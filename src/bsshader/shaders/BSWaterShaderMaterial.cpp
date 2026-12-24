// Functions of bsshader/shaders/BSWaterShaderMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x14288a3d0
namespace ns_BSWaterShaderMaterial_ComputeCRC32 {
// Gamebryo math types.
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& kOther)
    {
        x = kOther.x;
        y = kOther.y;
        z = kOther.z;
        return *this;
    }

    float x, y, z;
};

class NiColorA {
public:
    NiColorA(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f, float fA = 0.0f) : r(fR), g(fG), b(fB), a(fA) {}

    float r, g, b, a;
};

class NiPlane {
public:
    NiPlane();

    NiPoint3 m_kNormal;
    float m_fConstant;
};

class NiTexture;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& uiCRC, const void* __restrict pData, unsigned int uiSize, unsigned int uiSeed);
}

class BSShaderMaterial {
public:
    virtual ~BSShaderMaterial();
    virtual unsigned int ComputeCRC32(unsigned int auiUnique, bool aCombining) const;

    char pad08[0x38 - 0x08];
};

class BSWaterShaderMaterial : public BSShaderMaterial {
public:
    virtual unsigned int ComputeCRC32(unsigned int auiUnique, bool aCombining) const;

    NiPointer<NiTexture> spStaticReflectionMap;  // 38
    NiPointer<NiTexture> spNormalMap01;          // 40
    NiPointer<NiTexture> spNormalMap02;          // 48
    NiPointer<NiTexture> spNormalMap03;          // 50
    NiColorA kShallowColor;                      // 58
    NiColorA kDeepColor;                         // 68
    NiColorA kReflectionColor;                   // 78
    NiColorA kUnderwaterFogColor;                // 88
    NiColorA kLightSiltColor;                    // 98
    NiColorA kDarkSiltColor;                     // A8
    NiColorA kVarAmounts;                        // B8
    NiColorA kWaterParams;                       // C8
    NiColorA kWaterParams2;                      // D8
    NiColorA kWaterParams3;                      // E8
    NiColorA kWaterParams4;                      // F8
    NiColorA kNormalsScroll1;                    // 108
    NiColorA kNormalsScroll2;                    // 118
    NiColorA kNormalsScale;                      // 128
    NiColorA kNormalsAmplitude;                  // 138
    NiPlane kReflectPlane;                       // 148
    int uwTexOffsetX;                            // 158
    int uwTexOffsetY;                            // 15C
    bool bUpdateConstants;                       // 160
    bool bUseDefaultReflectionTexture;           // 161
    bool bUseSSR;                                // 162
};

// src: PC_PDB_2019 0x14288a3d0
unsigned int BSWaterShaderMaterial::ComputeCRC32(unsigned int auiUnique, bool aCombining) const
{
    // The values that make two water materials different, packed for hashing.
    struct CRCData {
        NiColorA kShallowColor;
        NiColorA kDeepColor;
        NiColorA kVarAmounts;
        NiColorA kWaterParams;
        NiColorA kWaterParams2;
        NiColorA kWaterParams3;
        NiColorA kWaterParams4;
        NiColorA kNormalsScroll1;
        NiColorA kNormalsScroll2;
        NiColorA kNormalsScale;
        NiColorA kNormalsAmplitude;
        NiPlane kReflectPlane;
        int uwTexOffsetX;
        int uwTexOffsetY;
        bool bUseSSR;
    } db;

    unsigned int uiBaseCRC = BSShaderMaterial::ComputeCRC32(auiUnique, aCombining);
    db.kShallowColor = kShallowColor;
    db.kDeepColor = kDeepColor;
    db.kVarAmounts = kVarAmounts;
    db.kWaterParams = kWaterParams;
    db.kWaterParams2 = kWaterParams2;
    db.kWaterParams3 = kWaterParams3;
    db.kWaterParams4 = kWaterParams4;
    db.kNormalsScroll1 = kNormalsScroll1;
    db.kNormalsScroll2 = kNormalsScroll2;
    db.kNormalsScale = kNormalsScale;
    db.kNormalsAmplitude = kNormalsAmplitude;
    db.kReflectPlane = kReflectPlane;
    db.uwTexOffsetX = uwTexOffsetX;
    db.uwTexOffsetY = uwTexOffsetY;
    db.bUseSSR = bUseSSR;

    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, &db, sizeof(db), uiBaseCRC);
    return uiCRC;
}
}   // namespace ns_BSWaterShaderMaterial_ComputeCRC32

// @f4 0x14288a540
namespace ns_BSWaterShaderMaterial_Create {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class BSWaterShaderMaterial_ctor_ {
    char unknown[0x168];

public:
    BSWaterShaderMaterial_ctor_() throw();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    BSWaterShaderMaterial_ctor_* BSWaterShaderMaterial_Create();
};

BSWaterShaderMaterial_ctor_* BSWaterShaderMaterial_ctor_::BSWaterShaderMaterial_Create()
{
    return new BSWaterShaderMaterial_ctor_;
}
}   // namespace ns_BSWaterShaderMaterial_Create

// @f4 0x14288a5a0
namespace ns_BSWaterShaderMaterial_GetDefault {
extern void* BSWaterShaderMaterial_pWaterDefault;

void* BSWaterShaderMaterial_GetDefault()
{
    return BSWaterShaderMaterial_pWaterDefault;
}
}   // namespace ns_BSWaterShaderMaterial_GetDefault

// @f4 0x14288a5b0
namespace ns_BSWaterShaderMaterial_GetType {
class BSWaterShaderMaterial;

unsigned int BSWaterShaderMaterial_GetType(const BSWaterShaderMaterial*)
{
    return 3u;
}
}   // namespace ns_BSWaterShaderMaterial_GetType

// @f4 0x14288a5c0
namespace ns_BSWaterShaderMaterial_CreateDefault {
extern void* BSWaterShaderMaterial_pWaterDefault;
extern void* BSTSingletonSDMBase_pinstanceS_74;
struct Description_142884fd0 {
    char data[0xb8];
};
struct Description_14288a5c0 {
    char data[0x168];
};
void BSWaterShaderMaterial_ctor(Description_14288a5c0* description);
void BSWaterShaderMaterial_dtor(Description_14288a5c0* description);
void* BSMaterialManager_RegisterMaterial(void* factory, Description_142884fd0* description, void* a, void* b);

// Creates the object at 0x146732cd8 once, from a description built by BSWaterShaderMaterial_ctor.
void BSWaterShaderMaterial_CreateDefault()
{
    if (!BSWaterShaderMaterial_pWaterDefault) {
        Description_14288a5c0 description;
        BSWaterShaderMaterial_ctor(&description);
        BSWaterShaderMaterial_pWaterDefault = BSMaterialManager_RegisterMaterial(BSTSingletonSDMBase_pinstanceS_74, reinterpret_cast<Description_142884fd0*>(&description), 0, 0);
        BSWaterShaderMaterial_dtor(&description);
    }
}
}   // namespace ns_BSWaterShaderMaterial_CreateDefault

// @f4 0x14288a620
namespace ns_BSWaterShaderMaterial_DestroyDefault {
extern void* BSTSingletonSDMBase_pinstanceS_74;
extern void* BSWaterShaderMaterial_pWaterDefault;
void BSMaterialManager_UnregisterMaterial(void*, void*);

void BSWaterShaderMaterial_DestroyDefault()
{
    BSMaterialManager_UnregisterMaterial(BSTSingletonSDMBase_pinstanceS_74, BSWaterShaderMaterial_pWaterDefault);
    BSWaterShaderMaterial_pWaterDefault = 0;
}
}   // namespace ns_BSWaterShaderMaterial_DestroyDefault

// @f4 0x14288aa50
namespace ns_BSCRC32_CRC_BSWaterShaderMaterial_ComputeCRC32_2_Databuffer {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

struct Object;
void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(Handle* handle, Object* object, int kind, uint32_t value);

// The kind-204 handle for the object and value.
uint32_t BSCRC32_CRC_BSWaterShaderMaterial_ComputeCRC32_2_Databuffer(Object* object, uint32_t value)
{
    Handle handle;
    BSCRC32_GenerateCRC_u_int_void_u_int_u_int(&handle, object, 204, value);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_BSWaterShaderMaterial_ComputeCRC32_2_Databuffer

// @f4 0x14288aa80
namespace ns_BSCRC32_CRC_BSWaterShaderMaterial {
void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0xCC-byte object, continuing from seed.
uint32_t BSCRC32_CRC_BSWaterShaderMaterial(const void* object, uint32_t seed, void* unused)
{
    uint32_t result;
    BSCRC32_GenerateCRC_u_int_void_u_int_u_int(&result, object, 0xCC, seed);
    return result;
}
}   // namespace ns_BSCRC32_CRC_BSWaterShaderMaterial

// @f4 0x14288aab0
namespace ns_BSWaterShaderMaterial_ComputeCRC32_Databuffer_ctor {
struct Object;

struct Memberb0_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned __int64 u78;
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned __int64 u90;
	unsigned __int64 u98;
	unsigned __int64 ua0;
	unsigned __int64 ua8;
	Memberb0_Object kb0;
};

void NiPlane_ctor_void(void*);

Object* BSWaterShaderMaterial_ComputeCRC32_Databuffer_ctor(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u58 = 0;
	apThis->u60 = 0;
	apThis->u68 = 0;
	apThis->u70 = 0;
	apThis->u78 = 0;
	apThis->u80 = 0;
	apThis->u88 = 0;
	apThis->u90 = 0;
	apThis->u98 = 0;
	apThis->ua0 = 0;
	apThis->ua8 = 0;
	NiPlane_ctor_void(&apThis->kb0);
	return apThis;
}
}   // namespace ns_BSWaterShaderMaterial_ComputeCRC32_Databuffer_ctor

// @f4 0x14288ab40
namespace ns_BSWaterShaderMaterial_scalar_deleting_dtor {
struct MemoryManager;

extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

class BSWaterShaderMaterial {
public:
    BSWaterShaderMaterial* BSWaterShaderMaterial_scalar_deleting_dtor(uint32_t destructionFlags);
};

void BSWaterShaderMaterial_dtor(BSWaterShaderMaterial* material);

BSWaterShaderMaterial* BSWaterShaderMaterial::BSWaterShaderMaterial_scalar_deleting_dtor(uint32_t destructionFlags)
{
    BSWaterShaderMaterial_dtor(this);
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSWaterShaderMaterial_scalar_deleting_dtor
