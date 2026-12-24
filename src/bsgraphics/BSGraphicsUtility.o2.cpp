// Functions of bsgraphics/BSGraphicsUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <string.h>
#include <emmintrin.h>
#include "NiObject.h"
#include "NiRefObject.h"

// @f4 0x141d2a020
namespace ns_BSGraphics_Utility_GetSSFMetadataFilename {
// src: PC_PDB_2019 0x141d2a020
extern const char* pstartPrefix_BSGraphicsUtility; // pstartPrefix ("meshes\\")

template <unsigned int N> class BSStaticStringT
{
public:
    BSStaticStringT() : pString(0), uiLength(0) {}
    ~BSStaticStringT() { uiLength = 0; }
    const char* c_str() const { return pString ? pString : ""; }
    char cBuffer[N];
    const char* pString;     // +0x108
    unsigned int uiLength;   // +0x110
};

namespace FilePathUtilities
{
    bool SplitExt(const char* apPath, BSStaticStringT<260>& arBase, BSStaticStringT<260>& arExt);
}

const char* BSstristr(const char* apString, const char* apSubString);
int FormatTextBuffer(char* apBuffer, unsigned __int64 auiBufferSize, const char* apFormat, ...); // BSsprintf

namespace BSGraphics { namespace Utility {

void GetSSFMetadataFilename(const char* apNIFName, char* apSSFBuffer, unsigned __int64 auiBufferSize)
{
    BSStaticStringT<260> kBase;
    BSStaticStringT<260> kExt;
    FilePathUtilities::SplitExt(apNIFName, kBase, kExt);
    const char* pName = kBase.c_str();
    const char* pPrefix = "";
    const char* pFound = BSstristr(pName, pstartPrefix_BSGraphicsUtility);
    pName = pFound ? pFound : pName;
    pPrefix = !pFound ? "meshes\\" : pPrefix;
    FormatTextBuffer(apSSFBuffer, auiBufferSize, "%s%s.ssf", pPrefix, pName);
}

} }
}   // namespace ns_BSGraphics_Utility_GetSSFMetadataFilename

// @f4 0x141d2a2f0
namespace ns_BSGraphics_Utility_LoadSSFMetadata_char_Json_Value {
namespace BSResource {
class Location;
}

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual size_t DoRead(void* apBuffer, size_t auiBytes);   // slot 0x28/8

    size_t Read(void* apBuffer, size_t auiBytes)
    {
        size_t uiBytesRead = DoRead(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiBytesRead;
        return uiBytesRead;
    }

    size_t m_uiAbsoluteCurrentPos;   // 0x08
};

class BSResourceNiBinaryStream : public NiBinaryStream {
public:
    BSResourceNiBinaryStream(const char* apName, bool abWrite, BSResource::Location* apLocation, bool abUnk);
    virtual ~BSResourceNiBinaryStream();
    unsigned int GetSize() const;

    char pad10[0x30 - 0x10];
};

class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t auiSize, size_t auiAlignment);
        ~AutoScrapBuffer();
        void* GetPtr() const { return pData; }

    private:
        void* pData;
    };
};

namespace Json {
class Value;

class Reader {
public:
    Reader();
    ~Reader();
    bool parse(const char* beginDoc, const char* endDoc, Value& root, bool collectComments);

    char data[0xc0];
};
}

namespace BSGraphics {
namespace Utility {

bool LoadSSFMetadata(const char* apSSFName, Json::Value& arOutJSONRoot);

// src: PC_PDB_2019 0x141d2a2f0
bool LoadSSFMetadata(const char* apSSFName, Json::Value& arOutJSONRoot)
{
    bool bresult = false;
    if (apSSFName && *apSSFName) {
        BSResourceNiBinaryStream stream(apSSFName, false, 0, false);
        unsigned int uiSize = stream.GetSize();
        if (uiSize) {
            MemoryManager::AutoScrapBuffer buffer(uiSize + 1, 8);
            char* pbuffer = static_cast<char*>(buffer.GetPtr());
            stream.Read(pbuffer, stream.GetSize());
            pbuffer[uiSize] = 0;
            for (unsigned int i = 0; i < uiSize; ++i) {
                if (pbuffer[i] == '\\' && pbuffer[i + 1] != '\\')
                    pbuffer[i] = '/';
            }
            Json::Reader reader;
            const char* pend = strrchr(pbuffer, '}');
            if (pend && reader.parse(pbuffer, pend + 1, arOutJSONRoot, false))
                bresult = true;
        }
    }
    return bresult;
}

}
}
}   // namespace ns_BSGraphics_Utility_LoadSSFMetadata_char_Json_Value

// @f4 0x141d2a7f0
namespace ns_BSGraphics_Utility_ApplySkinningToGeometry_BSTriShape_NiPoint3_NiPoint3_BSGraphics_TriShapeDataAccess {
class ScrapHeap {
public:
  void *Allocate(uint64_t aSize, uint64_t aAlignment);
  void Deallocate(void *apMem);
};
class MemoryManager {
public:
  static void UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
  ScrapHeap *GetThreadScrapHeap();
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager &GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return *reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}

inline void XMStoreFloat3(NiPoint3 *pDestination, const __m128 &V) {
  __m128 T1 = _mm_shuffle_ps(V, V, _MM_SHUFFLE(1, 1, 1, 1));
  __m128 T2 = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
  _mm_store_ss(&pDestination->x, V);
  _mm_store_ss(&pDestination->y, T1);
  _mm_store_ss(&pDestination->z, T2);
}

class BSTriShape {
public:
  char pad000[0x164];
  unsigned short usVertexCount;
};
namespace BSGraphics {
class TriShapeDataAccess;
namespace Utility {
void ApplySkinningToGeometry(BSTriShape *apTriShape, __m128 *apVerticesOut, __m128 *apNormalsOut,
                             TriShapeDataAccess *apTriShapeDataAccess);
void ApplySkinningToGeometry(BSTriShape *apTriShape, NiPoint3 *apVerticesOut, NiPoint3 *apNormalsOut,
                             TriShapeDataAccess *apTriShapeDataAccess);
}
}
// src: PC_PDB_2019 0x141d2a7f0
void BSGraphics::Utility::ApplySkinningToGeometry(BSTriShape *apTriShape, NiPoint3 *apVerticesOut,
                                                  NiPoint3 *apNormalsOut,
                                                  TriShapeDataAccess *apTriShapeDataAccess) {
  unsigned int uiVertexCount = apTriShape->usVertexCount;
  __m128 *pVertices = static_cast<__m128 *>(
      GetMemoryManager().GetThreadScrapHeap()->Allocate(uiVertexCount * sizeof(__m128), 16));
  __m128 *pNormals = 0;
  if (apNormalsOut)
    pNormals = static_cast<__m128 *>(
        GetMemoryManager().GetThreadScrapHeap()->Allocate(uiVertexCount * sizeof(__m128), 16));
  ApplySkinningToGeometry(apTriShape, pVertices, pNormals, apTriShapeDataAccess);
  for (unsigned int i = 0; i < uiVertexCount; ++i) {
    XMStoreFloat3(&apVerticesOut[i], pVertices[i]);
    if (apNormalsOut)
      XMStoreFloat3(&apNormalsOut[i], pNormals[i]);
  }
  GetMemoryManager().GetThreadScrapHeap()->Deallocate(pVertices);
  GetMemoryManager().GetThreadScrapHeap()->Deallocate(pNormals);
}
}   // namespace ns_BSGraphics_Utility_ApplySkinningToGeometry_BSTriShape_NiPoint3_NiPoint3_BSGraphics_TriShapeDataAccess

// @f4 0x141d2c2a0
namespace ns_BSGraphics_Utility_GetTriShapeDataAccess {
extern unsigned char BSGraphics_gRenderer[];
void BSGraphics_Renderer_GetTriShapeDataAccess_BSGraphics_TriShape_bool(void*, void*, bool);
void BSGraphics_Renderer_GetDynamicTriShapeStaticDataAccess(void*, void*, bool);

struct Owner
{
    uint8_t pad0[0x148];
    void* subobject;
    uint8_t pad150[0x8];
    uint8_t state;
};

void BSGraphics_Utility_GetTriShapeDataAccess(Owner* owner, bool flag)
{
    if (owner->state != 4)
    {
        BSGraphics_Renderer_GetTriShapeDataAccess_BSGraphics_TriShape_bool(BSGraphics_gRenderer, owner->subobject, flag);
        return;
    }
    BSGraphics_Renderer_GetDynamicTriShapeStaticDataAccess(BSGraphics_gRenderer, owner->subobject, flag);
}
}   // namespace ns_BSGraphics_Utility_GetTriShapeDataAccess

// @f4 0x141d2c2d0
namespace ns_BSGraphics_Utility_UndoCombinations {
struct BSFixedString {
    BSFixedString(const char* text);
    ~BSFixedString();
    const char* QString() const;
    void* data;
};
struct NiAVObject;

struct NiNode {
    virtual void virtual00();
    virtual void virtual01();
    virtual void virtual02();
    virtual void virtual03();
    virtual void virtual04();
    virtual void virtual05();
    virtual void virtual06();
    virtual void virtual07();
    virtual void virtual08();
    virtual void virtual09();
    virtual void virtual0a();
    virtual void virtual0b();
    virtual void virtual0c();
    virtual void virtual0d();
    virtual void virtual0e();
    virtual void virtual0f();
    virtual void virtual10();
    virtual void virtual11();
    virtual void virtual12();
    virtual void virtual13();
    virtual void virtual14();
    virtual void virtual15();
    virtual void virtual16();
    virtual void virtual17();
    virtual void virtual18();
    virtual void virtual19();
    virtual void virtual1a();
    virtual void virtual1b();
    virtual void virtual1c();
    virtual void virtual1d();
    virtual void virtual1e();
    virtual void virtual1f();
    virtual void virtual20();
    virtual void virtual21();
    virtual void virtual22();
    virtual void virtual23();
    virtual void virtual24();
    virtual void virtual25();
    virtual void virtual26();
    virtual void virtual27();
    virtual void virtual28();
    virtual void virtual29();
    virtual void virtual2a();
    virtual void virtual2b();
    virtual void virtual2c();
    virtual void virtual2d();
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    virtual void virtual2f();
    virtual void virtual30();
    virtual void virtual31();
    virtual void virtual32();
    virtual void virtual33();
    virtual void virtual34();
    virtual void virtual35();
    virtual void virtual36();
    virtual void virtual37();
    virtual void virtual38();
    virtual void virtual39();
    virtual void virtual3a();
    virtual void virtual3b();
    virtual void virtual3c();
    virtual void DetachChild_2(NiAVObject* child);
    void* field08;
    BSFixedString m_kName;
};

struct StaticString10 {
    char buffer[10];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};
struct StaticString128;
bool BSStringT_char_128_FixedLengthMemoryManagementPol_Set(StaticString128* str, const char* source, size_t count);
struct StaticString128 {
    char buffer[128];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
    StaticString128(const char* text) : pString(0), sLen(0), sMaxLen(0) { BSStringT_char_128_FixedLengthMemoryManagementPol_Set(this, text, 0); }
    ~StaticString128() { sLen = 0; }
};
struct UncullFunctor {};

extern const char string_2[];
extern const char string_1965[];
extern const unsigned char BSGraphics_Utility_UndoCombinations_data[];
StaticString128* BSStringT_char_128_FixedLengthMemoryManagementPol_operator_add_assign(StaticString128* str, const char* suffix);
unsigned int BSVisit_TraverseScenegraphGeometries_lambda_18debf14(NiAVObject* node, UncullFunctor* visitor);

namespace BSGraphics { namespace Utility {
void UndoCombinations(NiNode* apNode);
}}

// src: PC_PDB_2019 0x141d2c2d0
void BSGraphics::Utility::UndoCombinations(NiNode* apNode)
{
    UncullFunctor funcUncullTriShapes;
    {
        StaticString128 scombinedName(apNode->m_kName.QString());

        StaticString10 combined;
        combined.sLen = 0;
        combined.sMaxLen = 10;
        combined.pString = combined.buffer;
        if (BSGraphics_Utility_UndoCombinations_data <= (const unsigned char*)combined.buffer || (const unsigned char*)combined.buffer + 8 <= (const unsigned char*)string_1965)
            memcpy_s(combined.buffer, 8, string_1965, 8);
        else
            memmove_s(combined.buffer, 8, string_1965, 8);
        combined.pString[8] = 0;
        combined.sLen = 8;

        const char* suffix = string_2;
        if (combined.pString != 0)
            suffix = combined.pString;
        BSStringT_char_128_FixedLengthMemoryManagementPol_operator_add_assign(&scombinedName, suffix);

        const char* combinedText = string_2;
        if (scombinedName.pString != 0)
            combinedText = scombinedName.pString;

        NiAVObject* pCombined = apNode->GetObjectByName(BSFixedString(combinedText));
        if (pCombined != 0)
            apNode->DetachChild_2(pCombined);

    }
    BSVisit_TraverseScenegraphGeometries_lambda_18debf14((NiAVObject*)apNode, &funcUncullTriShapes);
}
}   // namespace ns_BSGraphics_Utility_UndoCombinations

// @f4 0x141d2cc70
namespace ns_BSGraphics_Utility_InsertVertexColors {
class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;

    void GetRGBA(unsigned int *puiRGBA) const
    {
        unsigned int auiColor[4];
        auiColor[1] = static_cast<unsigned int>(g * 255.0f);
        auiColor[2] = static_cast<unsigned int>(b * 255.0f);
        auiColor[3] = static_cast<unsigned int>(a * 255.0f);
        *puiRGBA = (((((auiColor[3] << 8) | (auiColor[2] & 255)) << 8) | (auiColor[1] & 255)) << 8)
            | (static_cast<unsigned int>(r * 255.0f) & 255);
    }
};

namespace BSGraphics {
namespace Utility {

// src: PC_PDB_2019 0x141d2cc70
unsigned __int64 InsertVertexColors(const unsigned char *apSource, unsigned __int64 aDesc,
                                    unsigned int aNumVerts, const NiColorA *apColors,
                                    unsigned char *apDest)
{
    const unsigned int sourceStride = static_cast<unsigned int>(aDesc << 2) & 0x3C;
    const unsigned int destStride = sourceStride + 4;
    unsigned int remaining = destStride * aNumVerts;

    unsigned char *pDest = apDest;
    const unsigned char *pSrc = apSource;
    const NiColorA *pColor = apColors;
    for (unsigned int i = 0; i < aNumVerts; ++i) {
        memcpy_s(pDest, remaining, pSrc, sourceStride);
        pDest += sourceStride;
        pSrc += sourceStride;
        pColor->GetRGBA(reinterpret_cast<unsigned int *>(pDest));
        ++pColor;
        pDest += 4;
        remaining -= sourceStride;
        remaining -= 4;
    }

    return (aDesc & ~0x0F00000FULL) | ((static_cast<unsigned __int64>(sourceStride) | (1ULL << 27)) << 22)
        | (destStride >> 2);
}

}
}
}   // namespace ns_BSGraphics_Utility_InsertVertexColors

// @f4 0x141d2cdb0
namespace ns_BSGraphics_Utility_InsertSameVertexColorForAllVertices {
class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;

    void GetRGBA(unsigned int* puiRGBA) const
    {
        unsigned int auiColor[4];
        auiColor[1] = static_cast<unsigned int>(g * 255.0f);
        auiColor[2] = static_cast<unsigned int>(b * 255.0f);
        auiColor[3] = static_cast<unsigned int>(a * 255.0f);
        *puiRGBA = (((((auiColor[3] << 8) | (auiColor[2] & 255)) << 8) | (auiColor[1] & 255)) << 8)
            | (static_cast<unsigned int>(r * 255.0f) & 255);
    }
};

namespace BSGraphics {
namespace Utility {

// src: PC_PDB_2019 0x141d2cdb0
unsigned __int64 InsertSameVertexColorForAllVertices(const unsigned char* apSource, unsigned __int64 aDesc,
                                                     unsigned int aNumVerts, const NiColorA& arColorC,
                                                     unsigned char* apDest)
{
    const unsigned int sourceStride = static_cast<unsigned int>(aDesc << 2) & 0x3C;
    const unsigned int destStride = sourceStride + 4;
    unsigned int remaining = destStride * aNumVerts;

    unsigned char* pDest = apDest;
    const unsigned char* pSrc = apSource;
    for (unsigned int i = 0; i < aNumVerts; ++i) {
        memcpy_s(pDest, remaining, pSrc, sourceStride);
        pDest += sourceStride;
        pSrc += sourceStride;
        arColorC.GetRGBA(reinterpret_cast<unsigned int*>(pDest));
        pDest += 4;
        remaining -= sourceStride;
        remaining -= 4;
    }

    return (aDesc & ~0x0F00000FULL) | ((static_cast<unsigned __int64>(sourceStride) | (1ULL << 27)) << 22)
        | (destStride >> 2);
}

}
}
}   // namespace ns_BSGraphics_Utility_InsertSameVertexColorForAllVertices

// @f4 0x141d2cf80
namespace ns_lambda_35d00069_operator_call {
extern const __m128 xmm_3f0000003f0000003f0000003f000000;
extern const __m128 DirectX_Internal_PermuteHelper_228_0_0_0_1_Permute_selectMask;
extern const __m128 x0y0z0w1C_BSGraphicsUtility;

template <unsigned x, unsigned y, unsigned z, unsigned w>
inline __m128 permuteLanes(__m128 a, __m128 b, __m128 selectB) {
  const int lanes = _MM_SHUFFLE(w & 3, z & 3, y & 3, x & 3);
  __m128 left = _mm_shuffle_ps(a, a, lanes);
  __m128 right = _mm_shuffle_ps(b, b, lanes);
  return _mm_or_ps(_mm_and_ps(right, selectB), _mm_andnot_ps(selectB, left));
}

struct MatrixRows {
  __m128 row[4];

  MatrixRows transpose() const {
    __m128 xy = _mm_shuffle_ps(row[0], row[1], 0x44);
    __m128 xyHigh = _mm_shuffle_ps(row[0], row[1], 0xee);
    __m128 zw = _mm_shuffle_ps(row[2], row[3], 0x44);
    __m128 zwHigh = _mm_shuffle_ps(row[2], row[3], 0xee);
    MatrixRows result;
    result.row[0] = _mm_shuffle_ps(xy, zw, 0x88);
    result.row[1] = _mm_shuffle_ps(xy, zw, 0xdd);
    result.row[2] = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
    result.row[3] = _mm_shuffle_ps(xyHigh, zwHigh, 0xdd);
    return result;
  }

  MatrixRows compose(const MatrixRows &rhs) const {
    MatrixRows result;
    result.row[0] = rhs.transform(row[0]);
    result.row[1] = rhs.transform(row[1]);
    result.row[2] = rhs.transform(row[2]);
    result.row[3] = rhs.transform(row[3]);
    return result;
  }
  __m128 transform(__m128 v) const {
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), row[0]);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), row[1]);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), row[2]);
    __m128 w = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), row[3]);
    return _mm_add_ps(_mm_add_ps(x, z), _mm_add_ps(y, w));
  }
};

struct BoneTransform {
  MatrixRows matrix;
  MatrixRows asMatrix() const {
    MatrixRows m = matrix;
    return m;
  }
};

struct BoneRecord {
  __m128 bound;
  BoneTransform transform;
};
struct SkinData {
  void *vtable;
  unsigned int referenceCount;
  unsigned int count;
  BoneRecord *bones;
};
struct BoneScale {
  float x, y, z, alignment;
};
struct SkinWriteContext {
  const BoneScale **scales;
  unsigned int *boneIndex;
  SkinData *skin;
  float **output;
  unsigned int *outputOffset;
};

unsigned int lambda_35d00069_operator_call(SkinWriteContext *context,
                           const BoneTransform *const *bone) {
  if (*bone) {
    __m128 scale = _mm_setzero_ps();
    if (*context->scales) {
      const BoneScale &s = (*context->scales)[*context->boneIndex];
      float values[4] = {s.x, s.y, s.z, 0.0f};
      scale = _mm_loadu_ps(values);
    }
    __m128 uniform = _mm_set1_ps((*bone)->matrix.row[3].m128_f32[3]);
    __m128 active =
        _mm_cmplt_ps(xmm_3f0000003f0000003f0000003f000000, _mm_shuffle_ps(scale, scale, 0));
    __m128 factor = _mm_or_ps(_mm_and_ps(active, _mm_mul_ps(uniform, scale)),
                              _mm_andnot_ps(active, uniform));
    factor = permuteLanes<0, 1, 2, 7>(factor, x0y0z0w1C_BSGraphicsUtility, DirectX_Internal_PermuteHelper_228_0_0_0_1_Permute_selectMask);
    MatrixRows local = (*bone)->asMatrix().transpose();
    MatrixRows bind = context->skin->bones[*context->boneIndex]
                          .transform.asMatrix()
                          .transpose();
    local.row[0] = _mm_mul_ps(local.row[0], factor);
    local.row[1] = _mm_mul_ps(local.row[1], factor);
    local.row[2] = _mm_mul_ps(local.row[2], factor);
    MatrixRows result = local.compose(bind);
    _mm_store_ps(*context->output + *context->outputOffset, result.row[0]);
    _mm_store_ps(*context->output + (*context->outputOffset + 4),
                 result.row[1]);
    _mm_store_ps(*context->output + (*context->outputOffset + 8),
                 result.row[2]);
  }
  ++*context->boneIndex;
  *context->outputOffset += 12;
  return 1;
}
}   // namespace ns_lambda_35d00069_operator_call

// @f4 0x141d2d280
namespace ns_BSGraphics_Utility_PackVertexData_ProcessAttribute {
// Records one 32-bit field into a bit-packed mask and advances the slot.
// src: reasoned name
void BSGraphics_Utility_PackVertexData_ProcessAttribute(const void* owner, uint32_t* out, uint32_t* base,
                   uint64_t* bits, uint32_t index, uint32_t value,
                   uint32_t flagIndex)
{
    uint32_t flag = (flagIndex >> index) & 1u;
    if (!owner && !flag)
        return;

    uint32_t* slot = base + flag;
    uint32_t current = *slot;
    *out = current;

    if (index != 0) {
        uint64_t keep = ~(0x0full << (index * 4 + 4));
        *bits = (*bits & keep) | ((uint64_t)current << (index * 4 + 2));
    }

    *bits |= (uint64_t)0x100000000000ull << (index + flag * 10);
    *slot += value;
}
}   // namespace ns_BSGraphics_Utility_PackVertexData_ProcessAttribute

// @f4 0x141d2d310
namespace ns_BSGraphics_Utility_PackDynamicParticleData_ParticleVertex_AddVertex {
// `BSGraphics::Utility::PackDynamicParticleData'::`2'::ParticleVertex::AddVertex
// src: PC_PDB_2019 0x141d2d310
namespace DirectX {
typedef __m128 XMVECTOR;
struct XMFLOAT3 { float x, y, z; };
inline void XMStoreFloat3(XMFLOAT3* pDestination, XMVECTOR V)
{
    XMVECTOR T1 = _mm_shuffle_ps(V, V, _MM_SHUFFLE(1, 1, 1, 1));
    XMVECTOR T2 = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
    _mm_store_ss(&pDestination->x, V);
    _mm_store_ss(&pDestination->y, T1);
    _mm_store_ss(&pDestination->z, T2);
}
namespace PackedVector {
unsigned short XMConvertFloatToHalf(float Value);
}
}

struct ParticleVertex_141d2d310
{
    unsigned short x, y, z, w;
    unsigned int uiColor;
    float fValue;

    void BSGraphics_Utility_PackDynamicParticleData_ParticleVertex_AddVertex(const DirectX::XMVECTOR& kPos, unsigned int auiColor, unsigned int auiIndex, float afValue);
};

void ParticleVertex_141d2d310::BSGraphics_Utility_PackDynamicParticleData_ParticleVertex_AddVertex(const DirectX::XMVECTOR& kPos, unsigned int auiColor, unsigned int auiIndex, float afValue)
{
    DirectX::XMFLOAT3 pos;
    DirectX::XMStoreFloat3(&pos, kPos);
    x = DirectX::PackedVector::XMConvertFloatToHalf(pos.x);
    y = DirectX::PackedVector::XMConvertFloatToHalf(pos.y);
    z = DirectX::PackedVector::XMConvertFloatToHalf(pos.z);
    w = DirectX::PackedVector::XMConvertFloatToHalf((float)auiIndex);
    uiColor = auiColor;
    fValue = afValue;
}
}   // namespace ns_BSGraphics_Utility_PackDynamicParticleData_ParticleVertex_AddVertex

// @f4 0x141d2d3b0
namespace ns_BSGraphics_Utility_FindSpecialGeometry {
// src: Gamebryo (NiRTTI: class name and parent class)
class NiRTTI
{
public:
    const char* m_pcName;          // 00
    const NiRTTI* m_pkBaseRTTI;    // 08
};

class NiNode;
class NiParticleSystem;
class NiGeometry;
class NiPSysModifier;
class NiPSysMeshEmitter;

// src: Gamebryo (NiTPointerList node: next, previous, element)
template <class T>
struct NiTListItem
{
    NiTListItem* m_pkNext;         // 00
    NiTListItem* m_pkPrev;         // 08
    T m_element;                   // 10
};

// src: Gamebryo (NiTPointerList<T>; only the head)
template <class T>
class NiTPointerList
{
public:
    NiTListItem<T>* GetHeadPos() const { return m_pkHead; }
    T& GetNext(NiTListItem<T>*& arPos) const
    {
        T& element = arPos->m_element;
        arPos = arPos->m_pkNext;
        return element;
    }

    NiTListItem<T>* m_pkHead;      // 00
};

// src: Gamebryo (NiTArray<T>; only the parts used here)
template <class T>
class NiTArray
{
public:
    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    void* vtable;                  // 00
    T* m_pBase;                    // 08
    unsigned short m_usMaxSize;    // 10
    unsigned short m_usSize;       // 12
};

// src: PC_PDB_2019 (NiAVObject; only the virtuals used here)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual NiParticleSystem* IsParticleSystem();
};

// src: PC_PDB_2019 (NiNode; only the children)
class NiNode : public NiAVObject
{
public:
    char pad008[0x120 - 0x008];
    NiTArray<NiAVObject*> m_kChildren;              // 120
};

// src: PC_PDB_2019 (NiParticleSystem; only the modifier list)
class NiParticleSystem : public NiAVObject
{
public:
    char pad008[0x170 - 0x008];
    NiTPointerList<NiPSysModifier*> m_kModifierList;   // 170
};

// src: Gamebryo (NiPSysModifier: an NiObject)
class NiPSysModifier
{
public:
    virtual ~NiPSysModifier();
    virtual void VirtualSlot01();
    virtual const NiRTTI* GetRTTI() const;
};

// src: Gamebryo (NiPSysMeshEmitter; only the emitter geometry array)
class NiPSysMeshEmitter : public NiPSysModifier
{
public:
    static const NiRTTI ms_RTTI;

    unsigned int GetGeometryEmitterCount() const { return m_kGeomEmitterArray.GetSize(); }
    NiGeometry* GetGeometryEmitter(unsigned int uiWhichEmitter) const
    {
        if (uiWhichEmitter < m_kGeomEmitterArray.GetSize())
            return m_kGeomEmitterArray.GetAt(uiWhichEmitter);
        return 0;
    }

    char pad008[0xc8 - 0x008];
    NiTArray<NiGeometry*> m_kGeomEmitterArray;      // c8
};

// The RTTI record of NiPSysMeshEmitter.
extern const NiRTTI NiPSysMeshEmitter_ms_RTTI;

// src: Gamebryo (NiIsKindOf)
inline bool IsMeshEmitter(const NiPSysModifier* apModifier)
{
    for (const NiRTTI* pRTTI = apModifier->GetRTTI(); pRTTI; pRTTI = pRTTI->m_pkBaseRTTI)
    {
        if (pRTTI == &NiPSysMeshEmitter_ms_RTTI)
            return true;
    }
    return false;
}

namespace BSGraphics
{
    namespace Utility
    {
        // src: PC_PDB_2019 (BSGraphics::Utility::EmitTarget)
        struct EmitTarget
        {
            NiGeometry* pNiGeom;                    // 00
            NiPSysMeshEmitter* pEmitter;            // 08
        };

        void FindSpecialGeometry(NiAVObject* apObject, EmitTarget* apEmitTargets, unsigned int& auiNumEmitTargets);
    }
}

// src: PC_PDB_2019 0x141d2d3b0 (BSGraphics/BSGraphicsUtility.cpp)
// Collects every geometry that a mesh emitter in this subtree emits from.
void BSGraphics::Utility::FindSpecialGeometry(NiAVObject* apObject, EmitTarget* apEmitTargets, unsigned int& auiNumEmitTargets)
{
    if (apObject->IsParticleSystem())
    {
        NiParticleSystem* pSystem = static_cast<NiParticleSystem*>(apObject);
        NiTListItem<NiPSysModifier*>* pPos = pSystem->m_kModifierList.GetHeadPos();
        while (pPos)
        {
            NiPSysModifier* pModifier = pSystem->m_kModifierList.GetNext(pPos);
            if (pModifier && IsMeshEmitter(pModifier))
            {
                NiPSysMeshEmitter* pEmitter = static_cast<NiPSysMeshEmitter*>(pModifier);
                for (unsigned int i = 0; i < pEmitter->GetGeometryEmitterCount(); ++i)
                {
                    apEmitTargets[auiNumEmitTargets].pEmitter = pEmitter;
                    apEmitTargets[auiNumEmitTargets].pNiGeom = pEmitter->GetGeometryEmitter(i);
                    ++auiNumEmitTargets;
                }
            }
        }
    }

    if (apObject->IsNode())
    {
        NiNode* pNode = static_cast<NiNode*>(apObject);
        for (unsigned int i = 0; i < pNode->m_kChildren.GetSize(); ++i)
        {
            NiAVObject* pChild = pNode->m_kChildren.GetAt(i);
            if (pChild)
                FindSpecialGeometry(pChild, apEmitTargets, auiNumEmitTargets);
        }
    }
}
}   // namespace ns_BSGraphics_Utility_FindSpecialGeometry

// @f4 0x141d2d4f0
namespace ns_BSGraphics_Utility_ConvertSegments {
struct Result;

class Source
{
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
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
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual Result* Slot59();
};

void BSGeometrySegmentData_CopyFrom(Result* result, void* dest);
void BSGeometrySegmentData_EnableAllSegments(Result* result);

class Owner
{
public:
    void BSGraphics_Utility_ConvertSegments(Source* source);

    char pad00[0x150];
    char field150[0x10];        // 0x150
};

void Owner::BSGraphics_Utility_ConvertSegments(Source* source)
{
    Result* result = source->Slot59();
    BSGeometrySegmentData_CopyFrom(result, field150);
    BSGeometrySegmentData_EnableAllSegments(result);
}
}   // namespace ns_BSGraphics_Utility_ConvertSegments

// @f4 0x141d2d550
namespace ns_lambda_4d91f0af_operator_call {
void NiObjectNET_AddExtraData_NiExtraData(void* target, void* source);

int lambda_4d91f0af_operator_call(void*** handle, void* source)
{
    if (source != 0)
        NiObjectNET_AddExtraData_NiExtraData(**handle, source);
    return 1;
}
}   // namespace ns_lambda_4d91f0af_operator_call

// @f4 0x141d2dd20
namespace ns_lambda_8494ca67_operator_call {
void NiObjectNET_AddExtraData_NiExtraData(void* target, void* source);

int lambda_8494ca67_operator_call(void*** handle, void* source)
{
    if (source != 0)
        NiObjectNET_AddExtraData_NiExtraData(**handle, source);
    return 1;
}
}   // namespace ns_lambda_8494ca67_operator_call

// @f4 0x141d2dd50
namespace ns_BSGraphics_Utility_PrepareSkinningData {
typedef __m128 XMVECTOR;
struct XMMATRIX {
    XMVECTOR r[4];
    XMMATRIX() {}
    XMMATRIX(const XMMATRIX &M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
    }
    XMMATRIX &operator=(const XMMATRIX &M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
        return *this;
    }
};

inline XMMATRIX XMMatrixTranspose(const XMMATRIX &m) {
    XMVECTOR temp1 = _mm_shuffle_ps(m.r[0], m.r[1], 0x44);
    XMVECTOR temp3 = _mm_shuffle_ps(m.r[0], m.r[1], 0xee);
    XMVECTOR temp2 = _mm_shuffle_ps(m.r[2], m.r[3], 0x44);
    XMVECTOR temp4 = _mm_shuffle_ps(m.r[2], m.r[3], 0xee);
    XMMATRIX result;
    result.r[0] = _mm_shuffle_ps(temp1, temp2, 0x88);
    result.r[1] = _mm_shuffle_ps(temp1, temp2, 0xdd);
    result.r[2] = _mm_shuffle_ps(temp3, temp4, 0x88);
    result.r[3] = _mm_shuffle_ps(temp3, temp4, 0xdd);
    return result;
}
inline XMVECTOR XMMatrixRow(XMVECTOR w, const XMMATRIX &m) {
    XMVECTOR x = _mm_shuffle_ps(w, w, 0x00);
    XMVECTOR y = _mm_shuffle_ps(w, w, 0x55);
    XMVECTOR z = _mm_shuffle_ps(w, w, 0xaa);
    w = _mm_shuffle_ps(w, w, 0xff);
    x = _mm_mul_ps(x, m.r[0]);
    y = _mm_mul_ps(y, m.r[1]);
    z = _mm_mul_ps(z, m.r[2]);
    w = _mm_mul_ps(w, m.r[3]);
    x = _mm_add_ps(x, z);
    y = _mm_add_ps(y, w);
    return _mm_add_ps(x, y);
}
inline XMMATRIX XMMatrixMultiply(const XMMATRIX &m1, const XMMATRIX &m2) {
    XMMATRIX result;
    result.r[0] = XMMatrixRow(m1.r[0], m2);
    result.r[1] = XMMatrixRow(m1.r[1], m2);
    result.r[2] = XMMatrixRow(m1.r[2], m2);
    result.r[3] = XMMatrixRow(m1.r[3], m2);
    return result;
}
inline XMMATRIX XMMatrixMultiplyTranspose(const XMMATRIX &m1, const XMMATRIX &m2) {
    return XMMatrixTranspose(XMMatrixMultiply(m1, m2));
}
extern const XMVECTOR DirectX_g_XMMask3, DirectX_g_XMSelect1110, DirectX_g_XMIdentityR3;
extern const XMVECTOR DirectX_g_XMIdentityR0, DirectX_g_XMIdentityR1, DirectX_g_XMIdentityR2;
inline XMMATRIX XMMatrixTranslationFromVector(XMVECTOR position) {
    XMMATRIX offset;
    offset.r[0] = DirectX_g_XMIdentityR0;
    offset.r[1] = DirectX_g_XMIdentityR1;
    offset.r[2] = DirectX_g_XMIdentityR2;
    offset.r[3] = _mm_or_ps(_mm_and_ps(DirectX_g_XMSelect1110, position),
                            _mm_andnot_ps(DirectX_g_XMSelect1110, DirectX_g_XMIdentityR3));
    return offset;
}


class MemoryManager;
class ScrapHeap;
class BSDynamicTriShape;
class BSTriShape;
class BSGeometry;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern ScrapHeap *MemoryManager_GetThreadScrapHeap(MemoryManager *self);
extern void *ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap *self, size_t aSize, size_t aAlignment);
extern unsigned __int64 BSGeometry_GetVertexDesc(const BSGeometry *self);
extern const void *BSDynamicTriShape_LockDynamicDataForRead(BSDynamicTriShape *self);
extern void BSGraphics_Utility_CalculateBoneMatrices(const BSGeometry &arGeometry);

struct SkinInstance {
    char skinObject[0x38];
    unsigned boneCount;
    char skinningState[0xa0 - 0x3c];
    float *boneMatrices;
};
struct GeometryMethods {
    void *objectQueries[11];
    BSDynamicTriShape *(*AsDynamicTriShape)(BSGeometry *);
};
class BSGeometry {
public:
    GeometryMethods *methods;
    char localTransformAndWorldRotation[0xa0 - sizeof(void *)];
    XMVECTOR worldTranslateAndScale;
    char boundsAndProperties[0x90];
    SkinInstance *skin;
    void *rendererData;
    unsigned __int64 vertexDesc;
    unsigned char type;
};
class BSTriShape : public BSGeometry {
public:
    unsigned numTriangles;
    unsigned short numVertices;
};
namespace BSGraphics {
    struct TriShapeDataAccess {
        char streamInfo[0x28];
        unsigned char *vertexData;
    };
    struct Renderer;
    namespace Utility {
        struct SoftwareSkinningData {
            void *rendererData;
            TriShapeDataAccess *staticData;
            BSDynamicTriShape *dynamicShape;
            unsigned numVertices;
            void *staticVertices;
            unsigned dynamicPositions;
            const void *positions;
            unsigned numBones;
            const void *weights;
            unsigned weightOffset, vertexStride, positionStride;
            XMMATRIX *boneTransforms;
        };
    }
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::TriShapeDataAccess *BSGraphics_Renderer_GetTriShapeDataAccess_BSGraphics_TriShape_bool(BSGraphics::Renderer *, void *, bool);
extern BSGraphics::TriShapeDataAccess *BSGraphics_Renderer_GetDynamicTriShapeStaticDataAccess(BSGraphics::Renderer *, void *, bool);
extern const XMVECTOR xmm_3f800000000000000000000000000000;

namespace BSGraphics { namespace Utility {
// src: PC_PDB_2019 0x141d2dd50
void PrepareSkinningData(BSTriShape *apTriShape, SoftwareSkinningData *apSkinningData) {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScrapHeap *heap = MemoryManager_GetThreadScrapHeap(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer));
    unsigned __int64 desc = BSGeometry_GetVertexDesc(apTriShape);
    SkinInstance *skin = apTriShape->skin;
    apSkinningData->rendererData = apTriShape->rendererData;
    apSkinningData->staticData = apTriShape->type != 4
        ? BSGraphics_Renderer_GetTriShapeDataAccess_BSGraphics_TriShape_bool(&BSGraphics_gRenderer, apTriShape->rendererData, true)
        : BSGraphics_Renderer_GetDynamicTriShapeStaticDataAccess(&BSGraphics_gRenderer, apTriShape->rendererData, true);
    apSkinningData->dynamicShape = apTriShape->methods->AsDynamicTriShape(apTriShape);
    apSkinningData->numVertices = apTriShape->numVertices;
    apSkinningData->staticVertices = apSkinningData->staticData->vertexData;
    apSkinningData->dynamicPositions = ((desc >> 44) & 1) == 0;
    apSkinningData->positions = !apSkinningData->dynamicPositions
        ? apSkinningData->staticData->vertexData : BSDynamicTriShape_LockDynamicDataForRead(apSkinningData->dynamicShape);
    apSkinningData->numBones = skin->boneCount;
    apSkinningData->weights = apSkinningData->staticData->vertexData + ((desc >> 26) & 60);
    apSkinningData->weightOffset = (unsigned)(desc >> 26) & 60;
    apSkinningData->positionStride = apSkinningData->vertexStride = (unsigned)(desc << 2) & 60;
    if (apSkinningData->dynamicShape)
        apSkinningData->positionStride = static_cast<unsigned>((apTriShape->vertexDesc & 0xf0) >> 2);
    apSkinningData->boneTransforms = static_cast<XMMATRIX *>(ScrapHeap_Allocate_u_int64_u_int64(heap,
        sizeof(XMMATRIX) * apSkinningData->numBones, 16));
    BSGraphics_Utility_CalculateBoneMatrices(*apTriShape);
    const float *matrices = skin->boneMatrices;
    for (unsigned i = 0; i < apSkinningData->numBones; ++i) {
        XMMATRIX kbonetransf;
        memcpy_s(&kbonetransf, sizeof(kbonetransf), matrices + i * 12, sizeof(float) * 12);
        kbonetransf.r[3] = xmm_3f800000000000000000000000000000;
        kbonetransf = XMMatrixTranspose(kbonetransf);
        XMVECTOR position = _mm_and_ps(apTriShape->worldTranslateAndScale, DirectX_g_XMMask3);
        XMMATRIX offset = XMMatrixTranslationFromVector(_mm_sub_ps(_mm_setzero_ps(), position));
        apSkinningData->boneTransforms[i] =
            XMMatrixMultiplyTranspose(kbonetransf, offset);
    }
}
}}
}   // namespace ns_BSGraphics_Utility_PrepareSkinningData

// @f4 0x141d30380
namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_RemoveHeadPage {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_RemoveHeadPage

// @f4 0x141d30400
namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve {
struct PoolBlock
{
    void* items[32];
    PoolBlock* next;
};

struct BlockPool
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock** tailLink;
    PoolBlock* current;
    PoolBlock* freeList;
    void** cursor;
    PoolBlock* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x141d30490
namespace ns_BSStringT_char_10_FixedLengthMemoryManagementPol_Set {
struct _141d30490_StaticString {
    char buf[0xa];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set(const char* src, size_t maxLen);
};


bool _141d30490_StaticString::Set(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0xa;
        if (maxLen > 0xa) {
            maxLen = 0xa;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace ns_BSStringT_char_10_FixedLengthMemoryManagementPol_Set

// @f4 0x141d30590
namespace ns_BSSkin_BoneData_Set {
// The engine's four-float vector, one rotation matrix row.  src: PDB 1.10.155
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};


class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound
{
public:
    NiBound& operator=(const NiBound& src)
    {
        SetCenterAndRadius(src.m_kCenter, src.m_fRadius);
        return *this;
    }

    void SetCenterAndRadius(const NiPoint3& kCenter, float fRadius)
    {
        m_kCenter = kCenter;
        m_fRadius = fRadius;
    }

    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

// src: PC_PDB_2019
namespace BSSkin
{
    // One bone's bounding sphere and world transform, 0x50 bytes.
    struct BoundTransform
    {
        NiBound Bound;
        NiTransform Transform;
    };

    // The element list of the bone data, in the layout of BSTArray's aligned allocator.
    class BoundTransformArray
    {
    public:
        BoundTransform& operator[](unsigned int auiIndex) { return data[auiIndex]; }

        BoundTransform* data;
        unsigned int capacity;
        unsigned int size;
    };

    class BoneData : public NiObject
    {
    public:
        void Set(unsigned int auiIndex, const NiBound& arBound, const NiTransform& arTrans);

        BoundTransformArray DataA;
    };
}

// src: PC_PDB_2019 0x141d30590
void BSSkin::BoneData::Set(unsigned int auiIndex, const NiBound& arBound, const NiTransform& arTrans)
{
    BoundTransform* pData = DataA.data;

    DataA[auiIndex].Bound = arBound;
    pData[auiIndex].Transform = arTrans;
}
}   // namespace ns_BSSkin_BoneData_Set

// @f4 0x141d30680
namespace ns_BSSkin_Instance_SetBoneMatrixCache {
struct Object;

struct Object
{
	char pad00[0xa0];
	unsigned __int64 ua0;
	char pada8[0x10];
	unsigned int ub8;
};

void BSSkin_Instance_SetBoneMatrixCache(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	apThis->ua0 = auiArg1;
	apThis->ub8 = (unsigned int)auiArg2;
}
}   // namespace ns_BSSkin_Instance_SetBoneMatrixCache

// @f4 0x141d30690
namespace ns_BSSkin_Instance_SetBoneMatrixInfo {
struct Object;

struct Object
{
	char pad00[0xb0];
	unsigned int ub0;
	unsigned int ub4;
};

void BSSkin_Instance_SetBoneMatrixInfo(Object* apThis, unsigned int auiArg1, unsigned int auiArg2)
{
	apThis->ub0 = (unsigned int)auiArg1;
	apThis->ub4 = (unsigned int)auiArg2;
}
}   // namespace ns_BSSkin_Instance_SetBoneMatrixInfo

// @f4 0x141d306a0
namespace ns_BSSkin_Instance_SetFrameID {
struct Obj {
    char m_pad[0xbc];
    int m_value;
};

void BSSkin_Instance_SetFrameID(Obj* self, int v) { self->m_value = v; }
}   // namespace ns_BSSkin_Instance_SetFrameID

// @f4 0x141d306b0
namespace ns_BSStringT_char_10_FixedLengthMemoryManagementPol_SetLength {
struct Object {
    char unk00[0x18];
    unsigned short width;   // 18
    unsigned short height;  // 1a
};

// src: reasoned; stores the width, capped at 0xffff. Name unknown.
void BSStringT_char_10_FixedLengthMemoryManagementPol_SetLength(Object* object, unsigned long long width)
{
    object->width = (unsigned short)(width <= 0xffff ? width : 0xffff);
}
}   // namespace ns_BSStringT_char_10_FixedLengthMemoryManagementPol_SetLength

// @f4 0x141d306d0
namespace ns_BSStringT_char_10_FixedLengthMemoryManagementPol_SetMaxLength {
struct Object {
    char unk00[0x18];
    unsigned short width;   // 18
    unsigned short height;  // 1a
};

// src: reasoned; stores the height, capped at 0xffff. Name unknown.
void BSStringT_char_10_FixedLengthMemoryManagementPol_SetMaxLength(Object* object, unsigned long long height)
{
    object->height = (unsigned short)(height <= 0xffff ? height : 0xffff);
}
}   // namespace ns_BSStringT_char_10_FixedLengthMemoryManagementPol_SetMaxLength

// @f4 0x141d306f0
namespace ns_BSSkin_Instance_SetPreviousBoneMatrixCache {
struct Obj {
    char m_pad_0x0[0xa8];
    void* m_value;
};

void BSSkin_Instance_SetPreviousBoneMatrixCache(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_BSSkin_Instance_SetPreviousBoneMatrixCache

// @f4 0x141d30700
namespace ns_NiPick_Record_SetTexture {
// An 8-byte value made of two 32-bit halves, copied in one piece.
struct Unk_Pair {
    uint32_t first;
    uint32_t second;
};

struct Unk {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    Unk_Pair unk24;

    void NiPick_Record_SetTexture(const Unk_Pair* value);
};

static_assert(offsetof(Unk, unk24) == 0x24, "pair sits at 0x24");

// Stores the pointed-to pair into the field at 0x24.
void Unk::NiPick_Record_SetTexture(const Unk_Pair* value) { unk24 = *value; }
}   // namespace ns_NiPick_Record_SetTexture

// @f4 0x141d30710
namespace ns_NiPick_Record_SetTriangleIndex {
// Stand-in for the object whose 0x38 member this unit writes.
class F4_141d30710
{
public:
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
    int unk30;
    int unk34;
    uint16_t unk38;

    void NiPick_Record_SetTriangleIndex(uint16_t value);
};

static_assert(offsetof(F4_141d30710, unk38) == 0x38, "");

// Stores a 16-bit value into the member at offset 0x38.
void F4_141d30710::NiPick_Record_SetTriangleIndex(uint16_t value)
{
    unk38 = value;
}
}   // namespace ns_NiPick_Record_SetTriangleIndex

// @f4 0x141d30720
namespace ns_NiBinaryExtraData_SetValue {
// Stores a 32-bit value at offset 0x20 and a 64-bit value at offset 0x18 of the object.
void NiBinaryExtraData_SetValue(char *obj, int a, void *b)
{
    *(int *)(obj + 0x20) = a;
    *(void **)(obj + 0x18) = b;
}
}   // namespace ns_NiBinaryExtraData_SetValue

// @f4 0x141d30730
namespace ns_DirectX_XMLoadFloat3A {
extern const __m128 DirectX_g_XMMask3;

// src: reasoned; the vector with the global lane mask applied (an absolute value). Name unknown.
__m128 DirectX_XMLoadFloat3A(const __m128* value)
{
    return _mm_and_ps(*value, DirectX_g_XMMask3);
}
}   // namespace ns_DirectX_XMLoadFloat3A

// @f4 0x141d30740
namespace ns_DirectX_PackedVector_XMLoadHalf2 {
float DirectX_PackedVector_XMConvertHalfToFloat(uint16_t half); // half to float

// Two packed halves.
struct Half2
{
    uint16_t x;
    uint16_t y;
};

// Expands to a vector (x, y, 0, 0).
__m128 DirectX_PackedVector_XMLoadHalf2(const Half2* value)
{
    union
    {
        __m128 m;
        struct
        {
            float    x;
            float    y;
            uint64_t zw;
        } f;
    } result;
    result.f.x = DirectX_PackedVector_XMConvertHalfToFloat(value->x);
    result.f.y = DirectX_PackedVector_XMConvertHalfToFloat(value->y);
    result.f.zw = 0;
    return result.m;
}
}   // namespace ns_DirectX_PackedVector_XMLoadHalf2

// @f4 0x141d307f0
namespace ns_DirectX_XMQuaternionRotationAxis {
extern __m128 DirectX_g_XMInfinity;
extern __m128 DirectX_g_XMQNaN;

namespace DirectX
{
    __m128 XMQuaternionRotationNormal(const __m128& NormalAxis, float Angle);
}

__m128 DirectX_XMQuaternionRotationAxis(const __m128& axis, float angle)
{
    __m128 normalized = axis;
    __m128 squared = _mm_mul_ps(normalized, normalized);
    __m128 shuffled = _mm_shuffle_ps(squared, squared, 0x99);
    squared = _mm_add_ss(squared, shuffled);
    shuffled = _mm_shuffle_ps(shuffled, shuffled, 0x55);
    squared = _mm_add_ss(squared, shuffled);
    squared = _mm_shuffle_ps(squared, squared, 0x00);
    __m128 length = _mm_sqrt_ps(squared);
    __m128 mask = _mm_cmpneq_ps(DirectX_g_XMInfinity, squared);
    normalized = _mm_div_ps(normalized, length);
    normalized = _mm_and_ps(normalized, _mm_cmpneq_ps(length, _mm_setzero_ps()));
    normalized = _mm_and_ps(normalized, mask);
    normalized = _mm_or_ps(normalized, _mm_andnot_ps(mask, DirectX_g_XMQNaN));
    return DirectX::XMQuaternionRotationNormal(normalized, angle);
}
}   // namespace ns_DirectX_XMQuaternionRotationAxis

// @f4 0x141d30860
namespace ns_DirectX_XMQuaternionRotationNormal {
extern "C" {
    extern const __m128 DirectX_g_XMIdentityR3;
    extern const __m128 DirectX_g_XMOne;
    extern const __m128 DirectX_g_XMMask3;
    extern const __m128 DirectX_g_XMMaskW;
    extern const __m128 DirectX_g_XMNegativeOne;
    extern const __m128 DirectX_g_XMNegativeZero;
    extern const __m128 DirectX_g_XMPi;
    extern const __m128 DirectX_g_XMTwoPi;
    extern const __m128 DirectX_g_XMHalfPi;
    extern const __m128 DirectX_g_XMReciprocalTwoPi;
    extern const __m128 DirectX_g_XMSinCoefficients0;
    extern const __m128 DirectX_g_XMSinCoefficients1;
    extern const __m128 DirectX_g_XMCosCoefficients0;
    extern const __m128 DirectX_g_XMCosCoefficients1;
    extern const __m128i DirectX_g_XMNoFraction;
    extern const __m128i DirectX_g_XMAbsMask;
}

namespace DirectX
{
    inline __m128 LoadConstF(const __m128& c) { return c; }
    inline __m128i LoadConstI(const __m128i& c) { return c; }

    inline __m128 XMVectorRound(const __m128& V)
    {
        __m128i vTest = _mm_and_si128(_mm_castps_si128(V), LoadConstI(DirectX_g_XMAbsMask));
        vTest = _mm_cmplt_epi32(vTest, LoadConstI(DirectX_g_XMNoFraction));
        __m128i vInt = _mm_cvtps_epi32(V);
        __m128 vResult = _mm_cvtepi32_ps(vInt);
        vResult = _mm_and_ps(vResult, reinterpret_cast<const __m128*>(&vTest)[0]);
        vTest = _mm_andnot_si128(vTest, _mm_castps_si128(V));
        vResult = _mm_or_ps(vResult, reinterpret_cast<const __m128*>(&vTest)[0]);
        return vResult;
    }

    inline __m128 XMVectorModAngles(const __m128& Angles)
    {
        __m128 vResult = _mm_mul_ps(Angles, LoadConstF(DirectX_g_XMReciprocalTwoPi));
        vResult = XMVectorRound(vResult);
        vResult = _mm_mul_ps(vResult, LoadConstF(DirectX_g_XMTwoPi));
        vResult = _mm_sub_ps(Angles, vResult);
        return vResult;
    }

    inline void XMVectorSinCos(__m128* pSin, __m128* pCos, __m128 const& V)
    {
        __m128 x = XMVectorModAngles(V);

        __m128 sign = _mm_and_ps(x, LoadConstF(DirectX_g_XMNegativeZero));
        __m128 c = _mm_or_ps(LoadConstF(DirectX_g_XMPi), sign);
        __m128 absx = _mm_andnot_ps(sign, x);
        __m128 rflx = _mm_sub_ps(c, x);
        __m128 comp = _mm_cmple_ps(absx, LoadConstF(DirectX_g_XMHalfPi));
        __m128 select0 = _mm_and_ps(comp, x);
        __m128 select1 = _mm_andnot_ps(comp, rflx);
        x = _mm_or_ps(select0, select1);
        select0 = _mm_and_ps(comp, LoadConstF(DirectX_g_XMOne));
        select1 = _mm_andnot_ps(comp, LoadConstF(DirectX_g_XMNegativeOne));
        sign = _mm_or_ps(select0, select1);

        __m128 x2 = _mm_mul_ps(x, x);

        const __m128 SC1 = LoadConstF(DirectX_g_XMSinCoefficients1);
        __m128 vConstants = _mm_shuffle_ps(SC1, SC1, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 Result = _mm_mul_ps(vConstants, x2);

        const __m128 SC0 = LoadConstF(DirectX_g_XMSinCoefficients0);
        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(3, 3, 3, 3));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(2, 2, 2, 2));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(1, 1, 1, 1));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(0, 0, 0, 0));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);
        Result = _mm_add_ps(Result, LoadConstF(DirectX_g_XMOne));
        Result = _mm_mul_ps(Result, x);
        *pSin = Result;

        const __m128 CC1 = LoadConstF(DirectX_g_XMCosCoefficients1);
        vConstants = _mm_shuffle_ps(CC1, CC1, _MM_SHUFFLE(0, 0, 0, 0));
        Result = _mm_mul_ps(vConstants, x2);

        const __m128 CC0 = LoadConstF(DirectX_g_XMCosCoefficients0);
        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(3, 3, 3, 3));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(2, 2, 2, 2));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(1, 1, 1, 1));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(0, 0, 0, 0));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);
        Result = _mm_add_ps(Result, LoadConstF(DirectX_g_XMOne));
        Result = _mm_mul_ps(Result, sign);
        *pCos = Result;
    }

    // src: PC_PDB_2019 0x141d30860
    __m128 XMQuaternionRotationNormal(__m128 const& NormalAxis, float Angle)
    {
        __m128 N = _mm_and_ps(NormalAxis, LoadConstF(DirectX_g_XMMask3));
        N = _mm_or_ps(N, LoadConstF(DirectX_g_XMIdentityR3));
        __m128 Scale = _mm_set_ps1(0.5f * Angle);
        __m128 vSine;
        __m128 vCosine;
        XMVectorSinCos(&vSine, &vCosine, Scale);
        Scale = _mm_and_ps(vSine, LoadConstF(DirectX_g_XMMask3));
        vCosine = _mm_and_ps(vCosine, LoadConstF(DirectX_g_XMMaskW));
        Scale = _mm_or_ps(Scale, vCosine);
        N = _mm_mul_ps(N, Scale);
        return N;
    }
}
}   // namespace ns_DirectX_XMQuaternionRotationNormal

// @f4 0x141d30a10
namespace ns_DirectX_XMVector3Rotate {
extern const __m128 DirectX_g_XMSelect1110;
extern const __m128 DirectX_XMQuaternionMultiply_ControlWZYX;
extern const __m128 DirectX_XMQuaternionMultiply_ControlZWXY;
extern const __m128 DirectX_XMQuaternionMultiply_ControlYXWZ;
extern const __m128 DirectX_XMQuaternionConjugate_NegativeOne3;

// src: PC_PDB_2019 0x141d30a10
namespace DirectX
{
__m128 XMVector3Rotate(__m128 const& V, __m128 const& RotationQuaternion)
{
    __m128 control = DirectX_g_XMSelect1110;
    __m128 A = _mm_or_ps(_mm_andnot_ps(control, control), _mm_and_ps(_mm_load_ps((const float*)&V), control));
    __m128 Q = _mm_mul_ps(RotationQuaternion, DirectX_XMQuaternionConjugate_NegativeOne3);

    __m128 Q2X = A;
    __m128 Q2Y = A;
    __m128 Q2Z = A;
    __m128 vResult = A;
    vResult = _mm_shuffle_ps(vResult, vResult, 0xff);
    Q2X = _mm_shuffle_ps(Q2X, Q2X, 0x00);
    Q2Y = _mm_shuffle_ps(Q2Y, Q2Y, 0x55);
    Q2Z = _mm_shuffle_ps(Q2Z, Q2Z, 0xaa);
    vResult = _mm_mul_ps(vResult, Q);
    __m128 Q1Shuffle = Q;
    Q1Shuffle = _mm_shuffle_ps(Q1Shuffle, Q1Shuffle, 0x1b);
    Q2X = _mm_mul_ps(Q2X, Q1Shuffle);
    Q1Shuffle = _mm_shuffle_ps(Q1Shuffle, Q1Shuffle, 0xb1);
    Q2X = _mm_mul_ps(Q2X, DirectX_XMQuaternionMultiply_ControlWZYX);
    vResult = _mm_add_ps(Q2X, vResult);
    Q2Y = _mm_mul_ps(Q2Y, Q1Shuffle);
    Q1Shuffle = _mm_shuffle_ps(Q1Shuffle, Q1Shuffle, 0x1b);
    Q2Y = _mm_mul_ps(Q2Y, DirectX_XMQuaternionMultiply_ControlZWXY);
    Q2Z = _mm_mul_ps(Q2Z, Q1Shuffle);
    Q2Z = _mm_mul_ps(Q2Z, DirectX_XMQuaternionMultiply_ControlYXWZ);
    Q2Y = _mm_add_ps(Q2Z, Q2Y);
    vResult = _mm_add_ps(vResult, Q2Y);

    __m128 Q2Xa = RotationQuaternion;
    __m128 Q2Ya = RotationQuaternion;
    __m128 Q2Za = RotationQuaternion;
    __m128 vResultA = RotationQuaternion;
    vResultA = _mm_shuffle_ps(vResultA, vResultA, 0xff);
    Q2Xa = _mm_shuffle_ps(Q2Xa, Q2Xa, 0x00);
    Q2Ya = _mm_shuffle_ps(Q2Ya, Q2Ya, 0x55);
    Q2Za = _mm_shuffle_ps(Q2Za, Q2Za, 0xaa);
    vResultA = _mm_mul_ps(vResultA, vResult);
    __m128 Q1ShuffleA = vResult;
    Q1ShuffleA = _mm_shuffle_ps(Q1ShuffleA, Q1ShuffleA, 0x1b);
    Q2Xa = _mm_mul_ps(Q2Xa, Q1ShuffleA);
    Q1ShuffleA = _mm_shuffle_ps(Q1ShuffleA, Q1ShuffleA, 0xb1);
    Q2Xa = _mm_mul_ps(Q2Xa, DirectX_XMQuaternionMultiply_ControlWZYX);
    vResultA = _mm_add_ps(Q2Xa, vResultA);
    Q2Ya = _mm_mul_ps(Q2Ya, Q1ShuffleA);
    Q1ShuffleA = _mm_shuffle_ps(Q1ShuffleA, Q1ShuffleA, 0x1b);
    Q2Ya = _mm_mul_ps(Q2Ya, DirectX_XMQuaternionMultiply_ControlZWXY);
    Q2Za = _mm_mul_ps(Q2Za, Q1ShuffleA);
    Q2Za = _mm_mul_ps(Q2Za, DirectX_XMQuaternionMultiply_ControlYXWZ);
    Q2Ya = _mm_add_ps(Q2Za, Q2Ya);
    return _mm_add_ps(vResultA, Q2Ya);
}
}
}   // namespace ns_DirectX_XMVector3Rotate

// @f4 0x141d30ba0
namespace ns_DirectX_XMVectorSinCos {
extern "C" {
    extern const __m128 DirectX_g_XMOne;
    extern const __m128 DirectX_g_XMNegativeOne;
    extern const __m128 DirectX_g_XMNegativeZero;
    extern const __m128 DirectX_g_XMPi;
    extern const __m128 DirectX_g_XMTwoPi;
    extern const __m128 DirectX_g_XMHalfPi;
    extern const __m128 DirectX_g_XMReciprocalTwoPi;
    extern const __m128 DirectX_g_XMSinCoefficients0;
    extern const __m128 DirectX_g_XMSinCoefficients1;
    extern const __m128 DirectX_g_XMCosCoefficients0;
    extern const __m128 DirectX_g_XMCosCoefficients1;
    extern const __m128i DirectX_g_XMNoFraction;
    extern const __m128i DirectX_g_XMAbsMask;
}

namespace DirectX
{
    inline __m128 LoadXMOne() { return DirectX_g_XMOne; }
    inline __m128 LoadXMNegativeOne() { return DirectX_g_XMNegativeOne; }

    inline __m128 XMVectorRound(const __m128& V)
    {
        __m128i vTest = _mm_and_si128(_mm_castps_si128(V), DirectX_g_XMAbsMask);
        vTest = _mm_cmplt_epi32(vTest, DirectX_g_XMNoFraction);
        __m128i vInt = _mm_cvtps_epi32(V);
        __m128 vResult = _mm_cvtepi32_ps(vInt);
        vResult = _mm_and_ps(vResult, reinterpret_cast<const __m128*>(&vTest)[0]);
        vTest = _mm_andnot_si128(vTest, _mm_castps_si128(V));
        vResult = _mm_or_ps(vResult, reinterpret_cast<const __m128*>(&vTest)[0]);
        return vResult;
    }

    inline __m128 XMVectorModAngles(const __m128& Angles)
    {
        __m128 vResult = _mm_mul_ps(Angles, DirectX_g_XMReciprocalTwoPi);
        vResult = XMVectorRound(vResult);
        vResult = _mm_mul_ps(vResult, DirectX_g_XMTwoPi);
        vResult = _mm_sub_ps(Angles, vResult);
        return vResult;
    }

    // src: PC_PDB_2019 0x141d30ba0
    void XMVectorSinCos(__m128* pSin, __m128* pCos, __m128 const& V)
    {
        __m128 x = XMVectorModAngles(V);

        __m128 sign = _mm_and_ps(x, DirectX_g_XMNegativeZero);
        __m128 c = _mm_or_ps(DirectX_g_XMPi, sign);
        __m128 absx = _mm_andnot_ps(sign, x);
        __m128 rflx = _mm_sub_ps(c, x);
        __m128 comp = _mm_cmple_ps(absx, DirectX_g_XMHalfPi);
        __m128 select0 = _mm_and_ps(comp, x);
        __m128 select1 = _mm_andnot_ps(comp, rflx);
        x = _mm_or_ps(select0, select1);
        select0 = _mm_and_ps(comp, LoadXMOne());
        select1 = _mm_andnot_ps(comp, LoadXMNegativeOne());
        sign = _mm_or_ps(select0, select1);

        __m128 x2 = _mm_mul_ps(x, x);

        const __m128 SC1 = DirectX_g_XMSinCoefficients1;
        __m128 vConstants = _mm_shuffle_ps(SC1, SC1, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 Result = _mm_mul_ps(vConstants, x2);

        const __m128 SC0 = DirectX_g_XMSinCoefficients0;
        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(3, 3, 3, 3));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(2, 2, 2, 2));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(1, 1, 1, 1));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(0, 0, 0, 0));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);
        Result = _mm_add_ps(Result, LoadXMOne());
        Result = _mm_mul_ps(Result, x);
        *pSin = Result;

        const __m128 CC1 = DirectX_g_XMCosCoefficients1;
        vConstants = _mm_shuffle_ps(CC1, CC1, _MM_SHUFFLE(0, 0, 0, 0));
        Result = _mm_mul_ps(vConstants, x2);

        const __m128 CC0 = DirectX_g_XMCosCoefficients0;
        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(3, 3, 3, 3));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(2, 2, 2, 2));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(1, 1, 1, 1));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(0, 0, 0, 0));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);
        Result = _mm_add_ps(Result, LoadXMOne());
        Result = _mm_mul_ps(Result, sign);
        *pCos = Result;
    }
}
}   // namespace ns_DirectX_XMVectorSinCos

// @f4 0x141d30d00
namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_begin_BSGraphicsUtility {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_begin_BSGraphicsUtility(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_begin_BSGraphicsUtility
