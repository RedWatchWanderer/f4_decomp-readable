// Scaleform::Render::HAL: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { namespace Render { class BeginDisplayData; class BlendPrimitive; class CacheablePrimitive; class ComplexMesh; class Cxform; struct DICommand; class FilterPrimitive; struct HALInitParams; class MaskPrimitive; class MeshCache; class Primitive; class PrimitiveBatch; class PrimitiveFill; struct PrimitiveFillData; class RQCacheInterface; class RenderBufferManager; class RenderEvent; class RenderQueueItem; class RenderQueueProcessor; class RenderSync; class RenderTarget; class Renderer2DImpl; class StereoImplBase; class Texture; class TextureManager; struct VertexFormat; }}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl { class HMatrix; }}}

namespace Scaleform { namespace Render {
class HAL
{
public:
    virtual ~HAL();
    virtual bool initHAL(const Scaleform::Render::HALInitParams &);
    virtual void initMatrices();
    virtual bool shutdownHAL();
    virtual bool IsInitialized() const;
    virtual bool BeginFrame();
    virtual void EndFrame();
    virtual void FinishFrame();
    virtual void Flush();
    virtual bool BeginScene();
    virtual bool EndScene();
    virtual void beginDisplay(Scaleform::Render::BeginDisplayData *);
    virtual void endDisplay();
    virtual void SetUserMatrix(void *);   // const Scaleform::Render::Matrix2x4<float> &
    virtual void SetUserMatrix(void *, void *);   // const Scaleform::Render::Matrix2x4<float> &; const Scaleform::Render::Matrix2x4<float> &
    virtual void CalcHWViewMatrix(unsigned int, void *, void *, int, int);   // Scaleform::Render::Matrix2x4<float> *; const Scaleform::Render::Rect<int> &
    virtual void *GetOrientationMatrix(void *) const;   // returns Scaleform::Render::Matrix2x4<float>
    virtual void updateViewport();
    virtual void clearSolidRectangle(void *, void *, bool);   // const Scaleform::Render::Rect<int> &; Scaleform::Render::Color by value
    virtual Scaleform::Render::RenderBufferManager *GetRenderBufferManager() const;
    virtual Scaleform::Render::RenderTarget *GetDefaultRenderTarget();
    virtual Scaleform::Render::RenderTarget *CreateRenderTarget(Scaleform::Render::Texture *, bool);
    virtual Scaleform::Render::RenderTarget *CreateTempRenderTarget(void *, bool);   // const Scaleform::Render::Size<unsigned long> &
    virtual bool SetRenderTarget(Scaleform::Render::RenderTarget *, bool);
    virtual void PushRenderTarget(void *, Scaleform::Render::RenderTarget *, unsigned int, void *);   // const Scaleform::Render::Rect<float> &; Scaleform::Render::Color by value
    virtual void PopRenderTarget(unsigned int);
    virtual bool createDefaultRenderBuffer();
    virtual void destroyRenderBuffers();
    virtual Scaleform::Render::PrimitiveFill *CreatePrimitiveFill(const Scaleform::Render::PrimitiveFillData &);
    virtual bool IsPrepassRequired() const;
    virtual void SetDisplayPass(int);
    virtual int GetDisplayPass() const;
    virtual void DrawBundleEntries(void *, Scaleform::Render::Renderer2DImpl *);   // Scaleform::Render::BundleIterator by value
    virtual void Draw(const Scaleform::Render::RenderQueueItem &);
    virtual void DrawProcessedPrimitive(Scaleform::Render::Primitive *, Scaleform::Render::PrimitiveBatch *, Scaleform::Render::PrimitiveBatch *);
    virtual void DrawProcessedComplexMeshes(Scaleform::Render::ComplexMesh *, void *);   // const Scaleform::Render::StrideArray<Scaleform::Render::MatrixPoolImpl::HMatrix> &
    virtual void PushMask_BeginSubmit(Scaleform::Render::MaskPrimitive *);
    virtual void EndMaskSubmit();
    virtual void PopMask();
    virtual void PushBlendMode(Scaleform::Render::BlendPrimitive *);
    virtual void PopBlendMode();
    virtual void applyBlendModeEnable(bool);
    virtual void applyBlendModeImpl(int, bool, bool);
    virtual void applyBlendModeEnableImpl(bool);
    virtual bool shouldRenderTargetBlend(const Scaleform::Render::BlendPrimitive *) const;
    virtual bool IsRasterModeSupported(int) const;
    virtual void PrepareCacheable(Scaleform::Render::CacheablePrimitive *, bool);
    virtual void PushFilters(Scaleform::Render::FilterPrimitive *);
    virtual void PopFilters();
    virtual void drawUncachedFilter(void *);   // const Scaleform::Render::HAL::FilterStackEntry &
    virtual void drawCachedFilter(Scaleform::Render::FilterPrimitive *);
    virtual unsigned int DrawableCommandGetFlags(const Scaleform::Render::DICommand *) const;
    virtual void DrawableCxform(Scaleform::Render::Texture **, void *, const Scaleform::Render::Cxform *);   // const Scaleform::Render::Matrix2x4<float> *
    virtual void DrawableCompare(Scaleform::Render::Texture **, void *);   // const Scaleform::Render::Matrix2x4<float> *
    virtual void DrawableCopyChannel(Scaleform::Render::Texture **, void *, void *);   // const Scaleform::Render::Matrix2x4<float> *; const Scaleform::Render::Matrix4x4<float> *
    virtual void DrawableMerge(Scaleform::Render::Texture **, void *, void *);   // const Scaleform::Render::Matrix2x4<float> *; const Scaleform::Render::Matrix4x4<float> *
    virtual void DrawableCopyPixels(Scaleform::Render::Texture **, void *, void *, bool, bool);   // const Scaleform::Render::Matrix2x4<float> *; const Scaleform::Render::Matrix2x4<float> &
    virtual void DrawablePaletteMap(Scaleform::Render::Texture **, void *, void *, unsigned int, const unsigned long *);   // const Scaleform::Render::Matrix2x4<float> *; const Scaleform::Render::Matrix2x4<float> &
    virtual void DrawableCopyback(Scaleform::Render::Texture *, void *, void *, unsigned int);   // const Scaleform::Render::Matrix2x4<float> &; const Scaleform::Render::Matrix2x4<float> &
    virtual void GetStats(void *, bool);   // Scaleform::Render::HAL::Stats *
    virtual Scaleform::Render::RenderEvent &GetEvent(int);
    virtual Scaleform::Render::TextureManager *GetTextureManager() const;
    virtual Scaleform::Render::MeshCache &GetMeshCache();
    virtual Scaleform::Render::RQCacheInterface &GetRQCacheInterface();
    virtual Scaleform::Render::RenderQueueProcessor &GetRQProcessor();
    virtual Scaleform::Render::RenderSync *GetRenderSync();
    virtual void MapVertexFormat(int, const Scaleform::Render::VertexFormat *, const Scaleform::Render::VertexFormat **, const Scaleform::Render::VertexFormat **, const Scaleform::Render::VertexFormat **, unsigned int);
    virtual unsigned int GetMaximumBatchCount(Scaleform::Render::Primitive *);
    virtual void SetStereoImpl(Scaleform::Render::StereoImplBase *);
    virtual void SetStereoParams(void *);   // Scaleform::Render::StereoParams by value
    virtual void SetStereoDisplay(int, bool);
    virtual float GetViewportScaling() const;
    virtual void PushUserData(void *);   // const Scaleform::Render::UserDataState::Data *
    virtual void PopUserData();
    virtual bool shouldRenderFilters(const Scaleform::Render::FilterPrimitive *) const;
    virtual void drawScreenQuad();
    virtual void profilerApplyUniform(int, unsigned int, float *);
    virtual void profilerDrawCacheablePrimArea(const Scaleform::Render::CacheablePrimitive *);
    virtual void applyDepthStencilMode(int, unsigned int);
    virtual bool checkDepthStencilBufferCaps();
    virtual void drawMaskClearRectangles(const Scaleform::Render::MatrixPoolImpl::HMatrix *, unsigned __int64);
    virtual void drawMaskClearRectangles(void *, unsigned __int64);   // const Scaleform::Render::Matrix2x4<float> *
    virtual void beginMaskDisplay();
    virtual void endMaskDisplay();
    virtual void applyRasterModeImpl(int);
};
}}   // namespace Scaleform::Render
