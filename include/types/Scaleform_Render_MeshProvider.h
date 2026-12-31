// Scaleform::Render::MeshProvider: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { namespace Render { class FillData; class MeshBase; struct StrokeGenerator; struct ToleranceParams; class VertexOutput; }}

namespace Scaleform { namespace Render {
class MeshProvider
{
public:
    virtual ~MeshProvider();
    virtual void AddRef();
    virtual void Release();
    virtual bool GetData(Scaleform::Render::MeshBase *, Scaleform::Render::VertexOutput *, unsigned int);
    virtual void OnEvict(Scaleform::Render::MeshBase *);
    virtual void *GetIdentityBounds(void *) const;   // returns Scaleform::Render::Rect<float>
    virtual void *GetBounds(void *, void *) const;   // returns Scaleform::Render::Rect<float>; const Scaleform::Render::Matrix2x4<float> &
    virtual void *GetCorrectBounds(void *, void *, float, Scaleform::Render::StrokeGenerator *, const Scaleform::Render::ToleranceParams *) const;   // returns Scaleform::Render::Rect<float>; const Scaleform::Render::Matrix2x4<float> &
    virtual bool HitTestShape(void *, float, float, float, Scaleform::Render::StrokeGenerator *, const Scaleform::Render::ToleranceParams *) const;   // const Scaleform::Render::Matrix2x4<float> &
    virtual unsigned int GetLayerCount() const;
    virtual unsigned int GetFillCount(unsigned int, unsigned int) const;
    virtual void GetFillData(Scaleform::Render::FillData *, unsigned int, unsigned int, unsigned int);
    virtual void GetFillMatrix(Scaleform::Render::MeshBase *, void *, unsigned int, unsigned int, unsigned int);   // Scaleform::Render::Matrix2x4<float> *
    virtual bool IsValid() const;
};
}}   // namespace Scaleform::Render
