// Functions of Scaleform/render/imagefiles/SIF_ImageReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1424227f0
namespace ns_Scaleform_Render_SIF_SIFFileImageSource_ctor {
// Base subobject initialized by Scaleform_Render_FileImageSource_ctor (Scaleform RefCountImplCore-style layout).
struct GFxBase {
    void* vtable;          // 0x00
    uint32_t refCount;     // 0x08
    uint32_t flags;        // 0x0c
    uint32_t handleId;     // 0x10
    uint32_t reserved;     // 0x14
    uint32_t localHandle;  // 0x18
    uint32_t state;        // 0x1c
    void* source;          // 0x20
    void* context;         // 0x28
    void* userData;        // 0x30
};

// Derived object: fixed-capacity array with an inline element buffer.
struct GFxArray : GFxBase {
    uint64_t occupied;     // 0x38
    uint32_t capacity;     // 0x40
    uint32_t alignment;    // 0x44
    void* data;            // 0x48
    uint64_t allocator;    // 0x50
    void* inlineItems[4];  // 0x58
};

extern "C" void Scaleform_Render_FileImageSource_ctor(GFxBase* self, void* source, uint32_t handleId, void* userData);
extern "C" char Scaleform_Render_SIF_SIFFileImageSource_vftable;

// Scaleform_Render_SIF_SIFFileImageSource_ctor: constructs a GFxArray, chaining to its base constructor.
GFxArray* Scaleform_Render_SIF_SIFFileImageSource_ctor(GFxArray* self, void* source, uint32_t handleId)
{
    Scaleform_Render_FileImageSource_ctor(self, source, handleId, 0);
    uint32_t* capacity = &self->capacity;
    self->vtable = &Scaleform_Render_SIF_SIFFileImageSource_vftable;
    self->occupied = 0;
    self->data = self->inlineItems;
    *capacity = 0x10000;
    self->allocator = 0;
    memset(self->inlineItems, 0, sizeof(self->inlineItems));
    return self;
}
}   // namespace ns_Scaleform_Render_SIF_SIFFileImageSource_ctor

// @f4 0x142422860
namespace ns_Scaleform_Render_SIF_SIFFileImageSource_dtor {
extern void* const Scaleform_Render_SIF_SIFFileImageSource_vftable[];

void Scaleform_Render_ImageData_freePlanes(void* data);
void Scaleform_Render_FileImageSource_dtor(void* source);

class MemoryHeap {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void* Alloc(unsigned __int64 size, const void* info);
    virtual void* Realloc(void* memory, unsigned __int64 size);
    virtual void Free(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct RefCounted
{
    long RefCount;
};

struct ImageData
{
    void* pPlane0;
    void* pPlane1;
    void* pPlane2;
    RefCounted* pImage;
    int PlaneCount;
    int Format;
    int Width;
    int Height;
    int Pitch;
    int Unk3C;
    int Unk40;
    int Unk44;
};

struct FileImageSource
{
    virtual ~FileImageSource();
    void* Unk08;
    void* Unk10;
    void* Unk18;
    void* Unk20;
    void* Unk28;
    void* Unk30;
};

struct SIFHeaderInfo
{
    int Width;
    int Height;
    int Format;
    int Unk0C;
    int Unk10;
    int Unk14;
};

struct SIFFileImageSource : public FileImageSource
{
    virtual ~SIFFileImageSource();
    ImageData Data;
    SIFHeaderInfo HeaderInfo;
};
// src: PC_PDB_2019 0x142422860
void Scaleform_Render_SIF_SIFFileImageSource_dtor(SIFFileImageSource* source)
{
    ImageData* pData = &source->Data;
    *reinterpret_cast<void* const**>(source) = Scaleform_Render_SIF_SIFFileImageSource_vftable;
    Scaleform_Render_ImageData_freePlanes(pData);
    RefCounted* pImage = pData->pImage;
    if (pImage && _InterlockedDecrement(&pImage->RefCount) == 0)
        Scaleform_Memory_pGlobalHeap->Free(pImage);
    Scaleform_Render_FileImageSource_dtor(source);
}
}   // namespace ns_Scaleform_Render_SIF_SIFFileImageSource_dtor

// @f4 0x1424228b0
namespace ns_Scaleform_Render_ImageFileReader_Mixin_scalar_deleting_dtor_SIF_ImageReader {
extern void* Scaleform_Render_ImageFileHandler_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_ImageFileReader_Mixin_scalar_deleting_dtor_SIF_ImageReader(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_ImageFileHandler_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_ImageFileReader_Mixin_scalar_deleting_dtor_SIF_ImageReader

// @f4 0x1424228e0
namespace ns_Scaleform_Render_SIF_FileReader_scalar_deleting_dtor {
extern char Scaleform_Render_ImageFileHandler_vftable;

// Frees an allocation made by the aligned allocator (src: reasoned name, mangled symbol in the executable).
void FreeDefaultAlignedAllocation(void* memory);

// Stand-in for a heap-allocated object whose first pointer is a table address.
struct Scaleform_Render_SIF_FileReader_scalar_deleting_dtor_Object {
	void** table;
};

void* Scaleform_Render_SIF_FileReader_scalar_deleting_dtor(Scaleform_Render_SIF_FileReader_scalar_deleting_dtor_Object* object, unsigned char flags)
{
	object->table = (void**)&Scaleform_Render_ImageFileHandler_vftable;
	if (flags & 1)
		FreeDefaultAlignedAllocation(object);
	return object;
}
}   // namespace ns_Scaleform_Render_SIF_FileReader_scalar_deleting_dtor

// @f4 0x142422990
namespace ns_Scaleform_Render_SIF_SIFFileImageSource_Decode {
// src: Scaleform GFx 4.3.28, Src/Render/ImageFiles/SIF_ImageReader.cpp, SIFFileImageSource::Decode
// src: PC_PDB_2019 0x142422990

namespace Scaleform {

typedef unsigned int       UInt32;
typedef unsigned short     UInt16;
typedef unsigned char      UByte;
typedef unsigned __int64   UPInt;

class MemoryHeap
{
public:
    virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
    virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
    virtual void m8(); virtual void m9(); virtual void m10();
    virtual void* Realloc(void* p, UPInt size);
    virtual void  Free(void* p);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;           // Memory::pGlobalHeap

namespace Render {

enum ImageFormat { Image_None = 0 };

struct Color
{
    UInt32 Raw;
    static Color FromColor32(UInt32 c) { Color r; r.Raw = c; return r; }
};

class Palette
{
    long            RefCount;
protected:
    UInt16          ColorCount;
    bool            HasAlphaFlag;
    Color           Colors[1];

public:
    Color& operator[] (unsigned i) { return Colors[i]; }

    void AddRef()  { _InterlockedExchangeAdd(&RefCount, 1); }
    void Release() { if ((_InterlockedExchangeAdd(&RefCount, -1) - 1) == 0) Scaleform_Memory_pGlobalHeap->Free(this); }

    static Palette* Create(unsigned colorCount, bool hasAlpha, MemoryHeap* heap = 0);
};

template<class C> class Ptr
{
public:
    C* pObject;
    Ptr() : pObject(0) {}
    const Ptr<C>& operator = (C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    C& operator * () const { return *pObject; }
};

struct ImagePlane
{
    UInt32  Width, Height;
    UPInt   Pitch, DataSize;
    UByte*  pData;
};

class ImageData
{
public:
    ImageFormat  Format;
    unsigned     Use;
    UByte        Flags;
    UByte        LevelCount;
    UInt16       RawPlaneCount;
    ImagePlane*  pPlanes;
    Ptr<Palette> pPalette;
    ImagePlane   Plane0;

    UPInt GetPitch() const { return pPlanes[0].Pitch; }
};

class File
{
public:
    virtual ~File();
    virtual void Pad1();
    virtual void Pad2();
    virtual void Pad3();
    virtual void Pad4();
    virtual void Pad5();
    virtual void Pad6();
    virtual void Pad7();
    virtual void Pad8();
    virtual void Pad9();
    virtual int Read(UByte* pbuffer, int numBytes);

    UByte   PRead8()  { UByte  v = 0; Read((UByte*)&v, 1); return v; }
    UInt16  PRead16() { UInt16 v = 0; Read((UByte*)&v, 2); return v; }
    UInt32  PRead32() { UInt32 v = 0; Read((UByte*)&v, 4); return v; }
    UByte   ReadUByte()   { return PRead8(); }
    UInt16  ReadUInt16()  { return PRead16(); }
    UInt32  ReadUInt32()  { return PRead32(); }
};

class ImageSource
{
public:
    virtual ~ImageSource();
    UPInt RefCountPad;
};

class FileImageSource : public ImageSource
{
protected:
    bool            seekFileToDecodeStart() const;

    ImageFormat     Format;
    struct ImageSize { unsigned Width, Height; } Size;
    unsigned        Use;
    File*           pFile;
    UPInt           FilePos;
    UPInt           FileLen;
    UPInt           ImageId;
};

namespace SIF {

struct SIFHeaderInfo
{
    ImageFormat Format;
    char        pad0[7];
    UByte       Flags;
    UByte       LevelCount;
    UInt16      RawPlaneCount;
    UInt32      Width, Height;
};

class SIFFileImageSource : public FileImageSource
{
public:
    typedef void (*CopyScanlineFunc)(UByte*, const UByte*, UPInt, Palette*, void*);
    virtual bool Decode(ImageData* pdest, CopyScanlineFunc copyScanline, void* arg) const;

    ImageData     Data;
    SIFHeaderInfo HeaderInfo;
};

bool SIFFileImageSource::Decode(ImageData* pdest, CopyScanlineFunc copyScanline, void* arg) const
{
    if (!seekFileToDecodeStart())
        return false;

    pdest->Flags |= HeaderInfo.Flags;

    UInt32 pitch = pFile->ReadUInt32();
    UInt32 dataSize = pFile->ReadUInt32();

    if (pdest->pPlanes[0].DataSize != dataSize || pdest->GetPitch() != pitch)
        return false;
    for (UPInt j = 0; j < pdest->pPlanes[0].DataSize; ++j)
    {
        pdest->pPlanes[0].pData[j] = pFile->ReadUByte();
    }

    for (UInt16 i = 1; i < pdest->RawPlaneCount; ++i)
    {
        UInt32 width = pFile->ReadUInt32();
        UInt32 height = pFile->ReadUInt32();
        UInt32 pitch = pFile->ReadUInt32();
        UInt32 dataSize = pFile->ReadUInt32();
        if (pdest->pPlanes[0].DataSize != dataSize || pdest->GetPitch() != pitch)
            return false;
        for (UPInt j = 0; j < pdest->pPlanes[i].DataSize; ++j)
        {
            pdest->pPlanes[i].pData[j] = pFile->ReadUByte();
        }
    }

    UInt16 colorCount = pFile->ReadUInt16();
    if (colorCount > 0)
    {
        bool hasAlpha = (pFile->ReadUByte() != 0);
        pdest->pPalette = Palette::Create(colorCount, hasAlpha);
        for (UInt16 i = 0; i < colorCount; ++i)
        {
            (*pdest->pPalette)[i] = Color::FromColor32(pFile->ReadUInt32());
        }
    }
    else
    {
        pdest->pPalette = 0;
    }
    return true;
}

}}}
}   // namespace ns_Scaleform_Render_SIF_SIFFileImageSource_Decode

// @f4 0x142422c90
namespace ns_Scaleform_Render_SIF_FileReader_GetFormat {
// Returns the fixed value 0xb; what the value means is not known yet.
int Scaleform_Render_SIF_FileReader_GetFormat()
{
    return 0xb;
}
}   // namespace ns_Scaleform_Render_SIF_FileReader_GetFormat

// @f4 0x142422ca0
namespace ns_Scaleform_Render_SIF_SIFFileImageSource_GetMipmapCount {
// The target object is only accessed at offset 0x8a; the preceding storage is
// represented by named stand-in fields so the access keeps its real offset.
struct TargetState {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint16_t field88;
    uint8_t  count;
};

// Returns the stored count, with a floor of one.
int Scaleform_Render_SIF_SIFFileImageSource_GetMipmapCount(TargetState *a1)
{
    unsigned int value = a1->count;
    return value < 1U ? 1U : value;
}
}   // namespace ns_Scaleform_Render_SIF_SIFFileImageSource_GetMipmapCount

// @f4 0x142422cc0
namespace ns_Scaleform_Render_ImageData_GetPitch {
struct Inner
{
    uint8_t unk00[0x8];
    void* value; // 0x08
};

struct Object
{
    void* Scaleform_Render_ImageData_GetPitch() const;

    uint8_t unk00[0x10];
    Inner* inner; // 0x10
};

// Returns the inner object's value.
void* Object::Scaleform_Render_ImageData_GetPitch() const
{
    return inner->value;
}
}   // namespace ns_Scaleform_Render_ImageData_GetPitch

// @f4 0x142422d50
namespace ns_Scaleform_Render_SIF_SIFFileImageSource_ReadHeader {
// src: Scaleform GFx 4.3.28, Src/Render/ImageFiles/SIF_ImageReader.cpp, SIFFileImageSource::ReadHeader
// src: PC_PDB_2019 0x142422d50


extern "C" int strncmp_2(const char*, const char*, unsigned __int64);

namespace Scaleform {
namespace Render {
namespace SIF {

typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef int SInt32;
typedef long long SInt64;

class File {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual SInt64 LTell();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual int Read(UByte* pbuf, int numBytes);
    virtual void v11(); virtual void v12(); virtual void v13();
    virtual int Seek(int offset, int origin);

    UInt32  PRead32() { UInt32 v = 0; Read((UByte*)&v, 4); return v; }
    UInt16  PRead16() { UInt16 v = 0; Read((UByte*)&v, 2); return v; }
    unsigned char PRead8() { unsigned char v = 0; Read((UByte*)&v, 1); return v; }
    inline UByte   ReadUByte()  { return (UByte)PRead8(); }
    inline UInt16  ReadUInt16() { return (UInt16)PRead16(); }
    inline UInt32  ReadUInt32() { return (UInt32)PRead32(); }
    inline SInt32  ReadSInt32() { return (SInt32)PRead32(); }
};

class ImageSize {
public:
    UInt32 Width, Height;
    ImageSize() {}
    ImageSize(UInt32 w, UInt32 h) : Width(w), Height(h) {}
    ImageSize& operator=(const ImageSize& o) { Width = o.Width; Height = o.Height; return *this; }
};

enum { Flag_AllocPlanes = 2 };

struct SIFHeaderInfo {
    SInt32  Format;
    UInt32  Height;
    UInt32  Width;
    UInt16  RawPlaneCount;
    UByte   LevelCount;
    UByte   Flags;
};

class FileImageSource {
public:
    virtual ~FileImageSource();
    UInt32 pad8;
    UInt32 pad0c;
    SInt32 Format;
    ImageSize Size;
    UInt32 Use;
    File* pFile;
    SInt64 FilePos;
    char pad30[8];
};

class SIFFileImageSource : public FileImageSource {
public:
    char Data[0x7c - 0x38];
    SIFHeaderInfo HeaderInfo;
    bool ReadHeader();
};

// src: PC_PDB_2019 0x142422d50
bool SIFFileImageSource::ReadHeader()
{
    UByte  fourcc[4];
    pFile->Read(fourcc, 4);
    if (strncmp_2((char*)fourcc, "SIF ", 4))
        return false;
    UByte hsize = pFile->ReadUByte();
    if (hsize != 4 + 1 + 4 + 4 + 1 + 1 + 2)
        return false;
    HeaderInfo.Format = Format = static_cast<SInt32>(pFile->ReadSInt32());
    Use = pFile->ReadUInt32();
    HeaderInfo.Flags = (pFile->ReadUByte() & (~Flag_AllocPlanes));
    HeaderInfo.LevelCount = pFile->ReadUByte();
    HeaderInfo.RawPlaneCount = pFile->ReadUInt16();

    HeaderInfo.Width = pFile->ReadUInt32();
    HeaderInfo.Height = pFile->ReadUInt32();

    Size = ImageSize(HeaderInfo.Width, HeaderInfo.Height);

    FilePos = pFile->LTell();
    return true;
}

}}}
}   // namespace ns_Scaleform_Render_SIF_SIFFileImageSource_ReadHeader

// @f4 0x142422ed0
namespace ns_Scaleform_Render_SIF_FileReader_ReadImageSource {
struct Source {
    virtual void v0();
    virtual void v1();
    virtual bool IsValid();
};

struct Params {
    char pad[0x20];
    uint32_t value;
};

struct Object {
    virtual void v0();
    virtual void v1();
    virtual void Destroy();
};

struct Allocator {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void* Allocate(uint32_t size, uint32_t align);
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

Object* Scaleform_Render_SIF_SIFFileImageSource_ctor(void* memory, Source* source, uint32_t value);
bool Scaleform_Render_SIF_SIFFileImageSource_ReadHeader(Object* object);

Object* Scaleform_Render_SIF_FileReader_ReadImageSource(void* unused, Source* source, Params* params)
{
    if (source && source->IsValid()) {
        void* memory = Scaleform_Memory_pGlobalHeap->Allocate(0x90, 0);
        Object* object;
        if (memory)
            object = Scaleform_Render_SIF_SIFFileImageSource_ctor(memory, source, params->value);
        else
            object = 0;
        if (object && !Scaleform_Render_SIF_SIFFileImageSource_ReadHeader(object)) {
            object->Destroy();
            return 0;
        }
        return object;
    }
    return 0;
}
}   // namespace ns_Scaleform_Render_SIF_FileReader_ReadImageSource

// @f4 0x142b37e40
namespace ns_init_Scaleform_Render_SIF_FileReader_Instance {
void atexit_Scaleform_Render_SIF_FileReader_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SIF_FileReader_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SIF_FileReader_Instance);
}
}   // namespace ns_init_Scaleform_Render_SIF_FileReader_Instance

// @f4 0x142c01bd0
namespace ns_atexit_Scaleform_Render_SIF_FileReader_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_ImageFileHandler_vftable;
extern void* Scaleform_Render_SIF_FileReader_Instance;

void atexit_Scaleform_Render_SIF_FileReader_Instance()
{
    Scaleform_Render_SIF_FileReader_Instance = &Scaleform_Render_ImageFileHandler_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SIF_FileReader_Instance
