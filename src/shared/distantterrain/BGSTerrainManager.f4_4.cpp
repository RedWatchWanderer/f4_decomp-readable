// Functions of shared/distantterrain/BGSTerrainManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiMatrix3.h"
#include <xmmintrin.h>
#include <new>

// @f4 0x1407c3590
namespace ns_BGSTerrainManager_UpdateLODLighting {
class NiColor
{
  public:
    float r, g, b;
    NiColor() : r(0), g(0), b(0) {}
    NiColor& operator=(const NiColor& color)
    {
        r = color.r;
        g = color.g;
        b = color.b;
        return *this;
    }
};
static inline void CopyRow(NiPoint4& dst, const NiPoint4& src)
{
    dst.v.x = src.v.x;
    dst.v.y = src.v.y;
    dst.v.z = src.v.z;
    dst.v.w = src.v.w;
}
extern const NiMatrix3 NiMatrix3_IDENTITY;
extern const __m128 DirectX_g_XMNegateX, DirectX_g_XMIdentityR2, DirectX_g_XMNegateZ, DirectX_g_XMIdentityR1;
extern float DEG_TO_RAD_BGSTerrainManager;
struct NiUpdateData
{
    float fTime;
    void* pCamera;
    unsigned uiFlags, uiRenderObjects, uiFadeNodeDepth;
    NiUpdateData() : fTime(0), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}
};
class NiAVObject
{
  public:
    char objectState[0x30];
    NiMatrix3 m_kLocalRotate;
    char transformState[0x120 - 0x60];
};
class NiDirectionalLight : public NiAVObject
{
  public:
    NiColor m_kAmb, m_kDiff, m_kSpec;
    char lightState[0x190 - 0x144];
    NiDirectionalLight();
};
static inline NiDirectionalLight* CreateLight()
{
    void* memory = MemoryManager::Instance().Allocate(sizeof(NiDirectionalLight), 16, true);
    return memory ? new (memory) NiDirectionalLight : 0;
}
class TESObjectCELL
{
  public:
    char formState[64];
    unsigned short sCellFlags;
    bool HasFlag(unsigned bit) const { return (sCellFlags >> bit) & 1; }
};
class TES;
class ShadowSceneNode;
extern TES* tes_2;
extern ShadowSceneNode* BSShaderManager_St;
extern bool BGSTerrainManager_Debug_LODLightingEnabled;
extern TESObjectCELL* TES_GetCurrentCell(TES*);
extern unsigned TESObjectCELL_GetDataDirectionalXY(TESObjectCELL*);
extern unsigned TESObjectCELL_GetDataDirectionalZ(TESObjectCELL*);
extern void DirectX_XMScalarSinCos(float*, float*, float);
extern void TESObjectCELL_GetDataDirectionalColor(TESObjectCELL*, NiColor&);
extern void ShadowSceneNode_SetLocalSunLight(ShadowSceneNode*, NiDirectionalLight*);
extern void NiAVObject_Update(NiAVObject*, NiUpdateData&);
extern void TESObjectCELL_GetDataDirectionalAmbientColors_NiColor_2_NiColor_float(const TESObjectCELL*, NiColor (*)[2], NiColor&, float&);
extern void BSShaderManager_SetLocalDirectionalAmbientColors(const NiColor (*)[2]);

struct PackedRow
{
    __m128 lanes;
    PackedRow(__m128 v) : lanes(v) {}
    PackedRow operator*(PackedRow v) const { return _mm_mul_ps(lanes, v.lanes); }
    PackedRow operator+(PackedRow rhs) const { return _mm_add_ps(lanes, rhs.lanes); }
    template <int N> PackedRow splat() const { return _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(N, N, N, N)); }
};

struct RotationRows
{
    __m128 x, y, z;
};
static inline RotationRows RotationZ(float angle)
{
    float sine, cosine;
    DirectX_XMScalarSinCos(&sine, &cosine, angle);
    __m128 cs = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
    RotationRows r = {cs, _mm_mul_ps(_mm_shuffle_ps(cs, cs, 0xe1), DirectX_g_XMNegateX), DirectX_g_XMIdentityR2};
    return r;
}
static inline RotationRows RotationY(float angle)
{
    float sine, cosine;
    DirectX_XMScalarSinCos(&sine, &cosine, angle);
    __m128 sc = _mm_shuffle_ps(_mm_set_ss(sine), _mm_set_ss(cosine), 0xcc);
    RotationRows r;
    r.x = _mm_mul_ps(_mm_shuffle_ps(sc, sc, 0xc6), DirectX_g_XMNegateZ);
    r.y = DirectX_g_XMIdentityR1;
    r.z = sc;
    return r;
}
class BGSTerrainManager
{
  public:
    static void UpdateLODLighting();
};
// src: PC_PDB_2019 0x1407c3590
void BGSTerrainManager::UpdateLODLighting()
{
    TESObjectCELL* cell = TES_GetCurrentCell(tes_2);
    if (cell && cell->HasFlag(8) && cell->HasFlag(12) && BGSTerrainManager_Debug_LODLightingEnabled)
    {
        NiDirectionalLight* light = CreateLight();
        NiMatrix3 lightDir = NiMatrix3_IDENTITY;
        RotationRows xy = RotationZ(-(TESObjectCELL_GetDataDirectionalXY(cell) * DEG_TO_RAD_BGSTerrainManager));
        RotationRows z = RotationY(-(TESObjectCELL_GetDataDirectionalZ(cell) * DEG_TO_RAD_BGSTerrainManager));
        NiMatrix3 vertical;
        _mm_store_ps(vertical.m_pEntry[0].m_pt, z.x);
        _mm_store_ps(vertical.m_pEntry[1].m_pt, z.y);
        _mm_store_ps(vertical.m_pEntry[2].m_pt, z.z);
        PackedRow basisX = xy.x, basisY = xy.y, basisZ = xy.z;
        {
            PackedRow row = _mm_load_ps(vertical.m_pEntry[0].m_pt);
            PackedRow xPart = row.splat<0>() * basisX;
            _mm_store_ps(lightDir.m_pEntry[0].m_pt,
                         (row.splat<1>() * basisY + xPart + row.splat<2>() * basisZ).lanes);
        }
        {
            PackedRow row = _mm_load_ps(vertical.m_pEntry[1].m_pt);
            PackedRow xPart = row.splat<0>() * basisX;
            _mm_store_ps(lightDir.m_pEntry[1].m_pt,
                         (row.splat<1>() * basisY + xPart + row.splat<2>() * basisZ).lanes);
        }
        {
            PackedRow row = _mm_load_ps(vertical.m_pEntry[2].m_pt);
            PackedRow xPart = row.splat<0>() * basisX;
            _mm_store_ps(lightDir.m_pEntry[2].m_pt,
                         (xPart + row.splat<1>() * basisY + row.splat<2>() * basisZ).lanes);
        }
        for (int i = 0; i < 3; ++i)
            CopyRow(light->m_kLocalRotate.m_pEntry[i], lightDir.m_pEntry[i]);
        NiColor kcolor;
        TESObjectCELL_GetDataDirectionalColor(cell, kcolor);
        light->m_kDiff = kcolor;
        ShadowSceneNode_SetLocalSunLight(BSShaderManager_St, light);
        NiUpdateData kupdate;
        NiAVObject_Update(light, kupdate);
        NiColor directionalambient[3][2], ambientspecular;
        float ffresnel = 1;
        TESObjectCELL_GetDataDirectionalAmbientColors_NiColor_2_NiColor_float(cell, directionalambient, ambientspecular, ffresnel);
        BSShaderManager_SetLocalDirectionalAmbientColors(directionalambient);
    }
    else
    {
        ShadowSceneNode_SetLocalSunLight(BSShaderManager_St, 0);
    }
}
}   // namespace ns_BGSTerrainManager_UpdateLODLighting
