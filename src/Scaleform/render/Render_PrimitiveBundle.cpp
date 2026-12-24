// Functions of Scaleform/render/Render_PrimitiveBundle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <atomic>
#include <new>
#include <stddef.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142397c10
namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexMesh_ctor_Scaleform_Ptr_Scaleform_Render_ComplexMesh {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_ComplexMesh_ctor_Scaleform_Ptr_Scaleform_Render_ComplexMesh(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_ComplexMesh_ctor_Scaleform_Ptr_Scaleform_Render_ComplexMesh(const ObjectPtr& other)
{
    if (other.object)
        Scaleform_RefCountImpl_AddRef(other.object);
    object = other.object;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexMesh_ctor_Scaleform_Ptr_Scaleform_Render_ComplexMesh

// @f4 0x142397c50
namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexMesh_ctor_Scaleform_Render_ComplexMesh {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_ComplexMesh_ctor_Scaleform_Render_ComplexMesh(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_ComplexMesh_ctor_Scaleform_Render_ComplexMesh(Object* other)
{
    if (other)
        Scaleform_RefCountImpl_AddRef(other);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexMesh_ctor_Scaleform_Render_ComplexMesh

// @f4 0x142397cd0
namespace ns_Scaleform_Ptr_Scaleform_Render_FilterSet_ctor_Scaleform_Render_FilterSet {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_FilterSet_ctor_Scaleform_Render_FilterSet(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_FilterSet_ctor_Scaleform_Render_FilterSet(Object* other)
{
    if (other)
        Scaleform_RefCountImpl_AddRef(other);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_FilterSet_ctor_Scaleform_Render_FilterSet

// @f4 0x142397e20
namespace ns_Scaleform_Render_BlendModeBundle_ctor {
namespace Scaleform {
namespace Render {

enum BlendMode {
    Blend_None,
    Blend_Normal
};

class BundleEntry;

// The vtables of the bundle classes (unnamed in the symbol map).
extern const void* const Scaleform_Render_Bundle_vftable[];
extern const void* const Scaleform_Render_BlendModeBundle_vftable[];
extern const void* const Scaleform_Render_BlendPrimitive_vftable[];
extern const void* const Scaleform_Render_BlendPrimitive_vftable_2[];

// A growable array of entry pointers.
struct EntryArray {
    struct Policy {
        Policy() : Capacity(0) {}
        uint64_t Capacity;
    };
    EntryArray() : Data(0), Size(0) {}
    void* Data;
    uint64_t Size;
    Policy Pol;
};

// The reference count every bundle starts with.
class RefCountCore {
public:
    RefCountCore() : RefCount(1) {}

    const void* const* pVTable;
    int RefCount;
};

// Installs a class's vtable once its base part is built.
template <class D, class B>
class VTableInit : public B {
public:
    VTableInit() { this->pVTable = D::GetVTable(); }
};

// A run of render entries drawn together.
class Bundle : public VTableInit<Bundle, RefCountCore> {
public:
    Bundle(BundleEntry* entry)
        : NeedsUpdate(true), ChainHeight(0)
    {
        UpdateChain(entry);
        NeedsUpdate = true;
    }

    static const void* const* GetVTable() { return Scaleform_Render_Bundle_vftable; }

    void UpdateChain(BundleEntry* entry);

    EntryArray Entries;
    void* pTop;
    bool NeedsUpdate;
    int ChainHeight;
};

// Installs a derived bundle's vtable once the Bundle part is built.
template <class D>
class BundleVTable : public Bundle {
public:
    BundleVTable(BundleEntry* entry) : Bundle(entry) { pVTable = D::GetVTable(); }
};

// A primitive whose render data can be cached between frames.
class CacheablePrimitive {
public:
    CacheablePrimitive(bool maskPresent);

    const void* const* pVTable;
    char Data0[8];
    const void* const* pVTable2;
    char Data1[0x38];
};

// The primitive that pushes and pops a blend mode.
class BlendPrimitive : public CacheablePrimitive {
public:
    BlendPrimitive(BlendMode mode, bool maskPresent) : CacheablePrimitive(maskPresent), Mode(mode)
    {
        pVTable = Scaleform_Render_BlendPrimitive_vftable;
        pVTable2 = Scaleform_Render_BlendPrimitive_vftable_2;
    }

    BlendMode Mode;
};

class BlendModeBundle : public BundleVTable<BlendModeBundle> {
public:
    BlendModeBundle(BlendMode mode, bool maskPresent);

    static const void* const* GetVTable() { return Scaleform_Render_BlendModeBundle_vftable; }

    BlendPrimitive Prim;
};

// src: PC_PDB_2019 0x142397e20
BlendModeBundle::BlendModeBundle(BlendMode mode, bool maskPresent)
    : BundleVTable<BlendModeBundle>(0), Prim(mode, maskPresent)
{
}

}
}
}   // namespace ns_Scaleform_Render_BlendModeBundle_ctor

// @f4 0x142397ec0
namespace ns_Scaleform_Render_BlendPrimitive_ctor {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x8];
	char* p10;
	char pad18[0x38];
	unsigned int u50;
};

extern char Scaleform_Render_BlendPrimitive_vftable[];
extern char Scaleform_Render_BlendPrimitive_vftable_2[];
void Scaleform_Render_CacheablePrimitive_ctor(Object*, unsigned int);

Object* Scaleform_Render_BlendPrimitive_ctor(Object* apThis, unsigned int auiArg1, unsigned char auiArg2)
{
	Scaleform_Render_CacheablePrimitive_ctor(apThis, (unsigned char)auiArg2);
	apThis->u50 = (unsigned int)auiArg1;
	apThis->p0 = Scaleform_Render_BlendPrimitive_vftable;
	apThis->p10 = Scaleform_Render_BlendPrimitive_vftable_2;
	return apThis;
}
}   // namespace ns_Scaleform_Render_BlendPrimitive_ctor

// @f4 0x142397f00
namespace ns_Scaleform_Render_Bundle_ctor {
struct Object
{
	void** pVtable;
	volatile unsigned int u8;
	char pad0c[0x4];
	volatile unsigned __int64 u10;
	volatile unsigned __int64 u18;
	volatile unsigned __int64 u20;
	char pad28[0x8];
	volatile unsigned char u30;
	char pad31[0x3];
	volatile unsigned int u34;
};
extern void* Scaleform_Render_Bundle_vftable[];
void Scaleform_Render_Bundle_UpdateChain(Object* apThis);

Object* Scaleform_Render_Bundle_ctor(Object* apThis)
{
	apThis->u8 = 1;
	apThis->pVtable = Scaleform_Render_Bundle_vftable;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u30 = 1;
	apThis->u34 = 0;
	Scaleform_Render_Bundle_UpdateChain(apThis);
	apThis->u30 = 1;
	return apThis;
}
}   // namespace ns_Scaleform_Render_Bundle_ctor

// @f4 0x142397f50
namespace ns_Scaleform_Render_ComplexPrimitiveBundle_ctor {
// The vtables of these classes have no names in the symbol map, so the vtable pointers are written as data.
extern const void* const Scaleform_Render_Bundle_vftable[];   // Scaleform::Render::Bundle
extern const void* const Scaleform_Render_ComplexPrimitiveBundle_vftable[];   // Scaleform::Render::ComplexPrimitiveBundle
extern const void* const Scaleform_Render_ComplexPrimitiveBundle_vftable_2[];   // ComplexPrimitiveBundle's RenderQueueItem::Interface

namespace Scaleform
{
    // src: Scaleform SDK (RefCountImplCore: vtable + reference count starting at 1)
    struct RefCountImplCore
    {
        RefCountImplCore() : RefCount(1) {}

        const void* const* vfptr;   // 00
        int RefCount;               // 08
    };

    // src: Scaleform SDK (ArrayLH: data, size, capacity)
    template <class T>
    struct ArrayLH
    {
        void Clear()
        {
            Data = 0;
            Size = 0;
            Capacity = 0;
        }

        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    namespace Render
    {
        class BundleEntry;

        // src: PC_PDB_2019 (Scaleform::Render::Bundle, reduced)
        class Bundle : public RefCountImplCore
        {
        public:
            Bundle(BundleEntry* pTop)
            {
                vfptr = Scaleform_Render_Bundle_vftable;
                Entries.Clear();
                NeedUpdate = true;
                ChainHeight = 0;
                UpdateChain(pTop);
                NeedUpdate = true;
            }

            void UpdateChain(BundleEntry* pTop);

            ArrayLH<BundleEntry*> Entries;   // 10
            BundleEntry* pTopEntry;          // 28
            bool NeedUpdate;                 // 30
            unsigned ChainHeight;            // 34
        };

        // src: PC_PDB_2019 (Scaleform::Render::RenderQueueItem::Interface, reduced)
        struct RenderQueueItemInterface
        {
            const void* const* vfptr;   // 00
        };

        // src: PC_PDB_2019 (Scaleform::Render::ComplexPrimitiveBundle)
        class ComplexPrimitiveBundle : public Bundle, public RenderQueueItemInterface
        {
        public:
            struct InstanceEntry;

            ComplexPrimitiveBundle();

            ArrayLH<InstanceEntry> Instances;   // 40
        };

        // src: PC_PDB_2019 0x142397f50
        ComplexPrimitiveBundle::ComplexPrimitiveBundle() : Bundle(0)
        {
            Bundle::vfptr = Scaleform_Render_ComplexPrimitiveBundle_vftable;
            RenderQueueItemInterface::vfptr = Scaleform_Render_ComplexPrimitiveBundle_vftable_2;
            Instances.Clear();
        }
    }
}
}   // namespace ns_Scaleform_Render_ComplexPrimitiveBundle_ctor

// @f4 0x142397fc0
namespace ns_Scaleform_Render_DrawableBundle_ctor {
struct Object;

struct Object
{
    void* __restrict m0; // +0x0
    uint32_t m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x8];
    unsigned char m30; // +0x30
    uint8_t pad31[0x3];
    int m34; // +0x34
    void* __restrict m38; // +0x38
    void* __restrict m40; // +0x40
};

extern bool Scaleform_Render_Bundle_vftable[];
extern unsigned char Scaleform_Render_DrawableBundle_vftable[];
void Scaleform_Render_Bundle_UpdateChain(Object*, int, void*) throw();
Object* Scaleform_Render_DrawableBundle_ctor(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m8 = 1;
    (&apArg1->m0)[0] = Scaleform_Render_Bundle_vftable;
    (&apArg1->m10)[0] = 0;
    (&apArg1->m18)[0] = 0;
    (&apArg1->m20)[0] = 0;
    apArg1->m30 = 1u;
    apArg1->m34 = 0;
    Scaleform_Render_Bundle_UpdateChain(apArg1, 0, apArg3);
    apArg1->m0 = Scaleform_Render_DrawableBundle_vftable;
    apArg1->m38 = apArg2;
    apArg1->m30 = 1;
    apArg1->m40 = apArg3;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DrawableBundle_ctor

// @f4 0x142398030
namespace ns_Scaleform_Render_FilterBundle_ctor {
extern "C" {
extern const unsigned char Scaleform_Render_Bundle_vftable[];
extern const unsigned char Scaleform_Render_FilterBundle_vftable[];
extern const unsigned char Scaleform_Render_FilterPrimitive_vftable[];
extern const unsigned char Scaleform_Render_FilterPrimitive_vftable_2[];

void Scaleform_RefCountImpl_AddRef(void* obj);
void Scaleform_Render_Bundle_UpdateChain(void* bundle, void* entry);
void Scaleform_Render_CacheablePrimitive_ctor(void* prim, bool maskPresent);
}

namespace Scaleform {
namespace Render {

class FilterSet;
class BundleEntry;

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr() {}
    void Init(T* obj) {
        if (obj)
            Scaleform_RefCountImpl_AddRef(obj);
        pObject = obj;
    }
};

struct ArrayData {
    void* Data;
    size_t Size;
    size_t Capacity;

    ArrayData() : Data(0), Size(0), Capacity(0) {}
};

class Bundle {
public:
    const void* vftable;
    uint32_t RefCount;
    uint32_t pad0c;
    ArrayData Entries;
    uint64_t pTop;
    bool NeedUpdate;
    uint32_t FrameId;

    Bundle(BundleEntry* top)
        : vftable(Scaleform_Render_Bundle_vftable), RefCount(1), Entries(), NeedUpdate(true), FrameId(0) {
        Scaleform_Render_Bundle_UpdateChain(this, top);
        NeedUpdate = true;
        vftable = Scaleform_Render_FilterBundle_vftable;
    }
};

class CacheablePrimitive {
public:
    const void* vftable;
    uint64_t refCountField;
    const void* interfaceVftable;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;

    CacheablePrimitive(bool maskPresent) {
        Scaleform_Render_CacheablePrimitive_ctor(this, maskPresent);
    }
};

class FilterPrimitive : public CacheablePrimitive {
public:
    Ptr<FilterSet> pFilters;

    FilterPrimitive(FilterSet* filters, bool maskPresent)
        : CacheablePrimitive(maskPresent) {
        vftable = Scaleform_Render_FilterPrimitive_vftable;
        interfaceVftable = Scaleform_Render_FilterPrimitive_vftable_2;
        pFilters.Init(filters);
    }
};

class FilterBundle : public Bundle {
public:
    FilterPrimitive Prim;

    // src: PC_PDB_2019 0x142398030
    FilterBundle(FilterSet* filters, bool maskPresent);
};

// src: PC_PDB_2019 0x142398030
FilterBundle::FilterBundle(FilterSet* filters, bool maskPresent)
    : Bundle(0), Prim(filters, maskPresent) {
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_FilterBundle_ctor

// @f4 0x1423980e0
namespace ns_Scaleform_Render_FilterPrimitive_ctor {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x8];
	char* p10;
	char pad18[0x38];
	unsigned __int64 u50;
};

extern char Scaleform_Render_FilterPrimitive_vftable[];
extern char Scaleform_Render_FilterPrimitive_vftable_2[];
void Scaleform_Render_CacheablePrimitive_ctor(Object*, unsigned int);
void Scaleform_RefCountImpl_AddRef(unsigned __int64);

Object* Scaleform_Render_FilterPrimitive_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned char auiArg2)
{
	Scaleform_Render_CacheablePrimitive_ctor(apThis, (unsigned char)auiArg2);
	apThis->p0 = Scaleform_Render_FilterPrimitive_vftable;
	apThis->p10 = Scaleform_Render_FilterPrimitive_vftable_2;
	if (auiArg1)
	{
	Scaleform_RefCountImpl_AddRef(auiArg1);
	}
	apThis->u50 = auiArg1;
	return apThis;
}
}   // namespace ns_Scaleform_Render_FilterPrimitive_ctor

// @f4 0x142398130
namespace ns_Scaleform_Render_ComplexPrimitiveBundle_InstanceEntry_ctor {
uint64_t Scaleform_RefCountImpl_AddRef(uint64_t);

extern unsigned char Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle[];

uint64_t Scaleform_Render_ComplexPrimitiveBundle_InstanceEntry_ctor(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value101;
    if (!(value101 == reinterpret_cast<uintptr_t>(Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle))) {
        const uint64_t value341 = *reinterpret_cast<const uint64_t*>(value101);
        *reinterpret_cast<uint32_t*>(value341 + 0x8) = (*reinterpret_cast<const uint32_t*>(value341 + 0x8) + 1);
    }
    const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    if (!(value401 == 0)) {
        Scaleform_RefCountImpl_AddRef(value401);
    }
    const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value541;
    return arg1;
}
}   // namespace ns_Scaleform_Render_ComplexPrimitiveBundle_InstanceEntry_ctor

// @f4 0x1423981a0
namespace ns_Scaleform_Render_MaskBundle_ctor {
// The vtables this constructor installs (no RTTI names for the class's own ones in the symbol map).
extern const void* const Scaleform_Render_Bundle_vftable;
extern const void* const Scaleform_Render_MaskBundle_vftable;
extern const void* const Scaleform_RefCountImplCore_vftable;  // Scaleform::RefCountImplCore's vtable (??_7RefCountImplCore@Scaleform@@6B@)
extern const void* const Scaleform_Render_MaskPrimitive_vftable;
extern const void* const Scaleform_Render_MaskPrimitive_vftable_2;

// A Scaleform object with three vtables: its primary base (reference count at +8), a RefCountImpl base at +0x38 and
// a third interface at +0x48.
struct ScaleformTripleBaseObject
{
	const void* volatile m_vtable;
	volatile int m_refCount;
	void* volatile m_unk10;
	void* volatile m_unk18;
	void* volatile m_unk20;
	void* m_unk28;
	bool m_unk30;
	int m_unk34;
	const void* volatile m_refCountImplVtable;
	volatile int m_refCountImplCount;
	const void* volatile m_interfaceVtable;
	void* volatile m_unk50;
	void* volatile m_unk58;
	void* volatile m_unk60;

	ScaleformTripleBaseObject* Scaleform_Render_MaskBundle_ctor();
};

void Scaleform_Render_Bundle_UpdateChain(ScaleformTripleBaseObject* a_object, void* a_argument);

// Constructor: the primary base (count 1, empty fields, flag set), its initialisation through Scaleform_Render_Bundle_UpdateChain, then the
// class's own vtables and the RefCountImpl base (count 1) and the empty fields after it.
ScaleformTripleBaseObject* ScaleformTripleBaseObject::Scaleform_Render_MaskBundle_ctor()
{
	m_refCount = 1;
	m_vtable = &Scaleform_Render_Bundle_vftable;
	m_unk10 = 0;
	m_unk18 = 0;
	m_unk20 = 0;
	m_unk30 = true;
	m_unk34 = 0;
	Scaleform_Render_Bundle_UpdateChain(this, 0);
	m_unk30 = true;
	m_vtable = &Scaleform_Render_MaskBundle_vftable;
	m_refCountImplVtable = &Scaleform_RefCountImplCore_vftable;
	m_refCountImplCount = 1;
	m_refCountImplVtable = &Scaleform_Render_MaskPrimitive_vftable;
	m_interfaceVtable = &Scaleform_Render_MaskPrimitive_vftable_2;
	m_unk50 = 0;
	m_unk58 = 0;
	m_unk60 = 0;
	return this;
}
}   // namespace ns_Scaleform_Render_MaskBundle_ctor

// @f4 0x142398270
namespace ns_Scaleform_Render_PrimitiveBundle_ctor {
// src: PDB 1.10.155 -- Scaleform::Render::PrimitiveBundle::PrimitiveBundle

extern const void *Scaleform_Render_PrimitiveBundle_vftable[];

struct TreeCacheRoot;

struct Primitive {
    char reserved[1];
};

struct Renderer2DImpl {
    char reserved[0x50];
    void *pObject;
};

struct SortKey {
    char reserved[8];
    void *Data;
};

void Scaleform_Render_DrawableBundle_ctor(void *pThis, void *proot, Renderer2DImpl *pr2d);
void Scaleform_Render_Primitive_ctor(Primitive *pPrim, void *pObject, void *pFill);

namespace Scaleform { namespace Render {

struct PrimitiveBundle {
    const void **vftable;
    char reserved[0x38];
    Renderer2DImpl *pRenderer2D;
    Primitive Prim;

    PrimitiveBundle(TreeCacheRoot *proot, const SortKey *key, Renderer2DImpl *pr2d); // src: PDB 1.10.155
};

PrimitiveBundle::PrimitiveBundle(TreeCacheRoot *proot, const SortKey *key, Renderer2DImpl *pr2d)
{
    Scaleform_Render_DrawableBundle_ctor(this, proot, pr2d);
    Renderer2DImpl *renderer = pRenderer2D;
    vftable = Scaleform_Render_PrimitiveBundle_vftable;
    void *pObject = renderer->pObject;
    void *pFill = key->Data;
    Scaleform_Render_Primitive_ctor(&Prim, pObject, pFill);
}

}}
}   // namespace ns_Scaleform_Render_PrimitiveBundle_ctor

// @f4 0x142398490
namespace ns_Scaleform_Render_ProjectionMatrix3DPrimitive_ctor {
extern void* Scaleform_Render_ProjectionMatrix3DPrimitive_vftable;
extern void* Scaleform_Render_ProjectionMatrix3DPrimitive_vftable_2;

namespace Scaleform
{
    // src: RTTI
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    namespace Render
    {
        // src: PC_PDB_2019 0x142398490
        class ProjectionMatrix3DPrimitive : public RefCountImplCore
        {
        public:
            ProjectionMatrix3DPrimitive();

            void* interfaceVtbl;
            char pad18[8];
            float ProjectionMatrix[4][4];
            bool bHasProjectionMatrix;
        };

        // src: PC_PDB_2019 0x142398490
        ProjectionMatrix3DPrimitive::ProjectionMatrix3DPrimitive()
        {
            *reinterpret_cast<void**>(this) = &Scaleform_Render_ProjectionMatrix3DPrimitive_vftable;
            interfaceVtbl = &Scaleform_Render_ProjectionMatrix3DPrimitive_vftable_2;
            memset(ProjectionMatrix, 0, sizeof(ProjectionMatrix));
            ProjectionMatrix[0][0] = 1.0f;
            ProjectionMatrix[1][1] = 1.0f;
            ProjectionMatrix[2][2] = 1.0f;
            ProjectionMatrix[3][3] = 1.0f;
            bHasProjectionMatrix = false;
        }
    }
}
}   // namespace ns_Scaleform_Render_ProjectionMatrix3DPrimitive_ctor

// @f4 0x142398630
namespace ns_Scaleform_Render_SortKey_ctor_Scaleform_Render_MeshProvider_bool {
namespace Scaleform {
namespace Render {

class MeshProvider
{
public:
    virtual ~MeshProvider();
};

class SortKeyInterface
{
public:
    virtual ~SortKeyInterface();
    virtual void Init(void* data) = 0;
};

class SortKey
{
public:
    SortKey(MeshProvider* fill, bool is3D);

    SortKeyInterface* pImpl;
    void* Data;
};

}
}

extern char Scaleform_Render_SKI_ComplexPrimitive_Instance[];
extern char Scaleform_Render_SKI_ComplexPrimitive_Instance3D[];

// src: PC_PDB_2019 0x142398630
Scaleform::Render::SortKey::SortKey(Scaleform::Render::MeshProvider* fill, bool is3D)
{
    Data = fill;
    if (!is3D) {
        pImpl = (Scaleform::Render::SortKeyInterface*)Scaleform_Render_SKI_ComplexPrimitive_Instance;
        (*(void (**)(Scaleform::Render::SortKeyInterface*, void*))(*(uint8_t**)Scaleform_Render_SKI_ComplexPrimitive_Instance + 8))(pImpl, Data);
    }
    else {
        pImpl = (Scaleform::Render::SortKeyInterface*)Scaleform_Render_SKI_ComplexPrimitive_Instance3D;
        (*(void (**)(Scaleform::Render::SortKeyInterface*, void*))(*(uint8_t**)Scaleform_Render_SKI_ComplexPrimitive_Instance3D + 8))(pImpl, Data);
    }
}
}   // namespace ns_Scaleform_Render_SortKey_ctor_Scaleform_Render_MeshProvider_bool

// @f4 0x142398680
namespace ns_Scaleform_Render_SortKey_ctor_Scaleform_Render_PrimitiveFill_bool {
// src: PC_PDB_2019 0x142398680 (Scaleform::Render::SortKeyInterface, only the vtable slots used)
struct SortKeyInterface_142398680 {
    virtual void Slot0();     // src: reasoned
    virtual void Slot1(void* data);  // src: reasoned
};

struct PrimitiveFill_142398680;

// src: PC_PDB_2019 0x142398680 (Scaleform::Render::SortKey)
struct SortKey_142398680 {
    SortKeyInterface_142398680* pImpl;
    PrimitiveFill_142398680* Data;
};

extern SortKeyInterface_142398680 Scaleform_Render_SKI_Primitive_Instance;
extern SortKeyInterface_142398680 Scaleform_Render_SKI_Primitive_Instance3D;

// src: PC_PDB_2019 0x142398680 (SortKey::SortKey(PrimitiveFill* fill, bool is3D))
SortKey_142398680* Scaleform_Render_SortKey_ctor_Scaleform_Render_PrimitiveFill_bool(SortKey_142398680* self, PrimitiveFill_142398680* fill, bool is3D) {
    self->Data = fill;
    if (!is3D) {
        self->pImpl = &Scaleform_Render_SKI_Primitive_Instance;
        self->pImpl->Slot1(fill);
    } else {
        self->pImpl = &Scaleform_Render_SKI_Primitive_Instance3D;
        self->pImpl->Slot1(fill);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_SortKey_ctor_Scaleform_Render_PrimitiveFill_bool

// @f4 0x1423986d0
namespace ns_Scaleform_Render_SortKey_ctor_Scaleform_Render_SortKeyMaskType {
class DispatchInterface_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(int64_t) = 0;
};

extern unsigned char SortKeyMaskInterfaces[];

uint64_t Scaleform_Render_SortKey_ctor_Scaleform_Render_SortKeyMaskType(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uintptr_t>(SortKeyMaskInterfaces) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) * 8));
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2))));
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    reinterpret_cast<DispatchInterface_21*>(value1)->Invoke(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2))));
    return arg1;
}
}   // namespace ns_Scaleform_Render_SortKey_ctor_Scaleform_Render_SortKeyMaskType

// @f4 0x142398700
namespace ns_Scaleform_Render_SortKey_ctor_Render_PrimitiveBundle {
namespace Scaleform {
namespace Render {

enum class SortKeyType : int
{
    UserData = 14
};

namespace UserDataState
{
struct Data;
}

struct SortKeyInterface;

}
}

extern void* Scaleform_Render_SKI_UserData_Start_Instance;
extern void* Scaleform_Render_SKI_UserData_End_Instance;

namespace Scaleform {
namespace Render {

class SortKey
{
public:
    SortKey(SortKeyType keyType, UserDataState::Data* data);

private:
    SortKeyInterface* pImpl;
    void* Data;
};

// src: PC_PDB_2019 0x142398700
SortKey::SortKey(SortKeyType keyType, UserDataState::Data* data)
{
    if (keyType == SortKeyType::UserData)
    {
        pImpl = (SortKeyInterface*)&Scaleform_Render_SKI_UserData_Start_Instance;
        Data = data;
        ((void(__fastcall*)(SortKeyInterface*, void*))(*(void***)&Scaleform_Render_SKI_UserData_Start_Instance)[1])(pImpl, data);
    }
    else
    {
        pImpl = (SortKeyInterface*)&Scaleform_Render_SKI_UserData_End_Instance;
        Data = nullptr;
        ((void(__fastcall*)(SortKeyInterface*, void*))(*(void***)&Scaleform_Render_SKI_UserData_End_Instance)[1])(pImpl, nullptr);
    }
}

}
}
}   // namespace ns_Scaleform_Render_SortKey_ctor_Render_PrimitiveBundle

// @f4 0x142398760
namespace ns_Scaleform_Render_SortKey_ctor_Render_PrimitiveBundle_2 {
struct Target
{
    virtual void unknown000();
    virtual void unknown008(uint64_t value);
};

extern Target Scaleform_Render_SKI_ViewMatrix3D_Start_Instance;
extern Target Scaleform_Render_SKI_ViewMatrix3D_End_Instance;

struct Object
{
    Target* target;
    uint64_t value;
};

Object* Scaleform_Render_SortKey_ctor_Render_PrimitiveBundle_2(Object* object, int type, uint64_t value)
{
    if (type == 10)
    {
        object->target = &Scaleform_Render_SKI_ViewMatrix3D_Start_Instance;
        object->value = value;
        object->target->unknown008(value);
    }
    else
    {
        object->target = &Scaleform_Render_SKI_ViewMatrix3D_End_Instance;
        object->value = 0;
        object->target->unknown008(0);
    }
    return object;
}
}   // namespace ns_Scaleform_Render_SortKey_ctor_Render_PrimitiveBundle_2

// @f4 0x1423987c0
namespace ns_Scaleform_Render_SortKey_ctor_Render_PrimitiveBundle_3 {
// An error category: a singleton object with virtual functions.
struct Category
{
    virtual void unk00();
    virtual void Notify(void* value); // slot 1
};

extern Category Scaleform_Render_SKI_ProjectionMatrix3D_Start_Instance; // the category used for code 12
extern Category Scaleform_Render_SKI_ProjectionMatrix3D_End_Instance; // the default category

inline Category& SpecialCategory() { return Scaleform_Render_SKI_ProjectionMatrix3D_Start_Instance; }
inline Category& DefaultCategory() { return Scaleform_Render_SKI_ProjectionMatrix3D_End_Instance; }

// A value paired with its category.
struct CategorizedValue
{
    CategorizedValue* Scaleform_Render_SortKey_ctor_Render_PrimitiveBundle_3(int32_t code, void* value);

    Category* category; // 0x00
    void*               value;    // 0x08
};

// Constructor: code 12 keeps the value under its own category, anything else becomes an empty default.
CategorizedValue* CategorizedValue::Scaleform_Render_SortKey_ctor_Render_PrimitiveBundle_3(int32_t code, void* value)
{
    if (code == 12)
    {
        category = &SpecialCategory();
        this->value = value;
        category->Notify(value);
        return this;
    }
    category = &DefaultCategory();
    this->value = NULL;
    category->Notify(NULL);
    return this;
}
}   // namespace ns_Scaleform_Render_SortKey_ctor_Render_PrimitiveBundle_3

// @f4 0x142398820
namespace ns_Scaleform_Render_SortKey_ctor_Scaleform_Render_SortKeyType_Scaleform_Render_FilterSet {
struct Target
{
    virtual void unknown000();
    virtual void unknown008(void* value);
};

struct Object
{
    Target* target;
    void* value;
};

extern Target Scaleform_Render_SKI_Filter_Start_Instance;
extern Target Scaleform_Render_SKI_Filter_End_Instance;

Object* Scaleform_Render_SortKey_ctor_Scaleform_Render_SortKeyType_Scaleform_Render_FilterSet(Object* object, int mode, void* value)
{
    if (mode == 8)
    {
        object->target = &Scaleform_Render_SKI_Filter_Start_Instance;
        object->value = value;
        object->target->unknown008(value);
    }
    else
    {
        object->target = &Scaleform_Render_SKI_Filter_End_Instance;
        object->value = 0;
        object->target->unknown008(0);
    }
    return object;
}
}   // namespace ns_Scaleform_Render_SortKey_ctor_Scaleform_Render_SortKeyType_Scaleform_Render_FilterSet

// @f4 0x142398880
namespace ns_Scaleform_Render_SortKey_ctor_Scaleform_Render_SortKeyType_Scaleform_Render_BlendMode {
namespace Scaleform {
namespace Render {

enum SortKeyType { SortKey_Dummy };
enum BlendMode { Blend_None };

class SortKeyInterface
{
public:
    virtual void vfunc0();
    virtual void InitData(unsigned long long data);
};

}
}

extern Scaleform::Render::SortKeyInterface Scaleform_Render_SKI_BlendMode_StartCacheable_Instance;
extern Scaleform::Render::SortKeyInterface Scaleform_Render_SKI_BlendMode_Start_Instance;
extern Scaleform::Render::SortKeyInterface Scaleform_Render_SKI_BlendMode_End_Instance;

static Scaleform::Render::SortKeyInterface& GetBlendA() { return Scaleform_Render_SKI_BlendMode_StartCacheable_Instance; }
static Scaleform::Render::SortKeyInterface& GetBlendB() { return Scaleform_Render_SKI_BlendMode_Start_Instance; }
static Scaleform::Render::SortKeyInterface& GetOther() { return Scaleform_Render_SKI_BlendMode_End_Instance; }

bool IsInValueSet2_7_13_14(unsigned int mode);

namespace Scaleform {
namespace Render {

class SortKey
{
public:
    SortKey(SortKeyType blendKeyType, BlendMode mode);
    SortKeyInterface* pImpl;
    void* Data;
};

// src: PC_PDB_2019 0x142398880
SortKey::SortKey(SortKeyType blendKeyType, BlendMode mode)
{
    if ((int)blendKeyType == 6)
    {
        bool alloc = IsInValueSet2_7_13_14(mode);
        Data = (void*)(long long)mode;
        if (alloc)
        {
            pImpl = &GetBlendA();
            GetBlendA().InitData((unsigned long long)Data);
        }
        else
        {
            pImpl = &GetBlendB();
            GetBlendB().InitData((unsigned long long)Data);
        }
    }
    else
    {
        pImpl = &GetOther();
        Data = (void*)(long long)mode;
        GetOther().InitData((unsigned long long)Data);
    }
}

}
}
}   // namespace ns_Scaleform_Render_SortKey_ctor_Scaleform_Render_SortKeyType_Scaleform_Render_BlendMode

// @f4 0x142398a00
namespace ns_Scaleform_Render_UserDataPrimitive_ctor {
extern const unsigned char Scaleform_RefCountImplCore_vftable[];
extern const unsigned char Scaleform_Render_UserDataPrimitive_vftable[];
extern const unsigned char Scaleform_Render_UserDataPrimitive_vftable_2[];

void Scaleform_RefCountImpl_AddRef(void* object);

struct RefCountImplCore
{
    const void* volatile vftable; // +0x00
    volatile int refCount;        // +0x08
};

struct UserDataPrimitive : RefCountImplCore
{
    const void* interfaceVftable; // +0x10
    void* pUserData;              // +0x18
};

// Scaleform::Render::UserDataPrimitive::UserDataPrimitive — src: PC_PDB_2019 0x142398a00
UserDataPrimitive* Scaleform_Render_UserDataPrimitive_ctor(UserDataPrimitive* self, void* data)
{
    self->vftable = Scaleform_RefCountImplCore_vftable;
    self->refCount = 1;
    self->vftable = Scaleform_Render_UserDataPrimitive_vftable;
    self->interfaceVftable = Scaleform_Render_UserDataPrimitive_vftable_2;
    if (data != nullptr)
    {
        Scaleform_RefCountImpl_AddRef(data);
    }
    self->pUserData = data;
    return self;
}
}   // namespace ns_Scaleform_Render_UserDataPrimitive_ctor

// @f4 0x142398a70
namespace ns_Scaleform_Render_ViewMatrix3DBundle_ctor {
extern "C" char Scaleform_Render_Bundle_vftable[];
extern "C" char Scaleform_Render_ViewMatrix3DBundle_vftable[];
extern "C" char Scaleform_Render_ViewMatrix3DPrimitive_vftable[];
extern "C" char Scaleform_Render_ViewMatrix3DPrimitive_vftable_2[];
extern "C" char Scaleform_RefCountImplCore_vftable[];
extern "C" void Scaleform_Render_Bundle_UpdateChain(void* bundle, void* entry);

struct Mat4 { float M[3][4]; };
struct MatRef {
    void* vt;
    volatile int ref;
    char pad[4];
    Mat4 m;
};
struct Bundle {
    void* vt;
    volatile int ref;
    void* data;
    unsigned __int64 size;
    unsigned __int64 cap;
    void* ptop;
    bool needUpdate;
    volatile unsigned int frameId;
    char pad38[8];
    void* primVt;
    volatile int primRef;
    char primPad[4];
    void* primIvt;
    char primPad2[8];
    Mat4 view;
    bool hasView;
    char pad91[15];
};

// src: PC_PDB_2019 0x142398a70
Bundle* Scaleform_Render_ViewMatrix3DBundle_ctor(Bundle* self, MatRef* pvm)
{
    self->ref = 1;
    void** pvt0 = &self->vt;
    *pvt0 = Scaleform_Render_Bundle_vftable;
    self->data = 0;
    self->size = 0;
    self->cap = 0;
    bool* pNeed = &self->needUpdate;
    *pNeed = true;
    self->frameId = 0;
    Scaleform_Render_Bundle_UpdateChain(self, 0);
    self->needUpdate = true;
    void** pvt = &self->vt;
    *pvt = Scaleform_Render_ViewMatrix3DBundle_vftable;

    self->primVt = Scaleform_RefCountImplCore_vftable;
    self->primRef = 1;
    self->primVt = Scaleform_Render_ViewMatrix3DPrimitive_vftable;
    self->primIvt = Scaleform_Render_ViewMatrix3DPrimitive_vftable_2;
    memset(&self->view, 0, sizeof(self->view));
    self->view.M[0][0] = 1.0f;
    self->view.M[1][1] = 1.0f;
    self->view.M[2][2] = 1.0f;
    self->hasView = false;
    if (pvm) {
        Mat4 tmp = pvm->m;
        self->view = tmp;
        self->hasView = true;
    }
    return self;
}
}   // namespace ns_Scaleform_Render_ViewMatrix3DBundle_ctor

// @f4 0x142398bd0
namespace ns_Scaleform_Render_ViewMatrix3DPrimitive_ctor {
// Scaleform::Render::ViewMatrix3DPrimitive  // src: PDB 1.10.155
struct ViewMatrix3DPrimitive
{
    const void* coreVftable;      // +0x00
    volatile int RefCount;        // +0x08
    const void* interfaceVftable; // +0x10
    char pad_0x18[8];             // +0x18
    float ViewMatrix[3][4];       // +0x20
    bool bHasViewMatrix;          // +0x50
};

// RefCountImplCore::`vftable'  // src: PDB 1.10.155
extern const unsigned char Scaleform_RefCountImplCore_vftable[];
// ViewMatrix3DPrimitive::`vftable' (for RefCountBase)  // src: PDB 1.10.155
extern const unsigned char Scaleform_Render_ViewMatrix3DPrimitive_vftable[];
// RenderQueueItem::Interface::`vftable'  // src: PDB 1.10.155
extern const unsigned char Scaleform_Render_ViewMatrix3DPrimitive_vftable_2[];

// memset  // src: PDB 1.10.155
void memset_2(__int64, int, int);

// Scaleform::Render::ViewMatrix3DPrimitive::ViewMatrix3DPrimitive  // src: PDB 1.10.155
ViewMatrix3DPrimitive* Scaleform_Render_ViewMatrix3DPrimitive_ctor(ViewMatrix3DPrimitive* this_)
{
    this_->coreVftable = (const void*)Scaleform_RefCountImplCore_vftable;
    this_->RefCount = 1;
    this_->coreVftable = (const void*)Scaleform_Render_ViewMatrix3DPrimitive_vftable;
    this_->interfaceVftable = (const void*)Scaleform_Render_ViewMatrix3DPrimitive_vftable_2;
    memset_2((__int64)this_->ViewMatrix, 0, 0x30);
    this_->ViewMatrix[0][0] = 1.0f;
    this_->ViewMatrix[1][1] = 1.0f;
    this_->ViewMatrix[2][2] = 1.0f;
    this_->bHasViewMatrix = false;
    return this_;
}
}   // namespace ns_Scaleform_Render_ViewMatrix3DPrimitive_ctor

// @f4 0x142398cc0
namespace ns_Scaleform_ArrayDataBase_dtor_Render_PrimitiveBundle {
extern "C" void Scaleform_RefCountImpl_Release(void* ptr);
extern "C" void Scaleform_Render_MatrixPoolImpl_DataHeader_Release(void* ptr);
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" uint8_t Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle[];

struct Cls {
    void* begin;
    uint64_t count;
};

struct Elem {
    void* unk00;
    void* unk08;
};

extern "C" void Scaleform_ArrayDataBase_dtor_Render_PrimitiveBundle(Cls* self)
{
    Elem* cur = reinterpret_cast<Elem*>(
        reinterpret_cast<uint8_t*>(self->begin) + (self->count << 4) - 0x10);
    uint64_t n = self->count;
    if (n != 0) {
        void* sentinel = Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;
        do {
            void* p = cur->unk08;
            if (p != nullptr) {
                Scaleform_RefCountImpl_Release(p);
            }
            void* q = cur->unk00;
            if (q != sentinel) {
                Scaleform_Render_MatrixPoolImpl_DataHeader_Release(*reinterpret_cast<void**>(q));
            }
            --cur;
            --n;
        } while (n != 0);
    }
    void* mgr = Scaleform_Memory_pGlobalHeap;
    void* data = self->begin;
    void** vtbl = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(mgr, data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_Render_PrimitiveBundle

// @f4 0x142398e70
namespace ns_Scaleform_Render_BlendModeBundle_dtor {
// The object's virtual table.  src: reasoned name
extern "C" char Scaleform_Render_Bundle_vftable[];

// The global manager.  src: reasoned name
extern "C" void* Scaleform_Memory_pGlobalHeap;

// Initialises the base record.  src: reasoned name
extern "C" void Scaleform_Render_CacheablePrimitive_dtor(void* aField);

// Destroys the base object.  src: reasoned name
extern "C" void Scaleform_RefCountNTSImplCore_dtor(void* aSelf);

// The manager's virtual table.  src: reasoned name
struct ManagerVtbl
{
    char pad000[0x60];
    void (*m_pfn60)(void* aSelf, void* aArg);  // 0x60
};

// The manager.  src: reasoned name
struct Manager
{
    ManagerVtbl* m_pVtbl;  // 0x00
};

// The object being destroyed.  src: reasoned name
struct Self
{
    void* m_pVtbl;       // 0x00
    char pad008[0x08];
    void* m_p10;         // 0x10
    char pad018[0x20];
    char m_a38[0x08];    // 0x38
};

// Unregisters the object and destroys it.
// src: reasoned name
void Scaleform_Render_BlendModeBundle_dtor(Self* self)
{
    Scaleform_Render_CacheablePrimitive_dtor(self->m_a38);
    void** pVtbl = &self->m_pVtbl;
    *pVtbl = Scaleform_Render_Bundle_vftable;

    Manager* manager = (Manager*)Scaleform_Memory_pGlobalHeap;
    manager->m_pVtbl->m_pfn60(manager, self->m_p10);

    Scaleform_RefCountNTSImplCore_dtor(self);
}
}   // namespace ns_Scaleform_Render_BlendModeBundle_dtor

// @f4 0x142398ec0
namespace ns_Scaleform_Render_Bundle_dtor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t Scaleform_Render_Bundle_vftable[];
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_RefCountNTSImplCore_dtor(uint64_t);

void Scaleform_Render_Bundle_dtor(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_Bundle_vftable);
  ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(argument1[2]));
  Scaleform_RefCountNTSImplCore_dtor((uint64_t)(argument1));
  return;
}
}   // namespace ns_Scaleform_Render_Bundle_dtor

// @f4 0x142398f00
namespace ns_Scaleform_Render_ComplexPrimitiveBundle_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x20];
    void* m38; // +0x38
    unsigned char m40; // +0x40
};

struct Object2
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
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_RenderQueueItem_Interface_vftable[];
extern unsigned char Scaleform_Render_Bundle_vftable[];
extern unsigned char Scaleform_Render_ComplexPrimitiveBundle_vftable[];
extern unsigned char Scaleform_Render_ComplexPrimitiveBundle_vftable_2[];
void Scaleform_RefCountNTSImplCore_dtor(void*);
void Scaleform_ArrayDataBase_dtor_Render_PrimitiveBundle(void*);

void Scaleform_Render_ComplexPrimitiveBundle_dtor(Object* apArg1)
{
    apArg1->m0 = Scaleform_Render_ComplexPrimitiveBundle_vftable;
    apArg1->m38 = Scaleform_Render_ComplexPrimitiveBundle_vftable_2;
    Scaleform_ArrayDataBase_dtor_Render_PrimitiveBundle(&apArg1->m40);
    apArg1->m38 = Scaleform_Render_RenderQueueItem_Interface_vftable;
    apArg1->m0 = Scaleform_Render_Bundle_vftable;
    Scaleform_Memory_pGlobalHeap->vf12((&apArg1->m10)[0]);
    Scaleform_RefCountNTSImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_ComplexPrimitiveBundle_dtor

// @f4 0x142398f60
namespace ns_Scaleform_Render_DrawableBundle_dtor {
struct Allocator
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

extern Allocator* Scaleform_Memory_pGlobalHeap;
extern void* Scaleform_Render_Bundle_vftable[];

void Scaleform_RefCountNTSImplCore_dtor(void* object); // base destructor

// A block owned through the global allocator.
struct Buffer
{
    ~Buffer() { Scaleform_Memory_pGlobalHeap->Free(data); }
    void* data;
};

struct Object
{
    void Scaleform_Render_DrawableBundle_dtor(); // destructor

    void** vtable; // 0x00
    void*  unk08;
    Buffer buffer; // 0x10
};

// Frees the buffer, then runs the base destructor.
void Object::Scaleform_Render_DrawableBundle_dtor()
{
    vtable = Scaleform_Render_Bundle_vftable;
    buffer.~Buffer();
    Scaleform_RefCountNTSImplCore_dtor(this);
}
}   // namespace ns_Scaleform_Render_DrawableBundle_dtor

// @f4 0x142398fa0
namespace ns_Scaleform_Render_FilterBundle_dtor {
extern "C" void Scaleform_RefCountImpl_Release(void* object);
extern "C" void Scaleform_Render_CacheablePrimitive_dtor(void* object);
extern "C" void Scaleform_RefCountNTSImplCore_dtor(void* object);
extern "C" uint8_t Scaleform_Render_Bundle_vftable[];

// The allocator interface with the free slot at 0x60.  src: reasoned name
struct AllocatorVtable
{
    void* m_auSlots00[12];                     // 0x00..0x5f
    void (*m_vfunc60)(void* self, void* ptr);  // 0x60
};

// src: reasoned name
struct Allocator
{
    AllocatorVtable* m_pVtable;  // 0x00
};

extern "C" Allocator* Scaleform_Memory_pGlobalHeap;

// src: reasoned name — tears the object down.
struct Obj
{
    void* m_pVtable;           // 0x00
    uint8_t m_auGap08[8];
    void* m_pField10;          // 0x10
    uint8_t m_auGap18[0x20];
    uint8_t m_kField38[0x50];  // 0x38
    void* m_pField88;          // 0x88
};

void Scaleform_Render_FilterBundle_dtor(Obj* self)
{
    char* sub = (char*)self->m_kField38;
    if (self->m_pField88)
        Scaleform_RefCountImpl_Release(self->m_pField88);

    Scaleform_Render_CacheablePrimitive_dtor(sub);

    void** slot = &self->m_pVtable;
    *slot = Scaleform_Render_Bundle_vftable;

    Allocator* allocator = Scaleform_Memory_pGlobalHeap;
    allocator->m_pVtable->m_vfunc60(allocator, self->m_pField10);

    Scaleform_RefCountNTSImplCore_dtor(self);
}
}   // namespace ns_Scaleform_Render_FilterBundle_dtor

// @f4 0x142399000
namespace ns_Scaleform_Render_FilterPrimitive_dtor {
struct Object;

struct Object
{
	char pad00[0x50];
	unsigned __int64 u50;
};

void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_Render_CacheablePrimitive_dtor(Object*);

void Scaleform_Render_FilterPrimitive_dtor(Object* apThis)
{
	unsigned __int64 v0 = apThis->u50;
	if (v0)
	{
	Scaleform_RefCountImpl_Release(v0);
	}
	Scaleform_Render_CacheablePrimitive_dtor(apThis);
}
}   // namespace ns_Scaleform_Render_FilterPrimitive_dtor

// @f4 0x142399030
namespace ns_Scaleform_Render_ComplexPrimitiveBundle_InstanceEntry_dtor {
// src: reasoned name from the vtable-style sentinel compare and the two call sites
extern "C" void Scaleform_RefCountImpl_Release(void* arg);
extern "C" void Scaleform_Render_MatrixPoolImpl_DataHeader_Release(void* arg);
extern "C" char Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

struct TrackedHandle {
    void* handle;   // offset 0
    void* owner;    // offset 8
};

void ReleaseTrackedHandle(TrackedHandle* self)
{
    if (self->owner)
        Scaleform_RefCountImpl_Release(self->owner);
    if (self->handle != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
        Scaleform_Render_MatrixPoolImpl_DataHeader_Release(*(void**)self->handle);
}
}   // namespace ns_Scaleform_Render_ComplexPrimitiveBundle_InstanceEntry_dtor

// @f4 0x142399070
namespace ns_Scaleform_Render_MaskBundle_dtor {
extern const unsigned char Scaleform_Render_RenderQueueItem_Interface_vftable[]; // RenderQueueItem::Interface vftable
extern const unsigned char Scaleform_Render_Bundle_vftable[]; // MaskBundle vftable
extern unsigned __int64 Scaleform_Memory_pGlobalHeap;      // pGlobalHeap

void Scaleform_ArrayDataBase_dtor_Render_Primitive_4(void* p);
void Scaleform_RefCountImplCore_dtor(void* p);
void Scaleform_RefCountNTSImplCore_dtor(void* p);

struct GlobalHeap
{
    void* vtable;
};

struct MaskPrimitive
{
    void* vftable0;         // 0x38
    unsigned char pad40[8]; // 0x40
    void* vftable1;         // 0x48
    void* maskAreasData;    // 0x50

    void destroy()
    {
        Scaleform_ArrayDataBase_dtor_Render_Primitive_4(&maskAreasData);
        vftable1 = (void*)Scaleform_Render_RenderQueueItem_Interface_vftable;
        Scaleform_RefCountImplCore_dtor(this);
    }
};

struct MaskBundle
{
    void* volatile vftable;    // 0x00
    unsigned char pad08[8];    // 0x08
    void* volatile entriesData; // 0x10
    unsigned char pad18[0x20]; // 0x18
    MaskPrimitive prim;        // 0x38

    void Scaleform_Render_MaskBundle_dtor();
};

// Scaleform::Render::MaskBundle::~MaskBundle  // src: PDB 1.10.155
void MaskBundle::Scaleform_Render_MaskBundle_dtor()
{
    prim.destroy();
    vftable = (void*)Scaleform_Render_Bundle_vftable;
    GlobalHeap* heap = (GlobalHeap*)Scaleform_Memory_pGlobalHeap;
    ((void (**)(void*, void*))heap->vtable)[0x0c](heap, entriesData);
    Scaleform_RefCountNTSImplCore_dtor(this);
}
}   // namespace ns_Scaleform_Render_MaskBundle_dtor

// @f4 0x1423990d0
namespace ns_Scaleform_Render_MaskPrimitive_dtor {
struct Member18
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	void** pVtable10;
	Member18 k18;
};
void Scaleform_ArrayDataBase_dtor_Render_Primitive_4(void* apThis);
extern void* Scaleform_Render_RenderQueueItem_Interface_vftable[];
void Scaleform_RefCountImplCore_dtor(Object* apThis);

void Scaleform_Render_MaskPrimitive_dtor(Object* apThis)
{
	Scaleform_ArrayDataBase_dtor_Render_Primitive_4(&apThis->k18);
	apThis->pVtable10 = Scaleform_Render_RenderQueueItem_Interface_vftable;
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace ns_Scaleform_Render_MaskPrimitive_dtor

// @f4 0x142399100
namespace ns_Scaleform_Render_PrimitiveBundle_dtor {
struct EntryOwner;
void DestroyLinkedEntryOwner(EntryOwner* owner);

struct Allocator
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

extern Allocator* Scaleform_Memory_pGlobalHeap;
extern void* Scaleform_Render_Bundle_vftable[];

void Scaleform_RefCountNTSImplCore_dtor(void* object); // base destructor

// A block owned through the global allocator.
struct Buffer
{
    ~Buffer() { Scaleform_Memory_pGlobalHeap->Free(data); }
    void* data;
};

struct Object
{
    void Scaleform_Render_PrimitiveBundle_dtor(); // destructor

    void**           vtable; // 0x00
    void*            unk08;
    Buffer buffer; // 0x10
    uint8_t          unk18[0x30];
    uint8_t          owner[8]; // 0x48
};

void Object::Scaleform_Render_PrimitiveBundle_dtor()
{
    DestroyLinkedEntryOwner((EntryOwner*)owner);
    vtable = Scaleform_Render_Bundle_vftable;
    buffer.~Buffer();
    Scaleform_RefCountNTSImplCore_dtor(this);
}
}   // namespace ns_Scaleform_Render_PrimitiveBundle_dtor

// @f4 0x142399140
namespace ns_Scaleform_Render_ProjectionMatrix3DBundle_dtor {
struct ProjectionMatrix3DBundle;
struct Object2;
struct Object3;

struct ProjectionMatrix3DBundle
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x28];
    unsigned char m40; // +0x40
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object3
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
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_RenderQueueItem_Interface_vftable[];
extern unsigned char Scaleform_Render_ProjectionMatrix3DPrimitive_vftable[];
extern unsigned char Scaleform_Render_Bundle_vftable[];
void Scaleform_RefCountImplCore_dtor(Object2*);
void Scaleform_RefCountNTSImplCore_dtor(void*);

void Scaleform_Render_ProjectionMatrix3DBundle_dtor(ProjectionMatrix3DBundle* apThis)
{
    Object2* sub = (Object2*)&apThis->m40;
    sub->m0 = Scaleform_Render_ProjectionMatrix3DPrimitive_vftable;
    sub->m10 = Scaleform_Render_RenderQueueItem_Interface_vftable;
    Scaleform_RefCountImplCore_dtor(sub);
    apThis->m0 = Scaleform_Render_Bundle_vftable;
    Scaleform_Memory_pGlobalHeap->vf12((&apThis->m10)[0]);
    Scaleform_RefCountNTSImplCore_dtor(apThis);
}
}   // namespace ns_Scaleform_Render_ProjectionMatrix3DBundle_dtor

// @f4 0x1423992f0
namespace ns_Scaleform_Render_UserDataPrimitive_dtor {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x8];
	char* p10;
	unsigned __int64 u18;
};

extern char Scaleform_Render_UserDataPrimitive_vftable[];
extern char Scaleform_Render_UserDataPrimitive_vftable_2[];
extern char Scaleform_Render_RenderQueueItem_Interface_vftable[];
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_RefCountImplCore_dtor(Object*);

void Scaleform_Render_UserDataPrimitive_dtor(Object* apThis)
{
	apThis->p0 = Scaleform_Render_UserDataPrimitive_vftable;
	apThis->p10 = Scaleform_Render_UserDataPrimitive_vftable_2;
	unsigned __int64 v0 = apThis->u18;
	if (v0)
	{
	Scaleform_RefCountImpl_Release(v0);
	}
	apThis->p10 = Scaleform_Render_RenderQueueItem_Interface_vftable;
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace ns_Scaleform_Render_UserDataPrimitive_dtor

// @f4 0x142399340
namespace ns_Scaleform_Render_ViewMatrix3DBundle_dtor {
extern const void *const Scaleform_Render_ViewMatrix3DPrimitive_vftable[];
extern const void *const Scaleform_Render_RenderQueueItem_Interface_vftable[];
extern const void *const Scaleform_Render_Bundle_vftable[];
extern void *Scaleform_Memory_pGlobalHeap;
extern void Scaleform_RefCountImplCore_dtor(void *component);
extern void Scaleform_RefCountNTSImplCore_dtor(void *object);

// src: reasoned destruction of the alternate interface and managed resource.
void DestroyAlternateManagedDisplayNode(void *object) {
  uint8_t *data = static_cast<uint8_t *>(object);
  uint8_t *component = data + 0x40;
  *reinterpret_cast<const void *const **>(component) = Scaleform_Render_ViewMatrix3DPrimitive_vftable;
  *reinterpret_cast<const void *const **>(component + 0x10) = Scaleform_Render_RenderQueueItem_Interface_vftable;
  Scaleform_RefCountImplCore_dtor(component);
  *reinterpret_cast<const void *const **>(data) = Scaleform_Render_Bundle_vftable;
  void *manager = Scaleform_Memory_pGlobalHeap;
  void *&resource = *reinterpret_cast<void **>(data + 0x10);
  typedef void (*Release)(void *, void *);
  reinterpret_cast<Release>((*static_cast<void ***>(manager))[12])(manager, resource);
  Scaleform_RefCountNTSImplCore_dtor(object);
}
}   // namespace ns_Scaleform_Render_ViewMatrix3DBundle_dtor

// @f4 0x1423993b0
namespace ns_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountNTSImpl_67_operator_new {
struct VTableObject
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
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070(uint64_t source, uint64_t object, uint32_t* code);
};

extern VTableObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountBaseStatImpl_Scaleform_RefCountNTSImpl_67_operator_new(uint64_t object, uint64_t source)
{
    uint32_t code = 0x43;
    Scaleform_Memory_pGlobalHeap->unknown070(source, object, &code);
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountNTSImpl_67_operator_new

// @f4 0x142399400
namespace ns_Scaleform_Ptr_Scaleform_Render_Bundle_operator_assign {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_Scaleform_Render_Bundle_operator_assign(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Bundle_operator_assign

// @f4 0x142399450
namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexMesh_operator_assign {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_ComplexMesh_operator_assign(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_ComplexMesh_operator_assign(Object* other)
{
    if (other)
        Scaleform_RefCountImpl_AddRef(other);
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexMesh_operator_assign

// @f4 0x1423994b0
namespace ns_Scaleform_Render_operator_ne {
extern "C" {
    int32_t memcmp_2(const void* param1, const void* param2, size_t param3);
}

bool Scaleform_Render_operator_ne(const void* param_rdi, const void* param_rsi, const void* param_rdx)
{
    uint32_t compare_size = 0x20;
    int32_t result = memcmp_2(param_rdi, param_rsi, compare_size);

    return (result != 0);
}
}   // namespace ns_Scaleform_Render_operator_ne

// @f4 0x1423995e0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Render_PrimitiveBundle {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_dtor_Render_PrimitiveBundle(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Render_PrimitiveBundle

// @f4 0x142399620
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Render_PrimitiveBundle_2 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_dtor_Render_PrimitiveBundle_2(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Render_PrimitiveBundle_2

// @f4 0x142399660
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Render_PrimitiveBundle_3 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_dtor_Render_PrimitiveBundle_3(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Render_PrimitiveBundle_3

// @f4 0x1423996a0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Render_PrimitiveBundle_4 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_dtor_Render_PrimitiveBundle_4(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Render_PrimitiveBundle_4

// @f4 0x1423996e0
namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_Render_PrimitiveBundle {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void* apThis);

void* Scaleform_RefCountBaseNTS_scalar_deleting_dtor_Render_PrimitiveBundle(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountNTSImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_Render_PrimitiveBundle

// @f4 0x142399720
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_Render_PrimitiveBundle {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void* apThis);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_Render_PrimitiveBundle(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountNTSImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_Render_PrimitiveBundle

// @f4 0x142399760
namespace ns_Scaleform_Render_BlendModeBundle_scalar_deleting_dtor {
struct Cls {
    void* vtable;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18[4];
};

extern "C" void Scaleform_Render_CacheablePrimitive_dtor(void* self);
extern "C" void Scaleform_RefCountNTSImplCore_dtor(void* self);
extern "C" void* Scaleform_Render_Bundle_vftable;
extern "C" void* Scaleform_Memory_pGlobalHeap;

extern "C" Cls* Scaleform_Render_BlendModeBundle_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    Scaleform_Render_CacheablePrimitive_dtor(static_cast<uint8_t*>(static_cast<void*>(self)) + 0x38);
    self->vtable = &Scaleform_Render_Bundle_vftable;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    void* iface = Scaleform_Memory_pGlobalHeap;
    void* arg = self->unk10;
    void** vt = *static_cast<void***>(iface);
    reinterpret_cast<void(*)(void*, void*)>(vt[0xc])(iface, arg);
    Scaleform_RefCountNTSImplCore_dtor(self);
    if (flags & 1) {
        void* iface2 = Scaleform_Memory_pGlobalHeap;
        void** vt2 = *static_cast<void***>(iface2);
        reinterpret_cast<void(*)(void*, void*)>(vt2[0xc])(iface2, self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_BlendModeBundle_scalar_deleting_dtor

// @f4 0x1423997c0
namespace ns_Scaleform_Render_BlendPrimitive_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_CacheablePrimitive_dtor(void* apThis);

void* Scaleform_Render_BlendPrimitive_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_CacheablePrimitive_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_BlendPrimitive_scalar_deleting_dtor

// @f4 0x142399800
namespace ns_Scaleform_Render_Bundle_scalar_deleting_dtor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t Scaleform_Render_Bundle_vftable[];
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_RefCountNTSImplCore_dtor(uint64_t);

uint64_t * Scaleform_Render_Bundle_scalar_deleting_dtor(uint64_t *argument1,uint32_t argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_Bundle_vftable);
  ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(argument1[2]));
  Scaleform_RefCountNTSImplCore_dtor((uint64_t)(argument1));
  if ((argument2 & 1) != 0) {
    ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace ns_Scaleform_Render_Bundle_scalar_deleting_dtor

// @f4 0x142399860
namespace ns_Scaleform_Render_ComplexPrimitiveBundle_scalar_deleting_dtor {
extern const unsigned char Scaleform_Render_RenderQueueItem_Interface_vftable[]; // RenderQueueItem::Interface vftable
extern const unsigned char Scaleform_Render_Bundle_vftable[]; // Bundle vftable
extern const unsigned char Scaleform_Render_ComplexPrimitiveBundle_vftable[]; // ComplexPrimitiveBundle vftable (Bundle base)
extern const unsigned char Scaleform_Render_ComplexPrimitiveBundle_vftable_2[]; // ComplexPrimitiveBundle vftable (Interface base)
extern unsigned __int64 Scaleform_Memory_pGlobalHeap;      // Scaleform::Memory::pGlobalHeap

void Scaleform_RefCountNTSImplCore_dtor(void* self);      // Scaleform::RefCountNTSImplCore::~RefCountNTSImplCore  // src: PDB 1.10.155
void Scaleform_ArrayDataBase_dtor_Render_PrimitiveBundle(void* instances); // Scaleform::ArrayDataBase<InstanceEntry>::~ArrayDataBase  // src: PDB 1.10.155

struct GlobalHeap
{
    void* vtable;
};

struct Instances
{
    void* data;
};

namespace Scaleform { namespace Render {

struct ComplexPrimitiveBundle
{
    void* volatile vftable;          // 0x00
    unsigned char pad08[8];          // 0x08
    void* volatile entriesData;      // 0x10
    unsigned char pad18[0x20];       // 0x18
    void* volatile interfaceVftable; // 0x38
    Instances instances;             // 0x40

    ComplexPrimitiveBundle* Scaleform_Render_ComplexPrimitiveBundle_scalar_deleting_dtor(int flags);
};

// Scaleform::Render::ComplexPrimitiveBundle::`scalar deleting destructor'  // src: PC_PDB_2019 0x142399860
ComplexPrimitiveBundle* ComplexPrimitiveBundle::Scaleform_Render_ComplexPrimitiveBundle_scalar_deleting_dtor(int flags)
{
    vftable = (void*)Scaleform_Render_ComplexPrimitiveBundle_vftable;
    interfaceVftable = (void*)Scaleform_Render_ComplexPrimitiveBundle_vftable_2;
    Scaleform_ArrayDataBase_dtor_Render_PrimitiveBundle(&instances);
    interfaceVftable = (void*)Scaleform_Render_RenderQueueItem_Interface_vftable;
    vftable = (void*)Scaleform_Render_Bundle_vftable;
    GlobalHeap* heap = (GlobalHeap*)Scaleform_Memory_pGlobalHeap;
    ((void (**)(void*, void*))heap->vtable)[0x0c](heap, entriesData);
    Scaleform_RefCountNTSImplCore_dtor(this);
    if ((flags & 1) != 0)
    {
        GlobalHeap* ownerHeap = (GlobalHeap*)Scaleform_Memory_pGlobalHeap;
        ((void (**)(void*, void*))ownerHeap->vtable)[0x0c](ownerHeap, this);
    }
    return this;
}

}}
}   // namespace ns_Scaleform_Render_ComplexPrimitiveBundle_scalar_deleting_dtor

// @f4 0x1423998e0
namespace ns_Scaleform_Render_DrawableBundle_scalar_deleting_dtor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t Scaleform_Render_Bundle_vftable[];
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_RefCountNTSImplCore_dtor(uint64_t);

uint64_t * Scaleform_Render_DrawableBundle_scalar_deleting_dtor(uint64_t *argument1,uint32_t argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_Bundle_vftable);
  ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(argument1[2]));
  Scaleform_RefCountNTSImplCore_dtor((uint64_t)(argument1));
  if ((argument2 & 1) != 0) {
    ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace ns_Scaleform_Render_DrawableBundle_scalar_deleting_dtor

// @f4 0x1423999c0
namespace ns_Scaleform_Render_FilterPrimitive_scalar_deleting_dtor {
class MemoryHeap
{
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
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct RefCountedResource
{
    void Scaleform_RefCountImpl_Release();
};

struct ResourceOwner
{
    const void* const* vtable;
    uint64_t unk08;
    const void* const* interfaceVtable;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    RefCountedResource* resource;

    void Scaleform_Render_CacheablePrimitive_dtor();
    ResourceOwner* Scaleform_Render_FilterPrimitive_scalar_deleting_dtor(uint32_t flags);
};

ResourceOwner* ResourceOwner::Scaleform_Render_FilterPrimitive_scalar_deleting_dtor(uint32_t flags)
{
    if (resource)
        resource->Scaleform_RefCountImpl_Release();
    Scaleform_Render_CacheablePrimitive_dtor();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace ns_Scaleform_Render_FilterPrimitive_scalar_deleting_dtor

// @f4 0x142399a10
namespace ns_Scaleform_Render_ComplexPrimitiveBundle_InstanceEntry_scalar_deleting_dtor {
uint64_t operator_delete_void(uint64_t);
uint64_t Scaleform_Render_MatrixPoolImpl_DataHeader_Release(uint64_t);
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

extern unsigned char Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle[];

uint64_t Scaleform_Render_ComplexPrimitiveBundle_InstanceEntry_scalar_deleting_dtor(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value131 == 0)) {
        Scaleform_RefCountImpl_Release(value131);
    }
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value291 == reinterpret_cast<uintptr_t>(Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle))) {
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value291);
        Scaleform_Render_MatrixPoolImpl_DataHeader_Release(value441);
    }
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        operator_delete_void(arg1);
    }
    return arg1;
}
}   // namespace ns_Scaleform_Render_ComplexPrimitiveBundle_InstanceEntry_scalar_deleting_dtor

// @f4 0x142399a60
namespace ns_Scaleform_Render_MaskBundle_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x20];
    void* m38; // +0x38
    uint8_t pad40[0x8];
    void* m48; // +0x48
    void* m50; // +0x50
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object3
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
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_RenderQueueItem_Interface_vftable[];
extern unsigned char Scaleform_Render_Bundle_vftable[];
void Scaleform_RefCountImplCore_dtor(Object2*);
void Scaleform_RefCountNTSImplCore_dtor(void*);
void Scaleform_ArrayDataBase_dtor_Render_Primitive_4(void*);

void* Scaleform_Render_MaskBundle_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    Object2* __restrict sub = (Object2*)((uint8_t*)apArg1 + 0x38);
    Scaleform_ArrayDataBase_dtor_Render_Primitive_4((uint8_t*)apArg1 + 0x50);
    apArg1->m48 = Scaleform_Render_RenderQueueItem_Interface_vftable;
    Scaleform_RefCountImplCore_dtor(sub);
    apArg1->m0 = Scaleform_Render_Bundle_vftable;
    Scaleform_Memory_pGlobalHeap->vf12((&apArg1->m10)[0]);
    Scaleform_RefCountNTSImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_MaskBundle_scalar_deleting_dtor

// @f4 0x142399ae0
namespace ns_Scaleform_Render_MaskPrimitive_scalar_deleting_dtor {
struct Object;
class Type;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	char* p10;
	Member18_Object k18;
};

class Type
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern char Scaleform_Render_RenderQueueItem_Interface_vftable[];
extern Type* Scaleform_Memory_pGlobalHeap;
void Scaleform_ArrayDataBase_dtor_Render_Primitive_4(void*);
void Scaleform_RefCountImplCore_dtor(Object*);

Object* Scaleform_Render_MaskPrimitive_scalar_deleting_dtor(Object* apThis, unsigned int auiArg1)
{
	Scaleform_ArrayDataBase_dtor_Render_Primitive_4(&apThis->k18);
	apThis->p10 = Scaleform_Render_RenderQueueItem_Interface_vftable;
	Scaleform_RefCountImplCore_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace ns_Scaleform_Render_MaskPrimitive_scalar_deleting_dtor

// @f4 0x142399b30
namespace ns_Scaleform_Render_PrimitiveBundle_scalar_deleting_dtor {
// Scaleform::Render::PrimitiveBundle::`scalar deleting destructor'  // src: PDB 1.10.155

extern const unsigned char Scaleform_Render_Bundle_vftable[]; // Bundle vftable  // src: PDB 1.10.155
extern unsigned __int64 Scaleform_Memory_pGlobalHeap;      // Scaleform::Memory::pGlobalHeap  // src: PDB 1.10.155

void Scaleform_Render_Primitive_dtor(void* prim);  // Scaleform::Render::Primitive::~Primitive  // src: PDB 1.10.155
void Scaleform_RefCountNTSImplCore_dtor(void* self);  // Scaleform::RefCountNTSImplCore::~RefCountNTSImplCore  // src: PDB 1.10.155

struct GlobalHeap
{
    void* vtable;
};

struct Primitive
{
    void* vftable; // 0x00
};

struct PrimitiveBundle
{
    void* volatile vftable;      // 0x00
    unsigned char pad08[8];      // 0x08
    void* volatile entriesData;  // 0x10
    unsigned char pad18[0x30];   // 0x18
    Primitive prim;              // 0x48

    PrimitiveBundle* Scaleform_Render_PrimitiveBundle_scalar_deleting_dtor(int flags);
};

PrimitiveBundle* PrimitiveBundle::Scaleform_Render_PrimitiveBundle_scalar_deleting_dtor(int flags)
{
    Scaleform_Render_Primitive_dtor(&prim);
    vftable = (void*)Scaleform_Render_Bundle_vftable;
    GlobalHeap* heap = (GlobalHeap*)Scaleform_Memory_pGlobalHeap;
    ((void (**)(void*, void*))heap->vtable)[0x0c](heap, entriesData);
    Scaleform_RefCountNTSImplCore_dtor(this);
    if ((flags & 1) != 0)
    {
        GlobalHeap* ownerHeap = (GlobalHeap*)Scaleform_Memory_pGlobalHeap;
        ((void (**)(void*, void*))ownerHeap->vtable)[0x0c](ownerHeap, this);
    }
    return this;
}
}   // namespace ns_Scaleform_Render_PrimitiveBundle_scalar_deleting_dtor

// @f4 0x142399b90
namespace ns_Scaleform_Render_ProjectionMatrix3DBundle_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x28];
    unsigned char m40; // +0x40
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object3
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
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_RenderQueueItem_Interface_vftable[];
extern unsigned char Scaleform_Render_ProjectionMatrix3DPrimitive_vftable[];
extern unsigned char Scaleform_Render_Bundle_vftable[];
void Scaleform_RefCountImplCore_dtor(Object2*, int);
void Scaleform_RefCountNTSImplCore_dtor(void*);

void* Scaleform_Render_ProjectionMatrix3DBundle_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    Object2* sub = (Object2*)&apArg1->m40;
    sub->m0 = Scaleform_Render_ProjectionMatrix3DPrimitive_vftable;
    sub->m10 = Scaleform_Render_RenderQueueItem_Interface_vftable;
    Scaleform_RefCountImplCore_dtor(sub, apArg2);
    apArg1->m0 = Scaleform_Render_Bundle_vftable;
    Scaleform_Memory_pGlobalHeap->vf12((&apArg1->m10)[0]);
    Scaleform_RefCountNTSImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ProjectionMatrix3DBundle_scalar_deleting_dtor

// @f4 0x142399c10
namespace ns_Scaleform_Render_ProjectionMatrix3DPrimitive_scalar_deleting_dtor {
// Dispatch tables installed by this function on the two levels of the object.
extern "C" void* Scaleform_Render_ProjectionMatrix3DPrimitive_vftable[];
extern "C" void* Scaleform_Render_RenderQueueItem_Interface_vftable[];

// The Scaleform ref-count base constructor: installs its own vtable in the object.
void Scaleform_RefCountImplCore_dtor(void* object);

// Interface called on the global service when the caller asks for registration.
struct ServiceVtable {
    char unk00[0x60];
    void (*registerObject)(void* service, void* object);
};

struct Service {
    ServiceVtable* vtable;
};

extern "C" Service* Scaleform_Memory_pGlobalHeap;

// Object rebuilt in place: its own vtable, its nested table and, optionally,
// registration with the global service.
struct Object {
    void* vtable;
    uint64_t unk08;
    void* innerVtable;
};

Object* Scaleform_Render_ProjectionMatrix3DPrimitive_scalar_deleting_dtor(Object* self, uint32_t flags)
{
    self->vtable = Scaleform_Render_ProjectionMatrix3DPrimitive_vftable;
    self->innerVtable = Scaleform_Render_RenderQueueItem_Interface_vftable;
    Scaleform_RefCountImplCore_dtor(self);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->vtable->registerObject(Scaleform_Memory_pGlobalHeap, self);
    return self;
}
}   // namespace ns_Scaleform_Render_ProjectionMatrix3DPrimitive_scalar_deleting_dtor

// @f4 0x142399c60
namespace ns_Scaleform_Render_SKI_MaskEnd_RQII_EndMask_scalar_deleting_dtor {
extern void* Scaleform_Render_RenderQueueItem_Interface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_SKI_MaskEnd_RQII_EndMask_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_RenderQueueItem_Interface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_SKI_MaskEnd_RQII_EndMask_scalar_deleting_dtor

// @f4 0x142399c90
namespace ns_Scaleform_Render_SKI_BlendMode_scalar_deleting_dtor {
extern void* Scaleform_Render_SortKeyInterface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_SKI_BlendMode_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_SortKeyInterface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_SKI_BlendMode_scalar_deleting_dtor

// @f4 0x142399cc0
namespace ns_Scaleform_Render_SKI_ComplexPrimitive_scalar_deleting_dtor {
extern void* Scaleform_Render_SortKeyInterface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_SKI_ComplexPrimitive_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_SortKeyInterface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_SKI_ComplexPrimitive_scalar_deleting_dtor

// @f4 0x142399cf0
namespace ns_Scaleform_Render_SKI_Filter_scalar_deleting_dtor {
extern void* Scaleform_Render_SortKeyInterface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_SKI_Filter_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_SortKeyInterface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_SKI_Filter_scalar_deleting_dtor

// @f4 0x142399d20
namespace ns_Scaleform_Render_SKI_MaskEnd_scalar_deleting_dtor {
extern void* Scaleform_Render_SortKeyInterface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_SKI_MaskEnd_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_SortKeyInterface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_SKI_MaskEnd_scalar_deleting_dtor

// @f4 0x142399d50
namespace ns_Scaleform_Render_SKI_MaskStart_scalar_deleting_dtor {
extern void* Scaleform_Render_SortKeyInterface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_SKI_MaskStart_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_SortKeyInterface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_SKI_MaskStart_scalar_deleting_dtor

// @f4 0x142399d80
namespace ns_Scaleform_Render_SKI_Primitive_scalar_deleting_dtor {
extern void* Scaleform_Render_SortKeyInterface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_SKI_Primitive_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_SortKeyInterface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_SKI_Primitive_scalar_deleting_dtor

// @f4 0x142399db0
namespace ns_Scaleform_Render_SKI_ProjectionMatrix3D_scalar_deleting_dtor {
extern void* Scaleform_Render_SortKeyInterface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_SKI_ProjectionMatrix3D_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_SortKeyInterface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_SKI_ProjectionMatrix3D_scalar_deleting_dtor

// @f4 0x142399de0
namespace ns_Scaleform_Render_SKI_UserData_scalar_deleting_dtor {
extern void* Scaleform_Render_SortKeyInterface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_SKI_UserData_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_SortKeyInterface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_SKI_UserData_scalar_deleting_dtor

// @f4 0x142399e10
namespace ns_Scaleform_Render_SKI_ViewMatrix3D_scalar_deleting_dtor {
extern void* Scaleform_Render_SortKeyInterface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_SKI_ViewMatrix3D_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_SortKeyInterface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_SKI_ViewMatrix3D_scalar_deleting_dtor

// @f4 0x142399e40
namespace ns_Scaleform_Render_SortKeyInterface_scalar_deleting_dtor {
extern void* Scaleform_Render_SortKeyInterface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_SortKeyInterface_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_SortKeyInterface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_SortKeyInterface_scalar_deleting_dtor

// @f4 0x142399e70
namespace ns_Scaleform_Render_SortKeyInterface_RefCountImpl_scalar_deleting_dtor {
extern void* Scaleform_Render_SortKeyInterface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_SortKeyInterface_RefCountImpl_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_SortKeyInterface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_SortKeyInterface_RefCountImpl_scalar_deleting_dtor

// @f4 0x142399ea0
namespace ns_Scaleform_Render_UserDataBundle_scalar_deleting_dtor {
typedef void (*DeallocateFn)(void* allocator, void* block);

extern "C" {
void Scaleform_Render_UserDataBundle_dtor(void* self, uint32_t flags);
extern void* Scaleform_Memory_pGlobalHeap;
}

// src: modding community (the engine's global allocator exposes its free routine
// through vtable slot 12, the same slot used by the array allocator's Deallocate path).
void* Scaleform_Render_UserDataBundle_scalar_deleting_dtor(void* self, uint32_t flags)
{
    Scaleform_Render_UserDataBundle_dtor(self, flags);
    if (flags & 1u) {
        ((DeallocateFn*)*(void**)Scaleform_Memory_pGlobalHeap)[12](Scaleform_Memory_pGlobalHeap, self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_UserDataBundle_scalar_deleting_dtor

// @f4 0x142399ee0
namespace ns_Scaleform_Render_UserDataPrimitive_scalar_deleting_dtor {
struct Object;
class Type;

struct Object
{
	char* p0;
	char pad08[0x8];
	char* p10;
	unsigned __int64 u18;
};

class Type
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern char Scaleform_Render_UserDataPrimitive_vftable[];
extern char Scaleform_Render_UserDataPrimitive_vftable_2[];
extern char Scaleform_Render_RenderQueueItem_Interface_vftable[];
extern Type* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_RefCountImplCore_dtor(Object*);

Object* Scaleform_Render_UserDataPrimitive_scalar_deleting_dtor(Object* apThis, unsigned int auiArg1)
{
	apThis->p0 = Scaleform_Render_UserDataPrimitive_vftable;
	apThis->p10 = Scaleform_Render_UserDataPrimitive_vftable_2;
	unsigned __int64 v0 = apThis->u18;
	if (v0)
	{
	Scaleform_RefCountImpl_Release(v0);
	}
	apThis->p10 = Scaleform_Render_RenderQueueItem_Interface_vftable;
	Scaleform_RefCountImplCore_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace ns_Scaleform_Render_UserDataPrimitive_scalar_deleting_dtor

// @f4 0x142399f50
namespace ns_Scaleform_Render_ViewMatrix3DBundle_scalar_deleting_dtor {
namespace Scaleform
{
    class MemoryHeap
    {
    public:
        virtual void V00();
        virtual void V01();
        virtual void V02();
        virtual void V03();
        virtual void V04();
        virtual void V05();
        virtual void V06();
        virtual void V07();
        virtual void V08();
        virtual void V09();
        virtual void V10();
        virtual void V11();
        virtual void Free(void* apMemory);
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern const void* Scaleform_Render_ViewMatrix3DPrimitive_vftable[];
extern const void* Scaleform_Render_RenderQueueItem_Interface_vftable[];
extern const void* Scaleform_Render_Bundle_vftable[];

// RefCountImplCore and RefCountNTSImplCore destructors.
void Scaleform_RefCountImplCore_dtor(void* apObject);
void Scaleform_RefCountNTSImplCore_dtor(void* apObject);

struct ViewMatrix3DPrimitive
{
    const void* const* vtable;
    int32_t iRefCount;
    const void* const* vtable10;
    void* unk18;
    void* unk20;
    void* unk28;
    void Destroy()
    {
        vtable = Scaleform_Render_ViewMatrix3DPrimitive_vftable;
        vtable10 = Scaleform_Render_RenderQueueItem_Interface_vftable;
        Scaleform_RefCountImplCore_dtor(this);
    }
};

struct EntryArray
{
    void* pData;
    uint64_t uiSize;
    uint64_t uiPolicy;

};

struct ViewMatrix3DBundle
{
    void* Scaleform_Render_ViewMatrix3DBundle_scalar_deleting_dtor(uint32_t auiFlags);

    const void* const* vtable;
    int32_t iRefCount;
    void* pEntries;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    ViewMatrix3DPrimitive Prim;
};

// Scalar deleting destructor: destroys the primitive, then the bundle, and frees the object when asked.
void* ViewMatrix3DBundle::Scaleform_Render_ViewMatrix3DBundle_scalar_deleting_dtor(uint32_t auiFlags)
{
    Prim.Destroy();
    const void* const** pSlot = &vtable;
    *pSlot = Scaleform_Render_Bundle_vftable;
    Scaleform_Memory_pGlobalHeap->Free(pEntries);
    Scaleform_RefCountNTSImplCore_dtor(this);
    if (auiFlags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace ns_Scaleform_Render_ViewMatrix3DBundle_scalar_deleting_dtor

// @f4 0x142399fd0
namespace ns_Scaleform_Render_ViewMatrix3DPrimitive_scalar_deleting_dtor {
struct Object;
class Type;

struct Object
{
	char* p0;
	char pad08[0x8];
	char* p10;
};

class Type
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern char Scaleform_Render_ViewMatrix3DPrimitive_vftable[];
extern char Scaleform_Render_RenderQueueItem_Interface_vftable[];
extern Type* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor();

Object* Scaleform_Render_ViewMatrix3DPrimitive_scalar_deleting_dtor(Object* apThis, unsigned int auiArg1)
{
	apThis->p0 = Scaleform_Render_ViewMatrix3DPrimitive_vftable;
	apThis->p10 = Scaleform_Render_RenderQueueItem_Interface_vftable;
	Scaleform_RefCountImplCore_dtor();
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace ns_Scaleform_Render_ViewMatrix3DPrimitive_scalar_deleting_dtor

// @f4 0x14239a020
namespace ns_Scaleform_Render_SKI_UserData_AcceptMatch {
struct Scaleform_Render_SKI_UserData_AcceptMatch_Item
{
    uint8_t unk00[0x1c];
    bool    active; // 0x1c
    uint8_t unk1d[3];
    uint8_t flags;  // 0x20
};

// Reasoned: whether two items are the same and not an active flagged one.
struct Scaleform_Render_SKI_UserData_AcceptMatch_Object
{
    bool Scaleform_Render_SKI_UserData_AcceptMatch(const Scaleform_Render_SKI_UserData_AcceptMatch_Item* a, const Scaleform_Render_SKI_UserData_AcceptMatch_Item* b) const;
};

bool Scaleform_Render_SKI_UserData_AcceptMatch_Object::Scaleform_Render_SKI_UserData_AcceptMatch(const Scaleform_Render_SKI_UserData_AcceptMatch_Item* a, const Scaleform_Render_SKI_UserData_AcceptMatch_Item* b) const
{
    if (a != b)
        return false;
    if (!a)
        return true;
    return !((a->flags & 4) && a->active);
}
}   // namespace ns_Scaleform_Render_SKI_UserData_AcceptMatch

// @f4 0x14239a050
namespace ns_Scaleform_Render_SKI_ComplexPrimitive_AddRef {
class Scaleform_Render_SKI_ComplexPrimitive_AddRef_Object
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
};

// Reasoned: calls virtual 0x8 on the object, if any (the owner is not used).
struct Scaleform_Render_SKI_ComplexPrimitive_AddRef_Owner
{
    void Scaleform_Render_SKI_ComplexPrimitive_AddRef(Scaleform_Render_SKI_ComplexPrimitive_AddRef_Object* object);
};

void Scaleform_Render_SKI_ComplexPrimitive_AddRef_Owner::Scaleform_Render_SKI_ComplexPrimitive_AddRef(Scaleform_Render_SKI_ComplexPrimitive_AddRef_Object* object)
{
    if (object)
        object->Unk01();
}
}   // namespace ns_Scaleform_Render_SKI_ComplexPrimitive_AddRef

// @f4 0x14239a070
namespace ns_Scaleform_Render_SortKeyInterface_AddRef {
// Does nothing (an empty override or callback).
void Scaleform_Render_SortKeyInterface_AddRef()
{
}
}   // namespace ns_Scaleform_Render_SortKeyInterface_AddRef

// @f4 0x14239a080
namespace ns_Scaleform_Render_SortKeyInterface_RefCountImpl_AddRef {
void Scaleform_RefCountImpl_AddRef(void*);

void Scaleform_Render_SortKeyInterface_RefCountImpl_AddRef(void*, void* object)
{
    if (object != 0) {
        Scaleform_RefCountImpl_AddRef(object);
    }
}
}   // namespace ns_Scaleform_Render_SortKeyInterface_RefCountImpl_AddRef

// @f4 0x14239a260
namespace ns_Scaleform_ConstructorMov_Construct_void_Scaleform_Render_ComplexPrimitiveBundle_InstanceEntry {
struct StringData
{
    void* storage;
    uint32_t referenceCount;
};

struct StringHandle
{
    StringData* data;
};

struct Resource;

extern StringHandle Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;
void Scaleform_RefCountImpl_AddRef(Resource* resource) throw();

struct StringReference
{
    StringHandle* handle;

    StringReference(const StringReference& source) throw() : handle(source.handle)
    {
        if (handle != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
            ++handle->data->referenceCount;
    }
};

struct ResourceReference
{
    Resource* resource;

    ResourceReference(const ResourceReference& source) throw()
    {
        if (source.resource)
            Scaleform_RefCountImpl_AddRef(source.resource);
        resource = source.resource;
    }
};

struct ResourceBinding
{
    StringReference name;
    ResourceReference resource;
};

void Scaleform_ConstructorMov_Construct_void_Scaleform_Render_ComplexPrimitiveBundle_InstanceEntry(ResourceBinding* destination, const ResourceBinding& source)
{
    new (destination) ResourceBinding(source);
}
}   // namespace ns_Scaleform_ConstructorMov_Construct_void_Scaleform_Render_ComplexPrimitiveBundle_InstanceEntry

// @f4 0x14239a300
namespace ns_Scaleform_ConstructorMov_Destruct_Scaleform_Render_ComplexPrimitiveBundle_InstanceEntry {
uint64_t Scaleform_Render_MatrixPoolImpl_DataHeader_Release(uint64_t);
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

extern unsigned char Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle[];

uint64_t Scaleform_ConstructorMov_Destruct_Scaleform_Render_ComplexPrimitiveBundle_InstanceEntry(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
        if (value2 == reinterpret_cast<uintptr_t>(Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)) {
            return reinterpret_cast<uintptr_t>(Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle);
        }
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
        return Scaleform_Render_MatrixPoolImpl_DataHeader_Release(value3);
    }
    Scaleform_RefCountImpl_Release(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value3 == reinterpret_cast<uintptr_t>(Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)) {
        return reinterpret_cast<uintptr_t>(Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle);
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
    return Scaleform_Render_MatrixPoolImpl_DataHeader_Release(value4);
}
}   // namespace ns_Scaleform_ConstructorMov_Destruct_Scaleform_Render_ComplexPrimitiveBundle_InstanceEntry

// @f4 0x14239a350
namespace ns_Scaleform_ConstructorMov_DestructArray_Render_PrimitiveBundle {
// An array of 16-byte entries destroyed from the last to the first: each entry releases its object at +8 (when
// set) and then its shared data block at +0 unless it is the global empty block.
struct SharedData
{
	void* m_payload;
};

void Scaleform_RefCountImpl_Release(void* a_object);
void Scaleform_Render_MatrixPoolImpl_DataHeader_Release(void* a_payload);

extern SharedData Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

struct Entry
{
	SharedData* m_data;
	void* m_object;

	~Entry()
	{
		if (m_object)
			Scaleform_RefCountImpl_Release(m_object);
		if (m_data != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
			Scaleform_Render_MatrixPoolImpl_DataHeader_Release(m_data->m_payload);
	}
};

void Scaleform_ConstructorMov_DestructArray_Render_PrimitiveBundle(Entry* a_entries, unsigned long long a_count)
{
	a_entries += a_count - 1;
	for (unsigned long long i = 0; i < a_count; ++i, --a_entries)
		a_entries->~Entry();
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_Render_PrimitiveBundle

// @f4 0x14239a3c0
namespace ns_Scaleform_Render_BlendModeBundle_Draw {
struct Context
{
    void* object;
    void* extra;
};

class Visitor
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void Visit(Context* context);     // slot 33 (+0x108)
};

struct Part { uint8_t bytes[0x10]; };

class Object
{
public:
    void Scaleform_Render_BlendModeBundle_Draw(Visitor* visitor);

    uint8_t pad00[0x38];
    Part part38;          // 0x38
    Part part48;          // 0x48
};

void Object::Scaleform_Render_BlendModeBundle_Draw(Visitor* visitor)
{
    Context context;
    Part* p = &part38;
    if (p)
        p = &part48;
    context.object = p;
    context.extra = 0;
    visitor->Visit(&context);
}
}   // namespace ns_Scaleform_Render_BlendModeBundle_Draw

// @f4 0x14239a400
namespace ns_Scaleform_Render_ComplexPrimitiveBundle_Draw {
// Scaleform::Render::ComplexPrimitiveBundle::Draw - queues each visible instance
// with the render HAL, skipping consecutive entries that share a mesh.  // src: PDB 1.10.155

struct ScaleformMesh;

struct MeshPtr {
    ScaleformMesh* pObject;
};

struct InstanceEntry {
    void* reserved;
    MeshPtr mesh;
};

struct InstanceArray {
    InstanceEntry* data;
    uint64_t size;
};

struct QueueItem {
    void* interfacePtr;
    uint64_t index;
};

struct HALVTable {
    char reserved[0x108];
    void (*draw)(void* hal, const QueueItem* item);
};

struct HAL {
    HALVTable* vtbl;
};

struct ComplexPrimitiveBundle {
    char reserved[0x38];
    void* interfacePtr;
    InstanceArray instances;
};

void Scaleform_Render_ComplexPrimitiveBundle_Draw(ComplexPrimitiveBundle* bundle, HAL* hal)
{
    uint64_t size = bundle->instances.size;
    uint64_t index = 0;
    if (size != 0)
    {
        void* iface = &bundle->interfacePtr;

        do
        {
            QueueItem item;
            item.interfacePtr = iface;
            item.index = index;
            hal->vtbl->draw(hal, &item);

            ScaleformMesh* pObject = bundle->instances.data[index].mesh.pObject;
            uint64_t count = bundle->instances.size - 1;
            if (index < count)
            {
                MeshPtr* mesh = &bundle->instances.data[index + 1].mesh;
                do
                {
                    if (mesh->pObject != pObject)
                        break;
                    ++index;
                    mesh += 2;
                } while (index < count);
            }
            ++index;
        } while (index < size);
    }
}
}   // namespace ns_Scaleform_Render_ComplexPrimitiveBundle_Draw

// @f4 0x14239a4b0
namespace ns_Scaleform_Render_FilterBundle_Draw {
// The member's two bases; the second sits at 0x10.
struct BaseA
{
    void* unk00;
    void* unk08;
};

struct BaseB
{
    void* unk00;
};

struct Member : BaseA, BaseB
{
};

// What the visitor is handed: the second base and a null.
struct Arguments
{
    Arguments(BaseB* b) : base(b), unk08(NULL) {}

    BaseB* base;
    void*            unk08;
};

struct Visitor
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
    virtual void unk0C();
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1A();
    virtual void unk1B();
    virtual void unk1C();
    virtual void unk1D();
    virtual void unk1E();
    virtual void unk1F();
    virtual void unk20();
    virtual void Visit(Arguments* arguments); // slot 33
};

struct Object
{
    void Scaleform_Render_FilterBundle_Draw(Visitor* visitor);

    uint8_t          unk00[0x38];
    Member member; // 0x38
};

void Object::Scaleform_Render_FilterBundle_Draw(Visitor* visitor)
{
    Arguments arguments(&member);
    visitor->Visit(&arguments);
}
}   // namespace ns_Scaleform_Render_FilterBundle_Draw

// @f4 0x14239a4f0
namespace ns_Scaleform_Render_MaskBundle_Draw {
// The member's two bases; the second sits at 0x10.
struct BaseA
{
    void* unk00;
    void* unk08;
};

struct BaseB
{
    void* unk00;
};

struct Member : BaseA, BaseB
{
};

// What the visitor is handed: the second base and a null.
struct Arguments
{
    Arguments(BaseB* b) : base(b), unk08(NULL) {}

    BaseB* base;
    void*            unk08;
};

struct Visitor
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
    virtual void unk0C();
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1A();
    virtual void unk1B();
    virtual void unk1C();
    virtual void unk1D();
    virtual void unk1E();
    virtual void unk1F();
    virtual void unk20();
    virtual void Visit(Arguments* arguments); // slot 33
};

struct Object
{
    void Scaleform_Render_MaskBundle_Draw(Visitor* visitor);

    uint8_t          unk00[0x38];
    Member member; // 0x38
};

void Object::Scaleform_Render_MaskBundle_Draw(Visitor* visitor)
{
    Arguments arguments(&member);
    visitor->Visit(&arguments);
}
}   // namespace ns_Scaleform_Render_MaskBundle_Draw

// @f4 0x14239a530
namespace ns_Scaleform_Render_PrimitiveBundle_Draw {
namespace Scaleform {
namespace Render {

struct RQCacheInterface {
    uint64_t cacheData;
};

struct PrimitiveBase {
    uint64_t vtableOrRef0;
    uint64_t ref1;
};

struct Primitive : public PrimitiveBase, public RQCacheInterface {
};

struct DrawableBundleArg {
    RQCacheInterface* item;
    uint64_t next;

    DrawableBundleArg(RQCacheInterface* pItem, void* pData = 0)
        : item(pItem)
        , next(reinterpret_cast<uint64_t>(pData))
    {
    }
};

struct HAL {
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
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void Draw(const DrawableBundleArg& arg);
    void Draw(RQCacheInterface* pItem)
    {
        DrawableBundleArg arg(pItem);
        Draw(arg);
    }
};

struct TreeCacheRoot {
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
    HAL* pHAL;
};

class DrawableBundle {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    TreeCacheRoot* pRoot;
};

class PrimitiveBundle : public DrawableBundle {
public:
    Primitive Prim;

    void Draw();
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x14239a530
void Scaleform::Render::PrimitiveBundle::Draw()
{
    pRoot->pHAL->Draw(&Prim);
}
}   // namespace ns_Scaleform_Render_PrimitiveBundle_Draw

// @f4 0x14239a570
namespace ns_Scaleform_Render_ProjectionMatrix3DBundle_Draw {
struct Part {
    char data[0x10];
};

struct Pair {
    Pair(Part* p) : first(p), second(0) {}
    Part* first;
    void* second;
};

struct Target {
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
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void Visit(Pair* pair);
};

struct Owner {
    char pad00[0x40];
    Part part40;      // 0x40
    Part part50;      // 0x50

    void Scaleform_Render_ProjectionMatrix3DBundle_Draw(Target* target);
};

void Owner::Scaleform_Render_ProjectionMatrix3DBundle_Draw(Target* target)
{
    Part* p = &part40;
    if (p)
        p = &part50;
    Pair pair(p);
    target->Visit(&pair);
}
}   // namespace ns_Scaleform_Render_ProjectionMatrix3DBundle_Draw

// @f4 0x14239a5b0
namespace ns_Scaleform_Render_UserDataBundle_Draw {
struct Part { char pad[16]; };
struct Pair { void* a; void* b; };
struct Target {     virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void Visit(Pair* p); };
struct Owner { char pad[0x38]; Part part38; Part part48; };

void Scaleform_Render_UserDataBundle_Draw(Owner* self, Target* t)
{
    Part* p = &self->part38;
    if (p) p = &self->part48;
    Pair pr;
    pr.a = p;
    pr.b = 0;
    t->Visit(&pr);
}
}   // namespace ns_Scaleform_Render_UserDataBundle_Draw

// @f4 0x14239a5f0
namespace ns_Scaleform_Render_ViewMatrix3DBundle_Draw {
// The member's two bases; the second sits at 0x10.
struct BaseA
{
    void* unk00;
    void* unk08;
};

struct BaseB
{
    void* unk00;
};

struct Member : BaseA, BaseB
{
};

// What the visitor is handed: the second base and a null.
struct Arguments
{
    Arguments(BaseB* b) : base(b), unk08(NULL) {}

    BaseB* base;
    void*            unk08;
};

struct Visitor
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
    virtual void unk0C();
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1A();
    virtual void unk1B();
    virtual void unk1C();
    virtual void unk1D();
    virtual void unk1E();
    virtual void unk1F();
    virtual void unk20();
    virtual void Visit(Arguments* arguments); // slot 33
};

struct Object
{
    void Scaleform_Render_ViewMatrix3DBundle_Draw(Visitor* visitor);

    uint8_t          unk00[0x40];
    Member member; // 0x40
};

void Object::Scaleform_Render_ViewMatrix3DBundle_Draw(Visitor* visitor)
{
    Arguments arguments(&member);
    visitor->Visit(&arguments);
}
}   // namespace ns_Scaleform_Render_ViewMatrix3DBundle_Draw

// @f4 0x14239a630
namespace ns_Scaleform_Render_SKI_BlendMode_DrawBundleEntry {
// The first base of the member; 0x10 bytes.  src: reasoned name
struct MemberHead {
    char unknown000[0x10];
};

// The interface the receiver is handed.  src: reasoned name
struct MemberView {
    char unknown000[1];
};

// A member that is both a head and a view (the view at +0x10).  src: reasoned name
struct Member : MemberHead, MemberView {
};

// src: reasoned name
struct Owner {
    char unknown000[0x38];
    Member member;
};

// src: reasoned name
struct OwnerHolder {
    char unknown000[0x28];
    Owner* owner;
};

// The argument block: the view and a null second word.  src: reasoned name
struct ViewArg {
    ViewArg(MemberView* view) : view(view), extra(0) {}
    MemberView* view;
    void* extra;
};

// Receives views through its vtable slot at +0x108.  src: reasoned name
class Receiver {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0a();
    virtual void Unknown0b();
    virtual void Unknown0c();
    virtual void Unknown0d();
    virtual void Unknown0e();
    virtual void Unknown0f();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown1a();
    virtual void Unknown1b();
    virtual void Unknown1c();
    virtual void Unknown1d();
    virtual void Unknown1e();
    virtual void Unknown1f();
    virtual void Unknown20();
    virtual void Receive(const ViewArg& arg);  // vtable +0x108
};

// src: reasoned name
struct Context {
    char unknown000[0x50];
    Receiver* receiver;
};

// Hands the owner's member view to the context's receiver.
void Scaleform_Render_SKI_BlendMode_DrawBundleEntry(void* unused1, void* unused2, OwnerHolder* holder, Context* context)
{
    Owner* owner = holder->owner;
    if (owner) {
        Receiver* receiver = context->receiver;
        receiver->Receive(ViewArg(&owner->member));
    }
}
}   // namespace ns_Scaleform_Render_SKI_BlendMode_DrawBundleEntry

// @f4 0x14239a680
namespace ns_Scaleform_Render_SKI_ComplexPrimitive_DrawBundleEntry {
void Scaleform_Render_ComplexPrimitiveBundle_Draw(void* target, void* value);

struct Scaleform_Render_SKI_ComplexPrimitive_DrawBundleEntry_A
{
    uint8_t unk00[0x28];
    void*   target; // 0x28
};

struct Scaleform_Render_SKI_ComplexPrimitive_DrawBundleEntry_B
{
    uint8_t unk00[0x50];
    void*   value; // 0x50
};

// Reasoned: a callback: hands B's value to A's target when there is one (the first arguments are not used).
void Scaleform_Render_SKI_ComplexPrimitive_DrawBundleEntry(void*, void*, Scaleform_Render_SKI_ComplexPrimitive_DrawBundleEntry_A* a, Scaleform_Render_SKI_ComplexPrimitive_DrawBundleEntry_B* b)
{
    if (a->target)
        Scaleform_Render_ComplexPrimitiveBundle_Draw(a->target, b->value);
}
}   // namespace ns_Scaleform_Render_SKI_ComplexPrimitive_DrawBundleEntry

// @f4 0x14239a6a0
namespace ns_Scaleform_Render_SKI_Filter_DrawBundleEntry {
// The first base of the member; 0x10 bytes.  src: reasoned name
struct MemberHead {
    char unknown000[0x10];
};

// The interface the receiver is handed.  src: reasoned name
struct MemberView {
    char unknown000[1];
};

// A member that is both a head and a view (the view at +0x10).  src: reasoned name
struct Member : MemberHead, MemberView {
};

// src: reasoned name
struct Owner {
    char unknown000[0x38];
    Member member;
};

// src: reasoned name
struct OwnerHolder {
    char unknown000[0x28];
    Owner* owner;
};

// The argument block: the view and a null second word.  src: reasoned name
struct ViewArg {
    ViewArg(MemberView* view) : view(view), extra(0) {}
    MemberView* view;
    void* extra;
};

// Receives views through its vtable slot at +0x108.  src: reasoned name
class Receiver {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0a();
    virtual void Unknown0b();
    virtual void Unknown0c();
    virtual void Unknown0d();
    virtual void Unknown0e();
    virtual void Unknown0f();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown1a();
    virtual void Unknown1b();
    virtual void Unknown1c();
    virtual void Unknown1d();
    virtual void Unknown1e();
    virtual void Unknown1f();
    virtual void Unknown20();
    virtual void Receive(const ViewArg& arg);  // vtable +0x108
};

// src: reasoned name
struct Context {
    char unknown000[0x50];
    Receiver* receiver;
};

// Hands the owner's member view to the context's receiver.
void Scaleform_Render_SKI_Filter_DrawBundleEntry(void* unused1, void* unused2, OwnerHolder* holder, Context* context)
{
    Owner* owner = holder->owner;
    if (owner) {
        Receiver* receiver = context->receiver;
        receiver->Receive(ViewArg(&owner->member));
    }
}
}   // namespace ns_Scaleform_Render_SKI_Filter_DrawBundleEntry

// @f4 0x14239a6f0
namespace ns_Scaleform_Render_SKI_MaskEnd_DrawBundleEntry {
class DispatchInterface_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char Scaleform_Render_SKI_MaskEnd_RQII_Instance[];

uint64_t Scaleform_Render_SKI_MaskEnd_DrawBundleEntry(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg4 + 0x50);
    localState1.value2 = arg2;
    localState1.value1 = reinterpret_cast<uintptr_t>(Scaleform_Render_SKI_MaskEnd_RQII_Instance);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_21*>(value1)->Invoke(reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace ns_Scaleform_Render_SKI_MaskEnd_DrawBundleEntry

// @f4 0x14239a720
namespace ns_Scaleform_Render_SKI_MaskStart_DrawBundleEntry {
// The first base of the member; 0x10 bytes.  src: reasoned name
struct MemberHead {
    char unknown000[0x10];
};

// The interface the receiver is handed.  src: reasoned name
struct MemberView {
    char unknown000[1];
};

// A member that is both a head and a view (the view at +0x10).  src: reasoned name
struct Member : MemberHead, MemberView {
};

// src: reasoned name
struct Owner {
    char unknown000[0x38];
    Member member;
};

// src: reasoned name
struct OwnerHolder {
    char unknown000[0x28];
    Owner* owner;
};

// The argument block: the view and a null second word.  src: reasoned name
struct ViewArg {
    ViewArg(MemberView* view) : view(view), extra(0) {}
    MemberView* view;
    void* extra;
};

// Receives views through its vtable slot at +0x108.  src: reasoned name
class Receiver {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0a();
    virtual void Unknown0b();
    virtual void Unknown0c();
    virtual void Unknown0d();
    virtual void Unknown0e();
    virtual void Unknown0f();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown1a();
    virtual void Unknown1b();
    virtual void Unknown1c();
    virtual void Unknown1d();
    virtual void Unknown1e();
    virtual void Unknown1f();
    virtual void Unknown20();
    virtual void Receive(const ViewArg& arg);  // vtable +0x108
};

// src: reasoned name
struct Context {
    char unknown000[0x50];
    Receiver* receiver;
};

// Hands the owner's member view to the context's receiver.
void Scaleform_Render_SKI_MaskStart_DrawBundleEntry(void* unused1, void* unused2, OwnerHolder* holder, Context* context)
{
    Owner* owner = holder->owner;
    if (owner) {
        Receiver* receiver = context->receiver;
        receiver->Receive(ViewArg(&owner->member));
    }
}
}   // namespace ns_Scaleform_Render_SKI_MaskStart_DrawBundleEntry

// @f4 0x14239a770
namespace ns_Scaleform_Render_SKI_Primitive_DrawBundleEntry {
namespace Scaleform {
namespace Render {

struct Bundle;
struct BundleEntry;
struct Renderer2DImpl;
struct DrawTarget;

struct PtrBundle {
    Bundle* p;
};

struct BundleEntry {
    BundleEntry* pNextPattern;
    BundleEntry* pChain;
    unsigned short ChainHeight;
    unsigned short IndexHint;
    unsigned int Reserved0;
    void* Key[2];
    PtrBundle pBundle;
};

struct Bundle {
    char Reserved0[0x40];
    void* RenderList;
    void* RenderData;
    void* Reserved50;
    void* ChainArg;
};

struct RenderList {
    char Reserved0[0x50];
    DrawTarget* Target;
};

struct RenderRequest {
    void* Source;
    void* Reserved;
};

struct DrawTarget {
    virtual void ReservedSlot00() = 0;
    virtual void ReservedSlot01() = 0;
    virtual void ReservedSlot02() = 0;
    virtual void ReservedSlot03() = 0;
    virtual void ReservedSlot04() = 0;
    virtual void ReservedSlot05() = 0;
    virtual void ReservedSlot06() = 0;
    virtual void ReservedSlot07() = 0;
    virtual void ReservedSlot08() = 0;
    virtual void ReservedSlot09() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void Draw(RenderRequest* request, BundleEntry* p, Renderer2DImpl* renderer) = 0;
};

struct SKI_Primitive {
    virtual void DrawBundleEntry(void*, BundleEntry*, Renderer2DImpl*);
};

// src: PC_PDB_2019 0x14239a770
void SKI_Primitive::DrawBundleEntry(void*, BundleEntry* p, Renderer2DImpl* renderer)
{
    Bundle* bundle = p->pBundle.p;
    if (!bundle)
        return;
    void* source = (&bundle->RenderData) ? (void*)&bundle->ChainArg : 0;
    RenderList* renderList = (RenderList*)bundle->RenderList;
    RenderRequest request;
    request.Source = source;
    RenderRequest* pRequest = &request;
    DrawTarget* target = renderList->Target;
    request.Reserved = 0;
    target->Draw(pRequest, p, renderer);
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_SKI_Primitive_DrawBundleEntry

// @f4 0x14239a7c0
namespace ns_Scaleform_Render_SKI_ProjectionMatrix3D_DrawBundleEntry {
struct EntryHeader {
    uint64_t unk00;
    uint64_t unk08;
};

struct EntryPayload {
    uint64_t unk00;
    uint64_t unk08;
};

struct ListenerEntry : EntryHeader, EntryPayload {
};

struct ListenerOwner {
    uint8_t unk00[0x40];
    ListenerEntry entry;
};

struct HandlerHolder {
    uint8_t unk00[0x28];
    ListenerOwner* owner;
};

struct HandlerMessage {
    EntryPayload* payload;
    uint64_t unk08;

    explicit HandlerMessage(EntryPayload* data) : payload(data), unk08(0) {}
};

class MessageSink {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Post(const HandlerMessage& message);
};

struct SinkHolder {
    uint8_t unk00[0x50];
    MessageSink* sink;
};

// Posts the owner's entry payload to the sink.
void Scaleform_Render_SKI_ProjectionMatrix3D_DrawBundleEntry(void* unused0, void* unused1, HandlerHolder* holder, SinkHolder* sinks) {
    ListenerOwner* owner = holder->owner;
    if (owner) {
        MessageSink* sink = sinks->sink;
        sink->Post(HandlerMessage(&owner->entry));
    }
}
}   // namespace ns_Scaleform_Render_SKI_ProjectionMatrix3D_DrawBundleEntry

// @f4 0x14239a810
namespace ns_Scaleform_Render_SKI_UserData_DrawBundleEntry {
// The first base of the member; 0x10 bytes.  src: reasoned name
struct MemberHead {
    char unknown000[0x10];
};

// The interface the receiver is handed.  src: reasoned name
struct MemberView {
    char unknown000[1];
};

// A member that is both a head and a view (the view at +0x10).  src: reasoned name
struct Member : MemberHead, MemberView {
};

// src: reasoned name
struct Owner {
    char unknown000[0x38];
    Member member;
};

// src: reasoned name
struct OwnerHolder {
    char unknown000[0x28];
    Owner* owner;
};

// The argument block: the view and a null second word.  src: reasoned name
struct ViewArg {
    ViewArg(MemberView* view) : view(view), extra(0) {}
    MemberView* view;
    void* extra;
};

// Receives views through its vtable slot at +0x108.  src: reasoned name
class Receiver {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0a();
    virtual void Unknown0b();
    virtual void Unknown0c();
    virtual void Unknown0d();
    virtual void Unknown0e();
    virtual void Unknown0f();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown1a();
    virtual void Unknown1b();
    virtual void Unknown1c();
    virtual void Unknown1d();
    virtual void Unknown1e();
    virtual void Unknown1f();
    virtual void Unknown20();
    virtual void Receive(const ViewArg& arg);  // vtable +0x108
};

// src: reasoned name
struct Context {
    char unknown000[0x50];
    Receiver* receiver;
};

// Hands the owner's member view to the context's receiver.
void Scaleform_Render_SKI_UserData_DrawBundleEntry(void* unused1, void* unused2, OwnerHolder* holder, Context* context)
{
    Owner* owner = holder->owner;
    if (owner) {
        Receiver* receiver = context->receiver;
        receiver->Receive(ViewArg(&owner->member));
    }
}
}   // namespace ns_Scaleform_Render_SKI_UserData_DrawBundleEntry

// @f4 0x14239a860
namespace ns_Scaleform_Render_SKI_ViewMatrix3D_DrawBundleEntry {
// The first base of the member; 0x10 bytes.  src: reasoned name
struct MemberHead {
    char unknown000[0x10];
};

// The interface the receiver is handed.  src: reasoned name
struct MemberView {
    char unknown000[1];
};

// A member that is both a head and a view (the view at +0x10).  src: reasoned name
struct Member : MemberHead, MemberView {
};

// src: reasoned name
struct Owner {
    char unknown000[0x40];
    Member member;
};

// src: reasoned name
struct OwnerHolder {
    char unknown000[0x28];
    Owner* owner;
};

// The argument block: the view and a null second word.  src: reasoned name
struct ViewArg {
    ViewArg(MemberView* view) : view(view), extra(0) {}
    MemberView* view;
    void* extra;
};

// Receives views through its vtable slot at +0x108.  src: reasoned name
class Receiver {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0a();
    virtual void Unknown0b();
    virtual void Unknown0c();
    virtual void Unknown0d();
    virtual void Unknown0e();
    virtual void Unknown0f();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown1a();
    virtual void Unknown1b();
    virtual void Unknown1c();
    virtual void Unknown1d();
    virtual void Unknown1e();
    virtual void Unknown1f();
    virtual void Unknown20();
    virtual void Receive(const ViewArg& arg);  // vtable +0x108
};

// src: reasoned name
struct Context {
    char unknown000[0x50];
    Receiver* receiver;
};

// Hands the owner's member view to the context's receiver.
void Scaleform_Render_SKI_ViewMatrix3D_DrawBundleEntry(void* unused1, void* unused2, OwnerHolder* holder, Context* context)
{
    Owner* owner = holder->owner;
    if (owner) {
        Receiver* receiver = context->receiver;
        receiver->Receive(ViewArg(&owner->member));
    }
}
}   // namespace ns_Scaleform_Render_SKI_ViewMatrix3D_DrawBundleEntry

// @f4 0x14239a8b0
namespace ns_Scaleform_Render_SortKeyInterface_DrawBundleEntry {
// Does nothing (an empty override or callback).
void Scaleform_Render_SortKeyInterface_DrawBundleEntry()
{
}
}   // namespace ns_Scaleform_Render_SortKeyInterface_DrawBundleEntry

// @f4 0x14239a8c0
namespace ns_Scaleform_Render_ComplexPrimitiveBundle_EmitToHAL {
// src: Scaleform GFx 4.3.28, Src/Render/Render_PrimitiveBundle.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14239a8c0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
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
template<class T>
struct ListNode
{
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
template<int Stat>
class NewOverrideBase
{
};
}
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
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform { namespace Render {
template<class C>
class StrideArray
{
    C*      pData;
    UPInt   Size;
    UPInt   StrideSize;
public:
    StrideArray(C* data, UPInt size, UPInt strideSize = sizeof(C))
        : pData(data), Size(size), StrideSize(strideSize)
    { }
};
}}
namespace Scaleform {
class RefCountImplCore
{
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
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
class HAL;
}}
namespace Scaleform { namespace Render {
class Color
{
public:
    inline Color(UInt32 raw32)                                                ;
};
}}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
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
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform { namespace Render {
typedef Size<UInt32> ImageSize;
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
}
    using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class HMatrixConstants
{
};
class HMatrix : public HMatrixConstants
{
};
}}}
namespace Scaleform { namespace Render {
class RenderBuffer : public NewOverrideBase<StatRender_TextureManager_Mem>, public RefCountVImpl
{
};
class RenderTarget : public RenderBuffer
{
};
class RenderBufferManager : public RefCountBase<RenderBufferManager, StatRender_TextureManager_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
struct PrimitiveFillData
{
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class CacheBase
{
};
enum CacheType
{
    Cache_Mesh  = 0,
    Cache_Glyph = 1,
    Cache_Count
};
class RQCacheInterface
{
private:
    CacheBase*  pCaches[Cache_Count];
    unsigned    LockFlags;
};
class RenderQueueProcessor;
class RenderQueueItem
{
public:
    class Interface
    {
    public:
        virtual void             EmitToHAL(RenderQueueItem&, RenderQueueProcessor&) ;
    };
    void*      GetData() const { return Data; }
protected:
    Interface* pImpl;
    void*      Data;
};
class Primitive : public RefCountBase<Primitive, StatRender_RenderPipeline_Mem>,
                  public RenderQueueItem::Interface
{
    friend class PrimitiveBatch;
};
class ComplexMesh : public MeshBase
{
};
}}
namespace Scaleform { namespace Render {
class BundleIterator;
class Bundle : public RefCountBaseNTS<Bundle, StatRender_RenderPipeline_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class MeshCacheConfig
{
};
}}
namespace Scaleform { namespace Render {
class MeshCache : public CacheBase, public MeshCacheConfig
{
public:
    enum QueueMode
    {
        QM_WaitForFences,
        QM_ExtendLocks
    };
};
}}
namespace Scaleform { namespace Render {
class RenderQueue
{
public:
    class Iterator
    {
        RenderQueue *pQueue;
        unsigned    QueuePos;
    };
};
struct RQPrepareBuffer
{
    enum { BufferSize = sizeof(void*) * 24 };
    bool   IsProcessing(void* p) const { return p == pItem; }
private:
    void* pItem;
};
class RenderQueueProcessor
{
public:
    enum QueueProcessFilter
    {
        QPF_All,
        QPF_CacheableOnly,
    };
    HAL*               GetHAL() const       { return pHAL; }
	QueueProcessFilter GetQueueEmitFilter() const					{ return QueueEmitFilter; }
    RQPrepareBuffer*   GetPrepareItemBuffer() { return &PrepareItemBuffer; }
private:
    HAL*                    pHAL;
    RQCacheInterface        Caches;
    RenderQueue&            Queue;
    MeshCache::QueueMode    QueueMode;
	QueueProcessFilter      QueuePrepareFilter;
	QueueProcessFilter      QueueEmitFilter;
    RenderQueue::Iterator   CurrentItem;
    union {
        RQPrepareBuffer PrepareItemBuffer;
        UByte           PrepareItemBufferBytes[RQPrepareBuffer::BufferSize];
    };
};
}}
namespace Scaleform { namespace Render {
enum DisplayPass
{
    Display_Prepass =   0x0001,
    Display_Final   =   0x0002,
    Display_All     =   0x0003
};
}}
namespace Scaleform { namespace Render {
typedef Matrix2F Matrix;
struct HALInitParams
{
};
class BeginDisplayData : public ListNode<BeginDisplayData>
{
};
class HAL : public RefCountBase<HAL, StatRender_Mem>
{
protected:
    virtual bool initHAL(const HALInitParams& params);
    virtual void initMatrices();
    virtual bool shutdownHAL();
public:
    virtual bool        IsInitialized() const ;
    virtual bool        BeginFrame();
    virtual void        EndFrame();
    virtual void        FinishFrame();
    virtual void        Flush();
    virtual bool        BeginScene();
    virtual bool        EndScene();
    virtual void        beginDisplay(BeginDisplayData* data);
    virtual void        endDisplay();
    virtual void        SetUserMatrix(const Matrix& m) ;
    virtual void        SetUserMatrix(const Matrix2F& user, const Matrix2F& user3D) ;
    virtual void        CalcHWViewMatrix(unsigned vpFlags, Matrix* pmatrix, const Rect<int>& viewRect, int dx, int dy);
    virtual Matrix2F    GetOrientationMatrix() const ;
    virtual void        updateViewport() = 0;
    virtual void        clearSolidRectangle(const Rect<int>& r, Color color, bool blend) = 0;
    virtual RenderBufferManager* GetRenderBufferManager() const ;
    virtual RenderTarget* GetDefaultRenderTarget();
    virtual RenderTarget* CreateRenderTarget(Texture* texture, bool needsStencil) = 0;
    virtual RenderTarget* CreateTempRenderTarget(const ImageSize& size, bool needsStencil) = 0;
    virtual bool    SetRenderTarget(RenderTarget* target, bool setState = 1) = 0;
    virtual void    PushRenderTarget(const RectF& frameRect, RenderTarget* prt, unsigned flags = 0, Color clearColor = 0) = 0;
    virtual void    PopRenderTarget(unsigned flags = 0) = 0;
    virtual bool    createDefaultRenderBuffer() = 0;
    virtual void    destroyRenderBuffers();
    virtual PrimitiveFill*  CreatePrimitiveFill(const PrimitiveFillData& data);
    virtual bool        IsPrepassRequired() const ;
    virtual void        SetDisplayPass(DisplayPass pass) ;
    virtual DisplayPass GetDisplayPass() const ;
    virtual void        DrawBundleEntries(BundleIterator ibundles, Renderer2DImpl* r2d);
    virtual void        Draw(const RenderQueueItem& item);
    virtual void        DrawProcessedPrimitive(Primitive* pprimitive,
                                               PrimitiveBatch* pstart, PrimitiveBatch *pend) = 0;
    virtual void        DrawProcessedComplexMeshes(ComplexMesh* p,
                                                   const StrideArray<HMatrix> &matrices) = 0;
};
}}
namespace Scaleform { namespace Render {
class ComplexPrimitiveBundle : public Bundle, public RenderQueueItem::Interface
{
public:
    virtual void             EmitToHAL(RenderQueueItem&, RenderQueueProcessor&);
private:
    struct InstanceEntry
    {
        HMatrix          M;
        Ptr<ComplexMesh> pMesh;
    };
    UPInt   countConsecutiveMeshesAtIndex(UPInt i) const
    {
        UPInt        j = i, count = Instances.GetSize();
        ComplexMesh* mesh = Instances[i].pMesh;
        while((j < (count-1)) && (Instances[j+1].pMesh == mesh))
            j++;
        return j-i+1;
    }
    ArrayLH<InstanceEntry> Instances;
};
}}
namespace Scaleform { namespace Render {
void ComplexPrimitiveBundle::EmitToHAL(RenderQueueItem& item, RenderQueueProcessor& qp)
{
    if ( qp.GetQueueEmitFilter() != RenderQueueProcessor::QPF_All )
        return;
    UPInt        index = (UPInt)item.GetData();
    ComplexMesh* mesh = Instances[index].pMesh;
    if (!qp.GetPrepareItemBuffer()->IsProcessing(&item) && mesh)
    {
        UPInt  instanceCount = countConsecutiveMeshesAtIndex(index);
        StrideArray<HMatrix> matrices(&Instances[index].M, instanceCount,
                                      sizeof(InstanceEntry));
        qp.GetHAL()->DrawProcessedComplexMeshes(mesh, matrices);
    }
}
}}
}   // namespace ns_Scaleform_Render_ComplexPrimitiveBundle_EmitToHAL

// @f4 0x14239a970
namespace ns_Scaleform_Render_SKI_MaskEnd_RQII_EndMask_EmitToHAL {
class DispatchInterface_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_15 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual uint64_t Invoke() = 0;
};

void Scaleform_Render_SKI_MaskEnd_RQII_EndMask_EmitToHAL(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg3 + 0x30);
    if (!(value1 != 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg3);
        if (!(value2 != 1)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
            reinterpret_cast<DispatchInterface_15*>(value3)->Invoke();
            return;
        }
        if (!(value2 != 2)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
            reinterpret_cast<DispatchInterface_24*>(value3)->Invoke();
            return;
        }
        return;
    }
    return;
}
}   // namespace ns_Scaleform_Render_SKI_MaskEnd_RQII_EndMask_EmitToHAL

// @f4 0x14239a9a0
namespace ns_Scaleform_Render_BlendModeEffect_GetBoundsMatrix {
extern unsigned char Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle[];

uint64_t Scaleform_Render_BlendModeEffect_GetBoundsMatrix(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x98);
    *reinterpret_cast<uint64_t*>(arg2) = value1;
    if (value1 == reinterpret_cast<uintptr_t>(Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)) {
        return arg2;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint32_t*>(value3 + 0x8) = (*reinterpret_cast<const uint32_t*>(value3 + 0x8) + 1);
    return arg2;
}
}   // namespace ns_Scaleform_Render_BlendModeEffect_GetBoundsMatrix

// @f4 0x14239a9c0
namespace ns_Scaleform_Render_FilterEffect_GetBoundsMatrix {
extern unsigned char Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle[];

uint64_t Scaleform_Render_FilterEffect_GetBoundsMatrix(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xa0);
    *reinterpret_cast<uint64_t*>(arg2) = value1;
    if (value1 == reinterpret_cast<uintptr_t>(Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)) {
        return arg2;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint32_t*>(value3 + 0x8) = (*reinterpret_cast<const uint32_t*>(value3 + 0x8) + 1);
    return arg2;
}
}   // namespace ns_Scaleform_Render_FilterEffect_GetBoundsMatrix

// @f4 0x14239a9e0
namespace ns_Scaleform_Render_MaskEffect_GetBoundsMatrix {
struct Reference {
  void *object;
  uint32_t count;
};

extern void *Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

void **Scaleform_Render_MaskEffect_GetBoundsMatrix(void *object, void **output) {
  void *value = *reinterpret_cast<void **>(static_cast<char *>(object) + 0xe0);
  *output = value;
  if (value != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle) {
    Reference *reference = *static_cast<Reference **>(value);
    ++reference->count;
  }
  return output;
}
}   // namespace ns_Scaleform_Render_MaskEffect_GetBoundsMatrix

// @f4 0x14239aa00
namespace ns_Scaleform_Render_RQCacheInterface_GetCache {
// src: REASONED reads a 64-bit element at a signed index.
uint64_t ReadSignedIndexQword(const uint64_t* values, int32_t index) {
    return values[index];
}
}   // namespace ns_Scaleform_Render_RQCacheInterface_GetCache

// @f4 0x14239aa10
namespace ns_Scaleform_ArrayDataBase_GetCapacity_Render_PrimitiveBundle {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* Scaleform_ArrayDataBase_GetCapacity_Render_PrimitiveBundle(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_Scaleform_ArrayDataBase_GetCapacity_Render_PrimitiveBundle

// @f4 0x14239aa20
namespace ns_Scaleform_Render_DrawableBundle_GetHAL {
struct Inner
{
    uint8_t unk00[0x50];
    void* value; // 0x50
};

struct Object
{
    void* Scaleform_Render_DrawableBundle_GetHAL() const;

    uint8_t unk00[0x40];
    Inner* inner; // 0x40
};

// Returns the inner object's value.
void* Object::Scaleform_Render_DrawableBundle_GetHAL() const
{
    return inner->value;
}
}   // namespace ns_Scaleform_Render_DrawableBundle_GetHAL

// @f4 0x14239aa30
namespace ns_Scaleform_Render_Primitive_GetMatrix {
// A 16-byte item.
struct Item {
    uint64_t unk00;
    uint64_t unk08;
};

struct ItemList {
    char unk00[1];
};

// Scaleform_Render_Primitive_GetMatrix: returns the address of the item at an index in the list stored at offset 0x40.  src: reasoned name (placeholder kept)
Item* Scaleform_Render_Primitive_GetMatrix(char* self, uint32_t index)
{
    Item* items = *(Item**)(self + 0x40);
    return &items[index];
}
}   // namespace ns_Scaleform_Render_Primitive_GetMatrix

// @f4 0x14239aa40
namespace ns_Scaleform_Render_TreeCacheMeshBase_GetMatrixSafe {
extern uint8_t Scaleform_Render_Matrix2x4_float_Identity[];

int64_t Scaleform_Render_TreeCacheMeshBase_GetMatrixSafe(int64_t argument1)

{

  uint64_t value1;

  value1 = *(uint64_t *)(argument1 + 0x20);

  if (value1 == 0) {

    return reinterpret_cast<uintptr_t>(Scaleform_Render_Matrix2x4_float_Identity);

  }

  return (*(uint64_t *)

           (*(int64_t *)((value1 & 0xfffffffffffff000) + 0x28) + 0x28 +

           ((int64_t)((value1 - (value1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) * 8) &

         0xfffffffffffffffe) + 0x10;

}
}   // namespace ns_Scaleform_Render_TreeCacheMeshBase_GetMatrixSafe

// @f4 0x14239aaa0
namespace ns_Scaleform_Render_RenderQueueProcessor_GetMeshCache {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_RenderQueueProcessor_GetMeshCache(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_RenderQueueProcessor_GetMeshCache

// @f4 0x14239aab0
namespace ns_Scaleform_Render_RenderQueueProcessor_GetPrepareItemBuffer {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t unk48;
};

void* Scaleform_Render_RenderQueueProcessor_GetPrepareItemBuffer(UnkObject* self) {
    return &self->unk48;
}
}   // namespace ns_Scaleform_Render_RenderQueueProcessor_GetPrepareItemBuffer

// @f4 0x14239aac0
namespace ns_Scaleform_Render_SortKey_GetPrimitiveFill {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_SortKey_GetPrimitiveFill(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_SortKey_GetPrimitiveFill

// @f4 0x14239aad0
namespace ns_Scaleform_Render_RenderQueueProcessor_GetQueuePrepareFilter {
struct Record
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
};
int Scaleform_Render_RenderQueueProcessor_GetQueuePrepareFilter(const Record* record)
{
    return record->unk2c;
}
}   // namespace ns_Scaleform_Render_RenderQueueProcessor_GetQueuePrepareFilter

// @f4 0x14239aae0
namespace ns_Scaleform_Render_SKI_BlendMode_GetRangeTransition {
struct TypedEntry
{
    void* unk00;
    int kind;
};

int Scaleform_Render_SKI_BlendMode_GetRangeTransition(const TypedEntry* entry, void* context, TypedEntry* const* other)
{
    if ((*other)->kind == 7 && entry->kind == 6)
        return 2;
    return 0;
}
}   // namespace ns_Scaleform_Render_SKI_BlendMode_GetRangeTransition

// @f4 0x14239ab00
namespace ns_Scaleform_Render_SKI_Filter_GetRangeTransition {
struct Scaleform_Render_SKI_Filter_GetRangeTransition_Typed
{
    uint64_t unk00;
    int32_t  type; // 0x08
};

// Reasoned: 2 when this is type 8 and the other is type 9, else 0.
struct Scaleform_Render_SKI_Filter_GetRangeTransition_Rule
{
    int32_t Scaleform_Render_SKI_Filter_GetRangeTransition(void* unused, Scaleform_Render_SKI_Filter_GetRangeTransition_Typed* const* other) const;

    uint64_t unk00;
    int32_t  type; // 0x08
};

int32_t Scaleform_Render_SKI_Filter_GetRangeTransition_Rule::Scaleform_Render_SKI_Filter_GetRangeTransition(void* unused, Scaleform_Render_SKI_Filter_GetRangeTransition_Typed* const* other) const
{
    if ((*other)->type == 9 && type == 8)
        return 2;
    return 0;
}
}   // namespace ns_Scaleform_Render_SKI_Filter_GetRangeTransition

// @f4 0x14239ab20
namespace ns_Scaleform_Render_SKI_MaskEnd_GetRangeTransition {
struct Scaleform_Render_SKI_MaskEnd_GetRangeTransition_Typed
{
    uint64_t unk00;
    int32_t  type; // 0x08
};

// Reasoned: 2 when the other object is of type 5, else 0 (the rule and the second argument are not used).
struct Scaleform_Render_SKI_MaskEnd_GetRangeTransition_Rule
{
    int32_t Scaleform_Render_SKI_MaskEnd_GetRangeTransition(void* unused, Scaleform_Render_SKI_MaskEnd_GetRangeTransition_Typed* const* other) const;
};

int32_t Scaleform_Render_SKI_MaskEnd_GetRangeTransition_Rule::Scaleform_Render_SKI_MaskEnd_GetRangeTransition(void* unused, Scaleform_Render_SKI_MaskEnd_GetRangeTransition_Typed* const* other) const
{
    int32_t result = 0;
    if ((*other)->type == 5)
        result = 2;
    return result;
}
}   // namespace ns_Scaleform_Render_SKI_MaskEnd_GetRangeTransition

// @f4 0x14239ab40
namespace ns_Scaleform_Render_SKI_MaskStart_GetRangeTransition {
struct StateObject {
    uint64_t unk00;
    uint32_t state;
};

// Scaleform_Render_SKI_MaskStart_GetRangeTransition: 1 when the object behind the pointer is in state 5.  src: reasoned name (placeholder kept)
int Scaleform_Render_SKI_MaskStart_GetRangeTransition(void* first, void* second, StateObject** object)
{
    return (*object)->state == 5;
}
}   // namespace ns_Scaleform_Render_SKI_MaskStart_GetRangeTransition

// @f4 0x14239ab50
namespace ns_Scaleform_Render_SKI_ProjectionMatrix3D_GetRangeTransition {
struct Scaleform_Render_SKI_ProjectionMatrix3D_GetRangeTransition_Typed
{
    uint64_t unk00;
    int32_t  type; // 0x08
};

// Reasoned: 2 when this is type 12 and the other is type 13, else 0.
struct Scaleform_Render_SKI_ProjectionMatrix3D_GetRangeTransition_Rule
{
    int32_t Scaleform_Render_SKI_ProjectionMatrix3D_GetRangeTransition(void* unused, Scaleform_Render_SKI_ProjectionMatrix3D_GetRangeTransition_Typed* const* other) const;

    uint64_t unk00;
    int32_t  type; // 0x08
};

int32_t Scaleform_Render_SKI_ProjectionMatrix3D_GetRangeTransition_Rule::Scaleform_Render_SKI_ProjectionMatrix3D_GetRangeTransition(void* unused, Scaleform_Render_SKI_ProjectionMatrix3D_GetRangeTransition_Typed* const* other) const
{
    if ((*other)->type == 13 && type == 12)
        return 2;
    return 0;
}
}   // namespace ns_Scaleform_Render_SKI_ProjectionMatrix3D_GetRangeTransition

// @f4 0x14239ab70
namespace ns_Scaleform_Render_SKI_UserData_GetRangeTransition {
struct Scaleform_Render_SKI_UserData_GetRangeTransition_Typed
{
    uint64_t unk00;
    int32_t  type; // 0x08
};

// Reasoned: 2 when this is type 14 and the other is type 15, else 0.
struct Scaleform_Render_SKI_UserData_GetRangeTransition_Rule
{
    int32_t Scaleform_Render_SKI_UserData_GetRangeTransition(void* unused, Scaleform_Render_SKI_UserData_GetRangeTransition_Typed* const* other) const;

    uint64_t unk00;
    int32_t  type; // 0x08
};

int32_t Scaleform_Render_SKI_UserData_GetRangeTransition_Rule::Scaleform_Render_SKI_UserData_GetRangeTransition(void* unused, Scaleform_Render_SKI_UserData_GetRangeTransition_Typed* const* other) const
{
    if ((*other)->type == 15 && type == 14)
        return 2;
    return 0;
}
}   // namespace ns_Scaleform_Render_SKI_UserData_GetRangeTransition

// @f4 0x14239ab90
namespace ns_Scaleform_Render_SKI_ViewMatrix3D_GetRangeTransition {
struct Scaleform_Render_SKI_ViewMatrix3D_GetRangeTransition_Typed
{
    uint64_t unk00;
    int32_t  type; // 0x08
};

// Reasoned: 2 when this is type 10 and the other is type 11, else 0.
struct Scaleform_Render_SKI_ViewMatrix3D_GetRangeTransition_Rule
{
    int32_t Scaleform_Render_SKI_ViewMatrix3D_GetRangeTransition(void* unused, Scaleform_Render_SKI_ViewMatrix3D_GetRangeTransition_Typed* const* other) const;

    uint64_t unk00;
    int32_t  type; // 0x08
};

int32_t Scaleform_Render_SKI_ViewMatrix3D_GetRangeTransition_Rule::Scaleform_Render_SKI_ViewMatrix3D_GetRangeTransition(void* unused, Scaleform_Render_SKI_ViewMatrix3D_GetRangeTransition_Typed* const* other) const
{
    if ((*other)->type == 11 && type == 10)
        return 2;
    return 0;
}
}   // namespace ns_Scaleform_Render_SKI_ViewMatrix3D_GetRangeTransition

// @f4 0x14239abb0
namespace ns_Scaleform_Render_SortKeyInterface_GetRangeTransition {
// Returns zero.
int Scaleform_Render_SortKeyInterface_GetRangeTransition() { return 0; }
}   // namespace ns_Scaleform_Render_SortKeyInterface_GetRangeTransition

// @f4 0x14239abc0
namespace ns_Scaleform_ArrayBase_GetSize_Render_PrimitiveBundle {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_ArrayBase_GetSize_Render_PrimitiveBundle(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_Render_PrimitiveBundle

// @f4 0x14239abd0
namespace ns_Scaleform_ArrayBase_InsertAt_Render_PrimitiveBundle {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_Render_PrimitiveBundle(void* self, void* a, uint64_t count);
extern "C" void memmove_2(void* dst, const void* src, uint64_t count);
extern "C" void Scaleform_RefCountImpl_AddRef(void* self);
extern "C" float Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

struct Cls {
    void* data;
    uint64_t size;
};

struct Elem {
    void* ptr;
    void* ref;
};

extern "C" void Scaleform_ArrayBase_InsertAt_Render_PrimitiveBundle(Cls* self, uint64_t index, Elem* src)
{
    uint64_t oldSize = self->size;
    uint64_t newSize = oldSize + 1;
    Scaleform_ArrayDataBase_ResizeNoConstruct_Render_PrimitiveBundle(self, self, newSize);

    if (newSize > oldSize) {
        Elem* p = reinterpret_cast<Elem*>(reinterpret_cast<uint8_t*>(self->data) + (oldSize << 4));
        uint64_t count = newSize - oldSize;
        if (count != 0) {
            do {
                if (p != nullptr) {
                    p->ptr = &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;
                    p->ref = nullptr;
                }
                ++p;
                --count;
            } while (count != 0);
        }
    }

    uint64_t size = self->size;
    if (index < size - 1) {
        uint64_t n = size - index - 1;
        void* dst = reinterpret_cast<uint8_t*>(self->data) + (index << 4) + 0x10;
        void* srcp = reinterpret_cast<uint8_t*>(self->data) + (index << 4);
        memmove_2(dst, srcp, n << 4);
    }

    Elem* slot = reinterpret_cast<Elem*>(reinterpret_cast<uint8_t*>(self->data) + (index << 4));
    if (slot != nullptr) {
        void* p = src->ptr;
        slot->ptr = p;
        if (p != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle) {
            void* v = *reinterpret_cast<void**>(p);
            ++*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(v) + 8);
        }
        void* r = src->ref;
        if (r != nullptr) {
            Scaleform_RefCountImpl_AddRef(r);
        }
        slot->ref = src->ref;
    }
}
}   // namespace ns_Scaleform_ArrayBase_InsertAt_Render_PrimitiveBundle

// @f4 0x14239ad50
namespace ns_Scaleform_Render_ComplexPrimitiveBundle_InsertEntry {
struct RefBlock
{
    uint64_t unk00;
    uint32_t refCount;
};

struct Handle
{
    RefBlock* block;
};

struct Worker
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
    virtual void unk60();
    virtual void unk68();
    virtual void* unk70();
    uint8_t padding[0xa8];
    Handle* handle;
};

struct Context
{
    uint8_t unk00[0x38];
    Worker* worker;
};

struct Source
{
    uint8_t unk00[0x40];
    uint64_t unk40;
};

struct Object
{
    Handle* handle;
    void* result;
};

extern void* Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;
void Scaleform_Render_Bundle_InsertEntry(void*, void*, void*);
void Scaleform_RefCountImpl_AddRef(void* result);
void Scaleform_ArrayBase_InsertAt_Render_PrimitiveBundle(uint64_t* target, void* arg, Object* pair);
void Scaleform_RefCountImpl_Release(void* result);
void Scaleform_Render_MatrixPoolImpl_DataHeader_Release(void*);

void Scaleform_Render_ComplexPrimitiveBundle_InsertEntry(Source* source, void* arg, Context* context)
{
    Scaleform_Render_Bundle_InsertEntry(source, arg, context);

    Worker* worker = context->worker;
    void* result = worker->unk70();

    Object pair;
    pair.handle = worker->handle;

    if (pair.handle != reinterpret_cast<Handle*>(&Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle))
        ++pair.handle->block->refCount;

    if (result)
        Scaleform_RefCountImpl_AddRef(result);

    pair.result = result;
    Scaleform_ArrayBase_InsertAt_Render_PrimitiveBundle(&source->unk40, arg, &pair);

    if (pair.result)
        Scaleform_RefCountImpl_Release(pair.result);

    if (pair.handle != reinterpret_cast<Handle*>(&Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle))
        Scaleform_Render_MatrixPoolImpl_DataHeader_Release(pair.handle->block);
}
}   // namespace ns_Scaleform_Render_ComplexPrimitiveBundle_InsertEntry

// @f4 0x14239aea0
namespace ns_Scaleform_Render_MaskBundle_InsertEntry {
struct RefCounted {
    virtual void unk00();
    virtual int unk08();
    RefCounted* next;
    uint8_t unk10[0xd0];
    void* unkE0;
};

struct Node {
    uint8_t unk00[0x38];
    Node* unk38;
};

struct Wrapper {
    void* ptr;
};

extern void* Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

void Scaleform_Render_Bundle_InsertEntry(void* a, void* b, void* c);
void Scaleform_Render_MaskPrimitive_Insert(void* target, void* arg, Wrapper* wrapper);
void Scaleform_Render_MatrixPoolImpl_DataHeader_Release(void* ptr);

void Scaleform_Render_MaskBundle_InsertEntry(void* self, void* arg, Node* node)
{
    Scaleform_Render_Bundle_InsertEntry(self, arg, node);

    Node* link = node->unk38;
    link = link->unk38;
    RefCounted* item = (RefCounted*)link;
    while (item != 0)
    {
        if (item->unk08() == 4)
            break;
        item = item->next;
    }

    Wrapper wrapper;
    wrapper.ptr = item->unkE0;
    if (wrapper.ptr != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
        ++*(int*)(*(uint8_t**)wrapper.ptr + 8);

    Scaleform_Render_MaskPrimitive_Insert((uint8_t*)self + 0x38, arg, &wrapper);

    void* p = wrapper.ptr;
    if (p != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
        Scaleform_Render_MatrixPoolImpl_DataHeader_Release(*(void**)p);
}
}   // namespace ns_Scaleform_Render_MaskBundle_InsertEntry

// @f4 0x14239af40
namespace ns_Scaleform_Render_PrimitiveBundle_InsertEntry {
class Owner;

// The object whose state is recorded.
class Source {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Unknown0C();
    virtual void Unknown0D();
    virtual void* GetData();

    char unknown08[0xa8];
    char extraData[1];
};

struct Context {
    char unknown00[0x38];
    Source* source;
};

void Scaleform_Render_Bundle_InsertEntry(Owner* owner, uint64_t id, Context* context);
void Scaleform_Render_Primitive_Insert(void* table, uint32_t id, void* data, void* extra);

class Owner {
public:
    void Record(uint64_t id, Context* context);

    char unknown00[0x48];
    char table[1];
};

// src: reasoned name (runs the base step, then records the source data and its extra data under the id)
void Owner::Record(uint64_t id, Context* context)
{
    Scaleform_Render_Bundle_InsertEntry(this, id, context);
    Source* source = context->source;
    Scaleform_Render_Primitive_Insert(table, static_cast<uint32_t>(id), source->GetData(), source->extraData);
}
}   // namespace ns_Scaleform_Render_PrimitiveBundle_InsertEntry

// @f4 0x14239afb0
namespace ns_Scaleform_Render_ComplexPrimitiveBundle_Prepare {
uint64_t Scaleform_Render_MeshCache_PrepareComplexMesh(uint64_t, uint64_t, uint32_t, uint64_t);

uint32_t Scaleform_Render_ComplexPrimitiveBundle_Prepare(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arg3 + 0x2c);
    if (value101 != 0) {
        return 0;
    } else {
        const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value411 = *reinterpret_cast<const uint64_t*>(value301 + ((value261 + value261) * 8) + 0x8);
        const uint64_t value461 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
        const uint64_t callResult501 = Scaleform_Render_MeshCache_PrepareComplexMesh(value461, value411, static_cast<uint32_t>(static_cast<uint8_t>(arg4)), arg4);
        if ((static_cast<uint8_t>(callResult501) != 0) || (arg2 == (*reinterpret_cast<const uint64_t*>(arg3 + 0x48)))) {
            *reinterpret_cast<uint64_t*>(arg3 + 0x48) = 0;
            return 0;
        } else {
            *reinterpret_cast<uint64_t*>(arg3 + 0x48) = arg2;
            return 1;
        }
    }
}
}   // namespace ns_Scaleform_Render_ComplexPrimitiveBundle_Prepare

// @f4 0x14239b020
namespace ns_Scaleform_Render_SKI_ComplexPrimitive_Release {
class Scaleform_Render_SKI_ComplexPrimitive_Release_Object
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
};

// Reasoned: calls virtual 0x10 on the object, if any (the owner is not used).
struct Scaleform_Render_SKI_ComplexPrimitive_Release_Owner
{
    void Scaleform_Render_SKI_ComplexPrimitive_Release(Scaleform_Render_SKI_ComplexPrimitive_Release_Object* object);
};

void Scaleform_Render_SKI_ComplexPrimitive_Release_Owner::Scaleform_Render_SKI_ComplexPrimitive_Release(Scaleform_Render_SKI_ComplexPrimitive_Release_Object* object)
{
    if (object)
        object->Unk02();
}
}   // namespace ns_Scaleform_Render_SKI_ComplexPrimitive_Release

// @f4 0x14239b040
namespace ns_Scaleform_Render_SortKeyInterface_Release {
// Does nothing (an empty override or callback).
void Scaleform_Render_SortKeyInterface_Release()
{
}
}   // namespace ns_Scaleform_Render_SortKeyInterface_Release

// @f4 0x14239b050
namespace ns_Scaleform_Render_SortKeyInterface_RefCountImpl_Release {
void Scaleform_RefCountImpl_Release(void*);

void Scaleform_Render_SortKeyInterface_RefCountImpl_Release(void*, void* object)
{
    if (object != 0) {
        Scaleform_RefCountImpl_Release(object);
    }
}
}   // namespace ns_Scaleform_Render_SortKeyInterface_RefCountImpl_Release

// @f4 0x14239b060
namespace ns_Scaleform_Render_BlendModeBundle_RemoveEntries {
struct Object
{
    uint8_t unknown000[0x38];
    void* child;
};

extern "C" void Scaleform_Render_CacheablePrimitive_Remove(void* field, uint64_t value, uint64_t index);
extern "C" void Scaleform_Render_Bundle_RemoveEntries(Object* object, uint64_t value, void* target);

void Scaleform_Render_BlendModeBundle_RemoveEntries(Object* object, uint64_t value, void* target)
{
    Scaleform_Render_CacheablePrimitive_Remove(&object->child, (uint32_t)value, (uint32_t)(uintptr_t)target);
    Scaleform_Render_Bundle_RemoveEntries(object, value, target);
}
}   // namespace ns_Scaleform_Render_BlendModeBundle_RemoveEntries

// @f4 0x14239b0b0
namespace ns_Scaleform_Render_ComplexPrimitiveBundle_RemoveEntries {
void Scaleform_ArrayBase_RemoveMultipleAt_Render_PrimitiveBundle(unsigned __int64);
void Scaleform_Render_Bundle_RemoveEntries(unsigned __int64, unsigned __int64, unsigned __int64);

void Scaleform_Render_ComplexPrimitiveBundle_RemoveEntries(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Scaleform_ArrayBase_RemoveMultipleAt_Render_PrimitiveBundle(auiArg0 + 0x40);
	Scaleform_Render_Bundle_RemoveEntries(auiArg0, auiArg1, auiArg2);
}
}   // namespace ns_Scaleform_Render_ComplexPrimitiveBundle_RemoveEntries

// @f4 0x14239b0f0
namespace ns_Scaleform_Render_FilterBundle_RemoveEntries {
struct Object
{
    uint8_t unknown000[0x38];
    void* child;
};

extern "C" void Scaleform_Render_CacheablePrimitive_Remove(void* field, uint64_t value, uint64_t index);
extern "C" void Scaleform_Render_Bundle_RemoveEntries(Object* object, uint64_t value, void* target);

void Scaleform_Render_FilterBundle_RemoveEntries(Object* object, uint64_t value, void* target)
{
    Scaleform_Render_CacheablePrimitive_Remove(&object->child, (uint32_t)value, (uint32_t)(uintptr_t)target);
    Scaleform_Render_Bundle_RemoveEntries(object, value, target);
}
}   // namespace ns_Scaleform_Render_FilterBundle_RemoveEntries

// @f4 0x14239b140
namespace ns_Scaleform_Render_MaskBundle_RemoveEntries {
struct Object
{
    uint8_t unknown000[0x38];
    void* child;
};

extern "C" void Scaleform_Render_MaskPrimitive_Remove(void* field, uint64_t value, uint64_t index);
extern "C" void Scaleform_Render_Bundle_RemoveEntries(Object* object, uint64_t value, void* target);

void Scaleform_Render_MaskBundle_RemoveEntries(Object* object, uint64_t value, void* target)
{
    Scaleform_Render_MaskPrimitive_Remove(&object->child, (uint32_t)value, (uint32_t)(uintptr_t)target);
    Scaleform_Render_Bundle_RemoveEntries(object, value, target);
}
}   // namespace ns_Scaleform_Render_MaskBundle_RemoveEntries

// @f4 0x14239b190
namespace ns_Scaleform_Render_PrimitiveBundle_RemoveEntries {
void Scaleform_Render_Primitive_Remove(unsigned __int64);
void Scaleform_Render_Bundle_RemoveEntries(unsigned __int64, unsigned __int64, unsigned __int64);

void Scaleform_Render_PrimitiveBundle_RemoveEntries(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Scaleform_Render_Primitive_Remove(auiArg0 + 0x48);
	Scaleform_Render_Bundle_RemoveEntries(auiArg0, auiArg1, auiArg2);
}
}   // namespace ns_Scaleform_Render_PrimitiveBundle_RemoveEntries

// @f4 0x14239b1d0
namespace ns_Scaleform_ArrayBase_RemoveMultipleAt_Render_PrimitiveBundle {
typedef unsigned long long uint64_t;
typedef long long int64_t;
typedef unsigned long long size_t;

extern void Scaleform_ConstructorMov_DestructArray_Render_PrimitiveBundle(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Render_PrimitiveBundle(uint64_t, uint64_t, uint64_t);
extern "C" void * memmove(void *, const void *, size_t);

void Scaleform_ArrayBase_RemoveMultipleAt_Render_PrimitiveBundle(int64_t *argument1,int64_t argument2,int64_t argument3)
{
  if (argument1[1] == argument3) {
    Scaleform_ArrayDataBase_ResizeNoConstruct_Render_PrimitiveBundle((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(0));
    return;
  }
  Scaleform_ConstructorMov_DestructArray_Render_PrimitiveBundle((uint64_t)(*argument1 + argument2 * 0x10), (uint64_t)(argument3));
  memmove((void *)(*argument1 + argument2 * 0x10), (const void *)((argument2 + argument3) * 0x10 + *argument1), (size_t)(((argument1[1] - argument2) - argument3) * 0x10));
  argument1[1] = argument1[1] - argument3;
  return;
}
}   // namespace ns_Scaleform_ArrayBase_RemoveMultipleAt_Render_PrimitiveBundle

// @f4 0x14239b270
namespace ns_Scaleform_ArrayDataBase_Reserve_Render_PrimitiveBundle {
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
		virtual void v10();
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
		virtual void v13();
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
	};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseLH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	namespace Render { namespace ComplexPrimitiveBundle { struct InstanceEntry { char data[16]; }; } }

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
		static bool IsMovable() { return true; }
	};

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

	// src: PC_PDB_2019 0x14239b270
	template <>
	void ArrayDataBase<Render::ComplexPrimitiveBundle::InstanceEntry, AllocatorLH<Render::ComplexPrimitiveBundle::InstanceEntry, 2>, ArrayDefaultPolicy >::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH<Render::ComplexPrimitiveBundle::InstanceEntry, 2> Alloc;
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				Alloc::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (Render::ComplexPrimitiveBundle::InstanceEntry*)Alloc::Realloc(Data, sizeof(Render::ComplexPrimitiveBundle::InstanceEntry) * capacity);
			else
				Data = (Render::ComplexPrimitiveBundle::InstanceEntry*)Alloc::Alloc(pheapAddr, sizeof(Render::ComplexPrimitiveBundle::InstanceEntry) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Render_PrimitiveBundle

// @f4 0x14239b310
namespace ns_Scaleform_ArrayData_Resize_Render_PrimitiveBundle {
struct Entry
{
    void* unknown000;
    uint64_t unknown008;
};

struct Object
{
    Entry* entries;
    uint64_t count;
};

extern unsigned char Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle[];

void Scaleform_ArrayDataBase_ResizeNoConstruct_Render_PrimitiveBundle(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_Render_PrimitiveBundle(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_Render_PrimitiveBundle(object, object, count);
    if (count > oldCount)
    {
        Entry* entry = object->entries + oldCount;
        count -= oldCount;
        while (count != 0)
        {
            if (entry)
            {
                entry->unknown000 = &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;
                entry->unknown008 = 0;
            }
            ++entry;
            --count;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_Render_PrimitiveBundle

// @f4 0x14239b380
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Render_PrimitiveBundle {
// A 16-byte entry.
struct Entry
{
    uint64_t unk00;
    uint64_t unk08;
};

void Scaleform_ConstructorMov_DestructArray_Render_PrimitiveBundle(Entry* entries, uint64_t count); // destroys entries, last to first

struct Allocator;

// A resizable array of 16-byte entries.
struct Array
{
    void Scaleform_ArrayDataBase_ResizeNoConstruct_Render_PrimitiveBundle(Allocator* allocator, uint64_t newSize);
    void Scaleform_ArrayDataBase_Reserve_Render_PrimitiveBundle(Allocator* allocator, uint64_t capacity); // reallocates the storage

    Entry* data;     // 0x00
    uint64_t         size;     // 0x08
    uint64_t         capacity; // 0x10
};

// Resizes the array, destroying removed entries and shrinking or growing the storage as needed.
void Array::Scaleform_ArrayDataBase_ResizeNoConstruct_Render_PrimitiveBundle(Allocator* allocator, uint64_t newSize)
{
    if (newSize < size)
    {
        Scaleform_ConstructorMov_DestructArray_Render_PrimitiveBundle(data + newSize, size - newSize);
        if (newSize < capacity >> 1)
        {
            Scaleform_ArrayDataBase_Reserve_Render_PrimitiveBundle(allocator, newSize);
        }
    }
    else if (newSize > capacity)
    {
        Scaleform_ArrayDataBase_Reserve_Render_PrimitiveBundle(allocator, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Render_PrimitiveBundle

// @f4 0x14239b420
namespace ns_Scaleform_Render_BundleEntry_SetBundle {
namespace Scaleform {
class RefCountNTSImpl;
namespace Render {
class Bundle;
class BundleEntry;
}
}
namespace Scaleform {
namespace Render {
class Bundle {
public:
    void RemoveEntry(Scaleform::Render::BundleEntry *);
};
class BundleEntry {
public:
    void SetBundle(Scaleform::Render::Bundle * b, unsigned __int64 indexHint);
};
}
class RefCountNTSImpl {
public:
    void Release() const;
};
}

// src: PC_PDB_2019 0x14239b420
void Scaleform::Render::BundleEntry::SetBundle(Scaleform::Render::Bundle * b, unsigned __int64 indexHint)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)b;
    struct { uint8_t *v; } w_v1;

    w_v1.v = *(uint8_t **)(self + 0x28);
    if ((w_v1.v != (uint8_t *)0x0) && (w_v1.v != a1)) {
        *(int *)(w_v1.v + 8) = *(int *)(w_v1.v + 8) + 1;
        w_v1.v = *(uint8_t **)(self + 0x28);
        ((Scaleform::Render::Bundle *)(w_v1.v))->RemoveEntry((Scaleform::Render::BundleEntry *)(self));
        if (w_v1.v != (uint8_t *)0x0) {
            ((Scaleform::RefCountNTSImpl *)((uint8_t *)w_v1.v))->Release();
        }
    }
    if (a1 != (uint8_t *)0x0) {
        *(int *)(a1 + 8) = *(int *)(a1 + 8) + 1;
    }
    if (*(uint8_t **)(self + 0x28) != (uint8_t *)0x0) {
        ((Scaleform::RefCountNTSImpl *)(*(uint8_t **)(self + 0x28)))->Release();
    }
    *(short *)(self + 0x12) = (short)indexHint;
    *(uint8_t **)(self + 0x28) = a1;
    return;
}
}   // namespace ns_Scaleform_Render_BundleEntry_SetBundle

// @f4 0x14239b570
namespace ns_Scaleform_Render_SKI_BlendMode_UpdateBundleEntry {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    void* m28;
};

struct Object2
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
    virtual void vf12();
    virtual void vf13();
    virtual void* vf14(void*, int, void*);
};

struct StackObj40
{
    int m0;
    StackObj40(int a) : m0(a) {}
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImpl_Release(void*);
bool Scaleform_Render_BlendState_IsTargetAllocationNeededForBlendMode(uint32_t);
void* Scaleform_Render_BlendModeBundle_ctor(void*, uint32_t, bool);
void Scaleform_Render_BundleEntry_SetBundle(void*, void*, uint64_t);
bool Scaleform_Render_isMaskPresentInsideRange(void*, int, int);

struct SKI_BlendMode
{
    virtual bool UpdateBundleEntry(void* d, Object* p, void* tr, void* r, void* ibundles);
};

bool SKI_BlendMode::UpdateBundleEntry(void* d, Object* p, void* tr, void* r, void* ibundles)
{
    if (!p->m28)
    {
        uint32_t mode = (uint32_t)(uintptr_t)d;
        StackObj40 tmp(0x43);
        void* mem = Scaleform_Memory_pGlobalHeap->vf14(tr, 0x90, &tmp);
        void* bundle;
        if (mem)
        {
            bundle = Scaleform_Render_BlendModeBundle_ctor(mem, mode, Scaleform_Render_BlendState_IsTargetAllocationNeededForBlendMode(mode) ? Scaleform_Render_isMaskPresentInsideRange(ibundles, 6, 7) : false);
        }
        else
        {
            bundle = 0;
        }
        Scaleform_Render_BundleEntry_SetBundle(p, bundle, 0);
        if (bundle)
        {
            Scaleform_RefCountNTSImpl_Release(bundle);
        }
    }
    return p->m28 != 0;
}
}   // namespace ns_Scaleform_Render_SKI_BlendMode_UpdateBundleEntry

// @f4 0x14239b640
namespace ns_Scaleform_Render_SKI_ComplexPrimitive_UpdateBundleEntry {
extern "C" void* Scaleform_Render_ComplexPrimitiveBundle_ctor(void* self);
extern "C" void Scaleform_Render_BundleEntry_SetBundle(void* self, void* a, uint32_t b);
extern "C" void Scaleform_RefCountNTSImpl_Release(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls {
    uint8_t unk00[0x28];
    void* unk28;
};

extern "C" bool Scaleform_Render_SKI_ComplexPrimitive_UpdateBundleEntry(void* a, void* b, Cls* self, void* d)
{
    if (self->unk28 == nullptr) {
        void* vtblOwner = Scaleform_Memory_pGlobalHeap;
        uint32_t local = 0x43;
        void** vtbl = *reinterpret_cast<void***>(vtblOwner);
        void* rax = reinterpret_cast<void*(*)(void*, void*, uint32_t, uint32_t*)>(vtbl[0xe])(vtblOwner, d, 0x58, &local);
        void* rbx;
        if (rax != nullptr) {
            rbx = Scaleform_Render_ComplexPrimitiveBundle_ctor(rax);
        } else {
            rbx = nullptr;
        }
        Scaleform_Render_BundleEntry_SetBundle(self, rbx, 0);
        if (rbx != nullptr) {
            Scaleform_RefCountNTSImpl_Release(rbx);
        }
    }
    return self->unk28 != nullptr;
}
}   // namespace ns_Scaleform_Render_SKI_ComplexPrimitive_UpdateBundleEntry

// @f4 0x14239b6d0
namespace ns_Scaleform_Render_SKI_Filter_UpdateBundleEntry {
namespace Scaleform {

struct AllocInfo {
    unsigned int StatId;
    AllocInfo(unsigned int statId) : StatId(statId) {}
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
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info);
};

class RefCountNTSImpl {
public:
    void Release() const;
};

namespace Render {

class TreeCacheRoot;
class Renderer2DImpl;
class FilterSet;

class SortKeyInterface {
public:
    uint8_t pad00[8];
    uint32_t Type;
};

class SortKey {
public:
    SortKeyInterface* pImpl;
    void* Data;
};

class Bundle : public RefCountNTSImpl {
};

class FilterBundle : public Bundle {
public:
    FilterBundle(FilterSet* pfilterSet, bool mask) throw();
    uint8_t pad00[0x90];
};

class BundleEntry {
public:
    BundleEntry* pNextPattern;
    BundleEntry* pChain;
    unsigned short ChainHeight;
    unsigned short IndexHint;
    SortKey Key;
    Bundle* pBundle;
    bool Removed;
    void* pSourceNode;

    void SetBundle(Bundle* pbundle, size_t key);
};

class BundleIterator {
public:
    BundleEntry* pFirst;
    BundleEntry* pLast;
};

class SKI_Filter {
public:
    virtual ~SKI_Filter();
    virtual bool UpdateBundleEntry(void* d, BundleEntry* p, TreeCacheRoot* tr, Renderer2DImpl*, const BundleIterator& ibundles);
    uint8_t pad08[8];
};

} // namespace Render
} // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Render {

// src: PC_PDB_2019 0x14239b6d0
bool SKI_Filter::UpdateBundleEntry(void* d, BundleEntry* p, TreeCacheRoot* tr, Renderer2DImpl*, const BundleIterator& ibundles) {
    if (!p->pBundle) {
        AllocInfo info(0x43);
        void* mem = Scaleform_Memory_pGlobalHeap->AllocAutoHeap(tr, sizeof(FilterBundle), &info);
        FilterBundle* b;
        if (mem) {
            bool mask = false;
            int depth = 0;
            BundleEntry* e = ibundles.pFirst;
            BundleEntry* last = ibundles.pLast;
            if (e) {
                do {
                    if (depth == 1) {
                        uint32_t t = e->Key.pImpl->Type;
                        if (t - 4 <= 1) {
                            mask = true;
                            break;
                        }
                    }
                    uint32_t t = e->Key.pImpl->Type;
                    if (t == 9) {
                        --depth;
                        if (depth <= 0) {
                            break;
                        }
                    } else if (t == 8) {
                        ++depth;
                    }
                    if (e == last) {
                        break;
                    }
                    e = e->pNextPattern;
                } while (e);
            }
            b = new (mem) FilterBundle(static_cast<FilterSet*>(d), mask);
        } else {
            b = nullptr;
        }
        p->SetBundle(b, 0);
        if (b) {
            b->Release();
        }
    }
    return p->pBundle != nullptr;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_SKI_Filter_UpdateBundleEntry

// @f4 0x14239b7c0
namespace ns_Scaleform_Render_SKI_MaskStart_UpdateBundleEntry {
// Scaleform_Render_SKI_MaskStart_UpdateBundleEntry: when the target has no object at +0x28 yet, creates one (0x68 bytes, stat 0x43,
// allocated from the heap that owns a_owner), hands it to the target and drops the local
// reference. Returns whether the target now has its object.

struct AllocInfo
{
    uint32_t statId;
};

class ScaleformHeap
{
public:
    virtual void Unk_00(); virtual void Unk_01(); virtual void Unk_02(); virtual void Unk_03();
    virtual void Unk_04(); virtual void Unk_05(); virtual void Unk_06(); virtual void Unk_07();
    virtual void Unk_08(); virtual void Unk_09(); virtual void Unk_0a(); virtual void Unk_0b();
    virtual void Unk_0c(); virtual void Unk_0d();
    virtual void* AllocAutoHeap(const void* a_owner, uint64_t a_size, AllocInfo* a_info);
};

extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;

struct CreatedObject;

CreatedObject* Scaleform_Render_MaskBundle_ctor(void* a_memory) throw();
void Scaleform_RefCountNTSImpl_Release(CreatedObject* a_object) throw();

struct ObjectTarget
{
    void Scaleform_Render_BundleEntry_SetBundle(CreatedObject* a_object, int a_unk) throw();

    unsigned char pad00[0x28];
    CreatedObject* object;
};

bool Scaleform_Render_SKI_MaskStart_UpdateBundleEntry(void* a_unused1, void* a_unused2, ObjectTarget* a_target, const void* a_owner)
{
    if (!a_target->object) {
        AllocInfo info;
        info.statId = 0x43;
        void* memory = Scaleform_Memory_pGlobalHeap->AllocAutoHeap(a_owner, 0x68, &info);
        CreatedObject* created = memory ? Scaleform_Render_MaskBundle_ctor(memory) : 0;
        a_target->Scaleform_Render_BundleEntry_SetBundle(created, 0);
        if (created) {
            Scaleform_RefCountNTSImpl_Release(created);
        }
    }
    return a_target->object != 0;
}
}   // namespace ns_Scaleform_Render_SKI_MaskStart_UpdateBundleEntry

// @f4 0x14239b850
namespace ns_Scaleform_Render_SKI_Primitive_UpdateBundleEntry {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
namespace Scaleform
{
namespace Render
{

struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(void*, Object*, void*);
    virtual void* vf2(void*);
};

struct Object3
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
    virtual void vf12();
    virtual void vf13();
    virtual Object4* vf14(void*, int, void*);
};

struct Object4
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    Object5* m40; // +0x40
    unsigned char m48; // +0x48
};

struct Object5
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

struct StackObj50
{
    int m0; // +0x0
};

extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_PrimitiveBundle_vftable[];
extern unsigned char Scaleform_Render_SKI_Primitive_Instance[];
void* Scaleform_RefCountNTSImpl_Release(Object4*);
void* Scaleform_Render_Primitive_ctor(void*, void*, void*);
void* Scaleform_Render_DrawableBundle_ctor(Object4*, void*, void*);
void* Scaleform_Render_BundleEntry_SetBundle(void*, Object4*, int);

struct SKI_Primitive
{
    bool UpdateBundleEntry(void* d, Object* p, void* tr, void* r);
};

// src: PC_PDB_2019 0x14239b850
bool SKI_Primitive::UpdateBundleEntry(void* d, Object* p, void* tr, void* r)
{
    StackObj50 tmp;
    if (p->m28 == 0)
    {
        ((Object2*)Scaleform_Render_SKI_Primitive_Instance)->vf1(d, p, tr);
        tmp.m0 = 0x43;
        Object4* result2 = (Object4*)(Scaleform_Memory_pGlobalHeap->vf14(tr, 0xa8, &tmp));
        Object4* value7;
        if (result2 != 0)
        {
            Scaleform_Render_DrawableBundle_ctor(result2, tr, r);
            Object5* value4 = result2->m40;
            result2->m0 = Scaleform_Render_PrimitiveBundle_vftable;
            Scaleform_Render_Primitive_ctor(&result2->m48, value4->m50, d);
            value7 = result2;
        }
        else
        {
            value7 = 0;
        }
        Scaleform_Render_BundleEntry_SetBundle(p, value7, 0);
        if (value7 != 0)
        {
            Scaleform_RefCountNTSImpl_Release(value7);
        }
        ((Object2*)Scaleform_Render_SKI_Primitive_Instance)->vf2(d);
    }
    return (p->m28 != 0);
}
}
}
}   // namespace ns_Scaleform_Render_SKI_Primitive_UpdateBundleEntry

// @f4 0x14239b930
namespace ns_Scaleform_Render_SKI_ProjectionMatrix3D_UpdateBundleEntry {
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void* Scaleform_Render_ProjectionMatrix3DBundle_ctor(void* self, void* a);
extern "C" void Scaleform_Render_BundleEntry_SetBundle(void* self, void* a, uint32_t b);
extern "C" void Scaleform_RefCountNTSImpl_Release(void* self);

struct Cls {
    uint8_t unk00[0x28];
    void* unk28;
};

extern "C" bool Scaleform_Render_SKI_ProjectionMatrix3D_UpdateBundleEntry(void* a, void* b, Cls* self, void* d)
{
    if (self->unk28 == nullptr) {
        void* mgr = Scaleform_Memory_pGlobalHeap;
        uint32_t local = 0x43;
        void** vtbl = *reinterpret_cast<void***>(mgr);
        void* obj = reinterpret_cast<void*(*)(void*, void*, uint32_t, uint32_t*)>(vtbl[0x0e])(mgr, d, 0xb0, &local);
        void* rbx;
        if (obj != nullptr) {
            rbx = Scaleform_Render_ProjectionMatrix3DBundle_ctor(obj, b);
        } else {
            rbx = nullptr;
        }
        Scaleform_Render_BundleEntry_SetBundle(self, rbx, 0);
        if (rbx != nullptr) {
            Scaleform_RefCountNTSImpl_Release(rbx);
        }
    }
    return self->unk28 != nullptr;
}
}   // namespace ns_Scaleform_Render_SKI_ProjectionMatrix3D_UpdateBundleEntry

// @f4 0x14239b9c0
namespace ns_Scaleform_Render_SKI_UserData_UpdateBundleEntry {
// Makes sure the movie object has its 0x58-byte helper: when it has none, creates one on the given heap from the
// source, hands it over and drops the local reference.  Returns whether the object now has a helper.

struct AllocInfo
{
	uint32_t statID;  // 00
};

class MemoryHeap
{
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
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void* AllocAutoHeap(const void* a_heapAddr, uint64_t a_size, const AllocInfo* a_info);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Helper
{
	void Scaleform_RefCountNTSImpl_Release();  // release
};

Helper* Scaleform_Render_UserDataBundle_ctor(void* a_memory, void* a_source);  // constructs the helper in place

struct MovieObject
{
	void Scaleform_Render_BundleEntry_SetBundle(Helper* a_helper, uint32_t a_flags);  // set helper

	uint64_t unk00;   // 00
	uint64_t unk08;   // 08
	uint64_t unk10;   // 10
	uint64_t unk18;   // 18
	uint64_t unk20;   // 20
	Helper* helper;   // 28
};

struct HelperInstaller
{
	bool Scaleform_Render_SKI_UserData_UpdateBundleEntry(void* a_source, MovieObject* a_object, const void* a_heapAddr);
};

bool HelperInstaller::Scaleform_Render_SKI_UserData_UpdateBundleEntry(void* a_source, MovieObject* a_object, const void* a_heapAddr)
{
	if (!a_object->helper) {
		AllocInfo info = { 0x43 };
		void* memory = Scaleform_Memory_pGlobalHeap->AllocAutoHeap(a_heapAddr, 0x58, &info);
		Helper* helper = memory ? Scaleform_Render_UserDataBundle_ctor(memory, a_source) : 0;
		a_object->Scaleform_Render_BundleEntry_SetBundle(helper, 0);
		if (helper)
			helper->Scaleform_RefCountNTSImpl_Release();
	}
	return a_object->helper != 0;
}
}   // namespace ns_Scaleform_Render_SKI_UserData_UpdateBundleEntry

// @f4 0x14239ba50
namespace ns_Scaleform_Render_SKI_ViewMatrix3D_UpdateBundleEntry {
struct AllocInfo
{
    uint32_t statId;
};

struct MemoryHeap
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Child
{
    Child* Scaleform_Render_ViewMatrix3DBundle_ctor(void* source);
    void Scaleform_RefCountNTSImpl_Release();
};

struct Parent
{
    uint8_t unk00[0x28];
    Child* child;

    void Scaleform_Render_BundleEntry_SetBundle(Child* value, bool notify);
};

struct ChildFactory
{
    bool Scaleform_Render_SKI_ViewMatrix3D_UpdateBundleEntry(void* source, Parent* parent, const void* heapOwner);
};

bool ChildFactory::Scaleform_Render_SKI_ViewMatrix3D_UpdateBundleEntry(void* source, Parent* parent, const void* heapOwner)
{
    if (!parent->child)
    {
        AllocInfo info = {0x43};
        void* memory = Scaleform_Memory_pGlobalHeap->AllocAutoHeap(heapOwner, 0xa0, &info);
        Child* created = memory ? static_cast<Child*>(memory)->Scaleform_Render_ViewMatrix3DBundle_ctor(source) : 0;
        parent->Scaleform_Render_BundleEntry_SetBundle(created, false);
        if (created)
            created->Scaleform_RefCountNTSImpl_Release();
    }
    return parent->child != 0;
}
}   // namespace ns_Scaleform_Render_SKI_ViewMatrix3D_UpdateBundleEntry

// @f4 0x14239bae0
namespace ns_Scaleform_Render_SortKeyInterface_UpdateBundleEntry {
// Always false (a trivial override).
bool Scaleform_Render_SortKeyInterface_UpdateBundleEntry()
{
    return false;
}
}   // namespace ns_Scaleform_Render_SortKeyInterface_UpdateBundleEntry

// @f4 0x14239baf0
namespace ns_Scaleform_Render_ComplexPrimitiveBundle_UpdateMesh {
extern "C" bool Scaleform_Render_Bundle_findEntryIndex(void* self, uint64_t* out, void* arg);
extern "C" void Scaleform_RefCountImpl_AddRef(void* self);
extern "C" void Scaleform_RefCountImpl_Release(void* self);

struct Cls {
    uint8_t unk00[0x40];
    uint8_t* unk40;
};

struct Cls_arg {
    uint8_t unk00[0x38];
    void* unk38;
};

extern "C" void Scaleform_Render_ComplexPrimitiveBundle_UpdateMesh(Cls* self, Cls_arg* arg)
{
    uint64_t out;
    if (!Scaleform_Render_Bundle_findEntryIndex(self, &out, arg)) {
        return;
    }
    void* rcx = arg->unk38;
    uint8_t* rbx = self->unk40 + (out << 4);
    void** vtbl = *reinterpret_cast<void***>(rcx);
    void* rax = reinterpret_cast<void*(*)(void*)>(vtbl[0xe])(rcx);
    void* rdi = rax;
    if (rax != nullptr) {
        Scaleform_RefCountImpl_AddRef(rax);
    }
    void* old = *reinterpret_cast<void**>(rbx + 8);
    if (old != nullptr) {
        Scaleform_RefCountImpl_Release(old);
    }
    *reinterpret_cast<void**>(rbx + 8) = rdi;
}
}   // namespace ns_Scaleform_Render_ComplexPrimitiveBundle_UpdateMesh

// @f4 0x14239bb60
namespace ns_Scaleform_Render_PrimitiveBundle_UpdateMesh {
uint64_t Scaleform_Render_Bundle_findEntryIndex(uint64_t, uint64_t, uint64_t);
class DispatchInterface_28 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t Scaleform_Render_Primitive_SetMesh(uint64_t, uint32_t, uint64_t);

uint64_t Scaleform_Render_PrimitiveBundle_UpdateMesh(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t callResult1 = Scaleform_Render_Bundle_findEntryIndex(arg1, reinterpret_cast<uintptr_t>(&outputValue1), arg2);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x38);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_28*>(value2)->Invoke();
    const uint32_t value5 = outputValue1;
    const uint64_t callResult3 = Scaleform_Render_Primitive_SetMesh(arg1 + 0x48, value5, callResult2);
    return callResult3;
}
}   // namespace ns_Scaleform_Render_PrimitiveBundle_UpdateMesh

// @f4 0x14239bc10
namespace ns_Scaleform_Render_isMaskPresentInsideRange {
struct Node {
    Node* next;
    uint64_t unk08;
    uint64_t unk10;
    void* data;
};

struct List {
    Node* head;
    Node* tail;
};

struct Data {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t count;
};

bool Scaleform_Render_isMaskPresentInsideRange(List* list, uint32_t matchValue, uint32_t otherValue)
{
    Node* node = list->head;
    Node* tail = list->tail;
    int balance = 0;

    if (node == 0)
        return false;

    for (;;) {
        if (balance == 1) {
            Data* data = (Data*)node->data;
            uint32_t remaining = data->count - 4;
            if (remaining <= (uint32_t)balance)
                return true;
        }

        Data* data = (Data*)node->data;
        uint32_t count = data->count;
        if (count == otherValue) {
            --balance;
            if (balance > 0)
                goto advance;
            return false;
        }
        if (count == matchValue)
            ++balance;

    advance:
        if (node == tail)
            return false;
        node = node->next;
        if (node == 0)
            return false;
    }
}
}   // namespace ns_Scaleform_Render_isMaskPresentInsideRange

// @f4 0x142b31890
namespace ns_init_Scaleform_Render_SKI_MaskStart_Combinable_Instance {
void atexit_Scaleform_Render_SKI_MaskStart_Combinable_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_MaskStart_Combinable_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_MaskStart_Combinable_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_MaskStart_Combinable_Instance

// @f4 0x142b318a0
namespace ns_init_Scaleform_Render_SKI_BlendMode_End_Instance {
void atexit_Scaleform_Render_SKI_BlendMode_End_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_BlendMode_End_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_BlendMode_End_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_BlendMode_End_Instance

// @f4 0x142b318b0
namespace ns_init_Scaleform_Render_SKI_Filter_End_Instance {
void atexit_Scaleform_Render_SKI_Filter_End_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_Filter_End_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_Filter_End_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_Filter_End_Instance

// @f4 0x142b318c0
namespace ns_init_Scaleform_Render_SKI_ProjectionMatrix3D_End_Instance {
void atexit_Scaleform_Render_SKI_ProjectionMatrix3D_End_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_ProjectionMatrix3D_End_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_ProjectionMatrix3D_End_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_ProjectionMatrix3D_End_Instance

// @f4 0x142b318d0
namespace ns_init_Scaleform_Render_SKI_UserData_End_Instance {
void atexit_Scaleform_Render_SKI_UserData_End_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_UserData_End_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_UserData_End_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_UserData_End_Instance

// @f4 0x142b318e0
namespace ns_init_Scaleform_Render_SKI_ViewMatrix3D_End_Instance {
void atexit_Scaleform_Render_SKI_ViewMatrix3D_End_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_ViewMatrix3D_End_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_ViewMatrix3D_End_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_ViewMatrix3D_End_Instance

// @f4 0x142b318f0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Render_PrimitiveBundle {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Render_PrimitiveBundle

// @f4 0x142b31930
namespace ns_init_Scaleform_Render_SKI_ComplexPrimitive_Instance3D {
void atexit_Scaleform_Render_SKI_ComplexPrimitive_Instance3D();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_ComplexPrimitive_Instance3D()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_ComplexPrimitive_Instance3D);
}
}   // namespace ns_init_Scaleform_Render_SKI_ComplexPrimitive_Instance3D

// @f4 0x142b31940
namespace ns_init_Scaleform_Render_SKI_Primitive_Instance3D {
void atexit_Scaleform_Render_SKI_Primitive_Instance3D();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_Primitive_Instance3D()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_Primitive_Instance3D);
}
}   // namespace ns_init_Scaleform_Render_SKI_Primitive_Instance3D

// @f4 0x142b31950
namespace ns_init_Scaleform_Render_SKI_ComplexPrimitive_Instance {
void atexit_Scaleform_Render_SKI_ComplexPrimitive_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_ComplexPrimitive_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_ComplexPrimitive_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_ComplexPrimitive_Instance

// @f4 0x142b31960
namespace ns_init_Scaleform_Render_SKI_MaskEnd_Instance {
void atexit_Scaleform_Render_SKI_MaskEnd_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_MaskEnd_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_MaskEnd_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_MaskEnd_Instance

// @f4 0x142b31970
namespace ns_init_Scaleform_Render_SKI_Primitive_Instance {
void atexit_Scaleform_Render_SKI_Primitive_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_Primitive_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_Primitive_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_Primitive_Instance

// @f4 0x142b31980
namespace ns_init_Scaleform_Render_SKI_MaskEnd_RQII_Instance {
void atexit_Scaleform_Render_SKI_MaskEnd_RQII_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_MaskEnd_RQII_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_MaskEnd_RQII_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_MaskEnd_RQII_Instance

// @f4 0x142b31990
namespace ns_init_Scaleform_Render_SKI_BlendMode_StartCacheable_Instance {
void atexit_Scaleform_Render_SKI_BlendMode_StartCacheable_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_BlendMode_StartCacheable_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_BlendMode_StartCacheable_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_BlendMode_StartCacheable_Instance

// @f4 0x142b319a0
namespace ns_init_Scaleform_Render_SKI_BlendMode_Start_Instance {
void atexit_Scaleform_Render_SKI_BlendMode_Start_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_BlendMode_Start_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_BlendMode_Start_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_BlendMode_Start_Instance

// @f4 0x142b319b0
namespace ns_init_Scaleform_Render_SKI_Filter_Start_Instance {
void atexit_Scaleform_Render_SKI_Filter_Start_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_Filter_Start_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_Filter_Start_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_Filter_Start_Instance

// @f4 0x142b319c0
namespace ns_init_Scaleform_Render_SKI_ProjectionMatrix3D_Start_Instance {
void atexit_Scaleform_Render_SKI_ProjectionMatrix3D_Start_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_ProjectionMatrix3D_Start_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_ProjectionMatrix3D_Start_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_ProjectionMatrix3D_Start_Instance

// @f4 0x142b319d0
namespace ns_init_Scaleform_Render_SKI_UserData_Start_Instance {
void atexit_Scaleform_Render_SKI_UserData_Start_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_UserData_Start_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_UserData_Start_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_UserData_Start_Instance

// @f4 0x142b319e0
namespace ns_init_Scaleform_Render_SKI_ViewMatrix3D_Start_Instance {
void atexit_Scaleform_Render_SKI_ViewMatrix3D_Start_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_ViewMatrix3D_Start_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_ViewMatrix3D_Start_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_ViewMatrix3D_Start_Instance

// @f4 0x142c01a50
namespace ns_atexit_Scaleform_Render_SKI_MaskStart_Combinable_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_MaskStart_Combinable_Instance;

void atexit_Scaleform_Render_SKI_MaskStart_Combinable_Instance()
{
    Scaleform_Render_SKI_MaskStart_Combinable_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_MaskStart_Combinable_Instance

// @f4 0x142c01a60
namespace ns_atexit_Scaleform_Render_SKI_BlendMode_End_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_BlendMode_End_Instance;

void atexit_Scaleform_Render_SKI_BlendMode_End_Instance()
{
    Scaleform_Render_SKI_BlendMode_End_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_BlendMode_End_Instance

// @f4 0x142c01a70
namespace ns_atexit_Scaleform_Render_SKI_Filter_End_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_Filter_End_Instance;

void atexit_Scaleform_Render_SKI_Filter_End_Instance()
{
    Scaleform_Render_SKI_Filter_End_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_Filter_End_Instance

// @f4 0x142c01a80
namespace ns_atexit_Scaleform_Render_SKI_ProjectionMatrix3D_End_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_ProjectionMatrix3D_End_Instance;

void atexit_Scaleform_Render_SKI_ProjectionMatrix3D_End_Instance()
{
    Scaleform_Render_SKI_ProjectionMatrix3D_End_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_ProjectionMatrix3D_End_Instance

// @f4 0x142c01a90
namespace ns_atexit_Scaleform_Render_SKI_UserData_End_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_UserData_End_Instance;

void atexit_Scaleform_Render_SKI_UserData_End_Instance()
{
    Scaleform_Render_SKI_UserData_End_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_UserData_End_Instance

// @f4 0x142c01aa0
namespace ns_atexit_Scaleform_Render_SKI_ViewMatrix3D_End_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_ViewMatrix3D_End_Instance;

void atexit_Scaleform_Render_SKI_ViewMatrix3D_End_Instance()
{
    Scaleform_Render_SKI_ViewMatrix3D_End_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_ViewMatrix3D_End_Instance

// @f4 0x142c01ab0
namespace ns_atexit_Scaleform_Render_SKI_ComplexPrimitive_Instance3D {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_ComplexPrimitive_Instance3D;

void atexit_Scaleform_Render_SKI_ComplexPrimitive_Instance3D()
{
    Scaleform_Render_SKI_ComplexPrimitive_Instance3D = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_ComplexPrimitive_Instance3D

// @f4 0x142c01ac0
namespace ns_atexit_Scaleform_Render_SKI_Primitive_Instance3D {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_Primitive_Instance3D;

void atexit_Scaleform_Render_SKI_Primitive_Instance3D()
{
    Scaleform_Render_SKI_Primitive_Instance3D = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_Primitive_Instance3D

// @f4 0x142c01ad0
namespace ns_atexit_Scaleform_Render_SKI_ComplexPrimitive_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_ComplexPrimitive_Instance;

void atexit_Scaleform_Render_SKI_ComplexPrimitive_Instance()
{
    Scaleform_Render_SKI_ComplexPrimitive_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_ComplexPrimitive_Instance

// @f4 0x142c01ae0
namespace ns_atexit_Scaleform_Render_SKI_MaskEnd_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_MaskEnd_Instance;

void atexit_Scaleform_Render_SKI_MaskEnd_Instance()
{
    Scaleform_Render_SKI_MaskEnd_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_MaskEnd_Instance

// @f4 0x142c01af0
namespace ns_atexit_Scaleform_Render_SKI_Primitive_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_Primitive_Instance;

void atexit_Scaleform_Render_SKI_Primitive_Instance()
{
    Scaleform_Render_SKI_Primitive_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_Primitive_Instance

// @f4 0x142c01b00
namespace ns_atexit_Scaleform_Render_SKI_MaskEnd_RQII_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_RenderQueueItem_Interface_vftable;
extern void* Scaleform_Render_SKI_MaskEnd_RQII_Instance;

void atexit_Scaleform_Render_SKI_MaskEnd_RQII_Instance()
{
    Scaleform_Render_SKI_MaskEnd_RQII_Instance = &Scaleform_Render_RenderQueueItem_Interface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_MaskEnd_RQII_Instance

// @f4 0x142c01b10
namespace ns_atexit_Scaleform_Render_SKI_BlendMode_StartCacheable_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_BlendMode_StartCacheable_Instance;

void atexit_Scaleform_Render_SKI_BlendMode_StartCacheable_Instance()
{
    Scaleform_Render_SKI_BlendMode_StartCacheable_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_BlendMode_StartCacheable_Instance

// @f4 0x142c01b20
namespace ns_atexit_Scaleform_Render_SKI_BlendMode_Start_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_BlendMode_Start_Instance;

void atexit_Scaleform_Render_SKI_BlendMode_Start_Instance()
{
    Scaleform_Render_SKI_BlendMode_Start_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_BlendMode_Start_Instance

// @f4 0x142c01b30
namespace ns_atexit_Scaleform_Render_SKI_Filter_Start_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_Filter_Start_Instance;

void atexit_Scaleform_Render_SKI_Filter_Start_Instance()
{
    Scaleform_Render_SKI_Filter_Start_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_Filter_Start_Instance

// @f4 0x142c01b40
namespace ns_atexit_Scaleform_Render_SKI_ProjectionMatrix3D_Start_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_ProjectionMatrix3D_Start_Instance;

void atexit_Scaleform_Render_SKI_ProjectionMatrix3D_Start_Instance()
{
    Scaleform_Render_SKI_ProjectionMatrix3D_Start_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_ProjectionMatrix3D_Start_Instance

// @f4 0x142c01b50
namespace ns_atexit_Scaleform_Render_SKI_UserData_Start_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_UserData_Start_Instance;

void atexit_Scaleform_Render_SKI_UserData_Start_Instance()
{
    Scaleform_Render_SKI_UserData_Start_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_UserData_Start_Instance

// @f4 0x142c01b60
namespace ns_atexit_Scaleform_Render_SKI_ViewMatrix3D_Start_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_ViewMatrix3D_Start_Instance;

void atexit_Scaleform_Render_SKI_ViewMatrix3D_Start_Instance()
{
    Scaleform_Render_SKI_ViewMatrix3D_Start_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_ViewMatrix3D_Start_Instance
