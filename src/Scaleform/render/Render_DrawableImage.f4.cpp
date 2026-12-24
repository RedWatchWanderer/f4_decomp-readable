// Functions of Scaleform/render/Render_DrawableImage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x1422d14b0
#pragma push_macro("SF_INLINE")
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_Scaleform_Render_DICommand_CopyPixels {
extern const void* const Scaleform_Render_DICommand_CopyPixels_vftable;   // vtable of Scaleform::Render::DICommand_SourceRectImpl<DICommand_CopyPixels>

#define SF_INLINE __forceinline   // Scaleform SDK

namespace Scaleform {


// src: Scaleform SDK (Ptr<C>: AddRef on copy)
template <class C> class Ptr
{
public:
    SF_INLINE Ptr(const Ptr<C>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    C* pObject;
};

namespace Render {

// src: PC_PDB_2019 (Scaleform::Render::DrawableImage; AddRef is virtual slot 1)
class DrawableImage
{
public:
    virtual ~DrawableImage();
    virtual void AddRef();
};

// src: PC_PDB_2019 (Scaleform::Render::Point<long>)
template <class T> class Point
{
public:
    SF_INLINE Point(const Point& pt) { SetPoint(pt.x, pt.y); }
    SF_INLINE void SetPoint(T x0, T y0) { x = x0; y = y0; }
    T x, y;
};

// src: PC_PDB_2019 (Scaleform::Render::DICommand_SourceRect)
struct DICommand_SourceRect
{
    DICommand_SourceRect(const DICommand_SourceRect& src);

    const void* vftable;   // 00
    char Body[0x28];       // 08
};


// src: PC_PDB_2019 (Scaleform::Render::DICommand_SourceRectImpl<C>)
template <class C> struct DICommand_SourceRectImpl : public DICommand_SourceRect
{
    DICommand_SourceRectImpl(const DICommand_SourceRectImpl& src) : DICommand_SourceRect(src)
    {
        vftable = &Scaleform_Render_DICommand_CopyPixels_vftable;
    }
};

// src: PC_PDB_2019 (Scaleform::Render::DICommand_CopyPixels)
struct DICommand_CopyPixels : public DICommand_SourceRectImpl<DICommand_CopyPixels>
{
    SF_INLINE DICommand_CopyPixels(const DICommand_CopyPixels& src)
        : DICommand_SourceRectImpl<DICommand_CopyPixels>(src), pAlphaSource(src.pAlphaSource),
          AlphaPoint(src.AlphaPoint), MergeAlpha(src.MergeAlpha)
    {
    }

    Ptr<DrawableImage> pAlphaSource;   // 30
    Point<long> AlphaPoint;            // 38
    bool MergeAlpha;                   // 40
};

// src: Scaleform SDK (Scaleform::Lock)
class Lock
{
public:
    void* cs[5];
};

class DICommandQueue;
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(DICommandQueue* queue, unsigned int size, Lock* plock);   // DICommandQueue::allocCommandFromPage

// src: PC_PDB_2019 (Scaleform::Render::DICommandQueue)
class DICommandQueue
{
public:
    template <class C> bool AddCommand_NTS(const C& src);

protected:
    SF_INLINE void* allocCommandFromPage(unsigned int size, Lock* plock) { return Scaleform_Render_DICommandQueue_allocCommandFromPage(this, size, plock); }

public:
    void* vftable;                    // 00
    int32_t RefCount;                 // 08
    void* pPrev;                      // 10
    void* pNext;                      // 18
    void* CommandSetMutex[5];         // 20
    void* CommandSetWC;               // 48
    void* pRTCommands;                // 50
    void* pCPUModifiedImageList;      // 58
    void* pGPUModifiedImageList;      // 60
    void* pRTCommandQueue;            // 68
    Lock QueueLock;                   // 70
};

// src: PC_PDB_2019 0x1422d14b0
template <class C> bool DICommandQueue::AddCommand_NTS(const C& src)
{
    void* data = allocCommandFromPage(sizeof(C), &QueueLock);
    if (data)
    {
        new (data) C(src);
        return true;
    }
    return false;
}

template bool DICommandQueue::AddCommand_NTS<DICommand_CopyPixels>(const DICommand_CopyPixels& src);

}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_Scaleform_Render_DICommand_CopyPixels
#pragma pop_macro("SF_INLINE")

// @f4 0x1422d15e0
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_Scaleform_Render_DICommand_FillRect {
// src: PC_PDB_2019 0x1422d15e0


namespace Scaleform {

class Lock {
public:
    char m_pad[40];
};

namespace Render {

struct DICommand_FillRect {
    DICommand_FillRect(const DICommand_FillRect& src);
    char m_pad[40];
};

class DICommandQueue {
public:
    template <class C>
    bool AddCommand_NTS(const C& src);

protected:
    void* allocCommandFromPage(unsigned int size, Lock* lock);

    char m_pad[0x70];
    Lock QueueLock;
    char m_padTail[0x58];
};

template <>
bool DICommandQueue::AddCommand_NTS<DICommand_FillRect>(const DICommand_FillRect& src) {
    void* mem = allocCommandFromPage(static_cast<unsigned int>(sizeof(DICommand_FillRect)), &QueueLock);
    if (mem) {
        ::new (mem) DICommand_FillRect(src);
        return true;
    }
    return false;
}

}
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_Scaleform_Render_DICommand_FillRect

// @f4 0x1422d4310
namespace ns_Scaleform_Render_DICommand_Draw_ctor_Scaleform_Render_DICommand_Draw {
extern const unsigned char Scaleform_Render_DICommand_vftable[];
extern const unsigned char Scaleform_Render_DICommand_Draw_vftable[];

namespace Scaleform {
namespace Render {

class TreeRoot {
public:
    virtual void AddRef();
};

struct RectLong {
    int left;
    int top;
    int right;
    int bottom;
};

class DICommand_2d4310 {
public:
    virtual ~DICommand_2d4310();
};

template <class Derived, class Base>
class DICommandImpl_2d4310 : public Base {
public:
    TreeRoot* pRefCount;
};

struct DICommand_Draw : DICommandImpl_2d4310<DICommand_Draw, DICommand_2d4310> {
    TreeRoot* pRoot;
    RectLong ClipRect;
    bool HasClipRect;

    DICommand_Draw(const DICommand_Draw& other);
};

// src: PC_PDB_2019 0x1422d4310
DICommand_Draw::DICommand_Draw(const DICommand_Draw& other)
{
    *(const void**)this = Scaleform_Render_DICommand_vftable;
    TreeRoot* ref = other.pRefCount;
    if (ref)
        ((void(__fastcall*)(TreeRoot*))*(void**)(*(uint8_t**)ref + 8))(ref);
    pRefCount = other.pRefCount;
    *(const void**)this = Scaleform_Render_DICommand_Draw_vftable;
    pRoot = other.pRoot;
    int left = other.ClipRect.left;
    int bottom = other.ClipRect.bottom;
    int right = other.ClipRect.right;
    int top = other.ClipRect.top;
    ClipRect.left = left;
    ClipRect.top = top;
    ClipRect.right = right;
    ClipRect.bottom = bottom;
    HasClipRect = other.HasClipRect;
}

}
}
}   // namespace ns_Scaleform_Render_DICommand_Draw_ctor_Scaleform_Render_DICommand_Draw

// @f4 0x1422d5330
namespace ns_Scaleform_Render_DICommand_PixelDissolve_ctor_Render_DrawableImage {
// Render::DICommandImpl<DICommand_PixelDissolve, DICommand> vftable
extern const void* const Scaleform_Render_DICommand_PixelDissolve_vftable[];

namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }

        C* pObject;
    };

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point(const Point& p) { SetPoint(p.x, p.y); }
            void SetPoint(T x0, T y0) { x = x0; y = y0; }

            T x, y;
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
        public:
            Rect(const Rect& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
            void SetRect(T l, T t, T r, T b) { this->x1 = l; this->y1 = t; this->x2 = r; this->y2 = b; }
        };

        class Color
        {
        public:
            Color(const Color& c) : Raw(c.Raw) {}

            unsigned int Raw;
        };

        // stand-in: only the reference count is reached here
        class DrawableImage
        {
        public:
            virtual ~DrawableImage();
            virtual void AddRef();
        };

        struct DICommand
        {
            DICommand(DrawableImage* image) : pImage(image) {}
            virtual ~DICommand();

            Ptr<DrawableImage> pImage;
        };

        // The game's DICommandImpl<DICommand_PixelDissolve, DICommand> vftable (Scaleform_Render_DICommand_PixelDissolve_vftable) has no
        // symbol-map name, so the derived ctor stores it by hand.
        template <class D, class B>
        struct __declspec(novtable) DICommandImpl : public B
        {
            DICommandImpl(DrawableImage* image) : B(image) {}
        };

        struct DICommand_PixelDissolve : public DICommandImpl<DICommand_PixelDissolve, DICommand>
        {
            DICommand_PixelDissolve(DrawableImage* image, DrawableImage* source, const Rect<long>& sourceRect, const Point<long>& destPoint,
                                    unsigned randomSeed, unsigned numPixels, Color fill, unsigned* result);

            Ptr<DrawableImage> pSource;
            Rect<long> SourceRect;
            Point<long> DestPoint;
            unsigned RandomSeed;
            unsigned NumPixels;
            Color Fill;
            unsigned* Result;
        };

        // src: PC_PDB_2019 0x1422d5330
        DICommand_PixelDissolve::DICommand_PixelDissolve(DrawableImage* image, DrawableImage* source, const Rect<long>& sourceRect, const Point<long>& destPoint,
                                                         unsigned randomSeed, unsigned numPixels, Color fill, unsigned* result)
            : DICommandImpl<DICommand_PixelDissolve, DICommand>(image), pSource((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_DICommand_PixelDissolve_vftable, source)),
              SourceRect(sourceRect), DestPoint(destPoint), RandomSeed(randomSeed), NumPixels(numPixels), Fill(fill), Result(result)
        {
        }
    }
}
}   // namespace ns_Scaleform_Render_DICommand_PixelDissolve_ctor_Render_DrawableImage

// @f4 0x1422d5430
namespace ns_Scaleform_Render_DICommand_Scroll_ctor_Scaleform_Render_DrawableImage_int_int {
// Render::DICommand_SourceRect vftable
extern const void* const Scaleform_Render_DICommand_SourceRect_vftable[];
// Render::DICommand_SourceRectImpl<DICommand_Scroll> vftable
extern const void* const Scaleform_Render_DICommand_Scroll_vftable[];

namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }

        C* pObject;
    };

    namespace Render
    {
        template <class T>
        class Size
        {
        public:
            T Width, Height;
        };

        template <class T>
        class Point
        {
        public:
            Point(T x0, T y0) : x(x0), y(y0) {}
            Point(const Point& p) : x(p.x), y(p.y) {}

            T x, y;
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
        public:
            Rect(T l, T t, T r, T b) { this->x1 = l; this->y1 = t; this->x2 = r; this->y2 = b; }
            Rect(const Rect& r) { this->x1 = r.x1; this->y1 = r.y1; this->x2 = r.x2; this->y2 = r.y2; }
        };

        // stand-in: only the reference count and the size are reached here
        class DrawableImage
        {
        public:
            virtual ~DrawableImage();
            virtual void AddRef();
            virtual void Release();
            virtual void vf18();
            virtual void vf20();
            virtual Size<unsigned long> GetSize() const;
        };

        struct DICommand
        {
            DICommand(DrawableImage* image) : pImage(image) {}
            virtual ~DICommand();

            Ptr<DrawableImage> pImage;
        };

        // The game's DICommand_SourceRect vftable (Scaleform_Render_DICommand_SourceRect_vftable) has no symbol-map name,
        // so the ctor stores it by hand.
        struct __declspec(novtable) DICommand_SourceRect : public DICommand
        {
            DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sourceRect, const Point<long>& destPoint)
                : DICommand(image), pSource((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_DICommand_SourceRect_vftable, source)), SourceRect(sourceRect), DestPoint(destPoint)
            {
            }

            Ptr<DrawableImage> pSource;
            Rect<long> SourceRect;
            Point<long> DestPoint;
        };

        // The game's DICommand_SourceRectImpl<DICommand_Scroll> vftable (Scaleform_Render_DICommand_Scroll_vftable) has no
        // symbol-map name, so the derived ctor stores it by hand.
        template <class D>
        struct __declspec(novtable) DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sourceRect, const Point<long>& destPoint)
                : DICommand_SourceRect(image, source, sourceRect, destPoint)
            {
            }
        };

        struct DICommand_Scroll : public DICommand_SourceRectImpl<DICommand_Scroll>
        {
            DICommand_Scroll(DrawableImage* image, int x, int y);

            int X;
            int Y;
        };

        // src: PC_PDB_2019 0x1422d5430
        DICommand_Scroll::DICommand_Scroll(DrawableImage* image, int x, int y)
            : DICommand_SourceRectImpl<DICommand_Scroll>(image, image, Rect<long>(0, 0, image->GetSize().Width, image->GetSize().Height), Point<long>(x, y)), X(x), Y((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_DICommand_Scroll_vftable, y))
        {
        }
    }
}
}   // namespace ns_Scaleform_Render_DICommand_Scroll_ctor_Scaleform_Render_DrawableImage_int_int

// @f4 0x1422d5ab0
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_DrawableImage_ctor_Render_DrawableImage_2 {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::DrawableImage vftable
extern const void* const Scaleform_Render_DrawableImage_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}
        AtomicValueBase(T v) : Value(v) {}

        volatile T Value;
    };

    template <class C>
    class AtomicPtr : public AtomicValueBase<C*>
    {
    public:
        AtomicPtr() : AtomicValueBase<C*>(0) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }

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
        class Texture;
        class ImageUpdateSync;
        template <class T>
        class Matrix2x4;
        class DICommandQueue;
        class Palette;
        class RenderTarget;
        class Fence;

        enum ImageFormat
        {
            Image_None
        };

        template <class T>
        class Size
        {
        public:
            T Width, Height;
        };

        class ImageBase : public RefCountImplCore
        {
        public:
            virtual void AddRef();
            virtual void Release();
            virtual void vf18();
            virtual ImageFormat GetFormat() const;
            virtual Size<unsigned long> GetSize() const;
        };

        class Image : public ImageBase
        {
        public:
            Image() : pUpdateSync(0), pInverseMatrix(0) {}
            virtual ~Image();

            AtomicPtr<Texture> pTexture;
            ImageUpdateSync* pUpdateSync;
            Matrix2x4<float>* pInverseMatrix;
        };

        struct ImagePlane
        {
            ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}

            unsigned long Width;
            unsigned long Height;
            UPInt Pitch;
            UPInt DataSize;
            unsigned char* pData;
        };

        class ImageData
        {
        public:
            ImageData() : Format(Image_None), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1), pPlanes(&Plane0) {}

            ImageFormat Format;
            unsigned int Use;
            unsigned char Flags;
            unsigned char LevelCount;
            unsigned short RawPlaneCount;
            ImagePlane* pPlanes;
            Ptr<Palette> pPalette;
            ImagePlane Plane0;
        };

        class DrawableImageContext : public RefCountVImpl
        {
        };

        // The game's DrawableImage vftable (Scaleform_Render_DrawableImage_vftable) has no symbol-map name, so the ctor stores it by hand.
        class SF_NOVTABLE DrawableImage : public Image, public ListNode<DrawableImage>
        {
        public:
            DrawableImage(bool transparent, ImageBase* originalData, DrawableImageContext* dicontext);

        protected:
            void initialize(ImageFormat format, const Size<unsigned long>& size, DrawableImageContext* dicontext);

        public:
            ImageFormat Format;
            Size<unsigned long> ISize;
            volatile unsigned int DrawableImageState;
            bool Transparent;
            Ptr<DICommandQueue> pQueue;
            ImageData MappedData;
            Ptr<DrawableImage> pCPUModifiedNext;
            Ptr<DrawableImage> pGPUModifiedNext;
            Ptr<ImageBase> pDelegateImage;
            Ptr<DrawableImageContext> pContext;
            Ptr<RenderTarget> pRT;
            Ptr<Fence> pFence;
        };

        // src: PC_PDB_2019 0x1422d5ab0
        DrawableImage::DrawableImage(bool transparent, ImageBase* originalData, DrawableImageContext* dicontext)
            : DrawableImageState((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_DrawableImage_vftable, 0u)), Transparent(transparent),
              pDelegateImage(originalData), pContext(dicontext)
        {
            initialize(originalData->GetFormat(), originalData->GetSize(), dicontext);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_ctor_Render_DrawableImage_2
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1422d5ff0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_dtor_Render_DrawableImage {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

namespace Scaleform {
namespace Render {
class DrawableImage
{
public:
    virtual ~DrawableImage();
    virtual void AddRef();
    virtual void Release();
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl();
};

struct DICommand_ColorTransform;

// src: PC_PDB_2019 0x1422d5ff0
template <>
DICommand_SourceRectImpl<DICommand_ColorTransform>::~DICommand_SourceRectImpl()
{
}
}
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_dtor_Render_DrawableImage

// @f4 0x1422d7160
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_Render_DrawableImage {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_ApplyFilter;
}
}

// src: PC_PDB_2019 0x1422d7160 (DICommand_SourceRectImpl<DICommand_ApplyFilter>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter>* DICommand_SourceRectImpl_ApplyFilter_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_Render_DrawableImage

// @f4 0x1422d71c0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_Render_DrawableImage_2 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_ColorTransform;
}
}

// src: PC_PDB_2019 0x1422d71c0 (DICommand_SourceRectImpl<DICommand_ColorTransform>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>* DICommand_SourceRectImpl_ColorTransform_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_Render_DrawableImage_2

// @f4 0x1422d7220
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_Render_DrawableImage_3 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_Compare;
}
}

// src: PC_PDB_2019 0x1422d7220 (DICommand_SourceRectImpl<DICommand_Compare>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare>* DICommand_SourceRectImpl_Compare_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_Render_DrawableImage_3

// @f4 0x1422d7280
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_Render_DrawableImage_4 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_CopyChannel;
}
}

// src: PC_PDB_2019 0x1422d7280 (DICommand_SourceRectImpl<DICommand_CopyChannel>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>* DICommand_SourceRectImpl_CopyChannel_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_Render_DrawableImage_4

// @f4 0x1422d72e0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_Render_DrawableImage_5 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_CopyPixels;
}
}

// src: PC_PDB_2019 0x1422d72e0 (DICommand_SourceRectImpl<DICommand_CopyPixels>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>* DICommand_SourceRectImpl_CopyPixels_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_Render_DrawableImage_5

// @f4 0x1422d7340
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_Render_DrawableImage_6 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_Merge;
}
}

// src: PC_PDB_2019 0x1422d7340 (DICommand_SourceRectImpl<DICommand_Merge>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>* DICommand_SourceRectImpl_Merge_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_Render_DrawableImage_6

// @f4 0x1422d73a0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_Render_DrawableImage_7 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_PaletteMap;
}
}

// src: PC_PDB_2019 0x1422d73a0 (DICommand_SourceRectImpl<DICommand_PaletteMap>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>* DICommand_SourceRectImpl_PaletteMap_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_Render_DrawableImage_7

// @f4 0x1422d7400
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_Render_DrawableImage_8 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_Scroll;
}
}

// src: PC_PDB_2019 0x1422d7400 (DICommand_SourceRectImpl<DICommand_Scroll>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>* DICommand_SourceRectImpl_Scroll_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_Render_DrawableImage_8

// @f4 0x1422d7460
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_Render_DrawableImage_9 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_Threshold;
}
}

// src: PC_PDB_2019 0x1422d7460 (DICommand_SourceRectImpl<DICommand_Threshold>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold>* DICommand_SourceRectImpl_Threshold_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_Render_DrawableImage_9

// @f4 0x1422d7640
namespace ns_Scaleform_Render_DICommand_ColorTransform_scalar_deleting_dtor {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_ColorTransform : DICommand_SourceRectImpl<DICommand_ColorTransform>
{
};
}
}

// src: PC_PDB_2019 0x1422d7640 (DICommand_ColorTransform::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_ColorTransform* DICommand_ColorTransform_ScalarDeletingDestructor(Scaleform::Render::DICommand_ColorTransform* command, unsigned int flags)
{
    command->~DICommand_ColorTransform();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_ColorTransform_scalar_deleting_dtor

// @f4 0x1422d7710
namespace ns_Scaleform_Render_DICommand_CopyChannel_scalar_deleting_dtor {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_CopyChannel : DICommand_SourceRectImpl<DICommand_CopyChannel>
{
};
}
}

// src: PC_PDB_2019 0x1422d7710 (DICommand_CopyChannel::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_CopyChannel* DICommand_CopyChannel_ScalarDeletingDestructor(Scaleform::Render::DICommand_CopyChannel* command, unsigned int flags)
{
    command->~DICommand_CopyChannel();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_CopyChannel_scalar_deleting_dtor

// @f4 0x1422d7a60
namespace ns_Scaleform_Render_DICommand_HitTest_scalar_deleting_dtor {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

template <class C, class B>
struct DICommandImpl : B
{
};

// Further fields are trivially destructible.
struct DICommand_HitTest : DICommandImpl<DICommand_HitTest, DICommand>
{
    Ptr<Image> SecondImage;
};
}
}

// src: PC_PDB_2019 0x1422d7a60 (DICommand_HitTest::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_HitTest* DICommand_HitTest_ScalarDeletingDestructor(Scaleform::Render::DICommand_HitTest* command, unsigned int flags)
{
    command->~DICommand_HitTest();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_HitTest_scalar_deleting_dtor

// @f4 0x1422d7ac0
namespace ns_Scaleform_Render_DICommand_Merge_scalar_deleting_dtor {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_Merge : DICommand_SourceRectImpl<DICommand_Merge>
{
};
}
}

// src: PC_PDB_2019 0x1422d7ac0 (DICommand_Merge::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_Merge* DICommand_Merge_ScalarDeletingDestructor(Scaleform::Render::DICommand_Merge* command, unsigned int flags)
{
    command->~DICommand_Merge();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_Merge_scalar_deleting_dtor

// @f4 0x1422d7bf0
namespace ns_Scaleform_Render_DICommand_PixelDissolve_scalar_deleting_dtor {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

template <class C, class B>
struct DICommandImpl : B
{
};

// Further fields are trivially destructible.
struct DICommand_PixelDissolve : DICommandImpl<DICommand_PixelDissolve, DICommand>
{
    Ptr<DrawableImage> pSource;
};
}
}

// src: PC_PDB_2019 0x1422d7bf0 (DICommand_PixelDissolve::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_PixelDissolve* DICommand_PixelDissolve_ScalarDeletingDestructor(Scaleform::Render::DICommand_PixelDissolve* command, unsigned int flags)
{
    command->~DICommand_PixelDissolve();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_PixelDissolve_scalar_deleting_dtor

// @f4 0x1422d7c50
namespace ns_Scaleform_Render_DICommand_Scroll_scalar_deleting_dtor {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_Scroll : DICommand_SourceRectImpl<DICommand_Scroll>
{
};
}
}

// src: PC_PDB_2019 0x1422d7c50 (DICommand_Scroll::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_Scroll* DICommand_Scroll_ScalarDeletingDestructor(Scaleform::Render::DICommand_Scroll* command, unsigned int flags)
{
    command->~DICommand_Scroll();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_Scroll_scalar_deleting_dtor

// @f4 0x1422d7d50
namespace ns_Scaleform_Render_DICommand_SourceRect_scalar_deleting_dtor {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};
}
}

// src: PC_PDB_2019 0x1422d7d50 (DICommand_SourceRect::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRect* DICommand_SourceRect_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRect* command, unsigned int flags)
{
    command->~DICommand_SourceRect();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRect_scalar_deleting_dtor

// @f4 0x1422d7db0
namespace ns_Scaleform_Render_DICommand_Threshold_scalar_deleting_dtor {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_Threshold : DICommand_SourceRectImpl<DICommand_Threshold>
{
};
}
}

// src: PC_PDB_2019 0x1422d7db0 (DICommand_Threshold::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_Threshold* DICommand_Threshold_ScalarDeletingDestructor(Scaleform::Render::DICommand_Threshold* command, unsigned int flags)
{
    command->~DICommand_Threshold();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_Threshold_scalar_deleting_dtor

// @f4 0x1422d7f40
namespace ns_Scaleform_Render_DrawableImageContext_AddTreeRootToKillList {
// src: PC_PDB_2019 0x1422d7f40
struct CRITICAL_SECTION { char data[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* cs);

namespace Scaleform {

class Mutex
{
public:
    CRITICAL_SECTION cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* m) : pMutex(m) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
    };
};

template <class T, int SID> struct AllocatorLH {};
struct ArrayDefaultPolicy
{
    unsigned __int64 Capacity;
    unsigned __int64 GetCapacity() const { return Capacity; }
};

template <class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    void PushBack(const T& val)
    {
        ResizeNoConstruct(this, Size + 1);
        ::new (&Data[Size - 1]) T(val);
    }
};

namespace Render {

class TreeRoot;

class DrawableImageContext
{
public:
    char pad[0x158];
    Mutex KillListLock;   // +0x158
    ArrayDataBase<TreeRoot*, AllocatorLH<TreeRoot*, 2>, ArrayDefaultPolicy> TreeRootKillList; // +0x180

    void AddTreeRootToKillList(TreeRoot* proot);
};

void DrawableImageContext::AddTreeRootToKillList(TreeRoot* proot)
{
    Mutex::Locker lock(&KillListLock);
    TreeRootKillList.PushBack(proot);
}

} }
}   // namespace ns_Scaleform_Render_DrawableImageContext_AddTreeRootToKillList
