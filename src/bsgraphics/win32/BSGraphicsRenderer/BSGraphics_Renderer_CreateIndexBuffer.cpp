#include "f4_common.h"

// src: PC_PDB_2019 0x141d0d8c0
// BSGraphics::Renderer::CreateIndexBuffer - queues an index buffer creation request.

extern "C" __declspec(thread) unsigned char BSD3DResourceCreator_bCreateBypassHeap;

class BSD3DResourceCreator;

namespace BSGraphics
{
    class Buffer
    {
    };

    class IndexBuffer : public Buffer
    {
    };

    struct BufferCreationRequest
    {
        unsigned char reserved0[8];
        unsigned int TypeToCreate;
        unsigned int DataSize;
        unsigned char bBypassHeap;
        unsigned char reserved1[7];
    };

    struct RendererData
    {
        unsigned char reserved0[8];
        ::BSD3DResourceCreator* D3DResourceCreator;
    };

    class Renderer
    {
        bool bSkipNextPresent;
        unsigned char reserved0[7];
        void* ResetRenderTargets;
        RendererData Data;
    public:
        IndexBuffer* CreateIndexBuffer(unsigned int auiIndexCount, unsigned short const* apIndices);
    };
}

extern "C" BSGraphics::Buffer* BSD3DResourceCreator_AddBufferToCreate(BSD3DResourceCreator* pCreator,
                                              const BSGraphics::BufferCreationRequest& request,
                                              const void* pData);

BSGraphics::IndexBuffer* BSGraphics::Renderer::CreateIndexBuffer(unsigned int auiIndexCount, unsigned short const* apIndices)
{
    BufferCreationRequest bufferCreationRequest;
    bufferCreationRequest.DataSize = auiIndexCount * 2;
    bufferCreationRequest.TypeToCreate = 1;
    bufferCreationRequest.bBypassHeap = BSD3DResourceCreator_bCreateBypassHeap;
    return static_cast<IndexBuffer*>(BSD3DResourceCreator_AddBufferToCreate(Data.D3DResourceCreator, bufferCreationRequest, apIndices));
}
