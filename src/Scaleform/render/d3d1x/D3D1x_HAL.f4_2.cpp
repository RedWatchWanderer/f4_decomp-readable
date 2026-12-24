// Functions of Scaleform/render/d3d1x/D3D1x_HAL in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>

// @f4 0x142146430
namespace ns_Scaleform_Render_D3D1x_FenceWrapper_ctor {
// Scaleform::Render::D3D1x::FenceWrapper vftable
extern const void* const Scaleform_Render_D3D1x_FenceWrapper_vftable[];

struct IUnknown
{
    virtual long __stdcall QueryInterface(const void* riid, void** ppvObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

enum D3D11_QUERY
{
    D3D11_QUERY_EVENT = 0
};

struct D3D11_QUERY_DESC
{
    D3D11_QUERY Query;
    unsigned int MiscFlags;
};

struct ID3D11Query : public IUnknown
{
};

struct ID3D11Device : public IUnknown
{
    virtual void __stdcall CreateBuffer() = 0;
    virtual void __stdcall CreateTexture1D() = 0;
    virtual void __stdcall CreateTexture2D() = 0;
    virtual void __stdcall CreateTexture3D() = 0;
    virtual void __stdcall CreateShaderResourceView() = 0;
    virtual void __stdcall CreateUnorderedAccessView() = 0;
    virtual void __stdcall CreateRenderTargetView() = 0;
    virtual void __stdcall CreateDepthStencilView() = 0;
    virtual void __stdcall CreateInputLayout() = 0;
    virtual void __stdcall CreateVertexShader() = 0;
    virtual void __stdcall CreateGeometryShader() = 0;
    virtual void __stdcall CreateGeometryShaderWithStreamOutput() = 0;
    virtual void __stdcall CreatePixelShader() = 0;
    virtual void __stdcall CreateHullShader() = 0;
    virtual void __stdcall CreateDomainShader() = 0;
    virtual void __stdcall CreateComputeShader() = 0;
    virtual void __stdcall CreateClassLinkage() = 0;
    virtual void __stdcall CreateBlendState() = 0;
    virtual void __stdcall CreateDepthStencilState() = 0;
    virtual void __stdcall CreateRasterizerState() = 0;
    virtual void __stdcall CreateSamplerState() = 0;
    virtual long __stdcall CreateQuery(const D3D11_QUERY_DESC* pQueryDesc, ID3D11Query** ppQuery) = 0;
};

struct ID3D11DeviceContext : public IUnknown
{
};

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }
        C** GetRawRef() { return &pObject; }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        // the list node is declared first (constructed first) but laid out after the
        // polymorphic RefCountBase subobject
        class FenceWrapper : public ListNode<FenceWrapper>, public RefCountBase<FenceWrapper, 2>
        {
        public:
            FenceWrapper() : ListNode<FenceWrapper>() {}
        };

        namespace D3D1x
        {
            // The game's D3D1x::FenceWrapper vftable (Scaleform_Render_D3D1x_FenceWrapper_vftable) has no symbol-map name,
            // so the ctor stores it by hand.
            class __declspec(novtable) FenceWrapper : public Render::FenceWrapper
            {
            public:
                FenceWrapper(ID3D11Device* pdevice, ID3D11DeviceContext* pdeviceCtx);

                Ptr<ID3D11DeviceContext> pDeviceContext;
                Ptr<ID3D11Query> pQuery;
            };

            // src: PC_PDB_2019 0x142146430
            FenceWrapper::FenceWrapper(ID3D11Device* pdevice, ID3D11DeviceContext* pdeviceCtx)
                : pDeviceContext((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_D3D1x_FenceWrapper_vftable, (ID3D11DeviceContext*)0))
            {
                D3D11_QUERY_DESC desc;
                memset(&desc, 0, sizeof(desc));
                desc.Query = D3D11_QUERY_EVENT;
                pdevice->CreateQuery(&desc, pQuery.GetRawRef());
                pDeviceContext = pdeviceCtx;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_FenceWrapper_ctor

// @f4 0x142146e10
namespace ns_Scaleform_Render_D3D1x_RenderSync_ctor {
struct ID3D11Device;
struct ID3D11DeviceContext;

// Scaleform::Render::D3D1x::RenderSync vftable
extern const void* const Scaleform_Render_D3D1x_RenderSync_vftable[];
// vftables of D3D1x::FenceWrapperList and its base
extern const void* const Scaleform_Render_FenceWrapperList_vftable[];
extern const void* const Scaleform_Render_D3D1x_FenceWrapperList_vftable[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        List() { Root.pNext = Root.pPrev = (T*)&Root; }

        ListNode<B> Root;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }

        C* pObject;
    };

    template <class T, int PageSize, int SID>
    class ListAllocLH
    {
    public:
        struct Page;

        ListAllocLH() : pFirstPage(0), pLastPage(0), NumElementsInPage(PageSize), pFirstEmptySlot(0), pHeapAddr(this) {}

        Page* pFirstPage;
        Page* pLastPage;
        unsigned NumElementsInPage;
        T* pFirstEmptySlot;
        const void* pHeapAddr;
    };

    template <class T, int PageSize, int SID>
    class ListAllocLH_POD
    {
    public:
        struct Page;

        ListAllocLH_POD() : pFirstPage(0), pLastPage(0), NumElementsInPage(PageSize), pFirstEmptySlot(0), pHeapAddr(this) {}

        Page* pFirstPage;
        Page* pLastPage;
        unsigned NumElementsInPage;
        T* pFirstEmptySlot;
        const void* pHeapAddr;
    };

    namespace Render
    {
        class FenceFrame;
        class FenceImpl;
        class Fence;

        // (its own vftable store is dead here: the D3D1x ctor overwrites it)
        class __declspec(novtable) RenderSync : public RefCountBase<RenderSync, 2>
        {
        public:
            RenderSync() : NextFenceID(0), OutstandingFrames(0), WithinFrame(false) {}

            List<FenceFrame, FenceFrame> FenceFrames;
            ListAllocLH<FenceFrame, 127, 2> FenceFrameAlloc;
            ListAllocLH_POD<FenceImpl, 127, 2> FenceImplAlloc;
            ListAllocLH<Fence, 127, 2> FenceAlloc;
            unsigned __int64 NextFenceID;
            unsigned int OutstandingFrames;
            bool WithinFrame;
        };

    }

    namespace Render
    {
        namespace D3D1x
        {
            class FenceWrapper : public RefCountBase<FenceWrapper, 2>, public ListNode<FenceWrapper>
            {
            public:
                void AddRef();
            };

            // Stand-in for the query list's base class: its vftable (Scaleform_Render_FenceWrapperList_vftable) has no
            // symbol-map name, so it is stored by hand.
            class FenceWrapperListBase
            {
            public:
                FenceWrapperListBase() { vfptr = Scaleform_Render_FenceWrapperList_vftable; }

                const void* const* vfptr;
            };

            class FenceWrapperList : public FenceWrapperListBase
            {
            public:
                FenceWrapperList() : unkD8((vfptr = Scaleform_Render_D3D1x_FenceWrapperList_vftable, 4)) {}

                List<FenceWrapper, FenceWrapper> Wrappers;
                unsigned int unkD8;
                Ptr<FenceWrapper> unkE0;
                Ptr<FenceWrapper> unkE8;
            };

            // The game's D3D1x::RenderSync vftable (Scaleform_Render_D3D1x_RenderSync_vftable) has no symbol-map name,
            // so the ctor stores it by hand instead of letting the compiler bind ??_7RenderSync.
            class __declspec(novtable) RenderSync : public Render::RenderSync
            {
            public:
                RenderSync();

                Ptr<FenceWrapper> pNextEndFrameFence;
                Ptr<ID3D11Device> pDevice;
                Ptr<ID3D11DeviceContext> pDeviceContext;
                FenceWrapperList QueryList;
            };

            // src: PC_PDB_2019 0x142146e10
            RenderSync::RenderSync() : pNextEndFrameFence((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_D3D1x_RenderSync_vftable, (FenceWrapper*)0))
            {
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_RenderSync_ctor

// @f4 0x142147430
namespace ns_Scaleform_ArrayDataBase_dtor_D3D1x_HAL {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void Free(void* ptr);
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
class RefCountVImplStandIn {
public:
    void Scaleform_RefCountImpl_Release();   // RefCountVImpl::Release
};
class VirtualRefObject {
public:
    virtual ~VirtualRefObject();
    virtual void AddRef();
    virtual void Release();
};
template <class C> class Ptr {
public:
    ~Ptr() { if (pObject) pObject->Release(); }
    C* pObject;
};
template <> class Ptr<RefCountVImplStandIn> {
public:
    ~Ptr() { if (pObject) pObject->Scaleform_RefCountImpl_Release(); }
    RefCountVImplStandIn* pObject;
};
namespace Render { namespace HAL {
struct BlendStackEntry {
    Ptr<RefCountVImplStandIn> pPrimitive;   // 00
    Ptr<VirtualRefObject> pRenderTarget;    // 08
    Ptr<VirtualRefObject> pLayerTarget;     // 10
    uint64_t unk18;
};
}}
template <class T, int SID>
struct AllocatorLH {
    static void DestructArray(T* pobj, size_t count) {
        T* p = pobj + count - 1;
        for (; count; --count) {
            p->~T();
            --p;
        }
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
template <int A, int B, int C>
struct ArrayConstPolicy {};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    ~ArrayDataBase();
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
}

using namespace Scaleform;
typedef Render::HAL::BlendStackEntry BlendEntry;

// src: PC_PDB_2019 0x142147430
template <>
ArrayDataBase<BlendEntry, AllocatorLH<BlendEntry, 2>, ArrayConstPolicy<0, 8, 1> >::~ArrayDataBase() {
    AllocatorLH<BlendEntry, 2>::DestructArray(Data, Size);
    AllocatorLH<BlendEntry, 2>::Free(Data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_D3D1x_HAL

// @f4 0x142148210
namespace ns_Scaleform_Render_HAL_RenderTargetEntry_dtor {
extern "C" void Scaleform_RefCountImplCore_dtor(void*);

namespace Scaleform {
class RefCountImplCore {
public:
    ~RefCountImplCore() { Scaleform_RefCountImplCore_dtor(this); }

protected:
    void* vftable;
    volatile int RefCount;
};

class RefCountImpl : public RefCountImplCore {
public:
    void AddRef();
    void Release();
};

class RefCountVImpl {
public:
    void AddRef();
    void Release();

protected:
    void* vftable;
    volatile int RefCount;
};

template <class Base, int Stat> class RefCountBaseStatImpl : public Base {};
template <class T, int Stat> class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat> {};
template <class T, int Stat> class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat> {};

template <class T> class Ptr {
public:
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }

protected:
    T* pObject;
};

namespace Render {
class HAL;
class RenderBufferManager;

enum { Stat_Default_Mem = 2, StatRender_Mem = 65 };
enum RenderBufferType : int;
enum StereoDisplay : int;

template <class T> struct Rect {
    T x1, y1, x2, y2;
};

template <class T> struct Size {
    T Width, Height;
};

class Viewport {
    int BufferWidth, BufferHeight;
    int Left, Top;
    int Width, Height;
    int ScissorLeft, ScissorTop;
    int ScissorWidth, ScissorHeight;
    unsigned Flags;
};

class RenderBuffer {
    class RenderTargetData;

public:
    virtual ~RenderBuffer();
    virtual void AddRef();
    virtual void Release();

private:
    volatile int RefCount;
    const RenderBufferType Type;
    RenderBufferManager* pManager;
    RenderTargetData* pRenderTargetData;
    Size<unsigned> BufferSize;
};

class RenderTarget : public RenderBuffer {
    Rect<int> ViewRect;
};

struct StereoParams {
    float DisplayWidthCm;
    float DisplayDiagInches;
    float Distortion;
    float EyeSeparationCm;
};

template <class T> class Matrix2x4 {
    __declspec(align(16)) T M[2][4];
};

template <class T> class Matrix3x4 {
    __declspec(align(16)) T M[3][4];
};

template <class T> class Matrix4x4 {
    __declspec(align(16)) T M[4][4];
};

typedef Matrix2x4<float> Matrix2F;
typedef Matrix3x4<float> Matrix3F;
typedef Matrix4x4<float> Matrix4F;

class StereoImplBase : public RefCountBaseV<StereoImplBase, Stat_Default_Mem> {
protected:
    StereoParams S3DParams;
};

class MatrixState : public RefCountBase<MatrixState, StatRender_Mem> {
public:
    Matrix2F View2D;
    Matrix3F View3D;
    Matrix4F Proj3D;
    mutable Matrix4F Proj3DLeft, Proj3DRight;
    Matrix2F User, User3D, Orient2D;
    Matrix4F Orient3D;
    Rect<int> ViewRectOriginal;
    mutable Rect<int> ViewRect;
    mutable Matrix2F UserView;
    mutable Matrix4F UVPO, ViewRectCompensated3D;
    mutable bool UVPOChanged;
    bool OrientationSet;
    StereoDisplay S3DDisplay;
    Ptr<StereoImplBase> S3DImpl;
    HAL* pHAL;

protected:
    Matrix2F FullViewportMVP;
};

class HAL {
public:
    struct RenderTargetEntry {
        ~RenderTargetEntry();

        Ptr<RenderTarget> pRenderTarget;
        MatrixState OldMatrixState;
        Rect<int> OldViewRect;
        Viewport OldViewport;
        unsigned PushFlags;
        bool StencilChecked;
        bool StencilAvailable;
        bool MultiBitStencil;
        bool DepthBufferAvailable;
    };
};

// src: PC_PDB_2019 0x142148210
HAL::RenderTargetEntry::~RenderTargetEntry() {
    static_assert(offsetof(MatrixState, S3DImpl) == 0x288, "matrix stereo implementation layout");
    static_assert(offsetof(RenderTargetEntry, OldMatrixState) == 0x10, "render target matrix layout");
}
}
}
}   // namespace ns_Scaleform_Render_HAL_RenderTargetEntry_dtor

// @f4 0x142149750
namespace ns_Scaleform_Render_ShaderHAL_scalar_deleting_dtor {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap
namespace Scaleform { namespace Render {
class HAL {
public:
    virtual ~HAL();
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
};
namespace D3D1x {
class ShaderManager { public: virtual ~ShaderManager(); uint64_t unk08; };
class ShaderInterface;
}
template <class SManager, class SInterface>
class __declspec(novtable) ShaderHAL : public HAL {
public:
    void* Scaleform_Render_ShaderHAL_scalar_deleting_dtor(unsigned int flags);   // scalar deleting destructor (unnamed)
    SManager SManager_;   // 358
};
}}

using namespace Scaleform::Render;
typedef ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface> D3DShaderHAL;

// unnamed scalar deleting destructor of ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>
template <>
void* D3DShaderHAL::Scaleform_Render_ShaderHAL_scalar_deleting_dtor(unsigned int flags) {
    this->D3DShaderHAL::~ShaderHAL();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace ns_Scaleform_Render_ShaderHAL_scalar_deleting_dtor

// @f4 0x142149ca0
namespace ns_Scaleform_Render_HAL_RenderTargetEntry_scalar_deleting_dtor {
void operator_delete_void(void*);
void Scaleform_RefCountImplCore_dtor(void*);

namespace Scaleform {

// src: PC_PDB_2019 0x14210ec90
class RefCountVImpl
{
public:
    // src: PC_PDB_2019 0x14210ec90
    void Release();
};

}

struct RenderTarget
{
    virtual void Method00();
    virtual void Method08();
    virtual void Release();
};

struct TargetPointer
{
    RenderTarget* object;

    ~TargetPointer()
    {
        if (object)
            object->Release();
    }
};

struct SharedPointer
{
    Scaleform::RefCountVImpl* object;

    ~SharedPointer()
    {
        if (object)
            object->Release();
    }
};

struct MatrixData
{
    char pad000[0x288];

    ~MatrixData()
    {
        Scaleform_RefCountImplCore_dtor(this);
    }
};

struct MatrixState
{
    MatrixData data;
    SharedPointer shared;
    char pad290[0x30];
};

struct RenderTargetEntry
{
    TargetPointer renderTarget;
    char pad008[8];
    MatrixState oldMatrixState;
};

// src: PC_PDB_2019 0x142149ca0
RenderTargetEntry* Scaleform_Render_HAL_RenderTargetEntry_scalar_deleting_dtor(RenderTargetEntry* entry, unsigned int flags)
{
    entry->~RenderTargetEntry();
    if (flags & 1)
        operator_delete_void(entry);
    return entry;
}
}   // namespace ns_Scaleform_Render_HAL_RenderTargetEntry_scalar_deleting_dtor

// @f4 0x14214c0f0
namespace ns_Scaleform_Render_ShaderHAL_DrawablePaletteMap {
// src: PC_PDB_2019 0x14214c0f0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap, the virtual slot at +0x60 is the heap's free; every slot is named by its vtable offset)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void unknown048() = 0;
        virtual void unknown050() = 0;
        virtual void* unknown058(void* p, size_t newSize) = 0;
        virtual void unknown060(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (the library's atomic layers: AtomicOps over its union of the value and the raw word, then the raw 4-byte
    // operations; the pointer parameters are volatile where the PDB prototypes declare them, the members they take are volatile too).
    // Written after the Scaleform GFx 4.3 source, in our own words.
    typedef volatile long* InterlockTPtr;

    struct AtomicOpsRaw_4ByteImpl
    {
        static long ExchangeAdd_NoSync(volatile long* p, long val) { return _InterlockedExchangeAdd(p, val); }
    };
    template<class Impl> struct AtomicOpsRaw_DefImpl : public Impl
    {
    };
    template<int Bytes> struct AtomicOpsRaw;
    template<> struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };
    // src: PDB 1.10.155 (class template, the exchange-add through the union of the value and the raw word)
    template <class T>
    class AtomicOps
    {
        typedef AtomicOpsRaw<sizeof(T)> Ops;
        union C2T_union
        {
            T c;
            long t;
        };

    public:
        static T ExchangeAdd_NoSync(volatile T* dest, T delta)
        {
            C2T_union u;
            u.c = delta;
            u.t = Ops::ExchangeAdd_NoSync(reinterpret_cast<InterlockTPtr>(dest), u.t);
            return u.c;
        }
    };

    // src: PDB 1.10.155 (class template AtomicValueBase: the volatile value; AtomicInt adds ExchangeAdd_NoSync)
    template<class T> class AtomicValueBase
    {
    public:
        volatile T Value;
    };
    template<class T> class AtomicInt : public AtomicValueBase<T>
    {
    public:
        T ExchangeAdd_NoSync(T val) { return AtomicOps<T>::ExchangeAdd_NoSync(&this->Value, val); }
    };

    // src: PDB 1.10.155 (class String: the constructor from a C string and the copy constructor stay in the library; DataDesc with RefCount, destructor)
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile long RefCount;
            char Data[1];

            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    Scaleform_Memory_pGlobalHeap->unknown060(this);
            }
        };

        String(const char* data);
        String(const String& src);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }

        size_t HeapTypeBits;
    };

    // src: PDB 1.10.155 (class RefCountVImpl: vptr and RefCount; AddRef and Release stay in the library)
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void AddRef();
        void Release();

        int RefCount;
    };

    // src: PDB 1.10.155 (class template Ptr: the smart pointer; built from a reference it takes the reference as it is)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(T& robj) : pObject(&robj) {}
        ~Ptr() { if (pObject) pObject->Release(); }

        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enum EventType, the one event used here)
        enum EventType
        {
            Event_DIPaletteMap = 0x14
        };

        // src: PDB 1.10.155 (enum BlendMode, the one mode used here)
        enum BlendMode
        {
            Blend_OverwriteAll = 0x10
        };

        // src: PDB 1.10.155 (enum ImageUse, the one value used here)
        enum ImageUse
        {
            ImageUse_Map_Mask = 0xc0
        };

        // src: PDB 1.10.155 (enum ImageFormat: only the first value and the type are used)
        enum ImageFormat
        {
            Image_None = 0
        };

        // src: PDB 1.10.155 (class template Size: the converting constructor builds the integer form from the unsigned one)
        template <class T>
        class Size
        {
        public:
            Size() {}
            Size(T w, T h) : Width(w), Height(h) {}
            Size(const Size<T>& sz) : Width(sz.Width), Height(sz.Height) {}
            template <class Other>
            Size(const Size<Other>& sz) : Width((T)sz.Width), Height((T)sz.Height) {}

            T Width;
            T Height;
        };

        typedef Size<unsigned long> ImageSize;

        // src: PDB 1.10.155 (class template Matrix2x4, class template Rect and the stand-in class and struct: only named, they are passed by reference or pointer)
        template <class T>
        class Matrix2x4;
        struct VertexFormat;
        class ImageBase;
        class MemoryManager;

        // src: PDB 1.10.155 (class template Rect: the corners; Left, Top, Right, Bottom in the library)
        template <class T>
        struct Rect
        {
            T x1, y1, x2, y2;
        };

        // src: PDB 1.10.155 (class RenderEvent, virtual End at +0x18)
        class RenderEvent
        {
        public:
            virtual ~RenderEvent();
            virtual int unknown008() const;
            virtual void Begin(String eventName);
            virtual void End();
        };

        // src: PDB 1.10.155 (class ScopedRenderEvent, the event name travels as a String: it ends its event when the scope ends)
        class ScopedRenderEvent
        {
        public:
            ScopedRenderEvent(RenderEvent& evt, String eventName, bool trigger = true) : EventObj(evt)
            {
                if (trigger)
                    EventObj.Begin(eventName);
            }
            ~ScopedRenderEvent() { EventObj.End(); }

        private:
            RenderEvent& EventObj;
        };

        // src: PDB 1.10.155 (class Palette: reference count, color count; the release frees through the heap)
        class Palette
        {
        public:
            void Release()
            {
                if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0)
                    Scaleform_Memory_pGlobalHeap->unknown060(this);
            }

            AtomicInt<int> RefCount;
            unsigned short ColorCount;
            bool HasAlphaFlag;
        };

        // src: PDB 1.10.155 (struct ImagePlane)
        struct ImagePlane
        {
            ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}

            unsigned char* GetScanline(unsigned y) { return pData + Pitch * y; }

            unsigned long Width;
            unsigned long Height;
            unsigned long long Pitch;
            unsigned long long DataSize;
            unsigned char* pData;
        };

        // src: PDB 1.10.155 (class ImageData: freePlanes stays in the library; the pixel store is the 32-bit form)
        class ImageData
        {
        public:
            ImageData() : Format(Image_None), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1), pPlanes(&Plane0), pPalette() {}
            ~ImageData() { freePlanes(); }

            unsigned char* GetScanline(unsigned y) { return pPlanes[0].GetScanline(y); }
            void SetPixelInScanline(unsigned char* scanline, unsigned x, unsigned long c) { ((unsigned long*)scanline)[x] = c; }

            ImageFormat Format;
            unsigned Use;
            unsigned char Flags;
            unsigned char LevelCount;
            unsigned short RawPlaneCount;
            ImagePlane* pPlanes;
            Ptr<Palette> pPalette;
            ImagePlane Plane0;

        private:
            void freePlanes();
        };

        // src: PDB 1.10.155 (class Texture: Map and Unmap, the other slots are named by their offset)
        class Texture : public RefCountVImpl
        {
        public:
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
            virtual bool Map(ImageData* pdata, unsigned mipLevel, unsigned levelCount);
            virtual bool Unmap();
        };

        // src: PDB 1.10.155 (class TextureManager: CreateTexture at slot 1, GetDrawableImageFormat at slot 13)
        class TextureManager
        {
        public:
            virtual ~TextureManager();
            virtual Texture* CreateTexture(ImageFormat format, unsigned mipLevels, const ImageSize& size, unsigned use,
                                           ImageBase* pimage, MemoryManager* pmanager) = 0;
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
            virtual ImageFormat GetDrawableImageFormat() const;
        };

        // src: PDB 1.10.155 (class RenderTarget: the view rectangle sits at +0x30)
        class RenderTarget
        {
        public:
            unsigned char unknown000[0x30];
            Rect<int> ViewRect;

            const Size<int> GetSize() const { Size<int> r; r.Width = ViewRect.x2 - ViewRect.x1; r.Height = ViewRect.y2 - ViewRect.y1; return r; }
        };

        // src: PDB 1.10.155 (class RefCountImplCore, vptr and RefCount)
        class RefCountImplCore
        {
        public:
            virtual ~RefCountImplCore();

            int RefCount;
        };

        // src: PDB 1.10.155 (struct HAL::RenderTargetEntry: the target pointer is the first member)
        struct RenderTargetEntry
        {
            Ptr<RenderTarget> pRenderTarget;
            unsigned char unknown008[0x308];
        };

        // src: PDB 1.10.155 (class HAL: the virtual slots are named by the library's names where used here, the others by their offset; RenderTargetStack at +0x278)
        class HAL : public RefCountImplCore
        {
        public:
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
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual RenderEvent& GetEvent(EventType type);
            virtual TextureManager* GetTextureManager() const = 0;
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void drawScreenQuad() = 0;

            void applyBlendMode(BlendMode mode, bool sfmode, bool forceAc);

            unsigned char gap010[0x268];
            RenderTargetEntry* RenderTargetStackData;       // +0x278
            unsigned long long RenderTargetStackSize;       // +0x280
            unsigned char gap288[0xa8];

            RenderTargetEntry& RenderTargetStackBack() { return RenderTargetStackData[RenderTargetStackSize - 1]; }
        };
    }

    namespace Render
    {
        namespace D3D1x
        {
            // src: PDB 1.10.155 (struct, class and class stand-ins that name the shader manager's template arguments)
            struct ShaderDesc;
            struct VertexShaderDesc;
            struct Uniform;
            class Texture;

            // src: PDB 1.10.155 (class ShaderInterface: the shader data block, 0x1190 bytes)
            class ShaderInterface
            {
            public:
                unsigned char unknown000[0x1190];
            };
        }

        // src: PDB 1.10.155 (class template StaticShaderManager: only SetDrawablePaletteMap is used here)
        template <class SDesc, class VSDesc, class UDesc, class SI, class Tex>
        class StaticShaderManager
        {
        public:
            bool SetDrawablePaletteMap(Render::Texture** tex, const Matrix2x4<float>* texgen, const Size<int> texsize,
                                       const Matrix2x4<float>& mvp, Render::Texture* paletteMap, const VertexFormat* pvf,
                                       SI* psi, unsigned flags = 0);
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (class ShaderManager: the static manager plus its tables, 0x37170 bytes in all)
            class ShaderManager : public StaticShaderManager<ShaderDesc, VertexShaderDesc, Uniform, ShaderInterface, Texture>
            {
            public:
                unsigned char unknown000[0x37170];
            };

            // src: PDB 1.10.155 (struct ShaderPair: the current shader set, five pointers)
            struct ShaderPair
            {
                const void* pVS;
                const void* pVDesc;
                const void* pFS;
                const void* pFDesc;
                const VertexFormat* pVFormat;
            };
        }

        // src: PDB 1.10.155 (class template ShaderHAL: DrawablePaletteMap, the shader manager and shader data members)
        template <class SManagerT, class SInterfaceT>
        class ShaderHAL : public HAL
        {
        public:
            virtual void DrawablePaletteMap(Texture** tex, const Matrix2x4<float>* texgen, const Matrix2x4<float>& mvp,
                                            unsigned channelMask, const unsigned long* values);

            const D3D1x::ShaderPair Shader;                     // +0x330
            SManagerT SManager;                                 // +0x358
            SInterfaceT ShaderData;                             // +0x374c8
            const VertexFormat* MappedXY16iAlphaTexture[3];    // +0x38658
        };

        template <>
        void ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>::DrawablePaletteMap(Texture** tex, const Matrix2x4<float>* texgen,
            const Matrix2x4<float>& mvp, unsigned channelMask, const unsigned long* values)
        {
            ScopedRenderEvent GPUEvent(GetEvent(Event_DIPaletteMap), "HAL::DrawablePaletteMap");

            ImageData data;
            TextureManager* mgr = GetTextureManager();
            Ptr<Texture> ptex = *mgr->CreateTexture(mgr->GetDrawableImageFormat(), 1, ImageSize(256, 4), ImageUse_Map_Mask, 0, 0);
            if (!ptex || !ptex->Map(&data, 0, 1))
                return;
            for (int channel = 0; channel < 4; ++channel)
            {
                unsigned long* dst = (unsigned long*)data.GetScanline(channel);
                if (channelMask & (1 << channel))
                {
                    memcpy(dst, values + channel * 256, 256 * sizeof(unsigned long));
                }
                else
                {
                    for (unsigned n = 0; n < 256; ++n)
                        *dst++ = (n << (channel * 8));
                }
            }
            if (!ptex->Unmap())
                return;

            applyBlendMode(Blend_OverwriteAll, true, true);
            SManager.SetDrawablePaletteMap(tex, texgen, RenderTargetStackBack().pRenderTarget->GetSize(), mvp, ptex,
                                           MappedXY16iAlphaTexture[1], &ShaderData, 0);
            drawScreenQuad();
        }
    }
}
}   // namespace ns_Scaleform_Render_ShaderHAL_DrawablePaletteMap

// @f4 0x14214e410
namespace ns_Scaleform_Render_D3D1x_HAL_PopRenderTarget {
struct ID3D11RenderTargetView;
struct ID3D11ShaderResourceView;
struct ID3D11SamplerState;

struct ID3D11DepthStencilView
{
    virtual void pad0() = 0;
    virtual void pad1() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3D11DeviceContext
{
    virtual void pad00() = 0;
    virtual void pad01() = 0;
    virtual void pad02() = 0;
    virtual void pad03() = 0;
    virtual void pad04() = 0;
    virtual void pad05() = 0;
    virtual void pad06() = 0;
    virtual void pad07() = 0;
    virtual void pad08() = 0;
    virtual void pad09() = 0;
    virtual void pad10() = 0;
    virtual void pad11() = 0;
    virtual void pad12() = 0;
    virtual void pad13() = 0;
    virtual void pad14() = 0;
    virtual void pad15() = 0;
    virtual void pad16() = 0;
    virtual void pad17() = 0;
    virtual void pad18() = 0;
    virtual void pad19() = 0;
    virtual void pad20() = 0;
    virtual void pad21() = 0;
    virtual void pad22() = 0;
    virtual void pad23() = 0;
    virtual void pad24() = 0;
    virtual void pad25() = 0;
    virtual void pad26() = 0;
    virtual void pad27() = 0;
    virtual void pad28() = 0;
    virtual void pad29() = 0;
    virtual void pad30() = 0;
    virtual void pad31() = 0;
    virtual void pad32() = 0;
    virtual void OMSetRenderTargets(unsigned int NumViews, ID3D11RenderTargetView* const* ppRenderTargetViews, ID3D11DepthStencilView* pDepthStencilView) = 0;
};

namespace Scaleform
{
    class MemoryHeap
    {
    public:
        virtual void pad00() = 0;
        virtual void pad01() = 0;
        virtual void pad02() = 0;
        virtual void pad03() = 0;
        virtual void pad04() = 0;
        virtual void pad05() = 0;
        virtual void pad06() = 0;
        virtual void pad07() = 0;
        virtual void pad08() = 0;
        virtual void pad09() = 0;
        virtual void pad10() = 0;
        virtual void pad11() = 0;
        virtual void Free(void* ptr) = 0;
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile long RefCount;
            char Data[1];
        };

        union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        };

        String(const char* pdata);
        String(const String& src);

        ~String()
        {
            DataDesc* pdesc = reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<size_t>(3));
            if (_InterlockedDecrement(&pdesc->RefCount) == 0)
            {
                Scaleform_Memory_pGlobalHeap->Free(pdesc);
            }
        }
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;

        C* GetPtr() const { return pObject; }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        const Ptr<C>& operator=(C* psrc)
        {
            if (psrc) psrc->AddRef();
            if (pObject) pObject->Release();
            pObject = psrc;
            return *this;
        }
    };

    template <class T, int SID = 2>
    struct AllocatorLH
    {
    };

    template <int MinCapacity = 0, int Granularity = 8, bool NeverShrink = false>
    struct ArrayConstPolicy
    {
        size_t Capacity;
    };

    template <class T>
    struct ConstructorMov
    {
        static void ConstructArray(void* p, size_t count);
    };

    template <class T, class Allocator, class SizePolicy>
    class ArrayDataBase
    {
    public:
        T* Data;
        size_t Size;
        SizePolicy Policy;

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
    };

    template <class T, class Allocator, class SizePolicy>
    class ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
    {
    public:
        void Resize(size_t newSize)
        {
            size_t oldSize = this->Size;
            this->ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
            {
                ConstructorMov<T>::ConstructArray(this->Data + oldSize, newSize - oldSize);
            }
        }
    };

    namespace Render
    {
        template <class T>
        struct Rect
        {
            T x1;
            T y1;
            T x2;
            T y2;

            void SetRect(T _x1, T _y1, T _x2, T _y2)
            {
                x1 = _x1;
                y1 = _y1;
                x2 = _x2;
                y2 = _y2;
            }

            const Rect<T>& operator=(const Rect<T>& r)
            {
                SetRect(r.x1, r.y1, r.x2, r.y2);
                return *this;
            }
        };

        struct Viewport
        {
            int BufferWidth;
            int BufferHeight;
            int Left;
            int Top;
            int Width;
            int Height;
            int ScissorLeft;
            int ScissorTop;
            int ScissorWidth;
            int ScissorHeight;
            int Flags;
        };

        enum EventType
        {
            Event_RenderTarget = 11
        };

        class RenderEvent
        {
        public:
            virtual void pad0() = 0;
            virtual void pad1() = 0;
            virtual void Begin(String eventName) = 0;
            virtual void End() = 0;
        };

        class ScopedRenderEvent
        {
        public:
            RenderEvent& Event;

            ScopedRenderEvent(RenderEvent& event, String eventName = 0, bool begin = true)
                : Event(event)
            {
                if (begin)
                {
                    Event.Begin(eventName);
                }
            }

            ~ScopedRenderEvent()
            {
                Event.End();
            }
        };

        class DepthStencilBuffer
        {
        public:
            virtual void pad0() = 0;
            virtual void AddRef() = 0;
            virtual void Release() = 0;
        };

        struct RenderTargetData
        {
            uint8_t pad00[0x10];
            Ptr<DepthStencilBuffer> pDepthStencilBuffer;
            uint8_t pad18[0x08];
            ID3D11RenderTargetView* pRenderSurface;
            ID3D11DepthStencilView* pDSSurface;
        };

        enum RenderBufferType
        {
            RBuffer_Temporary = 3
        };

        class RenderTarget
        {
        public:
            uint8_t pad00[0x10];
            RenderBufferType Type;
            uint8_t pad14[0x0c];
            RenderTargetData* pRenderTargetData;

            RenderBufferType GetType() const { return Type; }
            RenderTargetData* GetRenderTargetData() const { return pRenderTargetData; }
        };

        class MatrixState
        {
        public:
            virtual void v0();
            virtual void v1();
            virtual void v2();
            virtual void v3();
            virtual void v4();
            virtual void v5();
            virtual void CopyFrom(MatrixState* state);
            uint8_t data[0x2b8];
        };

        class HAL
        {
        public:
            enum HALStateFlags
            {
                HS_InRenderTarget = 0x10,
                HS_ViewValid = 0x20
            };

            enum PopRenderTargetFlags
            {
                PRT_NoSet = 0x04
            };

            struct RenderTargetEntry
            {
                Ptr<RenderTarget> pRenderTarget;
                uint8_t pad08[0x08];
                MatrixState OldMatrixState;
                Rect<int> OldViewRect;
                Viewport OldViewport;
                uint32_t pad30c;
            };

            struct Stats
            {
                uint32_t RTChanges;
            };

            typedef ArrayData<RenderTargetEntry, AllocatorLH<RenderTargetEntry, 2>, ArrayConstPolicy<0, 8, true> > RenderTargetStackData;

            struct RenderTargetStackType
            {
                RenderTargetStackData Data;

                size_t GetSize() const { return Data.Size; }
                RenderTargetEntry& Back() { return Data.Data[Data.Size - 1]; }
                void PopBack() { Data.Resize(Data.Size - 1); }
            };

            virtual void pad00() = 0;
            virtual void pad01() = 0;
            virtual void pad02() = 0;
            virtual void pad03() = 0;
            virtual void pad04() = 0;
            virtual void pad05() = 0;
            virtual void pad06() = 0;
            virtual void pad07() = 0;
            virtual void pad08() = 0;
            virtual void pad09() = 0;
            virtual void pad10() = 0;
            virtual void pad11() = 0;
            virtual void pad12() = 0;
            virtual void pad13() = 0;
            virtual void pad14() = 0;
            virtual void pad15() = 0;
            virtual void pad16() = 0;
            virtual void updateViewport() = 0;
            virtual void pad18() = 0;
            virtual void pad19() = 0;
            virtual void pad20() = 0;
            virtual void pad21() = 0;
            virtual void pad22() = 0;
            virtual void pad23() = 0;
            virtual void pad24() = 0;
            virtual void pad25() = 0;
            virtual void pad26() = 0;
            virtual void pad27() = 0;
            virtual void pad28() = 0;
            virtual void pad29() = 0;
            virtual void pad30() = 0;
            virtual void pad31() = 0;
            virtual void pad32() = 0;
            virtual void pad33() = 0;
            virtual void pad34() = 0;
            virtual void pad35() = 0;
            virtual void pad36() = 0;
            virtual void pad37() = 0;
            virtual void pad38() = 0;
            virtual void pad39() = 0;
            virtual void pad40() = 0;
            virtual void pad41() = 0;
            virtual void pad42() = 0;
            virtual void pad43() = 0;
            virtual void pad44() = 0;
            virtual void pad45() = 0;
            virtual void pad46() = 0;
            virtual void pad47() = 0;
            virtual void pad48() = 0;
            virtual void pad49() = 0;
            virtual void pad50() = 0;
            virtual void pad51() = 0;
            virtual void pad52() = 0;
            virtual void pad53() = 0;
            virtual void pad54() = 0;
            virtual void pad55() = 0;
            virtual void pad56() = 0;
            virtual void pad57() = 0;
            virtual void pad58() = 0;
            virtual void pad59() = 0;
            virtual RenderEvent& GetEvent(EventType eventType) = 0;
            virtual void PopRenderTarget(unsigned int flags) = 0;

            uint8_t _pad08[0x08];
            unsigned int HALState;
            uint8_t _pad14[0x14];
            Ptr<MatrixState> Matrices;
            uint8_t _pad30[0x28];
            Stats AccumulatedStats;
            uint8_t _pad5c[0x21c];
            RenderTargetStackType RenderTargetStack;
            uint8_t _pad290[0x60];
            Viewport VP;
            Rect<int> ViewRect;
        };

        namespace D3D1x
        {
            class TextureManager
            {
            public:
                void SetSamplerState(unsigned int stage, unsigned int viewCount, ID3D11ShaderResourceView** views, ID3D11SamplerState* state);
            };

            class HAL : public Render::HAL
            {
            public:
                uint8_t pad330[0x38360];
                ID3D11DeviceContext* pDeviceContext;
                uint8_t pad38698[0x320];
                Ptr<TextureManager> pTextureManager;

                virtual void PopRenderTarget(unsigned int flags);
            };
        }
    }
}

// src: PC_PDB_2019 0x14214e410
void Scaleform::Render::D3D1x::HAL::PopRenderTarget(unsigned int flags)
{
    ScopedRenderEvent GPUEvent(GetEvent(Event_RenderTarget), 0, false);

    RenderTargetEntry& entry = RenderTargetStack.Back();
    if (entry.pRenderTarget->GetType() == RBuffer_Temporary)
    {
        RenderTargetData* prtd = entry.pRenderTarget->GetRenderTargetData();
        if (prtd->pDSSurface)
        {
            prtd->pDSSurface->Release();
            prtd->pDSSurface = 0;
        }
        prtd->pDepthStencilBuffer = 0;
    }

    Matrices->CopyFrom(&entry.OldMatrixState);
    ViewRect = entry.OldViewRect;
    VP = entry.OldViewport;

    RenderTargetStack.PopBack();

    ID3D11DepthStencilView* pds = 0;
    RenderTargetData* prtd = 0;
    if (RenderTargetStack.GetSize() > 0)
    {
        RenderTargetEntry& back = RenderTargetStack.Back();
        prtd = back.pRenderTarget->GetRenderTargetData();
        pds = prtd->pDSSurface;
    }

    if (RenderTargetStack.GetSize() == 1)
    {
        HALState &= ~HS_InRenderTarget;
    }

    ID3D11ShaderResourceView* clearViews[2];
    memset(clearViews, 0, sizeof(clearViews));
    pTextureManager->SetSamplerState(0, 2, clearViews, 0);

    if ((flags & PRT_NoSet) == 0)
    {
        pDeviceContext->OMSetRenderTargets(1, &prtd->pRenderSurface, pds);
        ++AccumulatedStats.RTChanges;
        HALState |= HS_ViewValid;
        updateViewport();
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_PopRenderTarget

// @f4 0x14214f600
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_D3D1x_HAL {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};


class RefCountVImpl
{
public:
    void Release() const;
};

extern "C" void Scaleform_RefCountImpl_Release(const RefCountVImpl* p);

class IFace
{
public:
    virtual void Method00() = 0;
    virtual void Method08() = 0;
    virtual void Method10() = 0;
};

class IFacePtr
{
public:
    ~IFacePtr()
    {
        if (m_ptr)
            m_ptr->Method10();
    }

private:
    IFace* m_ptr;
};

class RefCountPtr
{
public:
    ~RefCountPtr()
    {
        if (m_ptr)
            Scaleform_RefCountImpl_Release(m_ptr);
    }

private:
    RefCountVImpl* m_ptr;
};

namespace Render
{
namespace HAL
{
struct BlendStackEntry
{
    RefCountPtr m_field0;
    IFacePtr m_field8;
    IFacePtr m_field10;
    unsigned char m_pad[8];
};
}
}

template <class T, int Stat>
struct AllocatorLH
{
    static void DestructArray(T* first, size_t count)
    {
        uintptr_t last = reinterpret_cast<uintptr_t>(first) + count * sizeof(T) - sizeof(T);
        for (; count; last -= sizeof(T), --count)
            reinterpret_cast<T*>(last)->~T();
    }
};

template <int Min, int Grow, int Step>
struct ArrayConstPolicy
{
    size_t Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    __declspec(nothrow) void Reserve(const void* pheapAddr, size_t capacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

// src: PC_PDB_2019 0x14214f600
template <>
void ArrayDataBase<Render::HAL::BlendStackEntry, AllocatorLH<Render::HAL::BlendStackEntry, 2>,
                   ArrayConstPolicy<0, 8, 1> >::ResizeNoConstruct(const void* pheapAddr, size_t newSize)
{
    if (newSize < Size)
    {
        AllocatorLH<Render::HAL::BlendStackEntry, 2>::DestructArray(Data + newSize, Size - newSize);
        if (newSize < Policy.Capacity / 2)
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize / 4 + newSize);
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_D3D1x_HAL

// @f4 0x1421544c0
namespace ns_Scaleform_Render_ShaderHAL_drawMaskClearRectangles {
// src: Scaleform GFx 4.3.28, Src/Render/Render_ShaderHAL.h, ShaderHAL::drawMaskClearRectangles (D3D1x instantiation)
// src: Scaleform GFx 4.3.28, Src/Render/Render_Shader.h (ShaderInterfaceBase::BeginPrimitive/SetUniform/SetUniform0), Render_Color.h (GetRGBAFloat)
// src: PC_PDB_2019 0x1421544c0


namespace Scaleform {

typedef size_t UPInt;

class IMemoryHeap {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* memory);
};
extern IMemoryHeap* Scaleform_Memory_pGlobalHeap_heap;

struct StringData { UPInt Size; long RefCount; };

class String {
public:
    UPInt HData;
    String(const char* s);
    String(const String& s);
    ~String()
    {
        StringData* d = (StringData*)(HData & ~(UPInt)3);
        if (_InterlockedDecrement(&d->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap_heap->Free(d);
    }
};

namespace Render {

typedef unsigned char UByte;
typedef unsigned int UInt32;

struct Color {
    UByte Blue, Green, Red, Alpha;
    Color(UInt32 c) { *(UInt32*)this = c; }
    Color(const Color& c) { *(UInt32*)this = *(const UInt32*)&c; }
    UByte GetRed() const { return Red; }
    UByte GetGreen() const { return Green; }
    UByte GetBlue() const { return Blue; }
    UByte GetAlpha() const { return Alpha; }
    void GetRGBFloat(float* pr, float* pg, float* pb) const
    {
        *pr = GetRed()   == 0 ? 0 : GetRed()   / float(255);
        *pg = GetGreen() == 0 ? 0 : GetGreen() / float(255);
        *pb = GetBlue()  == 0 ? 0 : GetBlue()  / float(255);
    }
    void GetAlphaFloat(float* pa) const { *pa = GetAlpha() == 0 ? 0 : GetAlpha() / float(255); }
    void GetRGBAFloat(float* pr, float* pg, float* pb, float* pa) const
    {
        GetRGBFloat(pr, pg, pb);
        GetAlphaFloat(pa);
    }
    void GetRGBAFloat(float* prgba) const { GetRGBAFloat(&prgba[0], &prgba[1], &prgba[2], &prgba[3]); }
};

struct Matrix2F { float M[2][4]; };

class RenderEvent {
public:
    virtual void v00();
    virtual void v01();
    virtual void Begin(String eventName);
    virtual void End();
};

class ScopedRenderEvent {
public:
    ScopedRenderEvent(RenderEvent& evt, String eventName) : EventObj(evt) { EventObj.Begin(eventName); }
    ~ScopedRenderEvent() { EventObj.End(); }
private:
    RenderEvent& EventObj;
};

class ProfileModifier {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual Color GetClearColor(Color c) const;
    unsigned FillFlags;
};

namespace D3D1x {

struct UniformVar {
    short         Location;
    short         ShadowOffset;
    unsigned char ElementSize;
    short         Size;
    unsigned char ElementCount;
    unsigned char BatchSize;
};

struct BatchVar {
    signed char   Array;
    signed char   Offset;
    unsigned char Size;
};

struct VertexShaderDesc {
    int Type;
    int Version;
    unsigned Flags;
    const UByte* pBinary;
    int BinarySize;
    const UniformVar* Uniforms;
    const BatchVar*   BatchUniforms;
};

struct FragShaderDesc {
    int Type;
    int Version;
    unsigned Flags;
    const UByte* pBinary;
    int BinarySize;
    const UniformVar* Uniforms;
    const BatchVar*   BatchUniforms;
};

struct VertexFormat;

struct ShaderPair {
    const void*             pVS;
    const VertexShaderDesc* pVDesc;
    const void*             pFS;
    const FragShaderDesc*   pFDesc;
    const VertexFormat*     pVFormat;
    const ShaderPair* operator->() const { return this; }
};

enum { SU_cxmul = 5, SU_mvp = 12, SU_Count = 25, SU_TotalSize = 1088 };

class ShaderInterface {
public:
    float      UniformData[SU_TotalSize];
    bool       UniformSet[SU_Count];
    void*      Textures[4];
    bool       PrimitiveOpen;
    void*      pHal;
    ShaderPair CurShaders;
    void*      pLastVS;
    void*      pLastFS;
    void*      pLastDecl;

    bool SetStaticShader(unsigned shader, const VertexFormat* pvf);
    void Finish(unsigned meshCount);
    void Scaleform_Render_ShaderInterfaceBase_SetUniform(const ShaderPair& sd, unsigned var, const float* v, unsigned n, unsigned index, unsigned batch);

    void BeginPrimitive()
    {
        if (PrimitiveOpen)
            return;
        PrimitiveOpen = true;
        memset(UniformSet, 0, sizeof(UniformSet));
        memset(Textures, 0, sizeof(Textures));
    }

    void SetUniform0(const ShaderPair& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
    {
        if (sd->pVDesc->Uniforms[var].Size)
        {
            memcpy(UniformData + sd->pVDesc->Uniforms[var].ShadowOffset +
                   sd->pVDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
        }
        if (sd->pFDesc->Uniforms[var].Size)
        {
            memcpy(UniformData + sd->pFDesc->Uniforms[var].ShadowOffset +
                   sd->pFDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
        }
        UniformSet[var] = 1;
    }

    void SetUniformInline(const ShaderPair& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
    {
        if (sd->pVDesc->BatchUniforms[var].Offset >= 0)
        {
            unsigned bvar = sd->pVDesc->BatchUniforms[var].Array;
            SetUniform0(sd, sd->pVDesc->BatchUniforms[var].Array, v, n,
                        batch * sd->pVDesc->Uniforms[bvar].BatchSize + sd->pVDesc->BatchUniforms[var].Offset + index);
        }
        else if (sd->pFDesc->BatchUniforms[var].Offset >= 0)
        {
            unsigned bvar = sd->pFDesc->BatchUniforms[var].Array;
            SetUniform0(sd, sd->pFDesc->BatchUniforms[var].Array, v, n,
                        batch * sd->pFDesc->Uniforms[bvar].BatchSize + sd->pFDesc->BatchUniforms[var].Offset + index);
        }
        else
            SetUniform0(sd, var, v, n, index, batch);
    }
};

class ShaderHAL {
public:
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
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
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
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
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
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual RenderEvent& GetEvent(unsigned e);
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v4a();
    virtual void v4b();
    virtual void v4c();
    virtual void v4d();
    virtual void v4e();
    virtual void v4f();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void setBatchUnitSquareVertexStream();
    virtual void setBatchUnitSquareVertexStreamPerDraw();
    virtual void v59();
    virtual void v5a();
    virtual void v5b();
    virtual void v5c();
    virtual void drawPrimitive(unsigned indexCount, unsigned meshCount);
    char pad0[0x30 - 8];
    ProfileModifier Profiler;
    char pad1[0x374c8 - 0x30 - sizeof(ProfileModifier)];
    ShaderInterface ShaderData;
    VertexFormat* MappedXY16iAlphaTexture[3];
    VertexFormat* MappedXY16iAlphaSolid[3];

    void drawMaskClearRectangles(const Matrix2F* matrices, UPInt count);
};

void ShaderHAL::drawMaskClearRectangles(const Matrix2F* matrices, UPInt count)
{
    ScopedRenderEvent GPUEvent(GetEvent(8), "HAL::drawMaskClearRectangles");

    ShaderInterface* psi = &ShaderData;
    psi->SetStaticShader(0x20002, MappedXY16iAlphaSolid[1]);
    psi->BeginPrimitive();
    const ShaderPair& pso = psi->CurShaders;
    unsigned drawRangeCount = 0;

    setBatchUnitSquareVertexStream();

    for (UPInt i = 0; i < count; i += (UPInt)drawRangeCount)
    {
        drawRangeCount = ((unsigned)count < 24u) ? (unsigned)count : 24u;

        if (i != 0)
            ShaderData.BeginPrimitive();

        for (unsigned j = 0; j < drawRangeCount; j++)
        {
            ShaderData.Scaleform_Render_ShaderInterfaceBase_SetUniform(pso, SU_mvp, &matrices[i + j].M[0][0], 8, 0, j);

            float colorf[4];
            Color c = Profiler.GetClearColor(0xFF00007F);
            c.GetRGBAFloat(colorf);
            ShaderData.SetUniformInline(pso, SU_cxmul, colorf, 4);
        }
        ShaderData.Finish(drawRangeCount);
        setBatchUnitSquareVertexStreamPerDraw();
        drawPrimitive(drawRangeCount * 6, drawRangeCount);
    }
}

}}}
}   // namespace ns_Scaleform_Render_ShaderHAL_drawMaskClearRectangles
