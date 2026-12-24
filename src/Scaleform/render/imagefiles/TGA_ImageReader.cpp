// Functions of Scaleform/render/imagefiles/TGA_ImageReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14241fad0
namespace ns_Scaleform_Render_FileHeaderReader_18_ctor {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

void Scaleform_Render_FileHeaderReaderImpl_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned char);

Object* Scaleform_Render_FileHeaderReader_18_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Scaleform_Render_FileHeaderReaderImpl_ctor(apThis, auiArg1, auiArg2, auiArg3, &apThis->k8, 0x12);
	return apThis;
}
}   // namespace ns_Scaleform_Render_FileHeaderReader_18_ctor

// @f4 0x14241fb40
namespace ns_Scaleform_Render_TGA_TGAFileImageSource_ctor {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x30];
	unsigned int u38;
	unsigned char u3c;
	char pad3d[0x3];
	unsigned __int64 u40;
};

extern char Scaleform_Render_TGA_TGAFileImageSource_vftable[];
void Scaleform_Render_FileImageSource_ctor(Object*, unsigned __int64, unsigned __int64, unsigned int);

Object* Scaleform_Render_TGA_TGAFileImageSource_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Scaleform_Render_FileImageSource_ctor(apThis, auiArg1, auiArg2, 0);
	apThis->p0 = Scaleform_Render_TGA_TGAFileImageSource_vftable;
	apThis->u38 = 0;
	apThis->u3c = 0;
	apThis->u40 = 0;
	return apThis;
}
}   // namespace ns_Scaleform_Render_TGA_TGAFileImageSource_ctor

// @f4 0x14241fbb0
namespace ns_Scaleform_Render_TGA_TGAFileImageSource_dtor {
struct RefCountedBlock
{
    long refCount;
};

struct Owner
{
    uint8_t unk00[0x40];
    RefCountedBlock* block;
};

struct Allocator
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_FileImageSource_dtor(Owner* owner);

void Scaleform_Render_TGA_TGAFileImageSource_dtor(Owner* owner)
{
    RefCountedBlock* block = owner->block;
    if (block != 0)
    {
        if (_InterlockedDecrement(&block->refCount) == 0)
            Scaleform_Memory_pGlobalHeap->unk60(block);
    }
    Scaleform_Render_FileImageSource_dtor(owner);
}
}   // namespace ns_Scaleform_Render_TGA_TGAFileImageSource_dtor

// @f4 0x14241fbf0
namespace ns_Scaleform_Ptr_Scaleform_Render_Palette_operator_assign_TGA_ImageReader {
struct SharedBuffer
{
    long references;
};

struct Heap;
struct HeapDispatch
{
    void* precedingMethods[12];
    void (*free)(Heap* heap, SharedBuffer* buffer);
};
struct Heap
{
    HeapDispatch* dispatch;
};
extern Heap* Scaleform_Memory_pGlobalHeap;

struct BufferOwner
{
    SharedBuffer* buffer;

    BufferOwner& Scaleform_Ptr_Scaleform_Render_Palette_operator_assign_TGA_ImageReader(SharedBuffer* replacement);
};

BufferOwner& BufferOwner::Scaleform_Ptr_Scaleform_Render_Palette_operator_assign_TGA_ImageReader(SharedBuffer* replacement)
{
    SharedBuffer* previous = buffer;
    if (previous && !_InterlockedDecrement(&previous->references))
    {
        Heap* heap = Scaleform_Memory_pGlobalHeap;
        heap->dispatch->free(heap, previous);
    }
    buffer = replacement;
    return *this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Palette_operator_assign_TGA_ImageReader

// @f4 0x14241fc60
namespace ns_Scaleform_Render_ImageFileReader_Mixin_scalar_deleting_dtor_TGA_ImageReader {
void operator_delete_void(void *object);

extern void *Scaleform_Render_ImageFileHandler_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Scaleform_Render_ImageFileReader_Mixin_scalar_deleting_dtor_TGA_ImageReader(UnkObject *object, unsigned char flags)
{
    object->vftable = &Scaleform_Render_ImageFileHandler_vftable;
    if (flags & 1)
        operator_delete_void(object);
    return object;
}
}   // namespace ns_Scaleform_Render_ImageFileReader_Mixin_scalar_deleting_dtor_TGA_ImageReader

// @f4 0x14241fc90
namespace ns_Scaleform_Render_TGA_FileReader_scalar_deleting_dtor {
extern void* Scaleform_Render_ImageFileHandler_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_TGA_FileReader_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_ImageFileHandler_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_TGA_FileReader_scalar_deleting_dtor

// @f4 0x14241fcc0
namespace ns_Scaleform_Render_ImageFileHandler_scalar_deleting_dtor {
extern void* Scaleform_Render_ImageFileHandler_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_ImageFileHandler_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_ImageFileHandler_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_ImageFileHandler_scalar_deleting_dtor

// @f4 0x14241fcf0
namespace ns_Scaleform_Render_ImageFileReader_scalar_deleting_dtor {
extern void* Scaleform_Render_ImageFileHandler_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_ImageFileReader_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_ImageFileHandler_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_ImageFileReader_scalar_deleting_dtor

// @f4 0x14241fd20
namespace ns_Scaleform_Render_TGA_TGAFileImageSource_scalar_deleting_dtor {
namespace Scaleform {

class MemoryHeap;

// src: PC_PDB_2019 (the global heap pointer at 0x146577eb0)
extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned (Scaleform::MemoryHeap; the v-table slot at +0x60 frees)
class MemoryHeap {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Free(void* apMemory);   // v-table +0x60
};

// src: reasoned (Scaleform::RefCountNTSImpl: count at +0)
class RefCounted {
public:
    volatile long m_refCount;   // +0x00
};

// src: reasoned (Scaleform::Render::Palette)
class Palette : public RefCounted {
};

// src: reasoned (Scaleform::Ptr)
template <class T>
class Ptr {
public:
    T* pObject;   // +0x00

    Ptr() : pObject(0) {}
    ~Ptr() throw()
    {
        T* p = pObject;
        if (p)
        {
            if (_InterlockedDecrement(&p->m_refCount) == 0)
                Scaleform_Memory_pGlobalHeap->Free(p);
        }
    }
};

// src: PC_PDB_2019 (Scaleform's allocator base; the heap delete)
template <int N>
class NewOverrideBase {
public:
    static void operator delete(void* apMemory)
    {
        Scaleform_Memory_pGlobalHeap->Free(apMemory);
    }
};

namespace Render {

// src: PC_PDB_2019 (Scaleform::Render::FileImageSource)
class FileImageSource {
public:
    virtual ~FileImageSource() throw();
    uint8_t m_pad008[0x30];   // to +0x38
};

namespace TGA {

// src: PC_PDB_2019 0x14241fd20 (Scaleform::Render::TGA::TGAFileImageSource)
//
// The scalar deleting destructor is induced the same way as
// 0x1423ae590: the `Ptr` member's inline release runs first, then the base
// destructor call (0x142423400), and the `if (flags & 1)` tail reaches the
// Scaleform heap through NewOverrideBase's operator delete.  Declaring the Ptr
// and base destructors `throw()` keeps cl from adding exception-cleanup states
// under /EHsc, so this function really is 86 bytes with the pack's own flags.
class TGAFileImageSource : public FileImageSource, public NewOverrideBase<326> {
public:
    int SourceFormat;             // +0x38
    unsigned char ImageDesc;      // +0x3c
    uint8_t m_pad03d[3];
    Ptr<Palette> pColorMap;       // +0x40
};

}
}
}

// Emit the v-table (and with it the deleting destructor).  Inline + address
// taken keeps every emitted function a COMDAT, so the checker's size rule
// selects the one 86-byte ??_G.
inline void ForceTgaVTable()
{
    Scaleform::Render::TGA::TGAFileImageSource kSource;
    (void)kSource;
}
typedef void (*TgaVTableFn)();
TgaVTableFn g_pTgaVTable = &ForceTgaVTable;
}   // namespace ns_Scaleform_Render_TGA_TGAFileImageSource_scalar_deleting_dtor

// @f4 0x14241ff60
namespace ns_Scaleform_Render_TGA_FileReader_GetFormat {
// Returns the fixed value 0x5; what the value means is not known yet.
int Scaleform_Render_TGA_FileReader_GetFormat()
{
    return 0x5;
}
}   // namespace ns_Scaleform_Render_TGA_FileReader_GetFormat

// @f4 0x14241ff70
namespace ns_Scaleform_Render_ImageFileHandler_GetFormat {
// Returns the fixed value 0x1; what the value means is not known yet.
int Scaleform_Render_ImageFileHandler_GetFormat()
{
    return 0x1;
}
}   // namespace ns_Scaleform_Render_ImageFileHandler_GetFormat

// @f4 0x14241ff80
namespace ns_Scaleform_Render_TGA_TGAFileImageSource_GetMipmapCount {
// Returns a constant nonzero status value.
// src: reasoned name -- unconditional "true"/success predicate.
int AlwaysTrue()
{
    return 1;
}
}   // namespace ns_Scaleform_Render_TGA_TGAFileImageSource_GetMipmapCount

// @f4 0x14241ff90
namespace ns_Scaleform_Render_ImageFileHandler_IsReader {
// Always false (a trivial override).
bool Scaleform_Render_ImageFileHandler_IsReader()
{
    return false;
}
}   // namespace ns_Scaleform_Render_ImageFileHandler_IsReader

// @f4 0x14241ffa0
namespace ns_Scaleform_Render_ImageFileReader_IsReader {
// Always true (a trivial override).
bool Scaleform_Render_ImageFileReader_IsReader()
{
    return true;
}
}   // namespace ns_Scaleform_Render_ImageFileReader_IsReader

// @f4 0x14241ffb0
namespace ns_Scaleform_Render_ImageScanlineBufferImpl_IsValid {
struct UnknownData
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
    void* unknown010;
};

bool Scaleform_Render_ImageScanlineBufferImpl_IsValid(const UnknownData* object)
{
    if (object->unknown000 != 0 && object->unknown008 != 0 && object->unknown010 != NULL)
        return true;
    return false;
}
}   // namespace ns_Scaleform_Render_ImageScanlineBufferImpl_IsValid

// @f4 0x14241ffd0
namespace ns_Scaleform_Render_ImageFileHandler_IsWriter {
// Always false (a trivial override).
bool Scaleform_Render_ImageFileHandler_IsWriter()
{
    return false;
}
}   // namespace ns_Scaleform_Render_ImageFileHandler_IsWriter

// @f4 0x142b37e00
namespace ns_init_Scaleform_Render_TGA_FileReader_Instance {
void atexit_Scaleform_Render_TGA_FileReader_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_TGA_FileReader_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_TGA_FileReader_Instance);
}
}   // namespace ns_init_Scaleform_Render_TGA_FileReader_Instance

// @f4 0x142c01b90
namespace ns_atexit_Scaleform_Render_TGA_FileReader_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_ImageFileHandler_vftable;
extern void* Scaleform_Render_TGA_FileReader_Instance;

void atexit_Scaleform_Render_TGA_FileReader_Instance()
{
    Scaleform_Render_TGA_FileReader_Instance = &Scaleform_Render_ImageFileHandler_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_TGA_FileReader_Instance
