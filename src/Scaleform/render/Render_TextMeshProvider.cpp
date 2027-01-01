// Functions of Scaleform/render/Render_TextMeshProvider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <math.h>
#include <type_traits>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include <xlocale>
#include <intrin.h>
#include "shared/Matrix.h"
#include "shared/Matrix3x4.h"
#include "shared/MemoryHeap.h"
#include "shared/RefCounted.h"
#include "shared/Rect.h"
#include "shared/ScaleformHeap.h"
#include "enums/Scaleform_Render.h"
#include "types/Scaleform_MemoryHeap.h"
#include "types/Scaleform_Render_MeshProvider.h"
#include "layout/ArrayDataDH_TextMeshLayer.h"
#include "layout/ArrayDefaultPolicy.h"
#include "layout/List_TextMeshProvider.h"
#include "layout/Ptr_Fence.h"
#include "layout/Render_Fence.h"
#include "layout/Render_GlyphCache.h"

// @f4 0x1424688e0  Scaleform/kernel/sf_alg.h:401
// addr: 0x1424688e0
// src: reasoned name

extern "C" void Scaleform_Alg_QuickSortSliced_TmpTextMeshEntry(void* object, int zero, void* extra, void* value);

void Scaleform_Alg_QuickSort_TmpTextMeshEntry(void* object, void* value)
{
    void* extra = *reinterpret_cast<void**>(static_cast<char*>(object) + 8);
    Scaleform_Alg_QuickSortSliced_TmpTextMeshEntry(object, 0, extra, value);
    goto done;
done:;
}

// @f4 0x142468fc0  Scaleform/kernel/sf_alg.h:31
struct Block
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pFill;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

void Scaleform_Alg_Swap_Scaleform_Render_TmpTextMeshEntry(Block* a, Block* b)
{
    Block temp = *a;
    *a = *b;
    *b = temp;
}

// @f4 0x142469040  Scaleform/render/Render_TextMeshProvider.cpp:629
namespace ns_Scaleform_Render_calcMiter_Scaleform_Render_CornerVertex {
namespace Scaleform {
namespace Render {
// Private stand-in (Q5 debt): the listing passes each vertex by value in one integer register (8 bytes, x then y).
struct CornerVertex {
    float x, y;
};
namespace Math2D {
bool Intersection(float ax, float ay, float bx, float by, float cx, float cy, float dx, float dy, float *x, float *y,
                  float epsilon);
// point distance, inlined in the game
inline float Distance(float x1, float y1, float x2, float y2) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    return sqrtf(dx * dx + dy * dy);
}
template <class T> inline float Distance(const T &p1, const T &p2) { return Distance(p1.x, p1.y, p2.x, p2.y); }
} // namespace Math2D
} // namespace Render
} // namespace Scaleform
using namespace Scaleform::Render;

// src: PC_PDB_2019 0x142469040 Scaleform::Render::calcMiter<Scaleform::Render::CornerVertex> (static template; written
// as a free function of that address)
void Scaleform_Render_calcMiter_Scaleform_Render_CornerVertex(CornerVertex v0, CornerVertex v1, CornerVertex v2, float width, float *x, float *y) {
    float len1 = Math2D::Distance(v0, v1);
    float len2 = Math2D::Distance(v1, v2);
    float dx1 = width * (v1.y - v0.y) / len1;
    float dy1 = width * (v0.x - v1.x) / len1;
    float dx2 = width * (v2.y - v1.y) / len2;
    float dy2 = width * (v1.x - v2.x) / len2;
    *x = v1.x;
    *y = v1.y;
    // epsilon 0.001f is a literal-pool constant (real_3a83126f): bound as an extern the load is ordered after the
    // stores through x and y, the game loads it before them
    Math2D::Intersection(v0.x + dx1, v0.y + dy1, v1.x + dx1, v1.y + dy1, v1.x + dx2, v1.y + dy2, v2.x + dx2, v2.y + dy2,
                         x, y, 0.001f);
}
}   // namespace ns_Scaleform_Render_calcMiter_Scaleform_Render_CornerVertex

// @f4 0x1424695c0
namespace ns_Scaleform_Render_TextMeshLayer_ctor {
namespace Scaleform
{
namespace Render
{
namespace MatrixPoolImpl
{
struct DataHeader
{
    char pad0[0x8];
    unsigned long RefCount; // +0x8
};
}
}
}

namespace Scaleform
{
    namespace Render
    {
        struct PrimitiveFill
        {
            char pad0[0x8];
            int RefCount; // +0x8
        };
    }
}

extern char Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle[];
void Scaleform_RefCountImpl_AddRef(void* p);

namespace Scaleform {
namespace Render {

struct TextMeshLayer {
    int Type;
    unsigned int Start;
    unsigned int Count;
    void* pMesh;
    void* pMeshKey;
    void* pShape;
    void* M;
    void* pFill;
    float SizeScale;

    TextMeshLayer(TextMeshLayer const& __that);
};

// src: PC_PDB_2019 0x1424695c0
TextMeshLayer::TextMeshLayer(TextMeshLayer const& __that)
{
    Type = __that.Type;
    Start = __that.Start;
    Count = __that.Count;

    if (__that.pMesh != 0)
        Scaleform_RefCountImpl_AddRef(__that.pMesh);
    pMesh = __that.pMesh;

    if (__that.pMeshKey != 0)
        ++*(int*)((uint8_t*)__that.pMeshKey + 0x24);
    pMeshKey = __that.pMeshKey;

    if (__that.pShape != 0) {
        void* shape = __that.pShape;
        void* base = (uint8_t*)shape + 0x10;
        ((::Scaleform::Render::MeshProvider *)base)->AddRef();
    }
    pShape = __that.pShape;

    M = __that.M;
    if (M != Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle) {
        void* ref = *(void**)M;
        ++reinterpret_cast<Scaleform::Render::MatrixPoolImpl::DataHeader*>(ref)->RefCount;
    }

    void* fill = __that.pFill;
    if (fill != 0)
        ++((Scaleform::Render::PrimitiveFill*)fill)->RefCount;
    pFill = __that.pFill;

    SizeScale = __that.SizeScale;
}

}
}
}   // namespace ns_Scaleform_Render_TextMeshLayer_ctor

// @f4 0x1424696a0  Scaleform/render/Render_TextMeshProvider.cpp:313
namespace ns_Scaleform_Render_TextMeshProvider_ctor {
extern void* Scaleform_Render_TextMeshProvider_vftable[];
extern uint8_t Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

namespace Scaleform {

class MemoryHeap;

template <class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

struct ArrayDefaultPolicy
{
    uint64_t Capacity;
    ArrayDefaultPolicy() : Capacity(0) {}
};

template <class T, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    uint64_t Size;
    SizePolicy Policy;

    ArrayDataBase()
        : Data(0)
        , Size(0)
        , Policy()
    {
    }
};

template <class T, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, SizePolicy>
{
    const MemoryHeap* pHeap;

    ArrayDataDH(const MemoryHeap* pheap)
        : ArrayDataBase<T, SizePolicy>()
        , pHeap(pheap)
    {
    }
};

template <class ArrayData>
struct ArrayBase
{
    ArrayData Data;

    ArrayBase(const MemoryHeap* pheap)
        : Data(pheap)
    {
    }
};

template <class T, int SID, class SizePolicy>
struct ArrayDH : ArrayBase<ArrayDataDH<T, SizePolicy> >
{
    ArrayDH(const MemoryHeap* pheap)
        : ArrayBase<ArrayDataDH<T, SizePolicy> >(pheap)
    {
    }
};

template <class T, int SID, class SizePolicy>
struct ArrayDH_POD : ArrayDH<T, SID, SizePolicy>
{
    ArrayDH_POD(const MemoryHeap* pheap)
        : ArrayDH<T, SID, SizePolicy>(pheap)
    {
    }
};

namespace Render {

class GlyphCache
{
public:
    void* vftable;
    uint64_t RefCount;
    void* pCacheBaseVftable;
    void* pConfigVftable;
    uint64_t Param0;
    uint64_t Param1;
    uint64_t Param2;
    uint64_t Param3;
    uint64_t Param4;
    uint64_t Param5;
    uint64_t Param6;
    MemoryHeap* pHeap;
};

class TextNotifier;
struct TextMeshEntry;
struct TextMeshLayer;
class TextPrimitiveBundle;
class BundleEntry;
class Renderer2DImpl;

template <class T>
struct Rect
{
    T x1;
    T y1;
    T x2;
    T y2;

    Rect()
        : x1(0)
        , y1(0)
        , x2(0)
        , y2(0)
    {
    }
};

namespace MatrixPoolImpl {
struct HMatrix
{
    void* pHandle;

    HMatrix()
        : pHandle(&Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
    {
    }
};
}

class MeshProvider
{
public:
    void* vftable;

    MeshProvider()
        : vftable(Scaleform_Render_TextMeshProvider_vftable)
    {
    }
};

class TextMeshProvider : public MeshProvider, public ListNode<TextMeshProvider>
{
public:
    TextMeshProvider(GlyphCache* cache);

    GlyphCache* pCache;
    unsigned int Flags;
    ArrayDH_POD<TextNotifier*, 2, ArrayDefaultPolicy> Notifiers;
    ArrayDH<TextMeshEntry, 2, ArrayDefaultPolicy> Entries;
    ArrayDH<TextMeshLayer, 2, ArrayDefaultPolicy> Layers;
    uint64_t PinCount;
    TextPrimitiveBundle* pBundle;
    BundleEntry* pBundleEntry;
    float HeightRatio;
    float PadA4;
    uint64_t PadA8;
    Rect<float> ClipBox;
    Rect<float> ClearBox;
    Rect<float> Bounds;
    Renderer2DImpl* pRenderer;
    MatrixPoolImpl::HMatrix ClearBounds;
};

}
}

// src: PC_PDB_2019 0x1424696a0
Scaleform::Render::TextMeshProvider::TextMeshProvider(Scaleform::Render::GlyphCache* cache)
    : MeshProvider()
    , pCache(cache)
    , Flags(0)
    , Notifiers(cache->pHeap)
    , Entries(cache->pHeap)
    , Layers(cache->pHeap)
    , PinCount(0)
    , pBundle(0)
    , pBundleEntry(0)
    , HeightRatio(0.0f)
    , ClipBox()
    , ClearBox()
    , Bounds()
    , pRenderer(0)
    , ClearBounds()
{
}
}   // namespace ns_Scaleform_Render_TextMeshProvider_ctor

// @f4 0x142469760  Scaleform/render/Render_TextMeshProvider.h:283
namespace ns_Scaleform_Render_TmpTextStorage_ctor {
struct Scaleform_Render_TmpTextStorage;

// One of the two lists of the pool; it knows the pool it belongs to.
struct BlockList {
    BlockList(Scaleform_Render_TmpTextStorage* pool) : Size(0), NumPages(0), MaxPages(0), Pages(0) { pHeap = pool; }

    Scaleform_Render_TmpTextStorage* pHeap;
    void* Size;
    void* NumPages;
    void* MaxPages;
    void* Pages;
};

// A pool that takes memory from a heap in blocks of 8192 bytes and keeps two lists of them.
struct Scaleform_Render_TmpTextStorage {
    enum { BlockSize = 0x2000 };

    Scaleform_Render_TmpTextStorage(MemoryHeap* heap);

    MemoryHeap* LHeap_pHeap;
    size_t LHeap_Granularity;
    void* LHeap_pPagePool;
    void* LHeap_pLastPage;
    void* LHeap_MaxPages;
    BlockList Entries;
    BlockList Layers;
};

// Starts out empty on the given heap.
Scaleform_Render_TmpTextStorage::Scaleform_Render_TmpTextStorage(MemoryHeap* heap)
    : LHeap_pHeap(heap), LHeap_Granularity(BlockSize), LHeap_pPagePool(0), LHeap_pLastPage(0), LHeap_MaxPages(0), Entries(this), Layers(this)
{
}
}   // namespace ns_Scaleform_Render_TmpTextStorage_ctor

// @f4 0x1424697b0  Scaleform/render/Render_TextMeshProvider.h:498
// A pair of 32-bit values at +0x0 and +0x4.
struct ValuePair
{
	int VStart;   // 00
	int IStart;  // 04

	ValuePair* Scaleform_Render_TextMeshProvider_VertexCountType_ctor();
};

// Clears both values and returns the pair.
ValuePair* ValuePair::Scaleform_Render_TextMeshProvider_VertexCountType_ctor()
{
	VStart = 0;
	IStart = 0;
	return this;
}

// @f4 0x1424697c0
namespace ns_Scaleform_ArrayBase_dtor_TextNotifier {
struct MemoryHeap {
  virtual void Unknown00();
  virtual void Unknown08();
  virtual void Unknown10();
  virtual void Unknown18();
  virtual void Unknown20();
  virtual void Unknown28();
  virtual void Unknown30();
  virtual void Unknown38();
  virtual void Unknown40();
  virtual void Unknown48();
  virtual void Unknown50();
  virtual void Unknown58();
  virtual void Free(uint32_t *count);
};

extern MemoryHeap *Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_dtor_TextNotifier(void *object) {
  Scaleform_Memory_pGlobalHeap->Free(*reinterpret_cast<uint32_t **>(object));
}
}   // namespace ns_Scaleform_ArrayBase_dtor_TextNotifier

// @f4 0x1424697e0
void Scaleform_ArrayDataBase_dtor_TextMeshEntry();

void Scaleform_ArrayBase_dtor_TextMeshEntry(void)
{
    Scaleform_ArrayDataBase_dtor_TextMeshEntry();
}

// @f4 0x1424697f0
namespace ns_Scaleform_ArrayBase_dtor_TextMeshLayer {
struct ArrayBase { layout::ArrayDataDH_TextMeshLayer Data; };   // the members used here

struct MemoryHeap
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void Free(void* apArg);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_Render_TextMeshLayer_DestructArray(void* apA, void* apB);

void Scaleform_ArrayBase_dtor_TextMeshLayer(ArrayBase* apThis)
{
	Scaleform_ConstructorMov_Scaleform_Render_TextMeshLayer_DestructArray(apThis->Data.Data, *reinterpret_cast<void**>(&apThis->Data.Size));
	Scaleform_Memory_pGlobalHeap->Free(apThis->Data.Data);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_TextMeshLayer

// @f4 0x142469830
namespace ns_Scaleform_ArrayDH_dtor_TextMeshLayer {
struct Scaleform_ArrayDH_Scaleform_Render_TextMeshLayer_2 { layout::ArrayDataDH_TextMeshLayer Data; };   // the members used here

struct MemoryHeap
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void Free(void* apArg);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_Render_TextMeshLayer_DestructArray(void* apA, void* apB);

void Scaleform_ArrayDH_dtor_TextMeshLayer(Scaleform_ArrayDH_Scaleform_Render_TextMeshLayer_2* apThis)
{
	Scaleform_ConstructorMov_Scaleform_Render_TextMeshLayer_DestructArray(apThis->Data.Data, *reinterpret_cast<void**>(&apThis->Data.Size));
	Scaleform_Memory_pGlobalHeap->Free(apThis->Data.Data);
}
}   // namespace ns_Scaleform_ArrayDH_dtor_TextMeshLayer

// @f4 0x1424698a0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_TextMeshEntry {
// src: PC_PDB_2019 0x1424698a0


extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    // A reference-counted implementation object; Release drops one reference.
    class RefCountNTSImpl
    {
    public:
        void Release() const;
    };

    // A pointer that releases the object it owns.
    template <class T>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (m_pObject)
                m_pObject->Release();
        }

        T* m_pObject;
    };

    // The array's growth and shrink policy.
    struct ArrayDefaultPolicy
    {
        int GrowSize;
        int ShrinkSize;
    };

    // The heap allocator of the array's block.
    template <class T, int Align>
    struct AllocatorDH
    {
        static void Free(void* pData)
        {
            Scaleform_Memory_pGlobalHeap->Free(pData);
        }
    };

    template <class T, class Allocator, class Policy>
    struct ArrayDataBase
    {
        ~ArrayDataBase();

        T* Data;
        size_t Size;
        Policy PolicyField;
    };

    namespace Render
    {
        // One cached text mesh: a mesh reference and the data that describes it.
        struct TextMeshEntry
        {
            uint8_t m_head[8];
            Ptr<RefCountNTSImpl> m_mesh;
            uint8_t m_body[0x18];
        };
    }

    // src: PC_PDB_2019 0x1424698a0
    template <class T, class Allocator, class Policy>
    ArrayDataBase<T, Allocator, Policy>::~ArrayDataBase()
    {
        size_t i = Size;
        T* pItem = Data + i - 1;
        while (i > 0)
        {
            pItem->~T();
            --pItem;
            --i;
        }

        Allocator::Free(Data);
    }

    template struct ArrayDataBase<Render::TextMeshEntry, AllocatorDH<Render::TextMeshEntry, 2>, ArrayDefaultPolicy>;
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_TextMeshEntry

// @f4 0x142469910  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_TextMeshLayer {
struct TextMeshLayer;
struct Scaleform_ArrayDataBase { TextMeshLayer* Data; unsigned __int64 Size; };   // the members used here

struct MemoryHeap
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void Free(void* apArg);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_Render_TextMeshLayer_DestructArray(void* apA, void* apB);

void Scaleform_ArrayDataBase_dtor_TextMeshLayer(Scaleform_ArrayDataBase* apThis)
{
	Scaleform_ConstructorMov_Scaleform_Render_TextMeshLayer_DestructArray(apThis->Data, *reinterpret_cast<void**>(&apThis->Size));
	Scaleform_Memory_pGlobalHeap->Free(apThis->Data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_TextMeshLayer

// @f4 0x142469970
namespace ns_Scaleform_ArrayDataDH_dtor_TextMeshLayer {
struct MemoryHeap
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void Free(void* apArg);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_Render_TextMeshLayer_DestructArray(void* apA, void* apB);

void Scaleform_ArrayDataDH_dtor_TextMeshLayer(layout::ArrayDataDH_TextMeshLayer* apThis)
{
	Scaleform_ConstructorMov_Scaleform_Render_TextMeshLayer_DestructArray(apThis->Data, *reinterpret_cast<void**>(&apThis->Size));
	Scaleform_Memory_pGlobalHeap->Free(apThis->Data);
}
}   // namespace ns_Scaleform_ArrayDataDH_dtor_TextMeshLayer

// @f4 0x1424699a0  Scaleform/kernel/sf_arraystaticbuff.h:38
// Releases an object's buffer back into its own inline storage: the data pointer at +0x58
// normally addresses the storage at +0x18, and when it does not, the block is handed to the
// process-wide allocator before the pointer is reset and the count at +0x08 cleared.
// No name evidence was available for this function: it loads no string and holds no vtable or
// RTTI reference, the pack gives no owner, and its only cross-reference is a .pdata unwind
// entry (begin/end/unwind-info triple at 0x1469ea314), not a table of pointers.

// The allocator behind the global pointer, as far as this function uses it: the entry at
// +0x60 of that object's table, called with the block being released. Named for that use;
// nothing in this function names it.
struct PoolAllocator
{
    virtual void entry_00();
    virtual void entry_08();
    virtual void entry_10();
    virtual void entry_18();
    virtual void entry_20();
    virtual void entry_28();
    virtual void entry_30();
    virtual void entry_38();
    virtual void entry_40();
    virtual void entry_48();
    virtual void entry_50();
    virtual void entry_58();
    virtual void Free(void* block);    // +0x60
};

extern "C" {

// The allocator every buffer in this family is released through.
extern PoolAllocator* Scaleform_Memory_pGlobalHeap;
}

// Only the fields this function reaches: the count at +0x08, the inline storage at +0x18 and
// the data pointer at +0x58 that defaults to it.
struct InlineBufferedObject
{
    void*         pHeap;
    uint64_t      Size;
    uint64_t      Reserved;
    unsigned char Static[0x40];
    void*         Data;
};

void Scaleform_ArrayStaticBuffPOD_unsigned_long_16_2_dtor(InlineBufferedObject* self)
{
    if (self->Data != self->Static)
    {
        Scaleform_Memory_pGlobalHeap->Free(self->Data);
    }
    self->Data = self->Static;
    self->Size = 0;
}

// @f4 0x142469a10
namespace ns_Scaleform_Render_TextMeshLayer_dtor {
extern void* Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

void Scaleform_RefCountNTSImpl_Release(void* ptr);
void Scaleform_Render_MatrixPoolImpl_DataHeader_Release(void* value);
void Scaleform_Render_MeshKey_Release(void* ptr);
void Scaleform_RefCountImpl_Release(void* ptr);

struct MeshProvider_RCImpl
{
    virtual void unk00();
    virtual void unk08();
    virtual void Release();
};

struct VectorGlyphShape
{
    void* unk00;
    void* unk08;
    MeshProvider_RCImpl iface;
};

struct TextMeshLayer
{
    void* unk00;
    void* unk08;
    void* pMesh;
    void* pMeshKey;
    VectorGlyphShape* pShape;
    void** M;
    void* pFill;
};

void Scaleform_Render_TextMeshLayer_dtor(TextMeshLayer* self)
{
    if (self->pFill != 0)
        Scaleform_RefCountNTSImpl_Release(self->pFill);

    if (self->M != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
        Scaleform_Render_MatrixPoolImpl_DataHeader_Release(*self->M);

    if (self->pShape != 0)
        self->pShape->iface.Release();

    if (self->pMeshKey != 0)
        Scaleform_Render_MeshKey_Release(self->pMeshKey);

    if (self->pMesh != 0)
        return Scaleform_RefCountImpl_Release(self->pMesh);
}
}   // namespace ns_Scaleform_Render_TextMeshLayer_dtor

// @f4 0x142469a80  Scaleform/render/Render_TextMeshProvider.cpp:317
namespace ns_Scaleform_Render_TextMeshProvider_dtor {
struct SharedData;

struct EntryHandle
{
    SharedData* pHeader;
};

struct LoaderRecords;
struct ResourceEntries
{
    void* Data_Data;
    size_t Data_Size;
    size_t Data_Policy;
};

struct ScaleformHeap;
struct HeapDispatch
{
    void (*allocationMethods[12])();
    void (*Free)(ScaleformHeap*, void*);
};

struct ScaleformHeap
{
    const HeapDispatch* dispatch;
};

struct TextMeshProvider
{
    const void* dispatch;
    std::aligned_storage<0x20, 8>::type baseState;
    void* Notifiers_Data_Data;
    std::aligned_storage<0x18, 8>::type bufferState;
    ResourceEntries resources;
    void* Entries_Data_pHeap;
    LoaderRecords* Layers_Data_Data;
    size_t Layers_Data_Size;
    std::aligned_storage<0x70, 8>::type loaderState;
    EntryHandle* ClearBounds;
};

extern const void* const Scaleform_Render_TextMeshProvider_vftable[];
extern const void* const Scaleform_Render_MeshProvider_vftable[];
extern const EntryHandle Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;
extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_TextMeshProvider_Clear(TextMeshProvider*);
void Scaleform_Render_MatrixPoolImpl_DataHeader_Release(SharedData*);
void Scaleform_ConstructorMov_Scaleform_Render_TextMeshLayer_DestructArray(LoaderRecords*, size_t count);
void Scaleform_ArrayDataBase_dtor_TextMeshEntry(ResourceEntries*);

void Scaleform_Render_TextMeshProvider_dtor(TextMeshProvider* loader)
{
    loader->dispatch = Scaleform_Render_TextMeshProvider_vftable;
    Scaleform_Render_TextMeshProvider_Clear(loader);

    const EntryHandle* sharedData = loader->ClearBounds;
    if (sharedData != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
        Scaleform_Render_MatrixPoolImpl_DataHeader_Release(sharedData->pHeader);

    Scaleform_ConstructorMov_Scaleform_Render_TextMeshLayer_DestructArray(loader->Layers_Data_Data, loader->Layers_Data_Size);
    Scaleform_Memory_pGlobalHeap->dispatch->Free(Scaleform_Memory_pGlobalHeap, loader->Layers_Data_Data);
    Scaleform_ArrayDataBase_dtor_TextMeshEntry(&loader->resources);
    Scaleform_Memory_pGlobalHeap->dispatch->Free(Scaleform_Memory_pGlobalHeap, loader->Notifiers_Data_Data);
    loader->dispatch = Scaleform_Render_MeshProvider_vftable;
}
}   // namespace ns_Scaleform_Render_TextMeshProvider_dtor

// @f4 0x142469b10  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_Render_Fence_operator_assign_Render_TextMeshProvider {
uint64_t Scaleform_Render_Fence_Release(layout::Render_Fence*);

layout::Ptr_Fence* Scaleform_Ptr_Scaleform_Render_Fence_operator_assign_Render_TextMeshProvider(layout::Ptr_Fence* self, layout::Ptr_Fence* src)
{
    if (src->pObject != 0) {
        src->pObject->RefCount = (src->pObject->RefCount + 1);
    }
    if (self->pObject != 0) {
        Scaleform_Render_Fence_Release(self->pObject);
    }
    self->pObject = src->pObject;
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Fence_operator_assign_Render_TextMeshProvider

// @f4 0x142469b50  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_Mesh_operator_assign_Render_TextMeshProvider {
extern void Scaleform_RefCountImpl_Release(void*);

// Stand-in (Q5 flagged until include/ has the class).
class Scaleform_Ptr_Scaleform_Render_Mesh {
public:
    void* pObject;              // +0x00

    Scaleform_Ptr_Scaleform_Render_Mesh* Scaleform_Ptr_Scaleform_Render_Mesh_operator_assign_Render_TextMeshProvider(void* p2);
};

Scaleform_Ptr_Scaleform_Render_Mesh* Scaleform_Ptr_Scaleform_Render_Mesh::Scaleform_Ptr_Scaleform_Render_Mesh_operator_assign_Render_TextMeshProvider(void* src)
{
    void* old = pObject;
    if (old) {
        Scaleform_RefCountImpl_Release(old);
        pObject = src;
    } else {
        pObject = src;
    }
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Mesh_operator_assign_Render_TextMeshProvider

// @f4 0x142469b90  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_PrimitiveFill_operator_assign_Render_TextMeshProvider {

struct Scaleform_Ptr_Scaleform_Render_PrimitiveFill
{
    RefCounted* pObject;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Scaleform_Ptr_Scaleform_Render_PrimitiveFill* Scaleform_Ptr_Scaleform_Render_PrimitiveFill_operator_assign_Render_TextMeshProvider(Scaleform_Ptr_Scaleform_Render_PrimitiveFill* holder, RefCounted* psrc)
{
    if (psrc != NULL)
        ++psrc->refCount;

    RefCounted* previous = holder->pObject;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->pObject = psrc;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_PrimitiveFill_operator_assign_Render_TextMeshProvider

// @f4 0x142469cc0
uint64_t operator_delete_BGSAIWorldLocation(uint64_t);
uint64_t Scaleform_RefCountNTSImpl_Release(uint64_t);

uint64_t Scaleform_Render_TextMeshEntry_scalar_deleting_dtor(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value131 != 0) {
        Scaleform_RefCountNTSImpl_Release(value131);
    }
    if ((static_cast<uint8_t>(arg2) & 1) != 0) {
        operator_delete_BGSAIWorldLocation(arg1);
    }
    return arg1;
}

// @f4 0x142469d00
namespace ns_Scaleform_Render_TextMeshLayer_scalar_deleting_dtor {
void Scaleform_Render_TextMeshLayer_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* Scaleform_Render_TextMeshLayer_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_TextMeshLayer_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_TextMeshLayer_scalar_deleting_dtor

// @f4 0x142469d30
void Scaleform_Render_TextMeshProvider_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* Scaleform_Render_TextMeshProvider_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_TextMeshProvider_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}

// @f4 0x142469d60  Scaleform/render/Render_TextMeshProvider.cpp:436
namespace ns_Scaleform_Render_TextMeshProvider_AddNotifier {
namespace Scaleform {
template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID>
struct AllocatorDH_POD {
    static void Construct(void* p, const T& source) { *static_cast<T*>(p) = source; }
};
struct ArrayDefaultPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, size_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
    const void* pHeap;   // 18
};
namespace Render {
struct GlyphSlot;
class GlyphQueue { public: static void PinSlot(GlyphSlot* slot); };
struct TextNotifier { uint64_t a, b, pText; GlyphSlot* pSlot; };
class TextMeshProvider {
public:
    void AddNotifier(TextNotifier* notifier);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pCache;
    uint64_t unk20;
    ArrayDataDH<TextNotifier*, AllocatorDH_POD<TextNotifier*, 2>, ArrayDefaultPolicy> Notifiers;   // 28
};
}}

// src: PC_PDB_2019 0x142469d60
void Scaleform::Render::TextMeshProvider::AddNotifier(TextNotifier* notifier) {
    if (notifier) {
        Notifiers.PushBack(notifier);
        GlyphQueue::PinSlot(notifier->pSlot);
    }
}
}   // namespace ns_Scaleform_Render_TextMeshProvider_AddNotifier

// @f4 0x142469e10  Scaleform/render/Render_TextMeshProvider.cpp:377
namespace ns_Scaleform_Render_TextMeshProvider_AddToInUseList {
struct TextMeshProvider { char pad00[0x18]; layout::Render_GlyphCache* pCache; unsigned int Flags; };   // the members used here

void Scaleform_Render_TextMeshProvider_AddToInUseList(TextMeshProvider* self)
{
    const uint32_t flags = self->Flags;
    if ((static_cast<uint8_t>(flags) & 6) == 0) {
        layout::Render_GlyphCache* value2 = self->pCache;
        self->Flags = (flags | 2);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(&value2->TextInUse);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint64_t>(self) + 0x8) = value4;
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint64_t>(self) + 0x10) = reinterpret_cast<uint64_t>(value2) + 0x1238;
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(&value2->TextInUse);
        *reinterpret_cast<uint64_t*>(value7 + 0x10) = reinterpret_cast<uint64_t>(self);
        *reinterpret_cast<uint64_t*>(&value2->TextInUse) = reinterpret_cast<uint64_t>(self);
        return;
    }
}
}   // namespace ns_Scaleform_Render_TextMeshProvider_AddToInUseList

// @f4 0x142469e50  Scaleform/kernel/sf_array.h:469
namespace ns_Scaleform_ArrayBase_At {
struct TextMeshLayer
{
    uint8_t unk00[0x40];
};

struct Scaleform_ArrayBase
{
    TextMeshLayer* Scaleform_ArrayBase_At(uint64_t index) const;

    TextMeshLayer* Data_Data; // 0x00
};

// The address of the item at the index.
TextMeshLayer* Scaleform_ArrayBase::Scaleform_ArrayBase_At(uint64_t index) const
{
    return &Data_Data[index];
}
}   // namespace ns_Scaleform_ArrayBase_At

// @f4 0x142469e60  Scaleform/kernel/sf_array.h:543
namespace ns_Scaleform_ArrayBase_Back {
// A 64-byte element.
struct TextMeshLayer
{
	unsigned long long m_word00;
	unsigned long long m_word08;
	unsigned long long pMesh;
	unsigned long long pMeshKey;
	unsigned long long pShape;
	unsigned long long M;
	unsigned long long pFill;
	unsigned long long m_word38;
};

// A plain array of 64-byte entries: data, then count.
struct Scaleform_ArrayBase
{
	TextMeshLayer* Data_Data;
	unsigned long long Data_Size;

	TextMeshLayer* Scaleform_ArrayBase_Back();
};

TextMeshLayer* Scaleform_ArrayBase::Scaleform_ArrayBase_Back()
{
	return &Data_Data[Data_Size - 1];
}
}   // namespace ns_Scaleform_ArrayBase_Back

// @f4 0x14246a400  Scaleform/kernel/sf_arraystaticbuff.h:43
namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_long_16_2_Clear {
struct Alloc {
    void** vtbl;
    void Free(void* p) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[12])(this, p);
    }
};

extern "C" extern Alloc* Scaleform_Memory_pGlobalHeap;

struct Scaleform_ArrayStaticBuffPOD_unsigned_long_16_2 {
    uint64_t pHeap;
    uint64_t Size;
    uint8_t unk10[0x8];
    uint8_t Static[0x40];
    uint8_t* Data;

    // Frees heap-backed buffer if out-of-line and resets cursor to inline storage.
    // src: reasoned name
    void Reset();
};

void Scaleform_ArrayStaticBuffPOD_unsigned_long_16_2::Reset() {
    if (Data != Static) {
        Scaleform_Memory_pGlobalHeap->Free(Data);
    }
    Data = Static;
    Size = 0;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_long_16_2_Clear

// @f4 0x14246a460  Scaleform/render/Render_TextMeshProvider.cpp:345
namespace ns_Scaleform_Render_TextMeshProvider_Clear {
struct TextMeshProvider;
struct Object2;
struct Object3;
struct MemoryHeap;

struct TextMeshProvider
{
    uint8_t pad0[0x8];
    Object2* m8;
    Object3* m10;
    uint8_t pad18[0x8];
    int Flags;
    uint8_t pad24[0x24];
    unsigned char m48;
    uint8_t pad49[0x1f];
    void* Layers_Data_Data;
    void* Layers_Data_Size;
    void* Layers_Data_Policy;
    uint8_t pad80[0x10];
    void* pBundle;
    void* pBundleEntry;
    void Clear();
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10;
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ArrayDataBase_ClearAndRelease_TextMeshEntry(void*);
void Scaleform_Render_TextMeshProvider_ClearEntries(void*);
void Scaleform_ConstructorMov_Scaleform_Render_TextMeshLayer_DestructArray(void*, void*);
void Scaleform_Render_TextMeshProvider_UnpinSlots(void*);
void Scaleform_Render_TextPrimitiveBundle_removeEntryFromLayers(void*, void*);

void TextMeshProvider::Clear()
{
    if ((Flags & 6) != 0)
    {
        Flags &= ~2;
        if ((Flags & 6) == 4)
        {
            Flags &= ~4;
            Scaleform_Render_TextMeshProvider_UnpinSlots(this);
        }
        m8->m10 = m10;
        m10->m8 = m8;
        (*(__int64*)&m8) = -1;
        (*(__int64*)&m10) = -1;
    }
    if (pBundle != 0)
    {
        Scaleform_Render_TextPrimitiveBundle_removeEntryFromLayers(pBundle, pBundleEntry);
        pBundle = 0;
        pBundleEntry = 0;
    }
    Scaleform_Render_TextMeshProvider_ClearEntries(this);
    Scaleform_ArrayDataBase_ClearAndRelease_TextMeshEntry(&m48);
    Scaleform_ConstructorMov_Scaleform_Render_TextMeshLayer_DestructArray(Layers_Data_Data, Layers_Data_Size);
    Scaleform_Memory_pGlobalHeap->Free(Layers_Data_Data);
    Layers_Data_Data = 0;
    Layers_Data_Size = 0;
    Layers_Data_Policy = 0;
}
}   // namespace ns_Scaleform_Render_TextMeshProvider_Clear

// @f4 0x14246a530  Scaleform/kernel/sf_array.h:456
namespace ns_Scaleform_ArrayBase_ClearAndRelease_TextNotifier {
struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void Free(void* data);
};

struct Scaleform_ArrayBase
{
    void* Data_Data;
    void* Data_Size;
    void* Data_Policy;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_ClearAndRelease_TextNotifier(Scaleform_ArrayBase* object)
{
    Scaleform_Memory_pGlobalHeap->Free(object->Data_Data);
    object->Data_Data = nullptr;
    object->Data_Size = nullptr;
    object->Data_Policy = nullptr;
}
}   // namespace ns_Scaleform_ArrayBase_ClearAndRelease_TextNotifier

// @f4 0x14246a570  Scaleform/kernel/sf_array.h:456
namespace ns_Scaleform_ArrayBase_ClearAndRelease_TextMeshLayer {
struct Scaleform_ArrayBase
{
    void* Data_Data;
    void* Data_Size;
    void* Data_Policy;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void Free(void* resource);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ConstructorMov_Scaleform_Render_TextMeshLayer_DestructArray(void* first, void* second);

void Scaleform_ArrayBase_ClearAndRelease_TextMeshLayer(Scaleform_ArrayBase* object)
{
    Scaleform_ConstructorMov_Scaleform_Render_TextMeshLayer_DestructArray(object->Data_Data, object->Data_Size);
    void* resource = object->Data_Data;
    Scaleform_Memory_pGlobalHeap->Free(resource);
    object->Data_Data = nullptr;
    object->Data_Size = nullptr;
    object->Data_Policy = nullptr;
}
}   // namespace ns_Scaleform_ArrayBase_ClearAndRelease_TextMeshLayer

// @f4 0x14246a5b0  Scaleform/kernel/sf_array.h:105
namespace ns_Scaleform_ArrayDataBase_ClearAndRelease_TextNotifier {
struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void Free(void* data);
};

struct Scaleform_ArrayDataBase
{
    void* Data;
    void* Size;
    void* Policy;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_ClearAndRelease_TextNotifier(Scaleform_ArrayDataBase* object)
{
    Scaleform_Memory_pGlobalHeap->Free(object->Data);
    object->Data = nullptr;
    object->Size = nullptr;
    object->Policy = nullptr;
}
}   // namespace ns_Scaleform_ArrayDataBase_ClearAndRelease_TextNotifier

// @f4 0x14246a5e0  Scaleform/kernel/sf_array.h:105
namespace ns_Scaleform_ArrayDataBase_ClearAndRelease_TextMeshEntry {
struct MemoryHeap
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void Free(void* block); // slot 12
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Counted;

void Scaleform_RefCountNTSImpl_Release(Counted* object); // releases a reference

struct TextMeshEntry
{
    ~TextMeshEntry()
    {
        if (pFill)
        {
            Scaleform_RefCountNTSImpl_Release(pFill);
        }
    }

    uint64_t           unk00;
    Counted* pFill; // 0x08
    uint64_t           unk10;
    uint64_t           unk18;
    uint64_t           unk20;
};

struct Scaleform_ArrayDataBase
{
    void Scaleform_ArrayDataBase_ClearAndRelease_TextMeshEntry();

    TextMeshEntry* Data;     // 0x00
    uint64_t         Size;     // 0x08
    uint64_t         Policy; // 0x10
};

// Destroys the entries, frees the storage and empties the array.
void Scaleform_ArrayDataBase::Scaleform_ArrayDataBase_ClearAndRelease_TextMeshEntry()
{
    uint64_t count = Size;
    TextMeshEntry* entry = Data + count - 1;
    if (count)
    {
        do
        {
            entry->~TextMeshEntry();
            --entry;
        } while (--count);
    }
    Scaleform_Memory_pGlobalHeap->Free(Data);
    Data = NULL;
    Size = 0;
    Policy = 0;
}
}   // namespace ns_Scaleform_ArrayDataBase_ClearAndRelease_TextMeshEntry

// @f4 0x14246a660  Scaleform/kernel/sf_array.h:105
namespace ns_Scaleform_ArrayDataBase_ClearAndRelease_TextMeshLayer {
struct Scaleform_ArrayDataBase
{
    void* Data;
    void* Size;
    void* Policy;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void Free(void* resource);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ConstructorMov_Scaleform_Render_TextMeshLayer_DestructArray(void* first, void* second);

void Scaleform_ArrayDataBase_ClearAndRelease_TextMeshLayer(Scaleform_ArrayDataBase* object)
{
    Scaleform_ConstructorMov_Scaleform_Render_TextMeshLayer_DestructArray(object->Data, object->Size);
    void* resource = object->Data;
    Scaleform_Memory_pGlobalHeap->Free(resource);
    object->Data = nullptr;
    object->Size = nullptr;
    object->Policy = nullptr;
}
}   // namespace ns_Scaleform_ArrayDataBase_ClearAndRelease_TextMeshLayer

// @f4 0x14246a6c0  Scaleform/render/Render_TextMeshProvider.cpp:323
namespace ns_Scaleform_Render_TextMeshProvider_ClearEntries {
// src: PC_PDB_2019 0x14246a6c0

extern "C" void* const Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
class RefCountVImpl {
public:
    void Release();
};
class RefCountNTSImpl {
public:
    void Release() const;
};
namespace Render {
struct TextNotifier;
class GlyphQueue {
public:
    void RemoveNotifier(TextNotifier*);
};
class GlyphCache {
public:
    char pad[0x1098];
    GlyphQueue queue;
};
struct TextMeshEntry {
    unsigned short LayerType;
    unsigned short pad0;
    RefCountNTSImpl* pFill;
    RefCountVImpl* v;
    char pad1[0x10];
};
struct PointerArray {
    void* data;
    unsigned __int64 size;
    unsigned __int64 capacity;
};
struct NotifierArray {
    TextNotifier** Data_Data;
    unsigned __int64 Data_Size;
    unsigned __int64 Data_Policy;
};
struct EntryArray {
    TextMeshEntry* Data_Data;
    unsigned __int64 Data_Size;
    unsigned __int64 Data_Policy;
    __forceinline void clear()
    {
        size_t count = Data_Size;
        TextMeshEntry* current = Data_Data + count;
        if (count) {
            do {
                RefCountNTSImpl* nts = *(RefCountNTSImpl**)((char*)current - 0x20);
                if (nts) nts->Release();
                --current;
                --count;
            } while (count);
        }
        void* allocator = Scaleform_Memory_pGlobalHeap;
        ((::Scaleform::MemoryHeap *)allocator)->Free((void *)Data_Data);
        Data_Data = 0;
        Data_Size = 0;
        Data_Policy = 0;
    }
};
class TextMeshProvider {
public:
    char pad0[0x18];
    GlyphCache* pCache;
    unsigned int Flags;
    unsigned int padFlags;
    NotifierArray Notifiers;
    char padAfter[8];
    EntryArray Entries;
    void ClearEntries();
};
}
}

extern "C" void* const Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace Render {
void TextMeshProvider::ClearEntries()
{
    unsigned __int64 zero = 0;
    size_t i = zero;
    if (i < Notifiers.Data_Size) {
        do {
            pCache->queue.RemoveNotifier(Notifiers.Data_Data[i]);
            ++i;
        } while (i < Notifiers.Data_Size);
    }
    void* allocator = Scaleform_Memory_pGlobalHeap;
    ((::Scaleform::MemoryHeap *)allocator)->Free((void *)Notifiers.Data_Data);
    Notifiers.Data_Data = 0;
    Notifiers.Data_Size = zero;
    Notifiers.Data_Policy = zero;

    i = zero;
    unsigned short mask = 0xfffb;
    if (i < Entries.Data_Size) {
        size_t offset = zero;
        do {
            TextMeshEntry* entry = (TextMeshEntry*)((char*)Entries.Data_Data + offset);
            if (((unsigned short)(entry->LayerType - 8) & mask) == 0)
                entry->v->Release();
            ++i;
            offset += sizeof(TextMeshEntry);
        } while (i < Entries.Data_Size);
    }

    Entries.clear();
    Flags &= 0xfffffe1f;
}
}}
}   // namespace ns_Scaleform_Render_TextMeshProvider_ClearEntries

// @f4 0x14246b620  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_Scaleform_Render_TextMeshEntry_DestructArray {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x14246b620
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template<class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();
        void Release() const;

        mutable int RefCount;
    };


    namespace Render
    {
        class PrimitiveFill : public RefCountNTSImpl
        {
        };

        union TextEntryUnion
        {
            struct
            {
                uint64_t unk00;
                uint64_t unk08;
                uint64_t unk10;
            } Raw;
        };

        struct TextMeshEntry
        {
            uint16_t           LayerType;
            uint16_t           TextureId;
            unsigned long      mColor;
            Ptr<PrimitiveFill> pFill;
            TextEntryUnion     EntryData;
        };
    }

    template void ConstructorMov<Render::TextMeshEntry >::DestructArray(Render::TextMeshEntry* p, UPInt count);
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_Render_TextMeshEntry_DestructArray

// @f4 0x14246b720  Scaleform/render/Render_TextMeshProvider.cpp:64
// src: PDB 1.10.155 name Scaleform::Render::VectorGlyphShape::GetBounds; description (ours): copies the observed fields in order.
uint32_t* Scaleform_Render_VectorGlyphShape_GetBounds(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[20];
    dest[1] = src[21];
    dest[2] = src[22];
    dest[3] = src[23];
    return dest;
}

// @f4 0x14246b740  Scaleform/kernel/sf_array.h:100
namespace ns_Scaleform_ArrayDataBase_GetCapacity_TextNotifier {
struct UnkObject {
    uint64_t Data;
    uint64_t Size;
    void* Policy;
};

void* Scaleform_ArrayDataBase_GetCapacity_TextNotifier(UnkObject* self) {
    return self->Policy;
}
}   // namespace ns_Scaleform_ArrayDataBase_GetCapacity_TextNotifier

// @f4 0x14246b750  Scaleform/kernel/sf_array.h:100
namespace ns_Scaleform_ArrayDataBase_GetCapacity_TextMeshEntry {
struct UnkObject {
    uint64_t Data;
    uint64_t Size;
    void* Policy;
};

void* Scaleform_ArrayDataBase_GetCapacity_TextMeshEntry(UnkObject* self) {
    return self->Policy;
}
}   // namespace ns_Scaleform_ArrayDataBase_GetCapacity_TextMeshEntry

// @f4 0x14246b760  Scaleform/kernel/sf_array.h:100
namespace ns_Scaleform_ArrayDataBase_GetCapacity_TextMeshLayer {
struct UnkObject {
    uint64_t Data;
    uint64_t Size;
    void* Policy;
};

void* Scaleform_ArrayDataBase_GetCapacity_TextMeshLayer(UnkObject* self) {
    return self->Policy;
}
}   // namespace ns_Scaleform_ArrayDataBase_GetCapacity_TextMeshLayer

// @f4 0x14246b770  Scaleform/render/Render_TextLayout.h:285
struct TextLayout {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t Param_TextParam_pFont;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t Param_ShadowParam_pFont;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint8_t unk60;
    void* GetClipBox();
};

void* TextLayout::GetClipBox() {
    return &unk60;
}

// @f4 0x14246b780  Scaleform/render/Render_TextMeshProvider.cpp:72

class Owner
{
public:
    Rect Scaleform_Render_VectorGlyphShape_GetCorrectBounds() const;

    char pad00[0x50];
    Rect rect;    // 0x50
};

// Returns a copy of the rectangle.
Rect Owner::Scaleform_Render_VectorGlyphShape_GetCorrectBounds() const
{
    return rect;
}

// @f4 0x14246b7a0  Scaleform/render/Render_TextMeshProvider.cpp:1205
namespace ns_Scaleform_Render_TextMeshProvider_GetData {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned long UInt32;

    template <class T, int SID = 2>
    class ArrayDH
    {
    public:
        const T& operator[](UPInt index) const { return Data[index]; }
        T& operator[](UPInt index) { return Data[index]; }

        T* Data;
        UPInt Size;
        UPInt Policy;
        void* pHeap;
    };

    namespace Render
    {
        template <class T>
        class Matrix2x4
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
            {
                M[0][0] = 1;
                M[0][1] = 0;
                M[0][2] = 0;
                M[0][3] = 0;
                M[1][0] = 0;
                M[1][1] = 1;
                M[1][2] = 0;
                M[1][3] = 0;
            }

            void SetScaling(T s)
            {
                M[0][0] = s;
                M[1][1] = s;
            }
            void SetScaling2(T sx, T sy)
            {
                M[0][0] = sx;
                M[1][1] = sy;
            }
            Matrix2x4(T s)
            {
                SetIdentity();
                M[0][0] = s;
                M[1][1] = s;
            }
            static Matrix2x4 Scaling(T s)
            {
                Matrix2x4 m;
                m.M[0][0] = s;
                m.M[1][1] = s;
                return m;
            }
            static Matrix2x4 Scaling(T sx, T sy)
            {
                Matrix2x4 m;
                m.M[0][0] = sx;
                m.M[1][1] = sy;
                return m;
            }
            T& Sx() { return M[0][0]; }
            T& Sy() { return M[1][1]; }

            T M[2][4];
        };

        typedef Matrix2x4<float> Matrix2F;

        class Renderer2DImpl;
        class VertexOutput;

        class MeshBase
        {
        public:
            virtual ~MeshBase();

            Renderer2DImpl* GetRenderer() const { return pRenderer2D; }
            unsigned GetLayer() const { return Layer; }

            char pad08[0x50 - 0x08];
            Renderer2DImpl* pRenderer2D;
            char pad58[0x94 - 0x58];
            unsigned Layer;
            unsigned MGFlags;
        };

        enum TextLayerType
        {
            TextLayer_Background,
            TextLayer_Selection,
            TextLayer_Shadow,
            TextLayer_ShadowText,
            TextLayer_RasterText,
            TextLayer_PackedText,
            TextLayer_PackedDFAText,
            TextLayer_Images,
            TextLayer_Shapes,
            TextLayer_Underline,
            TextLayer_Cursor,
            TextLayer_Mask,
            TextLayer_Shapes_Masked,
            TextLayer_Underline_Masked
        };

        struct TextMeshLayer
        {
            TextLayerType Type;
            unsigned Start;
            char pad08[0x40 - 0x08];
        };

        struct TextMeshEntry
        {
            unsigned unk00;
            UInt32 mColor;
            void* pFill;
            float Coord[4];
            UInt32 BorderColor;
            unsigned unk24;
        };

        class TextMeshProvider
        {
        public:
            virtual ~TextMeshProvider();
            virtual bool GetData(MeshBase* mesh, VertexOutput* verOut, unsigned meshGenFlags);

        private:
            __declspec(noalias) bool generateRectangle(Renderer2DImpl* ren, VertexOutput* verOut, const Matrix2F& mtx, const float* coord, UInt32 fillColor, UInt32 borderColor, unsigned meshGenFlags);
            __declspec(noalias) bool generateSelection(Renderer2DImpl* ren, VertexOutput* verOut, const TextMeshLayer& layer, const Matrix2F& mtx, unsigned meshGenFlags);
            bool generateRasterMesh(VertexOutput* verOut, const TextMeshLayer& layer);
            bool generatePackedMesh(VertexOutput* verOut, const TextMeshLayer& layer);
            bool generateImageMesh(VertexOutput* verOut, const TextMeshLayer& layer);
            __declspec(noalias) bool generateUnderlines(Renderer2DImpl* ren, VertexOutput* verOut, const TextMeshLayer& layer, const Matrix2F& mtx, unsigned meshGenFlags);
            bool generateMask(VertexOutput* verOut, const TextMeshLayer& layer);

        public:
            void* RefCountData[2];
            void* pCache;
            unsigned Flags;
            void* Notifiers[4];
            ArrayDH<TextMeshEntry> Entries;
            ArrayDH<TextMeshLayer> Layers;
            UPInt PinCount;
            void* pBundle;
            void* pBundleEntry;
            float HeightRatio;
        };

        // src: PC_PDB_2019 0x14246b7a0
        bool TextMeshProvider::GetData(MeshBase* mesh, VertexOutput* verOut, unsigned meshGenFlags)
        {
            Renderer2DImpl* ren = mesh->GetRenderer();
            const TextMeshLayer& layer = Layers[mesh->GetLayer()];
            const TextMeshEntry& ent = Entries[layer.Start];
            Matrix2F mtx = Matrix2F::Scaling(HeightRatio);
            switch (layer.Type)
            {
            case TextLayer_Background:
                return generateRectangle(ren, verOut, mtx, ent.Coord, ent.mColor, ent.BorderColor, meshGenFlags);

            case TextLayer_Selection:
                return generateSelection(ren, verOut, layer, mtx, meshGenFlags);

            case TextLayer_Shadow:
            case TextLayer_ShadowText:
            case TextLayer_RasterText:
                return generateRasterMesh(verOut, layer);

            case TextLayer_PackedText:
            case TextLayer_PackedDFAText:
                return generatePackedMesh(verOut, layer);

            case TextLayer_Images:
                return generateImageMesh(verOut, layer);

            case TextLayer_Underline:
            case TextLayer_Underline_Masked:
                return generateUnderlines(ren, verOut, layer, mtx, meshGenFlags);

            case TextLayer_Cursor:
                return generateRectangle(ren, verOut, mtx, ent.Coord, ent.mColor, 0, meshGenFlags);

            case TextLayer_Mask:
                return generateMask(verOut, layer);

            case TextLayer_Shapes:
            case TextLayer_Shapes_Masked:
                break;
            }
            return false;
        }
    }
}
}   // namespace ns_Scaleform_Render_TextMeshProvider_GetData

// @f4 0x14246c1c0  Scaleform/render/Render_TextMeshProvider.h:411
// Returns the fixed value 0x1; what the value means is not known yet.
int Scaleform_Render_TextMeshProvider_GetFillCount()
{
    return 0x1;
}

// @f4 0x14246c1d0  Scaleform/render/Render_TextMeshProvider.cpp:92
// Returns the fixed value 0x1; what the value means is not known yet.
int Scaleform_Render_VectorGlyphShape_GetFillCount()
{
    return 0x1;
}

// @f4 0x14246c1e0  Scaleform/render/Render_TextMeshProvider.cpp:1263
namespace ns_Scaleform_Render_TextMeshProvider_GetFillData {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp, TextMeshProvider::GetFillData
// src: PC_PDB_2019 0x14246c1e0

namespace Scaleform { namespace Render {

typedef unsigned char UByte;
typedef unsigned int  UInt32;
typedef unsigned short UInt16;
typedef size_t UPInt;

enum FillType { Fill_None, Fill_Mask, Fill_SolidColor, Fill_VColor, Fill_Image, Fill_Gradient, Fill_VColor_TestKey };

enum PrimitiveFillType
{
    PrimFill_None, PrimFill_Mask, PrimFill_SolidColor, PrimFill_VColor, PrimFill_VColor_EAlpha,
    PrimFill_Texture, PrimFill_Texture_EAlpha, PrimFill_Texture_VColor, PrimFill_Texture_VColor_EAlpha,
    PrimFill_2Texture, PrimFill_2Texture_EAlpha, PrimFill_UVTexture, PrimFill_UVTextureAlpha_VColor,
    PrimFill_UVTextureDFAlpha_VColor, PrimFill_Type_Count
};

enum WrapMode { Wrap_Repeat = 0, Wrap_Clamp = 1, Wrap_Mask = 1 };
enum SampleMode { Sample_Point = 0, Sample_Linear = 2, Sample_Mask = 2 };

enum ImageFormat { Image_None = 0, Image_A8 = 9 };

enum TextLayerType
{
    TextLayer_Background, TextLayer_Selection, TextLayer_Shadow, TextLayer_ShadowText,
    TextLayer_RasterText, TextLayer_PackedText, TextLayer_PackedDFAText, TextLayer_Images,
    TextLayer_Shapes, TextLayer_Underline, TextLayer_Cursor, TextLayer_Mask,
    TextLayer_Shapes_Masked, TextLayer_Underline_Masked
};

enum { Mesh_Mask = 2 };

struct ImageFillMode
{
    UByte Fill;
    ImageFillMode() : Fill(Wrap_Repeat | Sample_Point) { }
    ImageFillMode(WrapMode wrap, SampleMode sample) : Fill((UByte)(wrap | sample)) { }
    ImageFillMode(const ImageFillMode& s) : Fill(s.Fill) { }
    void operator = (const ImageFillMode& s) { Fill = s.Fill; }
};

struct VertexFormat;
class GradientData;

class Image
{
public:
    virtual ~Image();
    virtual void Placeholder1();
    virtual void Placeholder2();
    virtual void Placeholder3();
    virtual ImageFormat GetFormat() const;
};

class FillData
{
public:
    FillData(FillType type);
    FillData(Image* p, ImageFillMode fm);

    void operator = (const FillData& s)
    {
        Type = s.Type;
        Color = s.Color;
        pGradient = s.pGradient;
        pImage = s.pImage;
        PrimFill = s.PrimFill;
        FillMode = s.FillMode;
        pVFormat = s.pVFormat;
    }

    FillType            Type;
    union
    {
        UInt32          Color;
        GradientData*   pGradient;
        Image*          pImage;
    };
    PrimitiveFillType   PrimFill;
    ImageFillMode       FillMode;
    const VertexFormat* pVFormat;
};

extern const VertexFormat Scaleform_Render_VertexXY16iCF32_Format;
extern const VertexFormat Scaleform_Render_RasterGlyphVertex_Format;
extern const VertexFormat Scaleform_Render_ImageGlyphVertex_Format;

struct PackedGlyph { char pad[16]; Image* pImage; };

struct TextMeshEntry
{
    UInt16 LayerType;
    UInt16 TextureId;
    UInt32 mColor;
    void*  pFill;
    union
    {
        struct { float Coord[4]; PackedGlyph* pGlyph; } PackedData;
        struct { float Coord[4]; Image* pImage; } ImageData;
    } EntryData;
};

struct TextMeshLayer
{
    TextLayerType Type;
    unsigned      Start;
    char          pad[56];
};

class GlyphCache
{
public:
    Image* GetImage(unsigned id);
};

class TextMeshProvider
{
public:
    virtual void GetFillData(FillData* data, unsigned layer, unsigned fillIndex, unsigned meshGenFlags);

    char          pad0[16];
    GlyphCache*   pCache;
    unsigned      Flags;
    char          pad1[36];
    TextMeshEntry* Entries;
    char          pad2[24];
    TextMeshLayer* Layers;
};

void TextMeshProvider::GetFillData(FillData* data, unsigned layer, unsigned fillIndex, unsigned meshGenFlags)
{
    if (meshGenFlags & Mesh_Mask)
    {
        *data = FillData(Fill_Mask);
        return;
    }

    switch (Layers[layer].Type)
    {
    case TextLayer_Background:
    case TextLayer_Selection:
    case TextLayer_Shapes:
    case TextLayer_Underline:
    case TextLayer_Cursor:
    case TextLayer_Shapes_Masked:
    case TextLayer_Underline_Masked:
        {
            *data = FillData(Fill_VColor);
            data->PrimFill = PrimFill_VColor;
            data->pVFormat = &Scaleform_Render_VertexXY16iCF32_Format;
            break;
        }

    case TextLayer_Shadow:
    case TextLayer_ShadowText:
    case TextLayer_RasterText:
        {
            Image* img = pCache->GetImage(Entries[Layers[layer].Start].TextureId);
            *data = FillData(img, ImageFillMode(Wrap_Clamp, Sample_Linear));
            data->PrimFill = PrimFill_UVTextureAlpha_VColor;
            data->pVFormat = &Scaleform_Render_RasterGlyphVertex_Format;
            break;
        }

    case TextLayer_PackedText:
        {
            Image* img = Entries[Layers[layer].Start].EntryData.PackedData.pGlyph->pImage;
            *data = FillData(img, ImageFillMode(Wrap_Clamp, Sample_Linear));
            if (img->GetFormat() == Image_A8)
            {
                data->PrimFill = PrimFill_UVTextureAlpha_VColor;
                data->pVFormat = &Scaleform_Render_RasterGlyphVertex_Format;
            }
            else
            {
                data->PrimFill = PrimFill_UVTexture;
                data->pVFormat = &Scaleform_Render_ImageGlyphVertex_Format;
            }
            break;
        }

    case TextLayer_PackedDFAText:
        {
            Image* img = Entries[Layers[layer].Start].EntryData.PackedData.pGlyph->pImage;
            *data = FillData(img, ImageFillMode(Wrap_Clamp, Sample_Linear));
            data->PrimFill = PrimFill_UVTextureDFAlpha_VColor;
            data->pVFormat = &Scaleform_Render_RasterGlyphVertex_Format;
            break;
        }

    case TextLayer_Images:
        {
            unsigned idx = Layers[layer].Start;
            Image* img = Entries[idx].EntryData.ImageData.pImage;
            *data = FillData(img, ImageFillMode(Wrap_Clamp, Sample_Linear));
            data->PrimFill = PrimFill_UVTexture;
            data->pVFormat = &Scaleform_Render_ImageGlyphVertex_Format;
            break;
        }

    case TextLayer_Mask:
        {
            *data = FillData(Fill_Mask);
            break;
        }
    }
}

}}
}   // namespace ns_Scaleform_Render_TextMeshProvider_GetFillData

// @f4 0x14246c4d0  Scaleform/render/Render_TextMeshProvider.cpp:274
namespace ns_Scaleform_Render_VectorGlyphShape_GetFillData {
struct FillData {
    uint32_t Type;
    uint32_t unk04;
    union {
        uint32_t intValue;
        double numberValue;
        void* objectValue;
    } data;
    uint32_t PrimFill;
    bool FillMode;
    uint8_t unk15[3];
    const void* pVFormat;
};

extern const uint8_t Scaleform_Render_VertexXY16iCF32_Format[];
FillData* Scaleform_Render_FillData_ctor_FillType(FillData* value, uint32_t kind);

void Scaleform_Render_VectorGlyphShape_GetFillData(void* unused, FillData* out) {
    FillData temp;
    FillData* source = Scaleform_Render_FillData_ctor_FillType(&temp, Scaleform::Render::Fill_VColor);
    out->Type = source->Type;
    out->data.intValue = source->data.intValue;
    out->data.numberValue = source->data.numberValue;
    out->data.objectValue = source->data.objectValue;
    out->PrimFill = source->PrimFill;
    out->FillMode = source->FillMode;
    out->PrimFill = Scaleform::Render::PrimFill_VColor;
    out->pVFormat = Scaleform_Render_VertexXY16iCF32_Format;
}
}   // namespace ns_Scaleform_Render_VectorGlyphShape_GetFillData

// @f4 0x14246c530  Scaleform/render/Render_TextMeshProvider.h:418
struct Arg2;

#pragma pack(push, 1)
struct Arg2
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int M_1_0;
	unsigned __int64 u14;
	unsigned int M_1_3;
};
#pragma pack(pop)

void Scaleform_Render_TextMeshProvider_GetFillMatrix(void*, void*, Arg2* apArg2)
{
	apArg2->u0 = 0x3f800000;
	apArg2->u14 = 0x3f800000;
	apArg2->u8 = 0;
	apArg2->M_1_0 = 0;
	apArg2->M_1_3 = 0;
}

// @f4 0x14246c550  Scaleform/render/Render_TextMeshProvider.cpp:283
// src: reasoned (two rows of four floats)
struct Rows2x4
{
    float m[8];
};

// Writes the identity rows (1,0,0,0) and (0,1,0,0); the first two arguments are unused.
void Scaleform_Render_VectorGlyphShape_GetFillMatrix(void* unused1, void* unused2, Rows2x4* out)
{
    out->m[0] = 1.0f;
    out->m[1] = 0.0f;
    out->m[2] = 0.0f;
    out->m[3] = 0.0f;
    out->m[4] = 0.0f;
    out->m[5] = 1.0f;
    out->m[6] = 0.0f;
    out->m[7] = 0.0f;
}

// @f4 0x14246c570  Scaleform/render/Render_GlyphCache.h:296
namespace ns_Scaleform_Render_GlyphCache_GetHeap {
struct GlyphCache {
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
    void* pHeap;
    void* GetHeap();
};

void* GlyphCache::GetHeap() {
    return pHeap;
}
}   // namespace ns_Scaleform_Render_GlyphCache_GetHeap

// @f4 0x14246c580  Scaleform/render/Render_TextMeshProvider.cpp:59
namespace ns_Scaleform_Render_VectorGlyphShape_GetIdentityBounds {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword50To0And54To4And58To8And5CToC(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[20];
    dest[1] = src[21];
    dest[2] = src[22];
    dest[3] = src[23];
    return dest;
}
}   // namespace ns_Scaleform_Render_VectorGlyphShape_GetIdentityBounds

// @f4 0x14246c700  Scaleform/render/Render_TextMeshProvider.h:407
// Object whose 32-bit field at +0x70 is read by the getter.
struct FieldHolder {
    const void* const* vtable;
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint32_t unk70;

    uint32_t Scaleform_Render_TextMeshProvider_GetLayerCount() const;
};

// Returns the 32-bit value stored at +0x70.
uint32_t FieldHolder::Scaleform_Render_TextMeshProvider_GetLayerCount() const
{
    return unk70;
}

// @f4 0x14246c710  Scaleform/render/Render_TextMeshProvider.cpp:87
// Returns the fixed value 0x1; what the value means is not known yet.
int Scaleform_Render_VectorGlyphShape_GetLayerCount()
{
    return 0x1;
}

// @f4 0x14246c720  Scaleform/render/Render_TextMeshProvider.cpp:1138
namespace ns_Scaleform_Render_TextMeshProvider_GetMaskClearBounds {
namespace Scaleform
{
namespace Render
{
struct TextMeshProvider
{
    char pad0[0xE8];
    uint64_t ClearBounds; // +0xE8
};
}
}

extern unsigned char Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle[];

uint64_t Scaleform_Render_TextMeshProvider_GetMaskClearBounds(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = reinterpret_cast<Scaleform::Render::TextMeshProvider*>(arg1)->ClearBounds;
    *reinterpret_cast<uint64_t*>(arg2) = value1;
    if (value1 == reinterpret_cast<uintptr_t>(Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)) {
        return arg2;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint32_t*>(value3 + 0x8) = (*reinterpret_cast<const uint32_t*>(value3 + 0x8) + 1);
    return arg2;
}
}   // namespace ns_Scaleform_Render_TextMeshProvider_GetMaskClearBounds

// @f4 0x14246c740  Scaleform/render/Render_GlyphCache.h:343
namespace ns_Scaleform_Render_GlyphCache_GetMaxGlyphHeight {
struct GlyphCache {
    char m_pad_0x0[0x10ac];
    int Queue_MaxSlotHeight;
    int GetMaxGlyphHeight();
};

int GlyphCache::GetMaxGlyphHeight() { return Queue_MaxSlotHeight; }
}   // namespace ns_Scaleform_Render_GlyphCache_GetMaxGlyphHeight

// @f4 0x14246c750  Scaleform/render/Render_GlyphCache.h:300
namespace ns_Scaleform_Render_GlyphCache_GetMaxRasterScale {
struct GlyphCache {
    char m_pad[0x3c];
    float Param_MaxRasterScale;
    float GetMaxRasterScale();
};

float GlyphCache::GetMaxRasterScale() { return Param_MaxRasterScale; }
}   // namespace ns_Scaleform_Render_GlyphCache_GetMaxRasterScale

// @f4 0x14246c760  Scaleform/render/Render_Matrix2x4.h:956
// Largest scale of the matrix's x/y axes: the longer of its first two columns,
// measured over the first two rows.
// src: reasoned (FUN_ placeholder until the owning class is known)
float Scaleform_Render_Matrix2x4_float_GetMaxScale(const Matrix* matrix)
{
    float scaleX = matrix->m[0][0] * matrix->m[0][0] + matrix->m[1][0] * matrix->m[1][0];
    float scaleY = matrix->m[0][1] * matrix->m[0][1] + matrix->m[1][1] * matrix->m[1][1];
    return sqrtf(scaleX > scaleY ? scaleX : scaleY);
}

// @f4 0x14246c7a0  Scaleform/render/Render_GlyphQueue.h:224
namespace ns_Scaleform_Render_GlyphQueue_GetMaxSlotHeight {
struct GlyphQueue
{
    int MinSlotSpace;
    int FirstTexture;
    int NumTextures;
    int TextureWidth;
    int TextureHeight;
    int MaxSlotHeight;
    int GetMaxSlotHeight() const;
};
int GlyphQueue::GetMaxSlotHeight() const
{
    return MaxSlotHeight;
}
}   // namespace ns_Scaleform_Render_GlyphQueue_GetMaxSlotHeight

// @f4 0x14246c7b0  Scaleform/render/Render_TextMeshProvider.cpp:470
namespace ns_Scaleform_Render_TextMeshProvider_GetMeshUseStatus {
struct TextMeshLayer {
    int Type;
    uint64_t unk08;
    void* pMesh;
    uint64_t pMeshKey;
    uint64_t pShape;
    uint64_t M;
    uint64_t pFill;
    uint64_t unk38;
};

struct TextMeshProvider {
    virtual void unk00();
    virtual void LocalUnk08();
    virtual void LocalUnk10();
    virtual void LocalUnk18();
    virtual void LocalUnk20();
    virtual void LocalUnk28();
    virtual void LocalUnk30();
    virtual void LocalUnk38();
    virtual void LocalUnk40();
    virtual uint32_t count();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t pCache;
    uint64_t unk20;
    uint64_t Notifiers_Data_Data;
    uint64_t Notifiers_Data_Size;
    uint64_t Notifiers_Data_Policy;
    uint64_t Notifiers_Data_pHeap;
    uint64_t Entries_Data_Data;
    uint64_t Entries_Data_Size;
    uint64_t Entries_Data_Policy;
    uint64_t Entries_Data_pHeap;
    TextMeshLayer* Layers_Data_Data;
    uint64_t Layers_Data_Size;
    uint64_t Layers_Data_Policy;
    uint64_t Layers_Data_pHeap;
    uint64_t PinCount;
    int GetMeshUseStatus();
};

int Scaleform_Render_Mesh_GetUseStatus(void* object);

int TextMeshProvider::GetMeshUseStatus()
{
    int result = 0;
    if (PinCount != 0)
        return Scaleform::Render::MUS_Pinned;

    for (uint64_t i = 0; i < count(); ++i)
    {
        TextMeshLayer* element = &Layers_Data_Data[(uint32_t)i];
        if (element->Type > 4)
            break;
        if (element->Type >= 2 && element->pMesh != 0)
        {
            int value = Scaleform_Render_Mesh_GetUseStatus(element->pMesh);
            if (value > result)
                result = value;
        }
    }
    return result;
}
}   // namespace ns_Scaleform_Render_TextMeshProvider_GetMeshUseStatus

// @f4 0x14246c910  Scaleform/render/Render_TextMeshProvider.cpp:80
// Always false (a trivial override).
bool Scaleform_Render_VectorGlyphShape_HitTestShape()
{
    return false;
}

// @f4 0x14246c920  Scaleform/render/render_glyphparam.h:117
namespace ns_Scaleform_Render_GlyphParam_IsBitmapFont {
// An object with packed flags at +0xc.  src: reasoned name
struct GlyphParam {
    char unknown000[0xc];
    uint16_t Flags;

    uint32_t Scaleform_Render_GlyphParam_IsBitmapFont() const;
};

// The 1-bit field at bit 8.
uint32_t GlyphParam::Scaleform_Render_GlyphParam_IsBitmapFont() const
{
    return (Flags >> 8) & 1;
}
}   // namespace ns_Scaleform_Render_GlyphParam_IsBitmapFont

// @f4 0x14246c930  Scaleform/render/render_glyphparam.h:120
namespace ns_Scaleform_Render_GlyphParam_IsFauxBold {
// An object with packed flags at +0xc.  src: reasoned name
struct GlyphParam {
    char unknown000[0xc];
    uint16_t Flags;

    uint32_t Scaleform_Render_GlyphParam_IsFauxBold() const;
};

// The 1-bit field at bit 3.
uint32_t GlyphParam::Scaleform_Render_GlyphParam_IsFauxBold() const
{
    return (Flags >> 3) & 1;
}
}   // namespace ns_Scaleform_Render_GlyphParam_IsFauxBold

// @f4 0x14246c940  Scaleform/render/render_glyphparam.h:121
namespace ns_Scaleform_Render_GlyphParam_IsFauxItalic {
// An object with packed flags at +0xc.  src: reasoned name
struct GlyphParam {
    char unknown000[0xc];
    uint16_t Flags;

    uint32_t Scaleform_Render_GlyphParam_IsFauxItalic() const;
};

// The 1-bit field at bit 4.
uint32_t GlyphParam::Scaleform_Render_GlyphParam_IsFauxItalic() const
{
    return (Flags >> 4) & 1;
}
}   // namespace ns_Scaleform_Render_GlyphParam_IsFauxItalic

// @f4 0x14246c950  Scaleform/render/Render_TextMeshProvider.h:377
bool Scaleform_Render_TextMeshProvider_IsInList(const void* self)
{
    return (*(static_cast<const unsigned char*>(self) + 0x20) & 0x6u) != 0;
}

// @f4 0x14246c960  Scaleform/render/Render_TextMeshProvider.h:376
namespace ns_Scaleform_Render_TextMeshProvider_IsInPinList {
// An object with flag bits at +0x20.
struct TextMeshProvider
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* pCache;
	unsigned int Flags;  // 20

	bool Scaleform_Render_TextMeshProvider_IsInPinList() const;
};

// True when, of bits 1 and 2, only bit 2 is set.
bool TextMeshProvider::Scaleform_Render_TextMeshProvider_IsInPinList() const
{
	return (Flags & 6) == 4;
}
}   // namespace ns_Scaleform_Render_TextMeshProvider_IsInPinList

// @f4 0x14246c970  Scaleform/kernel/sf_allocator.h:381
// Always true (a trivial override).
bool Scaleform_ConstructorMov_Scaleform_Render_TextMeshEntry_IsMovable()
{
    return true;
}

// @f4 0x14246c980  Scaleform/kernel/sf_allocator.h:381
// Always true (a trivial override).
bool Scaleform_ConstructorMov_Scaleform_Render_TextMeshLayer_IsMovable()
{
    return true;
}

// @f4 0x14246c990  Scaleform/kernel/sf_allocator.h:308
// Always true (a trivial override).
bool Scaleform_ConstructorPOD_Scaleform_Render_TextNotifier_IsMovable()
{
    return true;
}

// @f4 0x14246c9a0  Scaleform/render/Render_Font.h:308
namespace ns_Scaleform_Render_Font_IsRasterOnly {
struct Font
{
    uint32_t Scaleform_Render_Font_IsRasterOnly() const;

    uint8_t unk00[0x1C];
    uint32_t unkBits : 7; // 0x1C
    uint32_t flag : 1;    // bit 7
};

// Returns flag bit 7.
uint32_t Font::Scaleform_Render_Font_IsRasterOnly() const
{
    return flag;
}
}   // namespace ns_Scaleform_Render_Font_IsRasterOnly

// @f4 0x14246c9b0  Scaleform/render/Render_TextMeshProvider.cpp:1637
namespace ns_Scaleform_Render_TextMeshProvider_NeedsUpdate {
struct TextFieldParam
{
    char pad[0xc];
    uint8_t flags;      // 0x0c
};


float Scaleform_Render_TextMeshProvider_calcHeightRatio(void* a, void* b, void* c);

class TextMeshProvider
{
public:
    bool Scaleform_Render_TextMeshProvider_NeedsUpdate(void* a, void* b, void* c, TextFieldParam* options);

    char pad[0xa0];
    float HeightRatio;        // 0xa0
};

bool TextMeshProvider::Scaleform_Render_TextMeshProvider_NeedsUpdate(void* m, void* m4, void* vp, TextFieldParam* param)
{
    float value = Scaleform_Render_TextMeshProvider_calcHeightRatio(m, m4, vp);
    float scale = 0.85f;
    if (param->flags & 1)
        scale = 0.99f;
    float lim = HeightRatio;
    bool result = false;
    if (lim * scale > value || value > lim / scale)
        result = true;
    return result;
}
}   // namespace ns_Scaleform_Render_TextMeshProvider_NeedsUpdate

// @f4 0x14246ca20  Scaleform/render/Render_TextMeshProvider.cpp:54
// Does nothing (an empty override or callback).
void Scaleform_Render_VectorGlyphShape_OnEvict()
{
}

// @f4 0x14246ca30  Scaleform/render/Render_TextMeshProvider.cpp:415
namespace ns_Scaleform_Render_TextMeshProvider_OnEvictSlots {
void Scaleform_Render_TextMeshProvider_Clear();

void Scaleform_Render_TextMeshProvider_OnEvictSlots(void)
{
    Scaleform_Render_TextMeshProvider_Clear();
}
}   // namespace ns_Scaleform_Render_TextMeshProvider_OnEvictSlots

// @f4 0x14246ca40  Scaleform/render/Render_GlyphCache.h:317
extern void Scaleform_Render_GlyphQueue_PinSlot(void* value);

void Scaleform_Render_GlyphCache_PinSlot(void*, void* value)
{
    Scaleform_Render_GlyphQueue_PinSlot(value);
}

// @f4 0x14246ca50  Scaleform/render/Render_TextMeshProvider.cpp:446
namespace ns_Scaleform_Render_TextMeshProvider_PinSlots {
struct TextNotifier {
    uint8_t unk00[0x18];
    void* pSlot;
};

struct ItemArray {
    uint8_t unk00[0x28];
    TextNotifier** items;
    uint64_t count;
};

struct TextMeshProvider {
    uint8_t unk00[0x28];
    TextNotifier** Notifiers_Data_Data;
    uint64_t Notifiers_Data_Size;
    void PinSlots();
};

void Scaleform_Render_GlyphQueue_PinSlot(void* target);

void TextMeshProvider::PinSlots()
{
    for (uint64_t i = 0; i < Notifiers_Data_Size; ++i) {
        Scaleform_Render_GlyphQueue_PinSlot(Notifiers_Data_Data[i]->pSlot);
    }
}
}   // namespace ns_Scaleform_Render_TextMeshProvider_PinSlots

// @f4 0x14246caa0  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_TextNotifier {
struct Scaleform_ArrayBase;

void Scaleform_ArrayDataBase_Reserve_TextNotifier(Scaleform_ArrayBase* self, void* heap, uint64_t capacity) throw();

// Scaleform-style growable array of 8-byte values.
struct Scaleform_ArrayBase
{
    uint64_t* Data_Data;         // 0x00
    uint64_t Data_Size;          // 0x08
    uint64_t Data_Policy;      // 0x10
    void* Data_pHeap;             // 0x18

    void Scaleform_ArrayBase_PushBack_TextNotifier(const uint64_t* value);
};

void Scaleform_ArrayBase::Scaleform_ArrayBase_PushBack_TextNotifier(const uint64_t* val)
{
    void* h = Data_pHeap;
    uint64_t newSize = Data_Size + 1;
    if (newSize < Data_Size)
    {
        if (newSize < (Data_Policy >> 1))
            Scaleform_ArrayDataBase_Reserve_TextNotifier(this, h, newSize);
    }
    else if (newSize > Data_Policy)
    {
        Scaleform_ArrayDataBase_Reserve_TextNotifier(this, h, newSize + (newSize >> 2));
    }
    Data_Size = newSize;
    Data_Data[newSize - 1] = *val;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_TextNotifier

// @f4 0x14246cb10  Scaleform/kernel/sf_array.h:306
namespace ns_Scaleform_ArrayDataDH_PushBack_TextNotifier {
namespace Scaleform {

typedef uint64_t UPInt;

class MemoryHeap;

namespace Render {
struct TextNotifier;
}

// Plain-data elements: construction is a copy, destruction does nothing.
template <class T>
struct ConstructorPOD {
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void DestructArray(T*, UPInt) {}
};

// Allocates array storage from an explicitly given heap under the stat id SID.
template <class T, int SID>
struct AllocatorDH_POD : ConstructorPOD<T> {};

struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize) {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1)) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const T& val);

    MemoryHeap* pHeap;
};

// src: PC_PDB_2019 0x14246cb10
template <class T, class Allocator, class SizePolicy>
void ArrayDataDH<T, Allocator, SizePolicy>::PushBack(const T& val) {
    BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
    Allocator::Construct(this->Data + this->Size - 1, val);
}

template void ArrayDataDH<Render::TextNotifier*, AllocatorDH_POD<Render::TextNotifier*, 2>, ArrayDefaultPolicy>::PushBack(
    Render::TextNotifier* const& val);

}  // namespace Scaleform
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_TextNotifier

// @f4 0x14246cb80  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_TmpTextMeshEntry {
namespace Scaleform { namespace Render {

class LinearHeap;
class PrimitiveFill;

struct TmpTextMeshEntry
{
    unsigned short LayerType;       // 0x00
    unsigned short TextureId;       // 0x02
    unsigned int EntryIdx;          // 0x04
    unsigned long mColor;           // 0x08
    PrimitiveFill* pFill;           // 0x10
    unsigned char EntryData[24];    // 0x18
};

template <class T, unsigned S, unsigned PageSize>
class ArrayPaged
{
public:
    void PushBack(const T& val);

private:
    void allocPage(unsigned __int64 pageIdx);

    LinearHeap* pHeap;              // 0x00
    unsigned __int64 Size;          // 0x08
    unsigned __int64 NumPages;      // 0x10
    unsigned __int64 MaxPages;      // 0x18
    T** Pages;                      // 0x20
};

// src: PC_PDB_2019 0x14246cb80
template <>
void ArrayPaged<TmpTextMeshEntry, 6, 4>::PushBack(const TmpTextMeshEntry& val)
{
    unsigned __int64 pageIdx = Size >> 6;
    if (pageIdx >= NumPages)
        allocPage(pageIdx);
    Pages[pageIdx][Size & 63] = val;
    ++Size;
}

}}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_TmpTextMeshEntry

// @f4 0x14246cc10  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_TmpTextMeshLayer {
struct TmpTextMeshLayer
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

struct Scaleform_Render_ArrayPaged
{
    uint8_t unknown000[0x8];
    uint64_t Size;
    uint64_t NumPages;
    uint8_t unknown018[0x8];
    TmpTextMeshLayer** Pages;
};

void Scaleform_Render_ArrayPaged_allocPage_TmpTextMeshLayer(Scaleform_Render_ArrayPaged* container, uint64_t blockIndex);

void Scaleform_Render_ArrayPaged_PushBack_TmpTextMeshLayer(Scaleform_Render_ArrayPaged* container, TmpTextMeshLayer* val)
{
    uint64_t blockIndex = container->Size >> 4;
    if (blockIndex >= container->NumPages)
        Scaleform_Render_ArrayPaged_allocPage_TmpTextMeshLayer(container, blockIndex);
    uint32_t slot = (uint32_t)container->Size & 0xf;
    TmpTextMeshLayer* block = container->Pages[blockIndex];
    TmpTextMeshLayer* dest = &block[slot];
    dest->unknown000 = val->unknown000;
    dest->unknown008 = val->unknown008;
    dest->unknown010 = val->unknown010;
    ++container->Size;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_TmpTextMeshLayer

// @f4 0x14246cc80  Scaleform/kernel/sf_arraystaticbuff.h:51
namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_long_16_2_PushBack {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
    __forceinline void* Realloc(void* p, size_t sz) {
        return ((void* (*)(MemoryHeap*, void*, size_t))vtbl[11])(this, p, sz);
    }
    __forceinline void* AllocAutoHeap(const void* thisPtr, size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, const void*, size_t, const void*))vtbl[14])(this, thisPtr, sz, info);
    }
};

extern "C" extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


struct ArrayStaticBuffPOD {
    MemoryHeap* pHeap;
    size_t Size;
    size_t Reserved;
    uint32_t Static[16];
    uint32_t* Data;

    void PushBack(const uint32_t& val);
};

// src: PC_PDB_2019 0x14246cc80
void ArrayStaticBuffPOD::PushBack(const uint32_t& val) {
    if (Size < 16) {
        Static[Size++] = val;
        return;
    }
    if (Size == 16) {
        Reserved *= 2;
        uint32_t* newData;
        if (pHeap) {
            newData = static_cast<uint32_t*>(pHeap->Alloc(Reserved * sizeof(uint32_t), 0));
        } else {
            newData = static_cast<uint32_t*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, Reserved * sizeof(uint32_t), 0));
        }
        Data = newData;
        memcpy(newData, Static, sizeof(Static));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<uint32_t*>(Scaleform_Memory_pGlobalHeap->Realloc(Data, Reserved * sizeof(uint32_t)));
    }
    Data[Size++] = val;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_long_16_2_PushBack

// @f4 0x14246cdc0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_TextNotifier {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace Render {
struct TextNotifier;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14246cdc0
template <>
void ArrayDataBase<Scaleform::Render::TextNotifier*, AllocatorDH_POD<Scaleform::Render::TextNotifier*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH_POD<Scaleform::Render::TextNotifier*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::TextNotifier**)Allocator::Realloc(Data, sizeof(Scaleform::Render::TextNotifier*) * newCapacity);
        } else {
            Data = (Scaleform::Render::TextNotifier**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::TextNotifier*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_TextNotifier

// @f4 0x14246ce70  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_TextMeshEntry {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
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
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <int Stat>
	class AllocatorBaseDH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { AllocInfo info(Stat); return ((MemoryHeap*)pheapAddr)->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorDH : AllocatorBaseDH<Stat> {
		static bool IsMovable() { return true; }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};

	namespace Render { struct TextMeshEntry { char data[40]; }; }

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x14246ce70
	template <>
	void ArrayDataBase<Render::TextMeshEntry, AllocatorDH<Render::TextMeshEntry, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorDH<Render::TextMeshEntry, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (Render::TextMeshEntry*)AllocatorDH<Render::TextMeshEntry, 2>::Realloc(Data, sizeof(Render::TextMeshEntry) * capacity);
			else
				Data = (Render::TextMeshEntry*)AllocatorDH<Render::TextMeshEntry, 2>::Alloc(pheapAddr, sizeof(Render::TextMeshEntry) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_TextMeshEntry

// @f4 0x14246cf20  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_TextMeshLayer {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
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
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <int Stat>
	class AllocatorBaseDH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { AllocInfo info(Stat); return ((MemoryHeap*)pheapAddr)->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorDH : AllocatorBaseDH<Stat> {
		static bool IsMovable() { return true; }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};

	namespace Render { struct TextMeshLayer { char data[64]; }; }

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x14246cf20
	template <>
	void ArrayDataBase<Render::TextMeshLayer, AllocatorDH<Render::TextMeshLayer, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorDH<Render::TextMeshLayer, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (Render::TextMeshLayer*)AllocatorDH<Render::TextMeshLayer, 2>::Realloc(Data, sizeof(Render::TextMeshLayer) * capacity);
			else
				Data = (Render::TextMeshLayer*)AllocatorDH<Render::TextMeshLayer, 2>::Alloc(pheapAddr, sizeof(Render::TextMeshLayer) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_TextMeshLayer

// @f4 0x14246cfc0  Scaleform/kernel/sf_array.h:458
namespace ns_Scaleform_ArrayBase_Resize_TextMeshEntry {
struct TextMeshEntry
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint8_t unknown010[0x18];
};

struct Scaleform_ArrayBase
{
    TextMeshEntry* Data_Data;
    uint64_t Data_Size;
    uint64_t Data_Policy;
    uint64_t Data_pHeap;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_TextMeshEntry(Scaleform_ArrayBase* container, uint64_t capacity, uint64_t count);

void Scaleform_ArrayBase_Resize_TextMeshEntry(Scaleform_ArrayBase* container, uint64_t newSize)
{
    uint64_t oldCount = container->Data_Size;
    Scaleform_ArrayDataBase_ResizeNoConstruct_TextMeshEntry(container, container->Data_pHeap, newSize);
    if (newSize <= oldCount)
        return;
    TextMeshEntry* item = container->Data_Data + oldCount;
    for (uint64_t remaining = newSize - oldCount; remaining != 0; --remaining)
    {
        if (item)
            item->unknown008 = 0;
        ++item;
    }
}
}   // namespace ns_Scaleform_ArrayBase_Resize_TextMeshEntry

// @f4 0x14246d040  Scaleform/kernel/sf_array.h:298
namespace ns_Scaleform_ArrayDataDH_Resize_TextMeshEntry {
struct RenderObject;
struct RenderAllocator;

struct TextMeshEntry
{
    uint64_t identifier;
    RenderObject* pFill;
    uint64_t state;
    uint64_t sortKey;
    uint64_t flags;

    TextMeshEntry() throw() : pFill(0) {}
};

struct Scaleform_ArrayDataDH
{
    TextMeshEntry* Data;
    size_t Size;
    size_t Policy;
    RenderAllocator* pHeap;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_TextMeshEntry(Scaleform_ArrayDataDH* entries, RenderAllocator* allocator, size_t size);

void Scaleform_ArrayDataDH_Resize_TextMeshEntry(Scaleform_ArrayDataDH* entries, size_t newSize)
{
    const size_t previousSize = entries->Size;
    Scaleform_ArrayDataBase_ResizeNoConstruct_TextMeshEntry(entries, entries->pHeap, newSize);
    if (newSize > previousSize)
    {
        TextMeshEntry* entry = entries->Data + previousSize;
        for (size_t remaining = newSize - previousSize; remaining; --remaining, ++entry)
            new (entry) TextMeshEntry;
    }
}
}   // namespace ns_Scaleform_ArrayDataDH_Resize_TextMeshEntry

// @f4 0x14246d0b0  Scaleform/kernel/sf_array.h:298
namespace ns_Scaleform_ArrayDataDH_Resize_TextMeshLayer {
struct ListHead;
extern ListHead Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

struct TextMeshLayer {
    uint64_t unk00;
    uint64_t unk08;
    void* pMesh_pObject;
    void* pMeshKey_pObject;
    void* pShape_pObject;
    ListHead* M_pHandle;
    void* pFill_pObject;
    uint64_t unk38;

    TextMeshLayer() : pMesh_pObject(0), pMeshKey_pObject(0), pShape_pObject(0), M_pHandle(&Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle), pFill_pObject(0) {}
};

struct Scaleform_ArrayDataDH {
    TextMeshLayer* Data;
    size_t Size;
    size_t Policy;
    const void* pHeap;

    void Scaleform_ArrayDataBase_ResizeNoConstruct_TextMeshLayer(const void* heapAddress, size_t newSize);
    void Scaleform_ArrayDataDH_Resize_TextMeshLayer(size_t newSize);
};

void Scaleform_ArrayDataDH::Scaleform_ArrayDataDH_Resize_TextMeshLayer(size_t newSize) {
    size_t oldSize = Size;
    Scaleform_ArrayDataBase_ResizeNoConstruct_TextMeshLayer(pHeap, newSize);
    if (newSize > oldSize) {
        TextMeshLayer* item = Data + oldSize;
        size_t count = newSize - oldSize;
        for (size_t i = 0; i < count; ++i, ++item)
            new (item) TextMeshLayer();
    }
}
}   // namespace ns_Scaleform_ArrayDataDH_Resize_TextMeshLayer

// @f4 0x14246d130  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_TextNotifier {
extern "C" void Scaleform_ArrayDataBase_Reserve_TextNotifier(void* self, void* alloc, size_t cap);
struct Scaleform_ArrayDataBase {
    void* Data;
    size_t Size;
    size_t Policy;
    void Scaleform_ArrayDataBase_ResizeNoConstruct_TextNotifier(void* alloc, size_t newSize);
};
void Scaleform_ArrayDataBase::Scaleform_ArrayDataBase_ResizeNoConstruct_TextNotifier(void* pheapAddr, size_t newSize) {
    if (newSize < Size) {
        if (newSize >= (Policy >> 1)) {
            Size = newSize;
            return;
        }
        Scaleform_ArrayDataBase_Reserve_TextNotifier(this, pheapAddr, newSize);
    } else {
        if (newSize <= Policy) {
            Size = newSize;
            return;
        }
        Scaleform_ArrayDataBase_Reserve_TextNotifier(this, pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_TextNotifier

// @f4 0x14246d190  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_TextMeshEntry {
// Scaleform array storage (SF_Array.h): resizing an array without constructing new elements; shrinking destroys
// the dropped elements (last first) and may release memory, growing reserves 25% extra.

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class RefCountNTSImpl
{
public:
    void Release() const;
};

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace Render {
struct TextMeshEntry
{
    void* pUnk00;
    Ptr<RefCountNTSImpl> pUnk08;   // field names not known
    char Unk10[0x18];
};
}

// src: PC_PDB_2019 0x14246d190
template void ArrayDataBase<Render::TextMeshEntry, AllocatorDH<Render::TextMeshEntry, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_TextMeshEntry

// @f4 0x14246d250  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_TextMeshLayer {
struct TextMeshLayer;
struct Scaleform_ArrayDataBase   // the members used here
{
    TextMeshLayer* Data;   // 0x00
    unsigned __int64 Size;   // 0x08
    layout::ArrayDefaultPolicy Policy;   // 0x10
};

uint64_t Scaleform_ArrayDataBase_Reserve_TextMeshLayer(Scaleform_ArrayDataBase*, uint64_t, uint64_t);
uint64_t Scaleform_ConstructorMov_Scaleform_Render_TextMeshLayer_DestructArray(uint64_t, uint64_t);

void Scaleform_ArrayDataBase_ResizeNoConstruct_TextMeshLayer(Scaleform_ArrayDataBase* self, uint64_t pheapAddr, uint64_t newSize)
{
    const uint64_t oldSize = self->Size;
    if (!(newSize >= oldSize)) {
        const uint64_t value2 = reinterpret_cast<uint64_t>(self->Data);
        const uint64_t callResult1 = Scaleform_ConstructorMov_Scaleform_Render_TextMeshLayer_DestructArray(((newSize << 6) + value2), (oldSize - newSize));
        if (!(newSize >= (self->Policy.Capacity >> 1))) {
            Scaleform_ArrayDataBase_Reserve_TextMeshLayer(self, pheapAddr, newSize);
            self->Size = newSize;
            return;
        }
        self->Size = newSize;
        return;
    }
    if (!(newSize <= self->Policy.Capacity)) {
        const uint64_t callResult1 = Scaleform_ArrayDataBase_Reserve_TextMeshLayer(self, pheapAddr, ((newSize >> 2) + newSize));
        self->Size = newSize;
        return;
    }
    self->Size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_TextMeshLayer

// @f4 0x14246d350  Scaleform/render/render_glyphparam.h:130

struct ScaledValue
{
    char pad00[0x0a];
    unsigned short FontSize;  // 0a: stored as a whole number of scale units
};

// Stores the float argument scaled by a constant factor, rounded down.
void Scaleform_Render_GlyphParam_SetFontSize(ScaledValue* self, float amount)
{
    self->FontSize = (unsigned short)floor(amount * 16.0);
}

// @f4 0x14246d3e0  Scaleform/render/Render_TextMeshProvider.cpp:456
namespace Scaleform
{
namespace Render
{
struct Fence
{
    char pad0[0x8];
    unsigned short RefCount; // +0x8
};
}
}

namespace Scaleform
{
namespace Render
{
struct TextMeshProvider
{
    char pad0[0x28];
    int64_t Notifiers_Data_Data; // +0x28
    unsigned __int64 Notifiers_Data_Size; // +0x30
};
}
}

extern void Scaleform_Render_Fence_Release(uint64_t);
extern uint64_t Scaleform_Render_TextMeshProvider_GetLatestFence(void);
extern void Scaleform_Render_GlyphQueue_UnpinSlot(uint64_t, uint64_t);

void Scaleform_Render_TextMeshProvider_UnpinSlots(int64_t self)
{
  int64_t latestFence = Scaleform_Render_TextMeshProvider_GetLatestFence();
  if (latestFence != 0) {
    ++reinterpret_cast<Scaleform::Render::Fence*>(latestFence)->RefCount;
  }
  for (uint64_t index = 0; index < reinterpret_cast<Scaleform::Render::TextMeshProvider*>(self)->Notifiers_Data_Size; ++index) {
    Scaleform_Render_GlyphQueue_UnpinSlot(*(uint64_t *)(*(int64_t *)(reinterpret_cast<Scaleform::Render::TextMeshProvider*>(self)->Notifiers_Data_Data + index * 8) + 0x18), (uint64_t)(latestFence));
  }
  if (latestFence != 0) {
    Scaleform_Render_Fence_Release((uint64_t)(latestFence));
  }
}

// @f4 0x14246d790  Scaleform/render/Render_TextMeshProvider.cpp:1372
namespace ns_Scaleform_Render_TextMeshProvider_addBackground {
struct RenderResources;

struct PrimitiveFill
{
    void* dispatch;
    uint32_t RefCount;
};

struct Scaleform_Render_Rect_float
{
    float left;
    float top;
    float right;
    float bottom;
};

// One 48-byte entry of the queue's paged command array.
struct TmpTextMeshEntry
{
    uint32_t operation;
    uint32_t EntryIdx;
    uint32_t mColor;
    PrimitiveFill* pFill;
    Scaleform_Render_Rect_float bounds;
    uint32_t flags;
};

// Paged array of commands: 64 commands per page.
struct Scaleform_Render_ArrayPaged
{
    void* pHeap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    TmpTextMeshEntry** Pages;
};

// Allocates the page with the given index.
void Scaleform_Render_ArrayPaged_allocPage_TmpTextMeshEntry(Scaleform_Render_ArrayPaged* pages, size_t page);

struct TmpTextStorage
{
    void* LHeap_pHeap;
    void* LHeap_Granularity;
    void* LHeap_pPagePool;
    void* LHeap_pLastPage;
    void* LHeap_MaxPages;
    Scaleform_Render_ArrayPaged Entries;
};

PrimitiveFill* Scaleform_Render_GlyphCache_GetFill(RenderResources* resources, uint32_t type, uint32_t index);

struct TextMeshProvider
{
    void* dispatch;
    void* renderer;
    void* target;
    RenderResources* pCache;

    void Scaleform_Render_TextMeshProvider_addBackground(TmpTextStorage* queue, unsigned long layer, unsigned long flags, const Scaleform_Render_Rect_float* bounds);
};

// Appends a command for the default resource (referenced once more) covering the given bounds.
void TextMeshProvider::Scaleform_Render_TextMeshProvider_addBackground(TmpTextStorage* queue, unsigned long color, unsigned long borderColor, const Scaleform_Render_Rect_float* rect)
{
    TmpTextMeshEntry e;
    memset(&e.operation, 0, sizeof(e.operation));
    e.EntryIdx = static_cast<uint32_t>(queue->Entries.Size);
    e.mColor = color;
    PrimitiveFill* resource = Scaleform_Render_GlyphCache_GetFill(pCache, Scaleform::Render::TextLayer_Background, 0);
    ++resource->RefCount;
    e.pFill = resource;
    e.bounds.left = rect->left;
    e.bounds.top = rect->top;
    e.bounds.right = rect->right;
    e.bounds.bottom = rect->bottom;
    e.flags = borderColor;

    Scaleform_Render_ArrayPaged* storage = &queue->Entries;
    size_t page = storage->Size >> 6;
    if (page >= storage->NumPages)
        Scaleform_Render_ArrayPaged_allocPage_TmpTextMeshEntry(storage, page);
    memcpy(&storage->Pages[page][storage->Size & 63], &e, sizeof(e));
    ++storage->Size;
}
}   // namespace ns_Scaleform_Render_TextMeshProvider_addBackground

// @f4 0x14246d880  Scaleform/render/Render_TextMeshProvider.cpp:1407
namespace ns_Scaleform_Render_TextMeshProvider_addCursor {
struct Heap;

struct TextMeshProvider {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Heap* pCache;
};

struct Scaleform_Render_Rect_float {
    float x;
    float y;
    float z;
    float w;
};

struct PrimitiveFill {
    uint64_t unk00;
    uint32_t RefCount;
    uint32_t unk0c;
};

struct GrowthBuffer {
    uint64_t unk00;
};

struct TmpTextMeshEntry {
    uint16_t LayerType;
    uint16_t TextureId;
    uint32_t EntryIdx;
    uint32_t mColor;
    uint32_t unk0c;
    PrimitiveFill* pFill;
    float a;
    float b;
    float c;
    float d;
    uint64_t unk28;
};

struct TmpTextStorage {
    uint64_t LHeap_pHeap;
    uint64_t LHeap_Granularity;
    uint64_t LHeap_pPagePool;
    uint64_t LHeap_pLastPage;
    uint64_t LHeap_MaxPages;
    GrowthBuffer Entries_pHeap;
    uint64_t Entries_Size;
    uint64_t Entries_NumPages;
    uint64_t Entries_MaxPages;
    TmpTextMeshEntry** Entries_Pages;
    __forceinline TmpTextStorage(const TmpTextStorage& rhs_) { LHeap_pHeap = rhs_.LHeap_pHeap; LHeap_Granularity = rhs_.LHeap_Granularity; LHeap_pPagePool = rhs_.LHeap_pPagePool; LHeap_pLastPage = rhs_.LHeap_pLastPage; LHeap_MaxPages = rhs_.LHeap_MaxPages; Entries_pHeap = rhs_.Entries_pHeap; Entries_Size = rhs_.Entries_Size; Entries_NumPages = rhs_.Entries_NumPages; Entries_MaxPages = rhs_.Entries_MaxPages; Entries_Pages = rhs_.Entries_Pages; }
    TmpTextStorage() {}
};

extern "C" PrimitiveFill* Scaleform_Render_GlyphCache_GetFill(Heap* heap, uint32_t type, uint32_t zero, Scaleform_Render_Rect_float* position);
extern "C" void Scaleform_Render_ArrayPaged_allocPage_TmpTextMeshEntry(GrowthBuffer* growth, uint64_t block);

static __forceinline void Help_1(TmpTextMeshEntry& record, TmpTextStorage*& container, TextMeshProvider*& manager, Scaleform_Render_Rect_float*& position)
{
    record.EntryIdx = (uint32_t)((container->Entries_Size));

    PrimitiveFill* object = Scaleform_Render_GlyphCache_GetFill((manager->pCache), 10, 0, position);

    ++object->RefCount;
    record.pFill = (object);
}

// src: PC_PDB_2019 0x14246d880
void Scaleform_Render_TextMeshProvider_addCursor(TextMeshProvider* manager, TmpTextStorage* storage, unsigned long color, Scaleform_Render_Rect_float* rect)
{
    {
      {
        TmpTextMeshEntry e;
        e.mColor = color;
        e.LayerType = 10;
        e.TextureId = 0;
        Help_1(e, storage, manager, rect);

        e.a = rect->x;
        e.b = rect->y;
        e.c = rect->z;
        e.d = rect->w;

        {
          uint64_t block = (&storage->Entries_Size)[0] >> 6;
          if (block >= storage->Entries_NumPages)
              Scaleform_Render_ArrayPaged_allocPage_TmpTextMeshEntry(&storage->Entries_pHeap, block);

          auto t1 = storage->Entries_Size;
          storage->Entries_Pages[block][(t1) & 0x3f] = e;
        }
      }
      ++storage->Entries_Size;
    }
}
}   // namespace ns_Scaleform_Render_TextMeshProvider_addCursor

// @f4 0x14246e2c0  Scaleform/render/Render_TextMeshProvider.cpp:1458
namespace ns_Scaleform_Render_TextMeshProvider_addLayer_TextLayerType {
namespace Scaleform {
namespace Render {

enum TextLayerType
{
    TextLayer_Background
};

class LinearHeap
{
public:
    void* pPageHeap;
    void* pPages;
    uint64_t NumPages;
    uint64_t MaxPages;
    void* pLastPage;
};

template <class T, int PageSh, int PtrPoolInc>
class ArrayPaged
{
public:
    enum { PageShift = PageSh, PageSize = 1 << PageSh, PageMask = PageSize - 1 };

    T& operator[](uint64_t i) { return Pages[i >> PageShift][i & PageMask]; }

    void PushBack(const T& v)
    {
        uint64_t pageIdx = Size >> PageShift;
        if (pageIdx >= NumPages)
            allocPage(pageIdx);
        Pages[pageIdx][Size & PageMask] = v;
        ++Size;
    }

private:
    void allocPage(uint64_t pageIdx);

    LinearHeap* pHeap;
    uint64_t Size;
    uint64_t NumPages;
    uint64_t MaxPages;
    T** Pages;
};

struct TmpTextMeshEntry
{
    uint32_t unk00;
    uint32_t EntryIdx;
    uint64_t unk08;
    void* pFill;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct TmpTextMeshLayer
{
    TextLayerType Type;
    unsigned Start;
    unsigned Count;
    void* pFill;
};

struct TmpTextStorage
{
    LinearHeap LHeap;
    ArrayPaged<TmpTextMeshEntry, 6, 4> Entries;
    ArrayPaged<TmpTextMeshLayer, 4, 4> Layers;
};

class TextMeshProvider
{
    void addLayer(TmpTextStorage& storage, TextLayerType type, unsigned start, unsigned count);
};

template <class T> inline T Min(T a, T b) { return (a < b) ? a : b; }

// src: PC_PDB_2019 0x14246e2c0
void TextMeshProvider::addLayer(TmpTextStorage& storage, TextLayerType type, unsigned start, unsigned count)
{
    do
    {
        unsigned layerCount = Min(count, 0x3FFEu);
        TmpTextMeshLayer layer;
        layer.Type = type;
        layer.Start = start;
        layer.Count = layerCount;
        layer.pFill = storage.Entries[start].pFill;
        storage.Layers.PushBack(layer);
        count -= layerCount;
        start += layerCount;
    } while (count);
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_TextMeshProvider_addLayer_TextLayerType

// @f4 0x14246e690  Scaleform/render/Render_TextMeshProvider.cpp:1441
namespace ns_Scaleform_Render_TextMeshProvider_addMask {
// Queued mask layer element, 0x30 bytes, written through the page allocator.
namespace Scaleform
{
namespace Render
{
struct Rect
{
    float x1;
    float y1;
    float x2;
    float y2;
};

struct GlyphNode;

struct PrimitiveFill
{
    char pad00[8];
    int RefCount;           // 0x08
};

struct GlyphCache;

struct TmpTextMeshEntry
{
    unsigned __int16 LayerType;     // 0x00
    unsigned __int16 TextureId;     // 0x02
    unsigned int EntryIdx;          // 0x04
    unsigned int mColor;            // 0x08
    unsigned int pad0c;             // 0x0c
    PrimitiveFill* pFill;           // 0x10
    float Coord[4];                 // 0x18
    const GlyphNode* pGlyph;        // 0x28
};

// Page container: element count, page count and the page table.
struct ArrayPagedEntries
{
    char pad00[8];
    unsigned __int64 Size;          // 0x08
    unsigned __int64 NumPages;      // 0x10
    char pad18[8];
    TmpTextMeshEntry** Pages;       // 0x20
};

struct TmpTextStorage
{
    char pad00[0x28];
    ArrayPagedEntries Entries;      // 0x28
};

enum TextLayerType
{
    TextLayer_Mask = 11
};

class TextMeshProvider
{
public:
    char pad00[0x18];
    GlyphCache* pCache;             // 0x18
    char pad20[0xb0 - 0x20];
    Rect ClipBox;                   // 0xb0

    void addMask  // src: PC_PDB_2019 0x14246e690
    (TmpTextStorage& storage);
};

PrimitiveFill* Scaleform_Render_GlyphCache_GetFill  // src: PDB 1.10.155 GlyphCache::GetFill
(GlyphCache* pCache, int layerType, int flags);
void Scaleform_Render_ArrayPaged_allocPage_TmpTextMeshEntry  // src: PDB 1.10.155 ArrayPaged<...>::allocPage
(ArrayPagedEntries* entries, unsigned __int64 page);

void TextMeshProvider::addMask  // src: PC_PDB_2019 0x14246e690
(TmpTextStorage& storage)
{
    TextMeshProvider* pThis = this;
    GlyphCache* cache = pThis->pCache;
    TmpTextMeshEntry e;

    e.LayerType = TextLayer_Mask;
    e.TextureId = 0;
    e.EntryIdx = (unsigned int)storage.Entries.Size;
    e.mColor = 0;
    PrimitiveFill* pFill = Scaleform_Render_GlyphCache_GetFill(cache, TextLayer_Mask, 0);
    ++pFill->RefCount;
    e.pFill = pFill;
    e.Coord[0] = pThis->ClipBox.x1;
    e.Coord[1] = pThis->ClipBox.y1;
    e.Coord[2] = pThis->ClipBox.x2;
    e.Coord[3] = pThis->ClipBox.y2;

    unsigned __int64 page = storage.Entries.Size >> 6;
    if (page >= storage.Entries.NumPages)
        Scaleform_Render_ArrayPaged_allocPage_TmpTextMeshEntry(&storage.Entries, page);

    storage.Entries.Pages[page][storage.Entries.Size & 0x3f] = e;
    ++storage.Entries.Size;
}
}
}
}   // namespace ns_Scaleform_Render_TextMeshProvider_addMask

// @f4 0x14246e780  Scaleform/render/Render_TextMeshProvider.cpp:1652
namespace ns_Scaleform_Render_TextMeshProvider_addRasterGlyph {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp, TextMeshProvider::addRasterGlyph
// src: PC_PDB_2019 0x14246e780

extern "C" float floorf(float);

namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned int   UInt32;
typedef size_t         UPInt;

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable int RefCount;
    void AddRef() const { ++RefCount; }
};

namespace Render {

class LinearHeap;

template<class T> struct Point { T x, y; };

template<class T> class Rect {
public:
    T x1, y1, x2, y2;
};
typedef Rect<float> RectF;

template<class T> class Matrix2x4 {
public:
    T M[2][4];
    inline void Transform(T* x, T* y) const
    {
        T tx = *x;
        T ty = *y;
        *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
        *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
    }
};

class Font {
public:
    enum { FF_RasterOnly = 0x0080 };
    char pad[0x1c];
    UInt32 Flags;
    bool IsRasterOnly() const { return (Flags & FF_RasterOnly) != 0; }
};

enum TextLayerType { TextLayer_Shadow = 2 };

struct GlyphRect { UInt16 x, y, w, h; };

struct GlyphParam
{
    void*   pFont;
    UInt16  GlyphIndex;
    UInt16  FontSize;
    UInt16  Flags;
    UInt16  BlurX;
    UInt16  BlurY;
    UInt16  BlurStrength;
    enum FlagsType { OptRead = 0x0001, Stretch = 0x0004 };
    float GetFontSize() const { return float(FontSize) / 16.0f; }
    bool  IsOptRead() const { return (Flags & OptRead) != 0; }
    float GetStretch() const { return (Flags & Stretch) ? 2.5f : 1.0f; }
};

struct GlyphSlot
{
    enum { Mask = 0x8000 };
    char   pad[0x40];
    UInt16 TextureId;
};

struct GlyphNode
{
    GlyphParam  Param;
    GlyphSlot*  pSlot;
    GlyphNode*  pNext;
    GlyphNode*  pNex2;
    GlyphRect   mRect;
    Point<short> Origin;
    float       Scale;
};

class PrimitiveFill : public RefCountNTSImpl {};

class GlyphCache
{
public:
    UInt16 GetTextureId(const GlyphNode* node) const { return UInt16(node->pSlot->TextureId & ~GlyphSlot::Mask); }
    PrimitiveFill* Scaleform_Render_GlyphCache_GetFill(TextLayerType type, unsigned textureId);
};

struct TextFieldParam
{
    char  pad[0x34];
    float ShadowOffsetX;
    float ShadowOffsetY;
    char  pad2[0x40 - 0x3c];
};

struct GlyphRunData
{
    TextFieldParam Param;
    RectF   Bounds;
    Font*   pFont;
    char    pad0[0x7c - 0x58];
    float   NewLineX;
    float   NewLineY;
    char    pad1[0xa0 - 0x84];
    Matrix2x4<float> DirMtx;
    Matrix2x4<float> InvMtx;
    float   HeightRatio;
};

struct GlyphRasterEnt
{
    float      Coord[4];
    GlyphNode* pGlyph;
};

union TextEntryUnion
{
    GlyphRasterEnt RasterData;
};

struct TmpTextMeshEntry
{
    UInt16         LayerType;
    UInt16         TextureId;
    unsigned       EntryIdx;
    UInt32         mColor;
    PrimitiveFill* pFill;
    TextEntryUnion EntryData;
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

    UPInt GetSize() const { return Size; }

private:
    void Scaleform_Render_ArrayPaged_allocPage_TmpTextMeshEntry(UPInt nb);

    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if (nb >= NumPages)
            Scaleform_Render_ArrayPaged_allocPage_TmpTextMeshEntry(nb);
        return Pages[nb] + (Size & PageMask);
    }

    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

struct TmpTextStorage
{
    char pad[0x28];
    ArrayPaged<TmpTextMeshEntry, 6, 4> Entries;
};

class TextMeshProvider
{
public:
    void* vt;
    char  pad0[0x18 - 8];
    GlyphCache* pCache;
    char  pad1[0xa0 - 0x20];
    float HeightRatio;

    float snapX(const GlyphRunData& data) const;
    void addRasterGlyph(TmpTextStorage& storage, TextLayerType type, GlyphRunData& data,
                        unsigned long color, GlyphNode* node, float screenSize, bool snap, float stretch);
};

float TextMeshProvider::snapX(const GlyphRunData& data) const
{
    float x = data.NewLineX;
    float y = data.NewLineY;
    data.DirMtx.Transform(&x, &y);
    x = floorf(x + 0.5f);
    data.InvMtx.Transform(&x, &y);
    return x;
}

void TextMeshProvider::addRasterGlyph(TmpTextStorage& storage, TextLayerType type, GlyphRunData& data,
                                      unsigned long color, GlyphNode* node, float screenSize, bool snap, float stretch)
{
    float data_NewLineX = data.NewLineX;
    if (snap &&
        (data.pFont->IsRasterOnly() ||
        (node->Param.IsOptRead() && node->Param.GetStretch() <= 1)))
    {
        data_NewLineX = snapX(data);
    }

    UInt16 textureId = pCache->GetTextureId(node);
    const GlyphRect& r = node->mRect;

    if (r.w > 1 && r.h > 1)
    {
        RectF rect;
        rect.x1 = (float(node->Origin.x) / 16.0f) + 1.0f;
        rect.y1 = (float(node->Origin.y) / 16.0f) + 1.0f;
        rect.x2 = rect.x1 + r.w - 2.0f;
        rect.y2 = rect.y1 + r.h - 2.0f;

        float size = node->Param.GetFontSize();
        if (size < 1e-5f)
            size = 1e-5f;
        float k = (node->Scale * screenSize / size) / data.HeightRatio;

        rect.x1 *= k / stretch;
        rect.y1 *= k;
        rect.x2 *= k / stretch;
        rect.y2 *= k;

        float offsetX = 0;
        float offsetY = 0;
        if (type == TextLayer_Shadow)
        {
            offsetX = data.Param.ShadowOffsetX;
            offsetY = data.Param.ShadowOffsetY;
        }

        rect.x1 += data_NewLineX + offsetX;
        rect.y1 += data.NewLineY + offsetY;
        rect.x2 += data_NewLineX + offsetX;
        rect.y2 += data.NewLineY + offsetY;

        TmpTextMeshEntry e;
        e.LayerType = (UInt16)type;
        e.TextureId = textureId;
        e.EntryIdx  = (unsigned)storage.Entries.GetSize();
        e.mColor    = color;
        e.pFill     = pCache->Scaleform_Render_GlyphCache_GetFill(type, textureId);
        e.pFill->AddRef();
        e.EntryData.RasterData.Coord[0] = rect.x1;
        e.EntryData.RasterData.Coord[1] = rect.y1;
        e.EntryData.RasterData.Coord[2] = rect.x2;
        e.EntryData.RasterData.Coord[3] = rect.y2;
        e.EntryData.RasterData.pGlyph = node;
        storage.Entries.PushBack(e);
    }
}

}}
}   // namespace ns_Scaleform_Render_TextMeshProvider_addRasterGlyph

// @f4 0x14246ea80  Scaleform/render/Render_TextMeshProvider.cpp:1390
namespace ns_Scaleform_Render_TextMeshProvider_addSelection {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14246ea80
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
}
namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    inline void    AddRef() const { RefCount++; }
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
}}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform { namespace Render {
class LinearHeap
{
    struct PageType
    {
    };
private:
    MemoryHeap*     pHeap;
    UPInt           Granularity;
    PageType*       pPagePool;
    PageType*       pLastPage;
    UPInt           MaxPages;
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
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
namespace Scaleform { namespace Render {
class TextureManager;
}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace Render {
enum TextLayerType
{
    TextLayer_Background,
    TextLayer_Selection,
    TextLayer_Shadow,
    TextLayer_ShadowText,
    TextLayer_RasterText,
    TextLayer_PackedText,
    TextLayer_PackedDFAText,
    TextLayer_Images,
    TextLayer_Shapes,
    TextLayer_Underline,
    TextLayer_Cursor,
    TextLayer_Mask,
    TextLayer_Shapes_Masked,
    TextLayer_Underline_Masked
};
}}
namespace Scaleform { namespace Render {
class PrimitiveFillManager;
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
}}
namespace Scaleform { namespace Render {
class VertexOutput;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class CacheBase
{
};
}}
namespace Scaleform { namespace Render {
class GlyphCache;
}}
namespace Scaleform { namespace Render {
class TessBase
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
struct GlyphRasterEnt
{
};
struct GlyphTextureEnt
{
};
struct GlyphVectorEnt
{
};
struct BackgroundEnt
{
    float   Coord[4];
    UInt32  BorderColor;
};
struct SelectionEnt
{
    float   Coord[4];
};
struct UnderlineEnt
{
};
struct TextImageEnt
{
};
struct MaskEnt
{
};
union TextEntryUnion
{
    GlyphRasterEnt  RasterData;
    GlyphTextureEnt PackedData;
    GlyphVectorEnt  VectorData;
    BackgroundEnt   BackgroundData;
    SelectionEnt    SelectionData;
    UnderlineEnt    UnderlineData;
    TextImageEnt    ImageData;
    MaskEnt         MaskData;
};
struct TmpTextMeshEntry
{
    UInt16              LayerType;
    UInt16              TextureId;
    unsigned            EntryIdx;
    UInt32              mColor;
    PrimitiveFill*      pFill;
    TextEntryUnion      EntryData;
};
struct TmpTextStorage
{
    Render::LinearHeap                         LHeap;
    Render::ArrayPaged<TmpTextMeshEntry, 6, 4> Entries;
};
class TextMeshProvider : public ListNode<TextMeshProvider>, public MeshProvider
{
public:
    virtual bool        GetData(MeshBase *mesh, VertexOutput* out, unsigned meshGenFlags);
private:
    void addSelection(TmpTextStorage& storage, unsigned long color, const RectF& rect);
    GlyphCache*                 pCache;
};
}}
namespace Scaleform { namespace Render {
class GlyphCacheConfig
{
};
}}
namespace Scaleform { namespace Render {
class StrokerTypes
{
};
}}
namespace Scaleform { namespace Render {
class GlyphCache : public RefCountBase<GlyphCache, Stat_Default_Mem>,
                   public CacheBase, public GlyphCacheConfig
{
public:
    PrimitiveFill* Scaleform_Render_GlyphCache_GetFill(TextLayerType type, unsigned textureId);
};
}}
namespace Scaleform { namespace Render {
void TextMeshProvider::addSelection(TmpTextStorage& storage, unsigned long color, const RectF& rect)
{
    TmpTextMeshEntry e;
    e.LayerType = TextLayer_Selection;
    e.TextureId = 0;
    e.EntryIdx  = (unsigned)storage.Entries.GetSize();
    e.mColor    = color;
    e.pFill     = pCache->Scaleform_Render_GlyphCache_GetFill(TextLayer_Selection, 0);
    e.pFill->AddRef();
    e.EntryData.SelectionData.Coord[0] = rect.x1;
    e.EntryData.SelectionData.Coord[1] = rect.y1;
    e.EntryData.SelectionData.Coord[2] = rect.x2;
    e.EntryData.SelectionData.Coord[3] = rect.y2;
    storage.Entries.PushBack(e);
}
}}
}   // namespace ns_Scaleform_Render_TextMeshProvider_addSelection

// @f4 0x14246ef30  Scaleform/render/Render_TextMeshProvider.cpp:1424
namespace ns_Scaleform_Render_TextMeshProvider_addUnderline {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14246ef30
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
}
namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    inline void    AddRef() const { RefCount++; }
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
{
};
}
namespace Scaleform { namespace Render {
class LinearHeap
{
    struct PageType
    {
    };
private:
    MemoryHeap*     pHeap;
    UPInt           Granularity;
    PageType*       pPagePool;
    PageType*       pLastPage;
    UPInt           MaxPages;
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
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
enum TextLayerType
{
    TextLayer_Background,
    TextLayer_Selection,
    TextLayer_Shadow,
    TextLayer_ShadowText,
    TextLayer_RasterText,
    TextLayer_PackedText,
    TextLayer_PackedDFAText,
    TextLayer_Images,
    TextLayer_Shapes,
    TextLayer_Underline,
    TextLayer_Cursor,
    TextLayer_Mask,
    TextLayer_Shapes_Masked,
    TextLayer_Underline_Masked
};
enum TextUnderlineStyle
{
    TextUnderline_Single,
    TextUnderline_Thick,
    TextUnderline_Dotted,
    TextUnderline_DottedThick,
    TextUnderline_Dithered,
    TextUnderline_DitheredThick
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
}}
namespace Scaleform { namespace Render {
class Fence
{
};
}}
namespace Scaleform { namespace Render {
class VertexOutput;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class CacheBase
{
};
}}
namespace Scaleform { namespace Render {
class GlyphCache;
}}
namespace Scaleform { namespace Render {
class TessBase
{
};
}}
namespace Scaleform { namespace Render {
struct GlyphRasterEnt
{
};
struct GlyphTextureEnt
{
};
struct GlyphVectorEnt
{
};
struct BackgroundEnt
{
    float   Coord[4];
    UInt32  BorderColor;
};
struct SelectionEnt
{
};
struct UnderlineEnt
{
    unsigned Style;
    float    x,y;
    float    Len;
};
struct TextImageEnt
{
};
struct MaskEnt
{
};
union TextEntryUnion
{
    GlyphRasterEnt  RasterData;
    GlyphTextureEnt PackedData;
    GlyphVectorEnt  VectorData;
    BackgroundEnt   BackgroundData;
    SelectionEnt    SelectionData;
    UnderlineEnt    UnderlineData;
    TextImageEnt    ImageData;
    MaskEnt         MaskData;
};
struct TmpTextMeshEntry
{
    UInt16              LayerType;
    UInt16              TextureId;
    unsigned            EntryIdx;
    UInt32              mColor;
    PrimitiveFill*      pFill;
    TextEntryUnion      EntryData;
};
struct TmpTextMeshLayer
{
};
struct TmpTextStorage
{
    Render::LinearHeap                         LHeap;
    Render::ArrayPaged<TmpTextMeshEntry, 6, 4> Entries;
};
class TextMeshProvider : public ListNode<TextMeshProvider>, public MeshProvider
{
public:
    virtual bool        GetData(MeshBase *mesh, VertexOutput* out, unsigned meshGenFlags);
private:
    void addUnderline(TmpTextStorage& storage, unsigned long color, TextUnderlineStyle style, float x, float y, float len);
    GlyphCache*                 pCache;
};
}}
namespace Scaleform { namespace Render {
class GlyphCacheConfig
{
};
}}
namespace Scaleform { namespace Render {
struct GlyphSlot;
class GlyphQueue
{
};
}}
namespace Scaleform { namespace Render {
class StrokerTypes
{
};
}}
namespace Scaleform { namespace Render {
class GlyphCache : public RefCountBase<GlyphCache, Stat_Default_Mem>,
                   public CacheBase, public GlyphCacheConfig
{
public:
    PrimitiveFill* Scaleform_Render_GlyphCache_GetFill(TextLayerType type, unsigned textureId);
};
}}
namespace Scaleform { namespace Render {
void TextMeshProvider::addUnderline(TmpTextStorage& storage, unsigned long color, TextUnderlineStyle style, float x, float y, float len)
{
    TmpTextMeshEntry e;
    e.LayerType = TextLayer_Underline;
    e.TextureId = 0;
    e.EntryIdx  = (unsigned)storage.Entries.GetSize();
    e.mColor    = color;
    e.pFill     = pCache->Scaleform_Render_GlyphCache_GetFill(TextLayer_Underline, 0);
    e.pFill->AddRef();
    e.EntryData.UnderlineData.Style = style;
    e.EntryData.UnderlineData.x     = x;
    e.EntryData.UnderlineData.y     = y;
    e.EntryData.UnderlineData.Len   = len;
    storage.Entries.PushBack(e);
}
}}
}   // namespace ns_Scaleform_Render_TextMeshProvider_addUnderline

// @f4 0x14246f020  Scaleform/render/Render_TextMeshProvider.cpp:1352
namespace ns_Scaleform_Render_TextMeshProvider_addVectorGlyph {
// src: PC_PDB_2019 0x14246f020
namespace Scaleform { namespace Render {
class Font;
class FontCacheHandle {
public:
    void* previous;
    void* next;
    void* pManager;
    Font* pFont;
};
class GlyphCache;
struct PrimitiveFill { void* vtable; unsigned RefCount; };
struct TmpTextMeshEntry {
    unsigned short LayerType, TextureId;
    unsigned EntryIdx;
    unsigned long mColor;
    PrimitiveFill* fill;
    Font* font;
    unsigned short glyph, flags;
    float fontSize, x, y;
};
struct EntryPages { void* pHeap; size_t Size, NumPages, MaxPages; TmpTextMeshEntry** Pages; };
struct TmpTextStorage { void* LHeap[5]; EntryPages Entries; };
class TextMeshProvider {
public:
    void* base[3];
    GlyphCache* pCache;
    void addVectorGlyph(TmpTextStorage&,unsigned long,FontCacheHandle*,unsigned short,unsigned short,float,float,float);
};
}}
using namespace Scaleform::Render;
PrimitiveFill* Scaleform_Render_GlyphCache_GetFill(GlyphCache*,unsigned,unsigned);
void Scaleform_RefCountImpl_AddRef(Font*);
void Scaleform_Render_ArrayPaged_allocPage_TmpTextMeshEntry(EntryPages*,size_t);
void TextMeshProvider::addVectorGlyph(TmpTextStorage& storage,unsigned long color,FontCacheHandle* font,
    unsigned short glyphIndex,unsigned short flags,float fontSize,float x,float y) {
    GlyphCache* cache = pCache;
    TmpTextMeshEntry e;
    e.LayerType = 8;
    e.TextureId = 0;
    e.EntryIdx = static_cast<unsigned>(storage.Entries.Size);
    e.mColor = color;
    e.fill = Scaleform_Render_GlyphCache_GetFill(cache,e.LayerType,0);
    ++e.fill->RefCount;
    Scaleform_RefCountImpl_AddRef(font->pFont);
    e.font = font->pFont;
    e.glyph = glyphIndex;
    e.flags = flags;
    e.fontSize = fontSize;
    e.x = x;
    e.y = y;
    EntryPages& entries = storage.Entries;
    size_t page = entries.Size >> 6;
    if (page >= entries.NumPages) Scaleform_Render_ArrayPaged_allocPage_TmpTextMeshEntry(&entries,page);
    memcpy(&entries.Pages[page][entries.Size & 63],&e,sizeof(e));
    ++entries.Size;
}
}   // namespace ns_Scaleform_Render_TextMeshProvider_addVectorGlyph

// @f4 0x14246f130  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_TmpTextMeshEntry {
// Bucket directory table: entry count at +0x10, capacity at +0x18, slot array at +0x20.
struct Scaleform_Render_ArrayPaged {
    void* pHeap;
    unsigned char pad08[8];
    unsigned long long NumPages;
    unsigned long long MaxPages;
    void** Pages;
};

extern "C" void* Scaleform_Render_LinearHeap_Alloc(void* allocator, unsigned long long size);
extern "C" void* memcpy_2(void* dst, const void* src, unsigned long long size);

// src: reasoned name
void ReserveSlot(Scaleform_Render_ArrayPaged* table, unsigned long long nb)
{
    if (nb >= table->MaxPages) {
        if (table->Pages != 0) {
            void** grown = (void**)Scaleform_Render_LinearHeap_Alloc(table->pHeap, table->MaxPages * 16);
            memcpy_2(grown, table->Pages, table->NumPages * 8);
            table->Pages = grown;
            table->MaxPages += table->MaxPages;
        } else {
            table->MaxPages = 0x4;
            table->Pages = (void**)Scaleform_Render_LinearHeap_Alloc(table->pHeap, 0x20);
        }
    }
    void* slot = Scaleform_Render_LinearHeap_Alloc(table->pHeap, 0xc00);
    table->Pages[nb] = slot;
    ++    table->NumPages;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_TmpTextMeshEntry

// @f4 0x14246f1d0  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_TmpTextMeshLayer {
// Bucket directory table: entry count at +0x10, capacity at +0x18, slot array at +0x20.
struct Scaleform_Render_ArrayPaged {
    void* pHeap;
    unsigned char pad08[8];
    unsigned long long NumPages;
    unsigned long long MaxPages;
    void** Pages;
};

extern "C" void* Scaleform_Render_LinearHeap_Alloc(void* allocator, unsigned long long size);
extern "C" void* memcpy_2(void* dst, const void* src, unsigned long long size);

// src: reasoned name
void ReserveSlot(Scaleform_Render_ArrayPaged* table, unsigned long long nb)
{
    if (nb >= table->MaxPages) {
        if (table->Pages != 0) {
            void** grown = (void**)Scaleform_Render_LinearHeap_Alloc(table->pHeap, table->MaxPages * 16);
            memcpy_2(grown, table->Pages, table->NumPages * 8);
            table->Pages = grown;
            table->MaxPages += table->MaxPages;
        } else {
            table->MaxPages = 0x4;
            table->Pages = (void**)Scaleform_Render_LinearHeap_Alloc(table->pHeap, 0x20);
        }
    }
    void* slot = Scaleform_Render_LinearHeap_Alloc(table->pHeap, 0x180);
    table->Pages[nb] = slot;
    ++    table->NumPages;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_TmpTextMeshLayer

// @f4 0x14246f4f0  Scaleform/render/Render_TextMeshProvider.cpp:731
namespace ns_Scaleform_Render_TextMeshProvider_clipGlyphRect {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp, TextMeshProvider::clipGlyphRect
// src: PC_PDB_2019 0x14246f4f0

namespace Scaleform { namespace Render {

template<class T> class Point {
public:
    T x, y;
    Point(T px, T py) : x(px), y(py) {}
};
template<class T> class Size {
public:
    T Width, Height;
    Size(T w, T h) : Width(w), Height(h) {}
};

template<class T> class Rect {
public:
    T x1, y1, x2, y2;

    Rect() { SetRect(0, 0, 0, 0); }
    Rect(const Rect<T>& rc) { SetRect(rc); }
    Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }

    inline void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    inline void SetRect(const Rect<T>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline void SetRect(const Point<T>& tl, const Size<T>& sz) { SetRect(tl.x, tl.y, tl.x + sz.Width, tl.y + sz.Height); }
    inline void Clear() { SetRect(Point<T>(0, 0), Size<T>(0, 0)); }
    inline bool IsEmpty() const { return (x1 >= x2) || (y1 >= y2); }
    inline T Width() const { return x2 - x1; }
    inline T Height() const { return y2 - y1; }

    inline bool Intersects(const Rect<T>& r) const
    {
        if ((y2 >= r.y1) && (r.y2 >= y1))
            if ((r.x2 >= x1) && (x2 >= r.x1))
                return 1;
        return 0;
    }
    inline Rect<T>& Intersect(T left, T top, T right, T bottom)
    {
        Rect<T> r(left, top, right, bottom);
        if (!Intersects(r))
        {
            Clear();
            return *this;
        }
        x1 = (x1 > r.x1) ? x1 : r.x1;
        x2 = (x2 > r.x2) ? r.x2 : x2;
        y1 = (y1 > r.y1) ? y1 : r.y1;
        y2 = (y2 > r.y2) ? r.y2 : y2;
        return *this;
    }
    inline Rect<T>& Intersect(const Rect<T>& r) { return Intersect(r.x1, r.y1, r.x2, r.y2); }

    inline const Rect<T>& operator=(const Rect<T>& r) { SetRect(r); return *this; }
    inline bool operator!=(const Rect<T>& r) const { return ((x1 != r.x1) || (x2 != r.x2) || (y1 != r.y1) || (y2 != r.y2)); }
};
typedef Rect<float> RectF;

class TextMeshProvider {
public:
    enum { BF_Clip = 8 };
private:
    char pad0[0x20];
    unsigned Flags;
    char pad1[0xb0 - 0x24];
    RectF ClipBox;
    char pad2[0xf0 - 0xc0];

    bool clipGlyphRect(RectF& chr, RectF& tex) const;
};

bool TextMeshProvider::clipGlyphRect(RectF& chr, RectF& tex) const
{
    if (Flags & BF_Clip)
    {
        RectF clippedChr = chr;
        clippedChr.Intersect(ClipBox);
        if (clippedChr.IsEmpty())
        {
            chr = ClipBox;
            chr.x2 = chr.x1; chr.y2 = chr.y1;
            tex.x2 = tex.x1; tex.y2 = tex.y1;
            return false;
        }

        if (clippedChr != chr)
        {
            RectF clippedTex = tex;

            if (chr.x1 != clippedChr.x1)
                clippedTex.x1 = tex.x1 + (clippedChr.x1 - chr.x1) * tex.Width() / chr.Width();

            if (chr.y1 != clippedChr.y1)
                clippedTex.y1 = tex.y1 + (clippedChr.y1 - chr.y1) * tex.Height() / chr.Height();

            if (chr.x2 != clippedChr.x2)
                clippedTex.x2 = tex.x2 - (chr.x2 - clippedChr.x2) * tex.Width() / chr.Width();

            if (chr.y2 != clippedChr.y2)
                clippedTex.y2 = tex.y2 - (chr.y2 - clippedChr.y2) * tex.Height() / chr.Height();

            chr = clippedChr;
            tex = clippedTex;
        }
    }
    return true;
}

}}
}   // namespace ns_Scaleform_Render_TextMeshProvider_clipGlyphRect

// @f4 0x14246fa90  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_TmpTextMeshEntry {
// Scaleform_Render_ArrayPaged_dataPtr_TmpTextMeshEntry: looks up a slot in a hash table.
// rcx = table with size at +8, capacity at +0x10, data at +0x20.
// Computes index = size >> 6, reserves if needed, returns slot address.
// src: reasoned from the hash table lookup pattern (shift, mask, stride).

struct TmpTextMeshEntry {
    uint8_t data[0x30];
};

struct Scaleform_Render_ArrayPaged {
    uint8_t pad[8];
    uint64_t Size;
    uint64_t NumPages;
    uint8_t pad2[8];
    TmpTextMeshEntry** Pages;
};

void Scaleform_Render_ArrayPaged_allocPage_TmpTextMeshEntry(Scaleform_Render_ArrayPaged* table, uint64_t index);

void* Scaleform_Render_ArrayPaged_dataPtr_TmpTextMeshEntry(Scaleform_Render_ArrayPaged* table)
{
    uint64_t index = table->Size >> 6;
    if (index >= table->NumPages) {
        Scaleform_Render_ArrayPaged_allocPage_TmpTextMeshEntry(table, index);
    }
    uint64_t mask = table->Size & 0x3f;
    TmpTextMeshEntry** slots = table->Pages;
    return (char*)slots[index] + mask * 3 * 16;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_TmpTextMeshEntry

// @f4 0x14246fae0  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_TmpTextMeshLayer {
struct TmpTextMeshLayer
{
    uint8_t unknown000[0x18];
};

struct Scaleform_Render_ArrayPaged
{
    uint8_t unknown000[0x8];
    uint64_t Size;
    uint64_t NumPages;
    uint8_t unknown018[0x8];
    TmpTextMeshLayer** Pages;
};

void Scaleform_Render_ArrayPaged_allocPage_TmpTextMeshLayer(Scaleform_Render_ArrayPaged* object, uint64_t blockIndex);

TmpTextMeshLayer* Scaleform_Render_ArrayPaged_dataPtr_TmpTextMeshLayer(Scaleform_Render_ArrayPaged* object)
{
    uint64_t blockIndex = object->Size >> 4;
    if (blockIndex >= object->NumPages)
    {
        Scaleform_Render_ArrayPaged_allocPage_TmpTextMeshLayer(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->Size & 0xf;
    TmpTextMeshLayer* block = object->Pages[blockIndex];
    return &block[slot];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_TmpTextMeshLayer

// @f4 0x142472210  Scaleform/render/Render_TextMeshProvider.cpp:1939

struct Params
{
    char pad00[0x7c];
    float NewLineX;                // 0x7c
    float NewLineY;                // 0x80
    char pad84[0x1c];
    float a0;               // 0xa0
    float a1;               // 0xa4
    char padA8[4];
    float a3;               // 0xac
    float b0;               // 0xb0
    float b1;               // 0xb4
    char padB8[4];
    float b3;               // 0xbc
    float c0;               // 0xc0
    float c1;               // 0xc4
    char padC8[4];
    float c3;               // 0xcc
};

float Scaleform_Render_TextMeshProvider_snapX(void* unused, Params* p)
{
    float x = p->NewLineX;
    float y = p->NewLineY;
    float f = floorf(y * p->a1 + x * p->a0 + p->a3 + 0.5f);
    float u = y * p->b1 + x * p->b0;
    return f * p->c0 + (u + p->b3) * p->c1 + p->c3;
}

// @f4 0x1424722b0  Scaleform/render/Render_TextMeshProvider.cpp:1950
namespace ns_Scaleform_Render_TextMeshProvider_snapY {
// src: PC_PDB_2019 0x1424722b0
namespace Scaleform { namespace Render {

struct Matrix2F { float M[2][4]; };

struct GlyphRunData
{
    char pad[0x7c];
    float NewLineX;          // +0x7c
    float NewLineY;          // +0x80
    char pad84[0x1c];
    Matrix2F DirMtx;         // +0xa0
    Matrix2F InvMtx;         // +0xc0
};

class TextMeshProvider
{
    float snapY(const GlyphRunData& data) const;
};

float TextMeshProvider::snapY(const GlyphRunData& data) const
{
    float x = data.NewLineX;
    float y = data.NewLineY;
    float ty = floorf(data.DirMtx.M[1][1] * y + data.DirMtx.M[1][0] * x + data.DirMtx.M[1][3] + 0.5f);
    float tx = data.DirMtx.M[0][1] * y + data.DirMtx.M[0][0] * x + data.DirMtx.M[0][3];
    return data.InvMtx.M[1][1] * ty + data.InvMtx.M[1][0] * tx + data.InvMtx.M[1][3];
}

} }
}   // namespace ns_Scaleform_Render_TextMeshProvider_snapY

// @f4 0x142b38060  Scaleform/render/Render_TextMeshProvider.cpp:50
namespace ns_init_Scaleform_Render_ImageGlyphVertex_Format {
void atexit_Scaleform_Render_ImageGlyphVertex_Format();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_ImageGlyphVertex_Format()
{
    atexit_atonexit(atexit_Scaleform_Render_ImageGlyphVertex_Format);
}
}   // namespace ns_init_Scaleform_Render_ImageGlyphVertex_Format

// @f4 0x142b38070  Scaleform/kernel/SF_RefCount.h:402
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// Original: dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity'. src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}

// @f4 0x142c01c00
namespace ns_atexit_Scaleform_Render_ImageGlyphVertex_Format {
// Same code as 0x1425b0830 (matched). Original: dynamic atexit destructor for 'Scaleform::Render::ImageGlyphVertex::Format'

extern void* Scaleform_Render_ImageGlyphVertex_Format_pSysFormat_pObject;

void Scaleform_RefCountImpl_Release(void* instance);

void atexit_Scaleform_Render_ImageGlyphVertex_Format()
{
    if (Scaleform_Render_ImageGlyphVertex_Format_pSysFormat_pObject) {
        Scaleform_RefCountImpl_Release(Scaleform_Render_ImageGlyphVertex_Format_pSysFormat_pObject);
    }
}
}   // namespace ns_atexit_Scaleform_Render_ImageGlyphVertex_Format
