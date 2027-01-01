#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#ifndef NDEBUG
#define NDEBUG
#endif
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiAVObject.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <DirectXPackedVector.h>
#include <new>
#include "NiExtraData.h"
#include "types/NiTimeController.h"
#include "types/NiNode.h"
#include "types/NiCollisionObject.h"
#include "types/NiAlphaProperty.h"
#include "types/BSShaderProperty.h"
#include "types/NiSkinInstance.h"

class BSTriShape;

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->QBuffer()) {
            this->Deallocate();
            this->size = 0;
        }
    }

    T* Data() { return static_cast<T*>(this->QBuffer()); }

    void Add(const T& item) {
        uint32_t index = this->AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this),
                                                this->QAllocSize(), sizeof(T));
        new (Data() + index) T(item);
    }
};

namespace BSGraphics {
    class TriShape;
    class Buffer;
    class TriShapeDataAccess {
    public:
        void* pQuery;
        void* pBuffer;
        Buffer* pVB;
        Buffer* pIB;
        uint32_t uiVBSize;
        unsigned char* pData;
        const uint16_t* pIndices;

        const uint16_t* GetIndices() const {
            return pQuery ? reinterpret_cast<const uint16_t*>(pData + uiVBSize) : pIndices;
        }
    };

    class Renderer {
    public:
        void ReleaseTriShapeDataAccess(TriShapeDataAccess* access);
    };

    extern Renderer gRenderer;

    namespace Utility {
        TriShapeDataAccess* GetTriShapeDataAccess(BSTriShape* shape, bool readOnly);
    }
}

static_assert(sizeof(NiAVObject) == 288, "NiAVObject layout");

class BSGeometry : public NiAVObject {
public:
    uint64_t GetVertexDesc() const;

    enum PositionFormat { Half4, Float4 };

    PositionFormat GetPositionFormat() const {
        const uint64_t position = 1ull << 44;
        const uint64_t fullPrecision = 1ull << 54;
        const uint64_t mask = position | fullPrecision;
        const uint64_t format = GetVertexDesc() & mask;
        return format == mask || format == 0 ? Float4 : Half4;
    }

    // The low nibble stores the vertex stride in four-byte units.
    uint32_t GetVertexStride() const { return static_cast<uint32_t>((vertexDesc << 2) & 0x3c); }

    NiPoint3 m_kModelBoundCenter;
    float m_fModelBoundRadius;
    NiAlphaProperty* m_spAlphaProperty;
    BSShaderProperty* m_spShaderProperty;
    NiSkinInstance* m_spSkinInstance;
    BSGraphics::TriShape* pRendererData;
    uint64_t vertexDesc;
    uint8_t ucType;
    bool bRegistered;
    uint16_t usUnknown15A;
    uint32_t uiUnknown15C;
};

class BSTriShape : public BSGeometry {
public:
    uint32_t TriangleCount;
    uint16_t VertexCount;
};

namespace BSVisit {
    enum BSVisitControl : int;
    template<class Visitor>
    BSVisitControl TraverseScenegraphAVObjects(NiAVObject* root, Visitor& visitor);
}

struct FlexExtAsset;
extern "C" FlexExtAsset* flexExtCreateRigidFromMesh(const float* vertices, int vertexCount,
                                                   const int* indices, int indexCount, float spacing,
                                                   float expand);
extern float NVFlex_radius;

namespace NVFlex {
    struct CollectMeshes {
        BSTArray<BSTriShape*> meshes;
    };

    // src: PC_PDB_2019 0x14025f0f0
    FlexExtAsset* ConvertMeshToFlexAsset(NiAVObject* root, float scale, float particleSpacingScale, const char* path)
    {
        using namespace DirectX;
        using namespace DirectX::PackedVector;
        BSTArray<NiPoint3> positions;
        BSTArray<int> indices;
        CollectMeshes visitor;
        BSVisit::TraverseScenegraphAVObjects(root, visitor);
        for (uint32_t i = 0; i < visitor.meshes.size; ++i) {
            BSTriShape* pgeom = visitor.meshes.Data()[i];
            const bool b32bitPositions = pgeom->GetPositionFormat() == BSGeometry::Float4;
            if (!pgeom->pRendererData)
                continue;

            const uint32_t startIndex = positions.size;
            BSGraphics::TriShapeDataAccess* pda = BSGraphics::Utility::GetTriShapeDataAccess(pgeom, true);
            const uint32_t stride = pgeom->GetVertexStride();
            const unsigned char* pbuf = pda->pData;
            const unsigned char* pvertsend = pbuf + pgeom->VertexCount * stride;
            // Q14: Parallel vertex pointers preserve the induction-variable +4 offset bias.
            const unsigned char* floatVertex = pbuf;
            const unsigned char* halfVertex = pbuf;
            for (; halfVertex != pvertsend; floatVertex += stride, halfVertex += stride) {
                const XMVECTOR position = b32bitPositions
                    ? XMLoadFloat4(reinterpret_cast<const XMFLOAT4*>(floatVertex))
                    : XMLoadHalf4(reinterpret_cast<const XMHALF4*>(halfVertex));
                positions.Add(NiPoint3A(position) * scale);
            }

            const uint16_t* pidata = pda->GetIndices();
            const uint32_t numIndices = 3 * pgeom->TriangleCount;
            for (uint32_t j = 0; j < numIndices; ++j)
                indices.Add(startIndex + pidata[j]);
            BSGraphics::gRenderer.ReleaseTriShapeDataAccess(pda);
        }

        if (positions.size)
            return flexExtCreateRigidFromMesh(&positions.Data()->x, positions.size, indices.Data(),
                                              indices.size, NVFlex_radius * particleSpacingScale * 0.75f, 0.0f);
        return nullptr;
    }
}
