// Scaleform::Render::D3D1x::MeshBuffer: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_Render_MeshBuffer.h"

struct ID3D11Device;
struct ID3D11DeviceContext;

namespace Scaleform { namespace Render { namespace D3D1x {
class MeshBuffer : public Scaleform::Render::MeshBuffer
{
public:
    // src: PC_PDB_2019
    enum BufferType
    {
        Buffer_Vertex,
        Buffer_Index,
    };

    virtual ~MeshBuffer();
    virtual bool allocBuffer(ID3D11Device *);
    virtual bool DoLock(ID3D11DeviceContext *);
    virtual void Unlock(ID3D11DeviceContext *);
    virtual int GetBufferType() const;
};
}}}   // namespace Scaleform::Render::D3D1x
