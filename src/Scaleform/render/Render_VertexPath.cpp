// Functions of Scaleform/render/Render_VertexPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <math.h>
#include "layout/Render_ArrayPaged_VertexBasic.h"

// @f4 0x14242f960  Scaleform/render/Render_VertexPath.cpp:28
namespace ns_Scaleform_Render_VertexPath_AddVertex {
extern "C" void Scaleform_Render_ArrayPaged_VertexBasic_allocPage(void* self, uint64_t count);

struct VertexPath {
    uint8_t unk00[8];
    uint64_t Size;
    uint64_t Vertices_Size;
    uint64_t unk18;
    void** unk20;
};

extern "C" void Scaleform_Render_VertexPath_AddVertex(VertexPath* self, float x, float y)
{
    uint64_t rdi = self->Vertices_Size >> 4;
    VertexPath* rbx = reinterpret_cast<VertexPath*>(reinterpret_cast<uint8_t*>(self) + 8);
    float pair[2];
    pair[0] = x;
    pair[1] = y;
    if (rdi >= rbx->Vertices_Size) {
        Scaleform_Render_ArrayPaged_VertexBasic_allocPage(rbx, rdi);
    }
    uint32_t edx = static_cast<uint32_t>(rbx->Size);
    void** rcx = rbx->unk20;
    uint64_t rax = *reinterpret_cast<uint64_t*>(pair);
    rcx = reinterpret_cast<void**>(rcx[rdi]);
    edx &= 0xf;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rcx) + static_cast<uint64_t>(edx) * 8) = rax;
    ++rbx->Size;
}
}   // namespace ns_Scaleform_Render_VertexPath_AddVertex

// @f4 0x14242f9e0  Scaleform/render/Render_VertexPath.cpp:21
// src: PDB 1.10.155 name Scaleform::Render::VertexPath::Clear; description (ours): initializes the selected object fields to their observed default values.
namespace Scaleform
{
namespace Render
{
struct VertexPath
{
    char pad0[0x10];
    unsigned __int64 Vertices_Size; // +0x10
    unsigned __int64 Vertices_NumPages; // +0x18
    unsigned __int64 Vertices_MaxPages; // +0x20
    uint64_t Vertices_Pages; // +0x28
    char pad30[0x8];
    unsigned __int64 Paths_Size; // +0x38
    unsigned __int64 Paths_NumPages; // +0x40
    unsigned __int64 Paths_MaxPages; // +0x48
    uint64_t Paths_Pages; // +0x50
    unsigned int LastVertex; // +0x58
};
}
}

void Scaleform_Render_VertexPath_Clear(uint8_t* fields) {
    Scaleform::Render::VertexPath* pThis = reinterpret_cast<Scaleform::Render::VertexPath*>(fields);
    pThis->Vertices_MaxPages = 0;
    pThis->Vertices_NumPages = 0;
    pThis->Vertices_Size = 0;
    pThis->Vertices_Pages = 0;
    pThis->Paths_MaxPages = 0;
    pThis->Paths_NumPages = 0;
    pThis->Paths_Size = 0;
    pThis->Paths_Pages = 0;
    pThis->LastVertex = 0;
}

// @f4 0x14242fa10  Scaleform/render/render_containers.h:199
namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_PathBasic {
class StandInClass {
public:
    void Scaleform_Render_ArrayPaged_ClearAndRelease_PathBasic();
};

void StandInClass::Scaleform_Render_ArrayPaged_ClearAndRelease_PathBasic()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_PathBasic

// @f4 0x14242fa30  Scaleform/render/render_containers.h:199
namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_VertexBasic {
class StandInClass {
public:
    void Scaleform_Render_ArrayPaged_ClearAndRelease_VertexBasic();
};

void StandInClass::Scaleform_Render_ArrayPaged_ClearAndRelease_VertexBasic()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_VertexBasic

// @f4 0x14242fa50  Scaleform/render/Render_VertexPath.cpp:34
namespace ns_Scaleform_Render_VertexPath_ClosePath {
// src: Scaleform GFx 4.3.28, Src/Render/Render_VertexPath.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14242fa50
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
}
namespace Scaleform { namespace Render {
class LinearHeap
{
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }
    UPInt GetSize() const
    {
        return Size;
    }
    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }
    const T& Back() const
    {
        return (*this)[Size - 1];
    }
private:
    void allocPage(UPInt nb);
    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
}}
namespace Scaleform { namespace Render {
struct VertexBasic
{
    float x,y;
};
struct PathBasic
{
};
class TessBase
{
};
class VertexPath : public TessBase
{
public:
    virtual void        ClosePath();
private:
    ArrayPaged<VertexBasic, 4, 16>  Vertices;
    ArrayPaged<PathBasic, 2, 4>     Paths;
    unsigned                        LastVertex;
};
}}
namespace Scaleform { namespace Render {
void VertexPath::ClosePath()
{
    if (Vertices.GetSize() - LastVertex > 2 &&
        (Vertices[LastVertex].x != Vertices.Back().x ||
         Vertices[LastVertex].y != Vertices.Back().y))
    {
        Vertices.PushBack(Vertices[LastVertex]);
    }
}
}}
}   // namespace ns_Scaleform_Render_VertexPath_ClosePath

// @f4 0x14242fb50  Scaleform/render/Render_VertexPath.cpp:44
namespace ns_Scaleform_Render_VertexPath_FinalizePath {
// src: Scaleform GFx 4.3.28, Src/Render/Render_VertexPath.cpp (VertexPath::FinalizePath)
// src: Scaleform GFx 4.3.28, Src/Render/Render_TessDefs.h (VertexPath, TessBase, VertexBasic, PathBasic)
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_ArrayPaged.h (ArrayPagedBase accessors, PushBack, CutAt)

namespace Scaleform {

typedef size_t UPInt;

struct LinearHeap;

// The LH allocator holds the heap pointer; it is the first base, so the array starts 8 bytes in.
struct AllocatorBaseLH
{
    LinearHeap* Heap;
};

template<class T, int SID> struct AllocatorPagedLH_POD : AllocatorBaseLH {};

// Out-of-line page growth (ArrayPagedBase::allocatePage) for the paths array.
extern "C" void Scaleform_Render_ArrayPaged_PathBasic_allocPage(void* self, UPInt nb);

template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
public:
    enum PageConsts
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    void PushBack(const T& val)
    {
        *acquireDataPtr() = val;
        ++Size;
    }

    void CutAt(UPInt newSize)
    {
        if (newSize < Size)
        {
            Size = newSize;
        }
    }

    UPInt GetSize() const { return Size; }

    const T& operator [] (UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
    T& operator [] (UPInt i) { return Pages[i >> PageShift][i & PageMask]; }

    const T& At(UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
    T& At(UPInt i) { return Pages[i >> PageShift][i & PageMask]; }

    const T& Back() const { return At(Size - 1); }
    T& Back() { return At(Size - 1); }

private:
    T* acquireDataPtr()
    {
        UPInt np = Size >> PageShift;
        if (np >= NumPages)
        {
            Scaleform_Render_ArrayPaged_PathBasic_allocPage(this, np);
        }
        return Pages[np] + (Size & PageMask);
    }

    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};

template<class T, int PageSh = 6, int PtrPoolInc = 64, int SID = 2>
class ArrayPagedPOD : public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> >
{
};

namespace Render {

struct VertexBasic
{
    float x, y;
};

struct PathBasic
{
    unsigned Start, Count;
};

struct Matrix2F
{
    float M[2][3];
};

class TessBase
{
public:
    virtual ~TessBase() {}
    virtual void        Clear() = 0;
    virtual float       GetLastX() const = 0;
    virtual float       GetLastY() const = 0;
    virtual void        AddVertex(float x, float y) = 0;
    virtual void        ClosePath() = 0;
    virtual void        FinalizePath(unsigned leftStyle, unsigned rightStyle,
                                     bool leftComplex, bool rightComplex) = 0;
    virtual void        Transform(const Matrix2F& m) = 0;
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2) = 0;
    virtual unsigned    GetVertexCount() const = 0;
    virtual unsigned    GetMeshCount() const = 0;
    virtual unsigned    GetMeshVertexCount(unsigned meshIdx) const = 0;
    virtual unsigned    GetMeshTriangleCount(unsigned meshIdx) const = 0;
};

class VertexPath : public TessBase
{
public:
    typedef float CoordType;
    typedef VertexBasic VertexType;

    virtual void        Clear();
    virtual float       GetLastX() const { return Vertices.Back().x; }
    virtual float       GetLastY() const { return Vertices.Back().y; }
    virtual void        AddVertex(float x, float y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool);

    virtual void        Transform(const Matrix2F&) {}
    virtual Matrix2F    StretchTo(float, float, float, float) { Matrix2F m; return m; }

    virtual unsigned    GetVertexCount() const { return 0; }
    virtual unsigned    GetMeshCount() const { return 0; }
    virtual unsigned    GetMeshVertexCount(unsigned) const { return 0; }
    virtual unsigned    GetMeshTriangleCount(unsigned) const { return 0; }

private:
    ArrayPagedPOD<VertexBasic, 4, 16>  Vertices;
    ArrayPagedPOD<PathBasic, 2, 4>     Paths;
    unsigned                           LastVertex;
};

void VertexPath::FinalizePath(unsigned, unsigned, bool, bool)
{
    if (Vertices.GetSize() - LastVertex < 3)
    {
        Vertices.CutAt(LastVertex);
    }
    else
    {
        PathBasic p = { LastVertex, (unsigned)Vertices.GetSize() - LastVertex };
        Paths.PushBack(p);
        LastVertex = (unsigned)Vertices.GetSize();
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_VertexPath_FinalizePath

// @f4 0x14242fbe0  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_PathBasic_2_4_PushBack {
struct Scaleform_Render_ArrayPaged_Scaleform_Render_PathBasic_2_4
{
    uint8_t unknown000[0x8];
    uint64_t Size;
    uint64_t NumPages;
    uint8_t unknown018[0x8];
    uint64_t** Pages;
};

void Scaleform_Render_ArrayPaged_PathBasic_allocPage(Scaleform_Render_ArrayPaged_Scaleform_Render_PathBasic_2_4* object, uint64_t blockIndex);

void Scaleform_Render_ArrayPaged_Scaleform_Render_PathBasic_2_4_PushBack(Scaleform_Render_ArrayPaged_Scaleform_Render_PathBasic_2_4* object, uint64_t* val)
{
    uint64_t blockIndex = object->Size >> 2;
    if (blockIndex >= object->NumPages)
        Scaleform_Render_ArrayPaged_PathBasic_allocPage(object, blockIndex);
    uint32_t slot = (uint32_t)object->Size & 3;
    object->Pages[blockIndex][slot] = *val;
    ++object->Size;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_PathBasic_2_4_PushBack

// @f4 0x14242fc40  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_VertexBasic_4_16_PushBack {
// A segmented array of pointers: 16 items per block.
struct Scaleform_Render_ArrayPaged_Scaleform_Render_VertexBasic_4_16 {
    void* pHeap;       // 00
    uint64_t Size;      // 08
    uint64_t NumPages; // 10
    char pad18[8];
    void*** Pages;      // 20

    void Scaleform_Render_ArrayPaged_Scaleform_Render_VertexBasic_4_16_PushBack(void* const& item);
};
// Make room for block `block`.
void Scaleform_Render_ArrayPaged_VertexBasic_allocPage(Scaleform_Render_ArrayPaged_Scaleform_Render_VertexBasic_4_16* list, uint64_t block);

// Append `item`, adding a block when the last one is full.
void Scaleform_Render_ArrayPaged_Scaleform_Render_VertexBasic_4_16::Scaleform_Render_ArrayPaged_Scaleform_Render_VertexBasic_4_16_PushBack(void* const& val)
{
    uint64_t block = Size >> 4;
    if (block >= NumPages)
    {
        Scaleform_Render_ArrayPaged_VertexBasic_allocPage(this, block);
    }
    Pages[block][Size & 0xf] = val;
    ++Size;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_VertexBasic_4_16_PushBack

// @f4 0x14242fca0  Scaleform/render/render_containers.h:250
// src: PDB 1.10.155 name Scaleform::Render::ArrayPaged::allocPage.
extern void* Scaleform_Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void Scaleform_Render_ArrayPaged_PathBasic_allocPage(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x4;
            fields[4] = reinterpret_cast<uintptr_t>(Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x20));
        }
    }
    void* entry = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x20);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}

// @f4 0x14242fd40  Scaleform/render/render_containers.h:250
// src: PDB 1.10.155 name Scaleform::Render::ArrayPaged::allocPage.
extern void* Scaleform_Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void Scaleform_Render_ArrayPaged_VertexBasic_allocPage(layout::Render_ArrayPaged_VertexBasic* fields, size_t index) {
    if (index >= fields->MaxPages) {
        if (fields->Pages) {
            void* table = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields->pHeap), 16 * fields->MaxPages);
            memcpy(table, reinterpret_cast<const void*>(fields->Pages), 8 * fields->NumPages);
            fields->Pages = reinterpret_cast<layout::Render_VertexBasic**>(table);
            fields->MaxPages *= 2;
        } else {
            fields->MaxPages = 0x10;
            fields->Pages = reinterpret_cast<layout::Render_VertexBasic**>(Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields->pHeap), 0x80));
        }
    }
    void* entry = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields->pHeap), 0x80);
    reinterpret_cast<void**>(fields->Pages)[index] = entry;
    ++fields->NumPages;
}

// @f4 0x14242fde0  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_PathBasic_2_4_dataPtr {
struct PathBasic
{
    uint64_t unknown000;
};

struct Scaleform_Render_ArrayPaged_Scaleform_Render_PathBasic_2_4
{
    uint8_t unknown000[0x8];
    uint64_t Size;
    uint64_t NumPages;
    uint8_t unknown018[0x8];
    PathBasic** Pages;
};

void Scaleform_Render_ArrayPaged_PathBasic_allocPage(Scaleform_Render_ArrayPaged_Scaleform_Render_PathBasic_2_4* object, uint64_t blockIndex);

PathBasic* Scaleform_Render_ArrayPaged_Scaleform_Render_PathBasic_2_4_dataPtr(Scaleform_Render_ArrayPaged_Scaleform_Render_PathBasic_2_4* object)
{
    uint64_t blockIndex = object->Size >> 2;
    if (blockIndex >= object->NumPages)
    {
        Scaleform_Render_ArrayPaged_PathBasic_allocPage(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->Size & 3;
    PathBasic* block = object->Pages[blockIndex];
    return &block[slot];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_PathBasic_2_4_dataPtr

// @f4 0x14242fe20  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_VertexBasic_4_16_dataPtr {
struct Scaleform_Render_ArrayPaged_Scaleform_Render_VertexBasic_4_16 {
    void* pHeap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    uint64_t** Pages;
};

extern void Scaleform_Render_ArrayPaged_VertexBasic_allocPage(Scaleform_Render_ArrayPaged_Scaleform_Render_VertexBasic_4_16* storage, size_t pageIndex);

uint64_t* Scaleform_Render_ArrayPaged_Scaleform_Render_VertexBasic_4_16_dataPtr(Scaleform_Render_ArrayPaged_Scaleform_Render_VertexBasic_4_16* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->Size / elementsPerPage;
    if (pageIndex >= storage->NumPages) {
        Scaleform_Render_ArrayPaged_VertexBasic_allocPage(storage, pageIndex);
    }
    return &storage->Pages[pageIndex][storage->Size % elementsPerPage];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_VertexBasic_4_16_dataPtr
