// Functions of bshavok/bhkCollisionQuery in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x142af8680
namespace ns_init_ClosestRequestA {
// src: PC_PDB_2019 0x142af8680
// Dynamic initializer of the anonymous-namespace ClosestRequestA pool
// (BSHavok/bhkCollisionQuery.cpp).

struct RequestEntry
{
    __m128 from;          // +0x00
    __m128 to;            // +0x10
    __m128 unset;         // +0x20
    void* owner;          // +0x30
    void* filter;         // +0x38
    unsigned int state;   // +0x40
    unsigned int type;    // +0x44
    unsigned int handle;  // +0x48
    unsigned int pad;     // +0x4c
};

extern RequestEntry ClosestRequestA_2[255];
extern __m128 g_vectorfConstants_2_m128_f32_0;

void atexit_ClosestRequestA();
void atexit_atonexit(void (*callback)());

void init_ClosestRequestA()
{
    __m128 zero = g_vectorfConstants_2_m128_f32_0;
    RequestEntry* entry = ClosestRequestA_2;
    int remaining = 255;

    do
    {
        --remaining;
        entry->from = zero;
        entry->to = zero;
        entry->owner = 0;
        entry->filter = 0;
        entry->state = 0;
        entry->handle = 0xffffffff;
        entry->type = 7;
        ++entry;
    } while (remaining >= 0);

    atexit_atonexit(&atexit_ClosestRequestA);
}
}   // namespace ns_init_ClosestRequestA

// @f4 0x142af86e0
namespace ns_init_ClosestResultA {
// src: reasoned from the collision result's invalid body and material identifiers.
struct hknpBodyIdTag;
struct hknpMaterialIdTag;
typedef hkHandle<uint32_t, 0x7fffffff, hknpBodyIdTag> hknpBodyId;
typedef hkHandle<uint16_t, 0xffff, hknpMaterialIdTag> hknpMaterialId;

// src: PC_PDB_2019, with field names inferred from the collision result layout.
struct hknpCollisionResult
{
    struct BodyInfo
    {
        BodyInfo() throw();

        hknpBodyId bodyId;
        hknpMaterialId materialId;
        uint32_t shapeKey;
        uint32_t collisionFilterInfo;
        uint64_t userData;
    };

    hknpCollisionResult() throw()
    {
        querySpecificData = 0;
        position.setZero();
        normal.setZero();
        fraction = 3.40282e+38f;
        queryBodyInfo.bodyId = hknpBodyId::invalid();
        queryBodyInfo.shapeKey = 0xffffffff;
        queryBodyInfo.materialId = hknpMaterialId::invalid();
        queryBodyInfo.collisionFilterInfo = 0;
        queryBodyInfo.userData = 0;
        hitBodyInfo.bodyId = hknpBodyId::invalid();
        hitBodyInfo.shapeKey = 0xffffffff;
        hitBodyInfo.materialId = hknpMaterialId::invalid();
        hitBodyInfo.collisionFilterInfo = 0;
        hitBodyInfo.userData = 0;
    }

    hkVector4f position;
    hkVector4f normal;
    float fraction;
    BodyInfo queryBodyInfo;
    BodyInfo hitBodyInfo;
    uint64_t querySpecificData;
};

extern hknpCollisionResult ClosestResultA[256];

// src: PC_PDB_2019 0x142af86e0
void InitializeClosestResultA()
{
    ::new (ClosestResultA) hknpCollisionResult[256];
}
}   // namespace ns_init_ClosestResultA

// @f4 0x142af87a0
namespace ns_init_RayCastRequestA {
// src: PC_PDB_2019 0x142af87a0
// Dynamic initializer of the anonymous-namespace RayCastRequestA pool
// (BSHavok/bhkCollisionQuery.cpp).

struct RequestEntry
{
    __m128 from;          // +0x00
    __m128 to;            // +0x10
    __m128 unset;         // +0x20
    void* owner;          // +0x30
    void* filter;         // +0x38
    unsigned int state;   // +0x40
    unsigned int type;    // +0x44
    unsigned int handle;  // +0x48
    unsigned int pad;     // +0x4c
};

extern RequestEntry RayCastRequestA_2[255];
extern __m128 g_vectorfConstants_2_m128_f32_0;

void atexit_RayCastRequestA();
void atexit_atonexit(void (*callback)());

void init_RayCastRequestA()
{
    __m128 zero = g_vectorfConstants_2_m128_f32_0;
    RequestEntry* entry = RayCastRequestA_2;
    int remaining = 255;

    do
    {
        --remaining;
        entry->from = zero;
        entry->to = zero;
        entry->owner = 0;
        entry->filter = 0;
        entry->state = 0;
        entry->handle = 0xffffffff;
        entry->type = 7;
        ++entry;
    } while (remaining >= 0);

    atexit_atonexit(&atexit_RayCastRequestA);
}
}   // namespace ns_init_RayCastRequestA

// @f4 0x142af8800
namespace ns_init_RayCastResultA {
// src: reasoned from the collision result's invalid body and material identifiers.
struct hknpBodyIdTag;
struct hknpMaterialIdTag;
typedef hkHandle<uint32_t, 0x7fffffff, hknpBodyIdTag> hknpBodyId;
typedef hkHandle<uint16_t, 0xffff, hknpMaterialIdTag> hknpMaterialId;

// src: PC_PDB_2019, with field names inferred from the collision result layout.
struct hknpCollisionResult
{
    struct BodyInfo
    {
        BodyInfo() throw();

        hknpBodyId bodyId;
        hknpMaterialId materialId;
        uint32_t shapeKey;
        uint32_t collisionFilterInfo;
        uint64_t userData;
    };

    hknpCollisionResult() throw()
    {
        querySpecificData = 0;
        position.setZero();
        normal.setZero();
        fraction = 3.40282e+38f;
        queryBodyInfo.bodyId = hknpBodyId::invalid();
        queryBodyInfo.shapeKey = 0xffffffff;
        queryBodyInfo.materialId = hknpMaterialId::invalid();
        queryBodyInfo.collisionFilterInfo = 0;
        queryBodyInfo.userData = 0;
        hitBodyInfo.bodyId = hknpBodyId::invalid();
        hitBodyInfo.shapeKey = 0xffffffff;
        hitBodyInfo.materialId = hknpMaterialId::invalid();
        hitBodyInfo.collisionFilterInfo = 0;
        hitBodyInfo.userData = 0;
    }

    hkVector4f position;
    hkVector4f normal;
    float fraction;
    BodyInfo queryBodyInfo;
    BodyInfo hitBodyInfo;
    uint64_t querySpecificData;
};

extern hknpCollisionResult RayCastResultA[256];

// src: PC_PDB_2019 0x142af86e0
void init_RayCastResultA()
{
    ::new (RayCastResultA) hknpCollisionResult[256];
}
}   // namespace ns_init_RayCastResultA

// @f4 0x142af88c0
namespace ns_init_RequestBufferALock {
extern unsigned char RequestBufferALock[];
void BSReadWriteLock_ctor(void*);

void init_RequestBufferALock()
{
    BSReadWriteLock_ctor(RequestBufferALock);
}
}   // namespace ns_init_RequestBufferALock

// @f4 0x142af88d0
namespace ns_init_ShapeCastRequestA {
// src: PC_PDB_2019 0x142af88d0
// Dynamic initializer of the 255-entry request pool in bhkCollisionQuery.cpp.

struct RequestEntry
{
    __m128 from;          // 0x00
    __m128 to;            // 0x10
    __m128 unset;         // 0x20
    void* owner;          // 0x30
    void* filter;         // 0x38
    unsigned int state;   // 0x40
    unsigned int type;    // 0x44
    unsigned int handle;  // 0x48
    unsigned int pad;     // 0x4c
};

extern RequestEntry ShapeCastRequestA[255];
extern __m128 g_vectorfConstants_2_m128_f32_0;

void atexit_ShapeCastRequestA();
void atexit_atonexit(void (*callback)());

void init_ShapeCastRequestA()
{
    __m128 zero = g_vectorfConstants_2_m128_f32_0;
    RequestEntry* entry = ShapeCastRequestA;
    int remaining = 255;

    do
    {
        --remaining;
        entry->from = zero;
        entry->to = zero;
        entry->owner = 0;
        entry->filter = 0;
        entry->state = 0;
        entry->handle = 0xffffffff;
        entry->type = 7;
        ++entry;
    } while (remaining >= 0);

    atexit_atonexit(&atexit_ShapeCastRequestA);
}
}   // namespace ns_init_ShapeCastRequestA

// @f4 0x142af8930
namespace ns_init_ShapeCastResultA {
// src: reasoned from the collision result's invalid body and material identifiers.
struct hknpBodyIdTag;
struct hknpMaterialIdTag;
typedef hkHandle<uint32_t, 0x7fffffff, hknpBodyIdTag> hknpBodyId;
typedef hkHandle<uint16_t, 0xffff, hknpMaterialIdTag> hknpMaterialId;

// src: PC_PDB_2019, with field names inferred from the collision result layout.
struct hknpCollisionResult
{
    struct BodyInfo
    {
        BodyInfo() throw();

        hknpBodyId bodyId;
        hknpMaterialId materialId;
        uint32_t shapeKey;
        uint32_t collisionFilterInfo;
        uint64_t userData;
    };

    hknpCollisionResult() throw()
    {
        querySpecificData = 0;
        position.setZero();
        normal.setZero();
        fraction = 3.40282e+38f;
        queryBodyInfo.bodyId = hknpBodyId::invalid();
        queryBodyInfo.shapeKey = 0xffffffff;
        queryBodyInfo.materialId = hknpMaterialId::invalid();
        queryBodyInfo.collisionFilterInfo = 0;
        queryBodyInfo.userData = 0;
        hitBodyInfo.bodyId = hknpBodyId::invalid();
        hitBodyInfo.shapeKey = 0xffffffff;
        hitBodyInfo.materialId = hknpMaterialId::invalid();
        hitBodyInfo.collisionFilterInfo = 0;
        hitBodyInfo.userData = 0;
    }

    hkVector4f position;
    hkVector4f normal;
    float fraction;
    BodyInfo queryBodyInfo;
    BodyInfo hitBodyInfo;
    uint64_t querySpecificData;
};

extern hknpCollisionResult ShapeCastResultA[256];

// src: PC_PDB_2019 0x142af86e0
void init_ShapeCastResultA()
{
    ::new (ShapeCastResultA) hknpCollisionResult[256];
}
}   // namespace ns_init_ShapeCastResultA

// @f4 0x142af89f0
namespace ns_init_bDrawVDBClosestResults {
// Static initializer: with the thread's context value temporarily set to 99, registers the setting at
// bDrawVDBClosestResults_2 with the INI setting collection, then queues its exit-time teardown.

extern __declspec(thread) int32_t etMemContextS_2;

struct SettingCollectionBase
{
	virtual void Unk00();
	virtual void AddSetting(void* a_setting);
};

extern SettingCollectionBase* SettingT_INISettingCollection_pCollection;

struct SettingData
{
	uint64_t unk00;  // 00
};

extern SettingData bDrawVDBClosestResults_2;

void SettingT_INISettingCollection_InitCollection();
void atexit_bDrawVDBClosestResults();
int atexit_atonexit(void (*a_func)());

void init_bDrawVDBClosestResults()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->AddSetting(&bDrawVDBClosestResults_2);
	etMemContextS_2 = saved;
	atexit_atonexit(atexit_bDrawVDBClosestResults);
}
}   // namespace ns_init_bDrawVDBClosestResults

// @f4 0x142af8a50
namespace ns_init_bDrawVDBContactResults {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bDrawVDBContactResults_2;   // INISetting "bDrawVDBContactResults:CollisionQuery"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bDrawVDBContactResults();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDrawVDBContactResults:CollisionQuery": registers it with the INISettingCollection.
// src: STRING "bDrawVDBContactResults:CollisionQuery" (the key of the setting at bDrawVDBContactResults_2)
void InitINISetting_bDrawVDBContactResults_CollisionQuery()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bDrawVDBContactResults_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bDrawVDBContactResults);
}
}   // namespace ns_init_bDrawVDBContactResults

// @f4 0x142af8ab0
namespace ns_init_bDrawVDBRaycastResults {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bDrawVDBRaycastResults_2;   // INISetting "bDrawVDBRaycastResults:CollisionQuery"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bDrawVDBRaycastResults();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDrawVDBRaycastResults:CollisionQuery": registers it with the INISettingCollection.
// src: STRING "bDrawVDBRaycastResults:CollisionQuery" (the key of the setting at bDrawVDBRaycastResults_2)
void InitINISetting_bDrawVDBRaycastResults_CollisionQuery()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bDrawVDBRaycastResults_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bDrawVDBRaycastResults);
}
}   // namespace ns_init_bDrawVDBRaycastResults

// @f4 0x142af8b10
namespace ns_init_bForceToPPU {
struct INISetting;

struct INISettings
{
    virtual void Destroy();
    virtual void Add(INISetting* setting);
};

extern __declspec(thread) int32_t etMemContextS_2;
extern INISettings* SettingT_INISettingCollection_pCollection;
extern INISetting bForceToPPU_2;

void SettingT_INISettingCollection_InitCollection();
void atexit_bForceToPPU();
int atexit_atonexit(void (*cleanup)());

int init_bForceToPPU()
{
    int32_t* context = &etMemContextS_2;
    int32_t previous = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bForceToPPU_2);
    *context = previous;

    return atexit_atonexit(atexit_bForceToPPU);
}
}   // namespace ns_init_bForceToPPU

// @f4 0x142af8b70
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCollisionQuery {
extern float fHk2BSScaleSC_bhkCollisionQuery;
extern float fBS2HkScaleSC_bhkCollisionQuery;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkCollisionQuery()
{
    fBS2HkScaleSC_bhkCollisionQuery = 1.0f / fHk2BSScaleSC_bhkCollisionQuery;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCollisionQuery

// @f4 0x142af8b90
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCollisionQuery {
extern float fBS2HkScaleSC_bhkCollisionQuery;
extern float vBS2HkScaleSC_bhkCollisionQuery;
extern float vBS2HkScaleSC_m128_f32_1_bhkCollisionQuery;
extern float vBS2HkScaleSC_m128_f32_2_bhkCollisionQuery;

void init_bhkConvert_vBS2HkScaleSC_bhkCollisionQuery()
{
	vBS2HkScaleSC_bhkCollisionQuery = fBS2HkScaleSC_bhkCollisionQuery;
	vBS2HkScaleSC_m128_f32_1_bhkCollisionQuery = fBS2HkScaleSC_bhkCollisionQuery;
	vBS2HkScaleSC_m128_f32_2_bhkCollisionQuery = fBS2HkScaleSC_bhkCollisionQuery;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCollisionQuery
