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

struct Size_1422d7fe0 {
    uint32_t Width;
    uint32_t Height;
};

struct RefCounted_1422d7fe0 {
    virtual void v0() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual Size_1422d7fe0 GetSize() const = 0;
};

struct Rect_1422d7fe0 {
    int32_t v[4];
    __forceinline Rect_1422d7fe0() {}
    __forceinline Rect_1422d7fe0(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422d7fe0(const Size_1422d7fe0& sz) { v[0] = 0; v[1] = 0; v[2] = (int32_t)sz.Width; v[3] = (int32_t)sz.Height; }
    __forceinline void SetRect(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422d7fe0(const Rect_1422d7fe0& o) { SetRect(o.v[0], o.v[1], o.v[2], o.v[3]); }
};

struct Point_1422d7fe0 {
    int32_t x;
    int32_t y;
    __forceinline Point_1422d7fe0(int32_t a, int32_t b) : x(a), y(b) {}
    __forceinline void SetPoint(int32_t a, int32_t b) { x = a; y = b; }
    __forceinline Point_1422d7fe0(const Point_1422d7fe0& o) { SetPoint(o.x, o.y); }
};

struct ContextNotify_1422d7fe0 {
    uint8_t pad00[0x93];
    uint8_t flag93;
};

struct Context_1422d7fe0 {
    uint8_t pad00[0x148];
    ContextNotify_1422d7fe0* notify;
};

struct DrawableImage_1422d7fe0 : public RefCounted_1422d7fe0 {
    uint8_t pad08[0x34];
    int32_t Width;
    int32_t Height;
    uint8_t pad44[0x0c];
    uint8_t* pCmdQueue;
    uint8_t pad58[0x58];
    Context_1422d7fe0* pContext;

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
    void ApplyFilter(DrawableImage_1422d7fe0* src, const Rect_1422d7fe0& srcRect, const Point_1422d7fe0& dstPt, void* filter);
};

struct Ptr_1422d7fe0 {
    DrawableImage_1422d7fe0* p;
    __forceinline Ptr_1422d7fe0(DrawableImage_1422d7fe0* o) {
        if (o) o->AddRef();
        p = o;
    }
    __forceinline Ptr_1422d7fe0(const Ptr_1422d7fe0& other) {
        if (other.p) other.p->AddRef();
        p = other.p;
    }
    __forceinline ~Ptr_1422d7fe0() {
        if (p) p->Release();
    }
};

struct DICommand_1422d7fe0 {
    void** vtable;
    Ptr_1422d7fe0 pImage;
    __forceinline DICommand_1422d7fe0(DrawableImage_1422d7fe0* img) : vtable(Scaleform_Render_DICommand_vftable), pImage(img) {}
    __forceinline DICommand_1422d7fe0(const DICommand_1422d7fe0& o) : vtable(Scaleform_Render_DICommand_vftable), pImage(o.pImage) {}
    __forceinline ~DICommand_1422d7fe0() { vtable = Scaleform_Render_DICommand_vftable; }
};

struct DICommand_SourceRectBase_1422d7fe0 : public DICommand_1422d7fe0 {
    __forceinline DICommand_SourceRectBase_1422d7fe0(DrawableImage_1422d7fe0* img) : DICommand_1422d7fe0(img) {
        vtable = Scaleform_Render_DICommand_SourceRect_vftable;
    }
    __forceinline DICommand_SourceRectBase_1422d7fe0(const DICommand_SourceRectBase_1422d7fe0& o) : DICommand_1422d7fe0(o) {
        vtable = Scaleform_Render_DICommand_SourceRect_vftable;
    }
};

struct DICommand_SourceRect_1422d7fe0 : public DICommand_SourceRectBase_1422d7fe0 {
    Ptr_1422d7fe0 pSource;
    Rect_1422d7fe0 SourceRect;
    Point_1422d7fe0 DestPoint;
    __forceinline DICommand_SourceRect_1422d7fe0(DrawableImage_1422d7fe0* img, DrawableImage_1422d7fe0* src,
                                           const Rect_1422d7fe0& r, const Point_1422d7fe0& pt)
        : DICommand_SourceRectBase_1422d7fe0(img), pSource(src), SourceRect(r), DestPoint(pt) {}
    __forceinline DICommand_SourceRect_1422d7fe0(const DICommand_SourceRect_1422d7fe0& o)
        : DICommand_SourceRectBase_1422d7fe0(o), pSource(o.pSource), SourceRect(o.SourceRect), DestPoint(o.DestPoint) {}
};

struct DICommand_DerivedBase_1422d7fe0 : public DICommand_SourceRect_1422d7fe0 {
    __forceinline DICommand_DerivedBase_1422d7fe0(DrawableImage_1422d7fe0* img, DrawableImage_1422d7fe0* src,
                                            const Rect_1422d7fe0& r, const Point_1422d7fe0& pt)
        : DICommand_SourceRect_1422d7fe0(img, src, r, pt) {
        vtable = Scaleform_Render_DICommand_ApplyFilter_vftable;
    }
    __forceinline DICommand_DerivedBase_1422d7fe0(const DICommand_DerivedBase_1422d7fe0& o)
        : DICommand_SourceRect_1422d7fe0(o) {
        vtable = Scaleform_Render_DICommand_ApplyFilter_vftable;
    }
};

struct FilterPtr_1422d7fe0 {
    void* p;
    __forceinline FilterPtr_1422d7fe0(void* o) {
        if (o) Scaleform_RefCountImpl_AddRef(o);
        p = o;
    }
    __forceinline FilterPtr_1422d7fe0(const FilterPtr_1422d7fe0& other) {
        if (other.p) Scaleform_RefCountImpl_AddRef(other.p);
        p = other.p;
    }
    __forceinline ~FilterPtr_1422d7fe0() {
        if (p) Scaleform_RefCountImpl_Release(p);
    }
};

struct DICommand_ApplyFilter_1422d7fe0 : public DICommand_DerivedBase_1422d7fe0 {
    FilterPtr_1422d7fe0 pFilter;

    __forceinline DICommand_ApplyFilter_1422d7fe0(DrawableImage_1422d7fe0* img, DrawableImage_1422d7fe0* src,
                                            const Rect_1422d7fe0& r, const Point_1422d7fe0& pt, void* filter)
        : DICommand_DerivedBase_1422d7fe0(img, src, r, pt), pFilter(filter) {}
    __forceinline DICommand_ApplyFilter_1422d7fe0(const DICommand_ApplyFilter_1422d7fe0& o)
        : DICommand_DerivedBase_1422d7fe0(o), pFilter(o.pFilter) {}
};

void DrawableImage_1422d7fe0::ApplyFilter(DrawableImage_1422d7fe0* src, const Rect_1422d7fe0& srcRect, const Point_1422d7fe0& dstPt, void* filter) {
    addCommand(DICommand_ApplyFilter_1422d7fe0(this, src, srcRect, dstPt, filter));
}
