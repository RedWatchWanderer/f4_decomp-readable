// Functions of Scaleform/render/imagefiles/DDS_ImageReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include "enums/Scaleform_Render_ImageFileFormat.h"

// @f4 0x1424204e0  Scaleform/render/imagefiles/Render_ImageFileUtil.h:142
// Scaleform_Render_FileHeaderReader_4_ctor: initialises the object through the shared initialiser, handing it the
// member at +8 and the kind 4.

struct SharedInitTarget
{
    SharedInitTarget* Scaleform_Render_FileHeaderReader_4_ctor(void* file, void* header, void* headerSize);
    void Scaleform_Render_FileHeaderReaderImpl_ctor(void* a_arg1, void* a_arg2, void* a_arg3, void* a_member, unsigned char a_kind);

    void* unk00;
    void* member;
};

SharedInitTarget* SharedInitTarget::Scaleform_Render_FileHeaderReader_4_ctor(void* file, void* header, void* headerSize)
{
    Scaleform_Render_FileHeaderReaderImpl_ctor(file, header, headerSize, &member, 4);
    return this;
}

// @f4 0x142420550  Scaleform/render/imagefiles/DDS_ImageReader.cpp:163
namespace ns_Scaleform_Render_DDS_DDSFileImageSource_ctor {
extern uint8_t Scaleform_Render_DDS_DDSFileImageSource_vftable;

struct DDSHeaderInfo {
    uint8_t storage[8];
    DDSHeaderInfo& operator=(uint64_t value) {
        *reinterpret_cast<uint64_t*>(storage) = value;
        return *this;
    }
};

struct DDSFileImageSource {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pFile;
    uint64_t FilePos;
    uint64_t FileLen;
    uint8_t ImageDesc;
    uint8_t unk39;
    uint8_t unk3a;
    uint8_t unk3b;
    DDSHeaderInfo field3c;
    DDSHeaderInfo field44;
    DDSHeaderInfo field4c;
    DDSHeaderInfo field54;
    DDSHeaderInfo field5c;
    uint8_t HeaderInfo_DDSFmt_HasAlpha;
    uint8_t HeaderInfo_DDSFmt_ShiftR;
    uint8_t HeaderInfo_DDSFmt_ShiftG;
    uint8_t HeaderInfo_DDSFmt_ShiftB;
    uint8_t HeaderInfo_DDSFmt_ShiftA;
    uint8_t unk69;
    uint8_t unk6a;
    uint8_t unk6b;
    uint8_t HeaderInfo_OppositeEndian;
};

void Scaleform_Render_FileImageSource_ctor(DDSFileImageSource* object, void* arg1, void* arg2, uint32_t arg3);

DDSFileImageSource* Scaleform_Render_DDS_DDSFileImageSource_ctor(DDSFileImageSource* object, void* file, void* format)
{
    Scaleform_Render_FileImageSource_ctor(object, file, format, 0);
    object->ImageDesc = 0;
    object->vtable = &Scaleform_Render_DDS_DDSFileImageSource_vftable;
    object->field4c = 1;
    object->field3c = 0;
    object->field44 = 0;
    object->field5c = 0;
    object->field54 = 0;
    uint8_t value = object->HeaderInfo_DDSFmt_ShiftA;
    object->HeaderInfo_DDSFmt_HasAlpha = 0;
    object->HeaderInfo_DDSFmt_ShiftB = value;
    object->HeaderInfo_DDSFmt_ShiftG = value;
    object->HeaderInfo_DDSFmt_ShiftR = value;
    (&object->HeaderInfo_OppositeEndian)[0] = 0;
    return object;
}
}   // namespace ns_Scaleform_Render_DDS_DDSFileImageSource_ctor

// @f4 0x142420650
namespace ns_Scaleform_Render_ImageFileReader_Mixin_scalar_deleting_dtor_DDS {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_Render_ImageFileHandler_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Scaleform_Render_ImageFileReader_Mixin_scalar_deleting_dtor_DDS(UnkObject *object, unsigned char flags)
{
    object->vftable = &Scaleform_Render_ImageFileHandler_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_Render_ImageFileReader_Mixin_scalar_deleting_dtor_DDS

// @f4 0x142420680
namespace ns_Scaleform_Render_DDS_DDSFileImageSource_scalar_deleting_dtor {
extern "C" void Scaleform_Render_FileImageSource_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void* Scaleform_Render_DDS_DDSFileImageSource_vftable;

struct DDSFileImageSource {
    void* vtable;
};

extern "C" DDSFileImageSource* Scaleform_Render_DDS_DDSFileImageSource_scalar_deleting_dtor(DDSFileImageSource* self, uint32_t flags)
{
    self->vtable = &Scaleform_Render_DDS_DDSFileImageSource_vftable;
    Scaleform_Render_FileImageSource_dtor(self);
    if (flags & 1) {
        void* mgr = Scaleform_Memory_pGlobalHeap;
        void** vt = *reinterpret_cast<void***>(mgr);
        typedef void (*FreeFn)(void*, void*);
        FreeFn fn = reinterpret_cast<FreeFn>(vt[0x60 / 8]);
        fn(mgr, self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_DDS_DDSFileImageSource_scalar_deleting_dtor

// @f4 0x1424206d0
namespace ns_Scaleform_Render_DDS_FileReader_scalar_deleting_dtor {
extern void* Scaleform_Render_ImageFileHandler_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_DDS_FileReader_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_ImageFileHandler_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_DDS_FileReader_scalar_deleting_dtor

// @f4 0x142420750  Scaleform/render/imagefiles/DDS_ImageReader.cpp:121
namespace Scaleform {
namespace Render {
namespace DDS {
struct DDSDescr {
    uint32_t RGBBitCount;
    uint32_t RBitMask;
    uint32_t GBitMask;
    uint32_t BBitMask;
    uint32_t ABitMask;
    uint8_t HasAlpha;
    uint8_t ShiftR;
    uint8_t ShiftG;
    uint8_t ShiftB;
    uint8_t ShiftA;
};
}
}
}

static inline uint32_t bit_width(uint32_t value)
{
    uint32_t shift = 0;
    if (value != 0)
    {
        if ((value & 0xffffff) == 0)
        {
            value >>= 24;
            shift = 24;
        }
        else if ((value & 0xffff) == 0)
        {
            value >>= 16;
            shift = 16;
        }
        else if ((value & 0xff) == 0)
        {
            value >>= 8;
            shift = 8;
        }
        while ((value & 1) == 0)
        {
            value >>= 1;
            ++shift;
        }
    }
    return shift;
}

void Scaleform_Render_DDS_DDSDescr_CalcShifts(Scaleform::Render::DDS::DDSDescr* self)
{
    self->ShiftR = (uint8_t)bit_width(self->RBitMask);
    self->ShiftG = (uint8_t)bit_width(self->GBitMask);
    self->ShiftB = (uint8_t)bit_width(self->BBitMask);
    self->ShiftA = (uint8_t)bit_width(self->ABitMask);
}

// @f4 0x142420ae0  Scaleform/render/imagefiles/dds_imagefile.h:33
// Returns the fixed value 0x3; what the value means is not known yet.
int Scaleform_Render_DDS_FileReader_GetFormat()
{
    return Scaleform::Render::ImageFile_DDS;
}

// @f4 0x142420af0  Scaleform/render/imagefiles/DDS_ImageReader.cpp:168
struct Record
{
    int unk00;
    int unk04;
    int RefCount;
    int unk0c;
    int Format;
    int Size_Width;
    int Size_Height;
    int Use;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int HeaderInfo_Width;
    int HeaderInfo_Height;
    int HeaderInfo_Pitch;
    int HeaderInfo_Format;
    int HeaderInfo_MipmapCount;
};
int Scaleform_Render_DDS_DDSFileImageSource_GetMipmapCount(const Record* record)
{
    return record->HeaderInfo_MipmapCount;
}

// @f4 0x142420b00  Scaleform/render/imagefiles/DDS_ImageReader.cpp:183
namespace ns_Scaleform_Render_DDS_Image_ParseDDSHeader {
namespace Scaleform { namespace Render { namespace DDS {

struct ImageInfo {
    unsigned Width;
    unsigned Height;
    unsigned Pitch;
    unsigned Format;
    unsigned MipmapCount;
    unsigned DDSFmt_RGBBitCount;
    unsigned DDSFmt_RBitMask;
    unsigned DDSFmt_GBitMask;
    unsigned DDSFmt_BBitMask;
    unsigned DDSFmt_ABitMask;
    bool DDSFmt_HasAlpha;
};

// src: PC_PDB_2019 0x142420b00
bool Image_ParseDDSHeader(ImageInfo* pinfo, const unsigned* buf, const void** pdata)
{
    const unsigned* cur = buf;
    unsigned flags = *buf++;
    unsigned height = *buf++;
    if (flags & 2)
        pinfo->Height = height;
    unsigned width = *buf++;
    if (flags & 4)
        pinfo->Width = width;
    unsigned pitch = *buf++;
    unsigned hasPitch = flags & 8;
    if (hasPitch)
        pinfo->Pitch = pitch;
    else if (flags & 0x80000)
        pinfo->Pitch = (pitch / pinfo->Height) * 4;
    cur += 5;
    unsigned mips = *cur++;
    if (flags & 0x20000)
        pinfo->MipmapCount = mips;
    if (flags & 0x1000) {
        cur += 11;
        unsigned pfSize = *cur++;
        if (pfSize != 32)
            return false;
        unsigned pfFlags = *cur++;
        unsigned fourCC = *cur++;
        if (pfFlags & 4) {
            if (fourCC == 0x35545844)
                pinfo->Format = 0x34;
            else if (fourCC == 0x33545844)
                pinfo->Format = 0x33;
            else if (fourCC == 0x31545844)
                pinfo->Format = 0x32;
            else if ((fourCC - 0x32545844 & 0xFDFFFFFF) == 0)
                return false;
            else if (fourCC == 0x30315844)
                pinfo->Format = 0x35;
            else
                return false;
            cur += 5;
        } else if ((pfFlags & 0x40) || (pfFlags & 2)) {
            unsigned bits = *cur++;
            pinfo->DDSFmt_RGBBitCount = bits;
            switch (bits) {
            case 8:
                if (!(pfFlags & 2))
                    return false;
                pinfo->Format = 9;
                break;
            case 24:
                pinfo->Format = 3;
                break;
            case 32:
                pinfo->Format = 1;
                break;
            default:
                return false;
            }
            if (!hasPitch)
                pinfo->Pitch = (bits >> 3) * pinfo->Width;
            pinfo->DDSFmt_RBitMask = *cur++;
            pinfo->DDSFmt_GBitMask = *cur++;
            pinfo->DDSFmt_BBitMask = *cur++;
            unsigned a = *cur++;
            if (pfFlags & 1) {
                pinfo->DDSFmt_ABitMask = a;
                pinfo->DDSFmt_HasAlpha = true;
            }
        }
        if (pinfo->Format == 0)
            return false;
    } else {
        cur += 19;
    }
    if (pdata)
        *pdata = cur + 5;
    return true;
}

}}}
}   // namespace ns_Scaleform_Render_DDS_Image_ParseDDSHeader

// @f4 0x142420d20  Scaleform/render/imagefiles/DDS_ImageReader.cpp:328
struct Shifts {
    uint8_t unk00[0x14];
    uint8_t HasAlpha;
    uint8_t ShiftR;
    uint8_t ShiftG;
    uint8_t ShiftB;
    uint8_t ShiftA;
};

bool Scaleform_Render_DDS_ProcessUDDSData(uint8_t* buffer, size_t size, uint32_t format, const Shifts* ddsFmt) {
    if (format == 3) {
        for (uint32_t i = 0; (size_t)i < size; i += 3) {
            uint32_t v = ((uint32_t)buffer[i + 2] << 16) | ((uint32_t)buffer[i + 1] << 8) | buffer[i];
            buffer[i + 2] = (uint8_t)(v >> ddsFmt->ShiftB);
            buffer[i + 1] = (uint8_t)(v >> ddsFmt->ShiftG);
            buffer[i] = (uint8_t)(v >> ddsFmt->ShiftR);
        }
    } else if (format == 1) {
        for (uint32_t i = 0; (size_t)i < size; i += 4) {
            uint32_t v = ((uint32_t)buffer[i + 3] << 24) | ((uint32_t)buffer[i + 2] << 16) | ((uint32_t)buffer[i + 1] << 8) | buffer[i];
            buffer[i + 2] = (uint8_t)(v >> ddsFmt->ShiftB);
            buffer[i + 1] = (uint8_t)(v >> ddsFmt->ShiftG);
            buffer[i] = (uint8_t)(v >> ddsFmt->ShiftR);
            if (ddsFmt->HasAlpha) {
                buffer[i + 3] = (uint8_t)(v >> ddsFmt->ShiftA);
            } else {
                buffer[i + 3] = 0xFF;
            }
        }
    }
    return true;
}

// @f4 0x142420f90  Scaleform/render/imagefiles/DDS_ImageReader.cpp:446
namespace ns_Scaleform_Render_DDS_FileReader_ReadImageSource {
namespace Scaleform
{

class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void* Alloc(size_t size, const void* info); // +0x50
};

class File
{
public:
    virtual void v0();
    virtual void v1();
    virtual bool IsValid(); // +0x10
};

namespace Render
{

enum ImageFormat
{
    Image_None = 0
};

class TextureManager;
class ImageUpdateSync;

struct ImageCreateArgs
{
    unsigned int Use;
    MemoryHeap* pHeap;
    TextureManager* pManager;
    ImageUpdateSync* pUpdateSync;
    ImageFormat Format;
};

class ImageSource
{
public:
    virtual void v0();
    virtual void v1();
    virtual void Release(); // +0x10
};

namespace DDS
{

class DDSFileImageSource : public ImageSource
{
public:
    bool ReadHeader();
};

class FileReader
{
public:
    virtual ImageSource* ReadImageSource(File* file, ImageCreateArgs const& args) const;
};

} // namespace DDS
} // namespace Render
} // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

Scaleform::Render::DDS::DDSFileImageSource* Scaleform_Render_DDS_DDSFileImageSource_ctor(
    void* mem,
    Scaleform::File* file,
    Scaleform::Render::ImageFormat format);

// src: PC_PDB_2019 0x142420f90
Scaleform::Render::ImageSource* Scaleform::Render::DDS::FileReader::ReadImageSource(
    Scaleform::File* file,
    Scaleform::Render::ImageCreateArgs const& args) const
{
    if (!file || !file->IsValid())
    {
        return 0;
    }

    void* mem = Scaleform_Memory_pGlobalHeap->Alloc(0x70, 0);
    DDSFileImageSource* source = mem ? Scaleform_Render_DDS_DDSFileImageSource_ctor(mem, file, args.Format) : 0;
    if (source && !source->ReadHeader())
    {
        source->Release();
        return 0;
    }
    return source;
}
}   // namespace ns_Scaleform_Render_DDS_FileReader_ReadImageSource

// @f4 0x142b37e10  Scaleform/render/imagefiles/DDS_ImageReader.cpp:461
namespace ns_init_Scaleform_Render_DDS_FileReader_Instance {
void atexit_Scaleform_Render_DDS_FileReader_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_DDS_FileReader_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_DDS_FileReader_Instance);
}
}   // namespace ns_init_Scaleform_Render_DDS_FileReader_Instance

// @f4 0x142c01ba0
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'Scaleform::Render::DDS::FileReader::Instance'

extern char Scaleform_Render_ImageFileHandler_vftable;
extern void* Scaleform_Render_DDS_FileReader_Instance;

void atexit_Scaleform_Render_DDS_FileReader_Instance()
{
    Scaleform_Render_DDS_FileReader_Instance = &Scaleform_Render_ImageFileHandler_vftable;
}
