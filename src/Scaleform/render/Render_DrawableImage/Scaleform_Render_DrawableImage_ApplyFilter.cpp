#include "f4_common.h"
#include <new>
#include <string.h>

extern "C" {
extern void* Scaleform_Render_DICommand_vftable[];
extern void* Scaleform_Render_DICommand_SourceRect_vftable[];
extern void* Scaleform_Render_DICommand_ApplyFilter_vftable[];
bool __fastcall Scaleform_Render_DICommand_ExecuteSWOnAddCommand(const void* cmd, void* img);
void* __fastcall Scaleform_Render_DICommandQueue_allocCommandFromPage(void* queue, size_t size, void* queueField);
void __fastcall Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void* queue);
void __fastcall Scaleform_RefCountImpl_AddRef(void* filter);
void __fastcall Scaleform_RefCountImpl_Release(void* filter);
}

struct LocalSize {
    uint32_t Width;
    uint32_t Height;
};

struct RefCounted {
    virtual void v0() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual LocalSize GetSize() const = 0;
};

struct Rect {
    int32_t v[4];
    __forceinline Rect() {}
    __forceinline Rect(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect(const LocalSize& sz) { v[0] = 0; v[1] = 0; v[2] = (int32_t)sz.Width; v[3] = (int32_t)sz.Height; }
    __forceinline void SetRect(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect(const Rect& o) { SetRect(o.v[0], o.v[1], o.v[2], o.v[3]); }
};

struct Point {
    int32_t x;
    int32_t y;
    __forceinline Point(int32_t a, int32_t b) : x(a), y(b) {}
    __forceinline void SetPoint(int32_t a, int32_t b) { x = a; y = b; }
    __forceinline Point(const Point& o) { SetPoint(o.x, o.y); }
};

struct ContextNotify {
    uint8_t pad00[0x93];
    uint8_t flag93;
};

struct Context {
    uint8_t pad00[0x148];
    ContextNotify* notify;
};

struct DrawableImage : public RefCounted {
    uint8_t pad08[0x34];
    int32_t Width;
    int32_t Height;
    uint8_t pad44[0x0c];
    uint8_t* pCmdQueue;
    uint8_t pad58[0x58];
    Context* pContext;

    template <class C>
    __forceinline void addCommand(const C& cmd) {
        if (pContext && pContext->notify) {
            pContext->notify->flag93 = 1;
        }
        if (!Scaleform_Render_DICommand_ExecuteSWOnAddCommand(&cmd, this)) {
            void* mem = Scaleform_Render_DICommandQueue_allocCommandFromPage(pCmdQueue, sizeof(C), pCmdQueue + 0x70);
            if (mem) {
                new (mem) C(cmd);
            }
            typedef uint8_t (__fastcall *GetCapsFn)(const void*);
            if ((((GetCapsFn)cmd.vtable[3])(&cmd) & 0x10) != 0) {
                Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(pCmdQueue);
            }
        }
    }

    // Queues or executes an ApplyFilter drawable image command applying a Render::Filter to a source region.
    // src: PC_PDB_2019 0x1422d7fe0
    void ApplyFilter(DrawableImage* src, const Rect& srcRect, const Point& dstPt, void* filter);
};

struct Ptr {
    DrawableImage* p;
    __forceinline Ptr(DrawableImage* o) {
        if (o) o->AddRef();
        p = o;
    }
    __forceinline Ptr(const Ptr& other) {
        if (other.p) other.p->AddRef();
        p = other.p;
    }
    __forceinline ~Ptr() {
        if (p) p->Release();
    }
};

struct DICommand {
    void** vtable;
    Ptr pImage;
    __forceinline DICommand(DrawableImage* img) : vtable(Scaleform_Render_DICommand_vftable), pImage(img) {}
    __forceinline DICommand(const DICommand& o) : vtable(Scaleform_Render_DICommand_vftable), pImage(o.pImage) {}
    __forceinline ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
};

struct DICommand_SourceRectBase : public DICommand {
    __forceinline DICommand_SourceRectBase(DrawableImage* img) : DICommand(img) {
        vtable = Scaleform_Render_DICommand_SourceRect_vftable;
    }
    __forceinline DICommand_SourceRectBase(const DICommand_SourceRectBase& o) : DICommand(o) {
        vtable = Scaleform_Render_DICommand_SourceRect_vftable;
    }
};

struct DICommand_SourceRect : public DICommand_SourceRectBase {
    Ptr pSource;
    Rect SourceRect;
    Point DestPoint;
    __forceinline DICommand_SourceRect(DrawableImage* img, DrawableImage* src,
                                           const Rect& r, const Point& pt)
        : DICommand_SourceRectBase(img), pSource(src), SourceRect(r), DestPoint(pt) {}
    __forceinline DICommand_SourceRect(const DICommand_SourceRect& o)
        : DICommand_SourceRectBase(o), pSource(o.pSource), SourceRect(o.SourceRect), DestPoint(o.DestPoint) {}
};

struct DICommand_DerivedBase : public DICommand_SourceRect {
    __forceinline DICommand_DerivedBase(DrawableImage* img, DrawableImage* src,
                                            const Rect& r, const Point& pt)
        : DICommand_SourceRect(img, src, r, pt) {
        vtable = Scaleform_Render_DICommand_ApplyFilter_vftable;
    }
    __forceinline DICommand_DerivedBase(const DICommand_DerivedBase& o)
        : DICommand_SourceRect(o) {
        vtable = Scaleform_Render_DICommand_ApplyFilter_vftable;
    }
};

struct FilterPtr {
    void* p;
    __forceinline FilterPtr(void* o) {
        if (o) Scaleform_RefCountImpl_AddRef(o);
        p = o;
    }
    __forceinline FilterPtr(const FilterPtr& other) {
        if (other.p) Scaleform_RefCountImpl_AddRef(other.p);
        p = other.p;
    }
    __forceinline ~FilterPtr() {
        if (p) Scaleform_RefCountImpl_Release(p);
    }
};

struct DICommand_ApplyFilter : public DICommand_DerivedBase {
    FilterPtr pFilter;

    __forceinline DICommand_ApplyFilter(DrawableImage* img, DrawableImage* src,
                                            const Rect& r, const Point& pt, void* filter)
        : DICommand_DerivedBase(img, src, r, pt), pFilter(filter) {}
    __forceinline DICommand_ApplyFilter(const DICommand_ApplyFilter& o)
        : DICommand_DerivedBase(o), pFilter(o.pFilter) {}
};

void DrawableImage::ApplyFilter(DrawableImage* src, const Rect& srcRect, const Point& dstPt, void* filter) {
    addCommand(DICommand_ApplyFilter(this, src, srcRect, dstPt, filter));
}
