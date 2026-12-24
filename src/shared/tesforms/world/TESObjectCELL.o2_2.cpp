// Functions of shared/tesforms/world/TESObjectCELL in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "TESForm.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>

// @f4 0x1403be460
namespace ns_TESObjectCELL_GetHasTempData {
struct Flags
{
	char pad00[0x40];
	unsigned char ucLow : 4;
	unsigned char ucField : 1;
};

bool TESObjectCELL_GetHasTempData(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace ns_TESObjectCELL_GetHasTempData

// @f4 0x1403be470
namespace ns_TESObjectCELL_SetHasTempData {
// An object with 16-bit flags at +0x40.  src: reasoned name
struct Flags {
    char unknown000[0x40];
    uint16_t bits;

    void TESObjectCELL_SetHasTempData(bool on);
};

// Turns flag 0x10 on or off.
void Flags::TESObjectCELL_SetHasTempData(bool on)
{
    if (on)
        bits |= 0x10;
    else
        bits &= ~0x10;
}
}   // namespace ns_TESObjectCELL_SetHasTempData

// @f4 0x1403be490
namespace ns_TESObjectCELL_GetVisibilityFilename {
class TESFile;
class TESForm;
class TESObjectCELL;
int BSsprintf(char *, unsigned __int64, char const *, ...);
class TESForm {
public:
    TESFile * GetFile(int);
};
class TESObjectCELL {
public:
    void GetVisibilityFilename(char * apOutBuffer, unsigned int auiBufferSize) const;
};

inline bool bit_7(uint32_t f) { return (f >> 7) & 1; }

// src: PC_PDB_2019 0x1403be490
void TESObjectCELL::GetVisibilityFilename(char * apOutBuffer, unsigned int auiBufferSize) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v1;
    uint32_t v2;

    if ((apOutBuffer != (char *)0x0) && (auiBufferSize != 0)) {
        v1 = ((uint8_t *)(((TESForm *)((uint8_t *)self))->GetFile(0)));
        if ((v1 != (uint8_t *)0x0) && (!bit_7(*(uint32_t *)(self + 0x10)))) {
            v2 = *(uint32_t *)(self + 0xe8);
            if (v2 == 0xffffffff) {
                v2 = *(uint32_t *)(self + 0x14);
            }
            BSsprintf(apOutBuffer, auiBufferSize, (char const *)("Data\\Vis\\%s\\%08X.uvd"), v1 + 0x70, v2 & 0xffffff);
            return;
        }
        *apOutBuffer = '\0';
    }
    return;
}
}   // namespace ns_TESObjectCELL_GetVisibilityFilename

// @f4 0x1403be530
namespace ns_TESObjectCELL_QueueVisibilityData {
class TESFile
{
public:
    char pad00[0x70];
    char filename[0x104];       // 0x70
};

class TESForm
{
public:
    TESFile* GetFile(int index);

    bool IsFlag80() const { return (flags >> 7) & 1; }

    void* vtable;               // 0x00
    char pad08[0x10 - 0x8];
    uint32_t flags;             // 0x10
    uint32_t formID;            // 0x14
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Streamed resource entry; bits 28-30 of the flags are its state.
struct ResourceEntry
{
    char pad00[0xC];
    volatile uint32_t flags;    // 0x0C: updated by the loader threads
    char pad10[0x20 - 0x10];

    bool IsLoaded() const
    {
        uint32_t state = flags & 0x70000000;
        return state == 0x30000000 || state == 0x40000000;
    }
};

int BSPrecomputedVisibility_BSVisDB_Request_BSVisDB_2(const char* path, ResourceEntry** entry, uint32_t flag);

class VisibilityOwner : public TESForm
{
public:
    void TESObjectCELL_QueueVisibilityData();

    char pad18[0xE0 - 0x18];
    ResourceEntry* visibility;    // 0xE0
    uint32_t visibilityID;                  // 0xE8
    uint16_t field_ec;                      // 0xEC
};

void VisibilityOwner::TESObjectCELL_QueueVisibilityData()
{
    if (!visibility || !visibility->IsLoaded())
    {
        TESFile* file = GetFile(0);
        if (file && !IsFlag80())
        {
            uint32_t id = visibilityID;
            if (id == 0xFFFFFFFF)
                id = formID;
            char path[0x104];
            FormatTextBuffer(path, sizeof(path), "Data\\Vis\\%s\\%08X.uvd", file->filename, id & 0xFFFFFF);
            if (path[0] && BSPrecomputedVisibility_BSVisDB_Request_BSVisDB_2(path, &visibility, 1) != 1)
                return;
        }
        field_ec = 0;
    }
}
}   // namespace ns_TESObjectCELL_QueueVisibilityData

// @f4 0x1403be5f0
namespace ns_TESObjectCELL_LoadAndAttachVisibilityData {
class TESFile
{
public:
    char pad00[0x70];
    char filename[0x104];       // 0x70
};

class TESForm
{
public:
    TESFile* GetFile(int index);

    bool IsFlag80() const { return (flags >> 7) & 1; }

    void* vtable;               // 0x00
    char pad08[0x10 - 0x8];
    uint32_t flags;             // 0x10
    uint32_t formID;            // 0x14
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Streamed resource entry; bits 28-30 of the flags are its state.
struct ResourceEntry
{
    char pad00[0xC];
    volatile uint32_t flags;    // 0x0C: updated by the loader threads
    char pad10[0x20 - 0x10];
    void* data;                 // 0x20

    bool IsLoaded() const
    {
        uint32_t state = flags & 0x70000000;
        return state == 0x30000000 || state == 0x40000000;
    }
};

void BSPrecomputedVisibility_BSVisDB_Demand_BSVisDB_2(const char* path, ResourceEntry** entry);
void BSPrecomputedVisibility_MultiCellVisibilityData_AddCellVisibilityData(void* manager, uint32_t formID, void** data);

extern void* BSTSingletonSDMBase_pinstanceS_31;

class VisibilityOwner : public TESForm
{
public:
    void TESObjectCELL_LoadAndAttachVisibilityData();

    char pad18[0xE0 - 0x18];
    ResourceEntry* visibility;    // 0xE0
    uint32_t visibilityID;                  // 0xE8: -1 = use the form ID
};

// Requests the form's precomputed visibility file (Data\Vis\<plugin>\<id>.uvd) and registers it once loaded.
void VisibilityOwner::TESObjectCELL_LoadAndAttachVisibilityData()
{
    if (!visibility || !visibility->IsLoaded())
    {
        TESFile* file = GetFile(0);
        if (file && !IsFlag80())
        {
            uint32_t id = visibilityID;
            if (id == 0xFFFFFFFF)
                id = formID;
            char path[0x104];
            FormatTextBuffer(path, sizeof(path), "Data\\Vis\\%s\\%08X.uvd", file->filename, id & 0xFFFFFF);
            if (path[0])
                BSPrecomputedVisibility_BSVisDB_Demand_BSVisDB_2(path, &visibility);
        }
    }
    if (visibility && visibility->IsLoaded() && visibility->data)
        BSPrecomputedVisibility_MultiCellVisibilityData_AddCellVisibilityData(BSTSingletonSDMBase_pinstanceS_31, formID, &visibility->data);
}
}   // namespace ns_TESObjectCELL_LoadAndAttachVisibilityData

// @f4 0x1403be700
namespace ns_TESObjectCELL_LoadedVisibleDistantRef {
struct Target
{
    uint8_t  unk000[0x1b8];
    uint32_t unk1B8; // 0x1b8
};

struct Data
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual Target* GetTarget(); // slot 6

    uint8_t  unk008[0x100];
    uint64_t flags; // 0x108
};

struct Source
{
    Data* GetData() { return ((Data* (*)(Source*))(*(void***)this)[140])(this); }
};

struct Object
{
    void TESObjectCELL_LoadedVisibleDistantRef(Source* source);
};

void Object::TESObjectCELL_LoadedVisibleDistantRef(Source* source)
{
    Data* data = source->GetData();
    if ((uint8_t)(data->flags >> 14) & 1)
    {
        Target* target = data->GetTarget();
        if (target)
        {
            target->unk1B8 = 0;
        }
    }
}
}   // namespace ns_TESObjectCELL_LoadedVisibleDistantRef

// @f4 0x1403be750
namespace ns_TESObjectCELL_QReadyToHideLOD {
struct Object;
struct Type1_d0;

struct Object
{
	char pad00[0xd0];
	Type1_d0* pd0;
};

struct Type1_d0
{
	char pad00[0x1f8];
	unsigned __int64 u1f8;
	char pad200[0x10];
	unsigned int u210;
};

extern unsigned __int64 appTimer_uiLastTime;

unsigned char TESObjectCELL_QReadyToHideLOD(Object* apThis)
{
	Type1_d0* v0 = apThis->pd0;
	if (v0)
	{
	unsigned __int64 v1 = v0->u1f8;
	if (appTimer_uiLastTime > v1)
	{
	if (v0->u210)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_TESObjectCELL_QReadyToHideLOD

// @f4 0x1403be920
namespace ns_TESObjectCELL_GetLoadingTempData {
// Thread-local byte holding the cell's temporary loading data.  // src: PDB 1.10.155
extern __declspec(thread) unsigned char TESObjectCELL_bLoadingTempData;

// TESObjectCELL::GetLoadingTempData  // src: PDB 1.10.155
unsigned char TESObjectCELL_GetLoadingTempData()
{
    return TESObjectCELL_bLoadingTempData;
}
}   // namespace ns_TESObjectCELL_GetLoadingTempData

// @f4 0x1403be950
namespace ns_TESObjectCELL_SetLoadingTempData {
extern __declspec(thread) uint8_t TESObjectCELL_bLoadingTempData;
// src: reasoned — assigns the thread-local processing flag.
void SetThreadProcessingFlag(uint8_t value) { TESObjectCELL_bLoadingTempData = value; }
}   // namespace ns_TESObjectCELL_SetLoadingTempData

// @f4 0x1403be980
namespace ns_TESObjectCELL_RENDER_DATA_ctor {
// src: reasoned name
struct Limits {
    uint32_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
    int64_t last;
    uint32_t count;

    Limits* TESObjectCELL_RENDER_DATA_ctor();
};

// Starts with the default limits.
Limits* Limits::TESObjectCELL_RENDER_DATA_ctor()
{
    first = 1200;
    second = 800000;
    third = 100;
    fourth = 15;
    last = -1;
    count = 8;
    return this;
}
}   // namespace ns_TESObjectCELL_RENDER_DATA_ctor

// @f4 0x1403be9c0
namespace ns_TESObjectCELL_RENDER_TEST_DATA_ctor {
void TESObjectCELL_DefaultRenderTestCallback();

class TESObjectCELL {
public:
    struct RENDER_DATA {
        int32_t unk00;
        int32_t unk04;
        int32_t unk08;
        int32_t unk0C;
        int64_t unk10;
        int32_t unk18;
        int32_t unk1C;

        RENDER_DATA()
            : unk00(0x4B0)
            , unk04(0xC3500)
            , unk08(0x64)
            , unk0C(0x0F)
            , unk10(-1)
            , unk18(8)
        {}
    };

    struct RENDER_TEST_DATA {
        RENDER_DATA Thresholds;
        void (*pFailureCallbackFunc)();
        void* pFailureCallbackData;

        RENDER_TEST_DATA();
    };
};

// src: PC_PDB_2019 0x1403be9c0
TESObjectCELL::RENDER_TEST_DATA::RENDER_TEST_DATA()
    : Thresholds()
    , pFailureCallbackFunc(&TESObjectCELL_DefaultRenderTestCallback)
    , pFailureCallbackData(0)
{}
}   // namespace ns_TESObjectCELL_RENDER_TEST_DATA_ctor

// @f4 0x1403bef30
namespace ns_TESObjectCELL_RenderTestPos {
namespace DirectX {
void XMScalarSinCos(float *sine, float *cosine, float radians);
}
extern const __m128 DirectX_g_XMIdentityR2, DirectX_g_XMIdentityR0, DirectX_g_XMNegateX, DirectX_g_XMNegateY;

static inline void makeZRotation(NiMatrix3 &rot, float angle) {
    float sinAngle, cosAngle;
    DirectX::XMScalarSinCos(&sinAngle, &cosAngle, angle);
    __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
    __m128 x = _mm_unpacklo_ps(c, s);
    _mm_store_ps(rot.m_pEntry[0].m_pt, x);
    _mm_store_ps(rot.m_pEntry[1].m_pt, _mm_mul_ps(_mm_shuffle_ps(x, x, 0xe1), DirectX_g_XMNegateX));
    _mm_store_ps(rot.m_pEntry[2].m_pt, DirectX_g_XMIdentityR2);
}

static inline void makeXRotation(NiMatrix3 &rot, float angle) {
    float sinAngle, cosAngle;
    DirectX::XMScalarSinCos(&sinAngle, &cosAngle, angle);
    const __m128 &c = _mm_set_ss(cosAngle);
    const __m128 &s = _mm_set_ss(sinAngle);
    const __m128 &y = _mm_shuffle_ps(c, s, 0xc3);
    _mm_store_ps(rot.m_pEntry[0].m_pt, DirectX_g_XMIdentityR0);
    _mm_store_ps(rot.m_pEntry[1].m_pt, y);
    _mm_store_ps(rot.m_pEntry[2].m_pt, _mm_mul_ps(_mm_shuffle_ps(y, y, 0xd8), DirectX_g_XMNegateY));
}

static inline __m128 rotateRow(__m128 row, const __m128 &xAxis, const __m128 &yAxis, const __m128 &zAxis) {
    const __m128 &xLane = _mm_shuffle_ps(row, row, 0);
    const __m128 &yLane = _mm_shuffle_ps(row, row, 0x55);
    const __m128 &zLane = _mm_shuffle_ps(row, row, 0xaa);
    __m128 x = _mm_mul_ps(xLane, xAxis);
    __m128 y = _mm_mul_ps(yLane, yAxis);
    __m128 z = _mm_mul_ps(zLane, zAxis);
    return _mm_add_ps(_mm_add_ps(y, x), z);
}

static inline void copyRotation(NiMatrix3 &dest, const NiMatrix3 &src) {
    _mm_store_ps(dest.m_pEntry[0].m_pt, _mm_load_ps(src.m_pEntry[0].m_pt));
    _mm_store_ps(dest.m_pEntry[1].m_pt, _mm_load_ps(src.m_pEntry[1].m_pt));
    _mm_store_ps(dest.m_pEntry[2].m_pt, _mm_load_ps(src.m_pEntry[2].m_pt));
}

extern float DEG_TO_RAD_TESObjectCELL;
class TESObjectCELL : public TESForm {
public:
  struct RENDER_TEST_DATA;
  static bool RenderTestPosRot(TESObjectCELL *, const NiPoint3 &,
                               const NiMatrix3 &, RENDER_TEST_DATA *);
  static bool RenderTestPos(TESObjectCELL *, const NiPoint3 &,
                            RENDER_TEST_DATA *);
};

// src: PC_PDB_2019 0x1403bef30
bool TESObjectCELL::RenderTestPos(TESObjectCELL *apCell,
                                  const NiPoint3 &aTestPos,
                                  RENDER_TEST_DATA *apTestData) {
  bool passed = true;
  int pitch = 45;
  for (size_t elevations = 3; elevations; --elevations) {
    float radiansPerDegree = DEG_TO_RAD_TESObjectCELL;
    NiMatrix3 pitchRotation;
    const float &pitchRadians = -(pitch * radiansPerDegree);
    makeXRotation(pitchRotation, pitchRadians);
    pitch -= 45;

    int yaw = 0;
    size_t directions = 8;
    for (;;) {
      NiMatrix3 yawRotation;
      makeZRotation(yawRotation, -(yaw * radiansPerDegree));
      NiMatrix3 testrot;
      copyRotation(testrot, pitchRotation);

      yaw += 45;

      NiMatrix3 product;
      const __m128 xAxis = _mm_load_ps(yawRotation.m_pEntry[0].m_pt);
      const __m128 yAxis = _mm_load_ps(yawRotation.m_pEntry[1].m_pt);
      const __m128 zAxis = _mm_load_ps(yawRotation.m_pEntry[2].m_pt);
      _mm_store_ps(product.m_pEntry[0].m_pt,
                   rotateRow(_mm_load_ps(testrot.m_pEntry[0].m_pt), xAxis, yAxis, zAxis));
      _mm_store_ps(product.m_pEntry[1].m_pt,
                   rotateRow(_mm_load_ps(testrot.m_pEntry[1].m_pt), xAxis, yAxis, zAxis));
      {
        const __m128 row = _mm_load_ps(testrot.m_pEntry[2].m_pt);
        __m128 x = _mm_mul_ps(_mm_shuffle_ps(row, row, 0), xAxis);
        __m128 y = _mm_mul_ps(_mm_shuffle_ps(row, row, 0x55), yAxis);
        __m128 z = _mm_mul_ps(_mm_shuffle_ps(row, row, 0xaa), zAxis);
        _mm_store_ps(product.m_pEntry[2].m_pt, _mm_add_ps(_mm_add_ps(y, x), z));
      }
      copyRotation(testrot, product);

      if (!RenderTestPosRot(apCell, aTestPos, testrot, apTestData))
        passed = false;
      if (!--directions)
        break;
      radiansPerDegree = DEG_TO_RAD_TESObjectCELL;
    }
  }
  return passed;
}
}   // namespace ns_TESObjectCELL_RenderTestPos

// @f4 0x1403c6730
namespace ns_hknpClosestPointFuncs_externMeshVsShape_TESObjectCELL {
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct KeyPath
{
    // Appends a child index in the next numBits bits; the unused low bits stay set.
    void Append(int index, int numBits)
    {
        int newSize = size + numBits;
        key = (key & hknpShapeKeyPath_usedBitsMaskTable[size]) | (((index + 1) << (sizeof(key) * 8 - newSize)) - 1);
        size += numBits;
    }

    unsigned int key;           // 0x00
    int size;                   // 0x04
};

// A collection of child shapes.
struct ChildCollection
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual int GetCount();
    virtual void GetChild(int index, void* child);
    virtual unsigned short GetChildKey(int index);
};

// A shape whose children are walked.
struct Shape
{
    char pad00[0x12];
    unsigned char keyBits;                  // 0x12
    char pad13[0x60 - 0x13];
    ChildCollection* children;    // 0x60
};

// The shape a child is unpacked into.
struct ChildShape
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// The query being run (0x38 bytes).
struct Query
{
    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    void* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
struct Context
{
    Context(const Context& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    KeyPath path;     // 0x18
    void* unk20;                // 0x20
    void* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

struct Filter
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// Told about each child before it is processed.
struct ChildListener
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void OnChild(unsigned short childKey, int kind, void* context0, void* context8, Shape* shape,
                         unsigned int key, ChildShape* child, void** queryData);
};

struct Walker
{
    void* dispatcher;                       // 0x00
    ChildListener* listener;      // 0x08
    ChildShape* childShape;       // 0x10
};

struct ChildData
{
    __m128 unk00;
};

// The bounds of a child: lower and upper corner.
struct ChildBounds
{
    ChildData lower;
    ChildData upper;
};

void hknpTriangleShape_setVertices(ChildShape* child, ChildData* data, ChildData* out0,
                   ChildData* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker* walker, Query* query, Context* context,
                   const Filter* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape_TESObjectCELL(Walker* walker, const Query* query, const Context* context,
                   const Filter* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9)
{
    Shape* shape = (Shape*)query->shape;
    ChildCollection* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData data;
        children->GetChild(i, &data);
        ChildShape* child = walker->childShape;
        ChildBounds bounds;
        hknpTriangleShape_setVertices(child, &data, &bounds.lower, &bounds.upper);
        child->filterInfo = filter->filterInfo;

        Context childContext(*context);
        childContext.path.Append(i, shape->keyBits);

        Query childQuery = *query;
        childQuery.shape = child;

        if (walker->listener)
        {
            unsigned short childKey = children->GetChildKey(i);
            walker->listener->OnChild(childKey, 4, context->unk00, context->unk08, shape, childContext.path.key, child,
                                      &childQuery.unk08);
        }
        hknpCollisionQueryDispatcherBase_getClosestPoints(walker->dispatcher, walker, &childQuery, &childContext, filter, arg5, arg6, arg7, arg8, arg9);
    }
}
}   // namespace ns_hknpClosestPointFuncs_externMeshVsShape_TESObjectCELL

// @f4 0x1403c6970
namespace ns_hknpClosestPointFuncs_compoundVsShape_TESObjectCELL {
// stand-in: hkVector4 (Havok SIMD vector)
struct hkVector4 {
    hkVector4() {}
    hkVector4(const hkVector4& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// stand-in: hkTransform (rotation columns, then the translation)
struct hkTransform {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const hkTransform& a, const hkTransform& b);

    hkVector4 m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(hkTransform& out, const hkTransform& aTb, const hkTransform& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4 g_vectorfConstants_3_m128_f32_0;   // (1, 1, 1, 1)
extern const hkVector4 g_vectorfConstants_35_m128_f32_0;   // the scale tolerance
extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];  // key masks by the number of bits used

// stand-in: hknpShape
struct hknpShape {
    uint8_t pad00[0x12];
    uint8_t m_numShapeKeyBits;          // 12
    uint8_t pad13;
    float m_convexRadius;               // 14
};

// stand-in: hknpShapeInstance (0x80 bytes)
struct hknpShapeInstance {
    hkTransform m_transform;            // 00 (w of the first column holds flags)
    hkVector4 m_scale;                  // 40
    const hknpShape* m_shape;           // 50
    uint16_t m_shapeTag;                // 58
    uint8_t pad5a[0x60 - 0x5a];
    uint8_t m_isFree;                   // 60
    uint8_t pad61[0x80 - 0x61];
};

// stand-in: hknpStaticCompoundShape
struct hknpStaticCompoundShape : hknpShape {
    uint8_t pad18[0x60 - 0x18];
    // walks the instances in use (free slots are skipped)
    struct Iterator {
        Iterator(const hknpStaticCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_instanceCount) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isFree)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        int16_t getIndex() const { return (int16_t)m_index; }

        const hknpStaticCompoundShape& m_shape;
        int m_index;
    };

    hknpShapeInstance* m_instances;     // 60
    int m_instanceCount;                // 68
};

// stand-in: the shape key path of a query
struct hknpShapeKeyPath {
    // appends the key of a child to the path
    void appendSubKey(uint32_t subKey, uint8_t numBits)
    {
        const int newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};

// stand-in: hkPadSpu<T> (a plain wrapper on PC)
template <class T>
class hkPadSpu {
public:
    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    operator T() const { return m_storage; }
    T operator->() const { return m_storage; }

private:
    T m_storage;
};

// stand-in: hknpShapeQueryInfo
struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeAabb = other.m_shapeAabb;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeHasFlippedFaces = other.m_shapeHasFlippedFaces;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const void*> m_body;                 // 00
    hkPadSpu<const hknpShape*> m_rootShape;       // 08
    hkPadSpu<const hknpShape*> m_parentShape;     // 10
    hknpShapeKeyPath m_shapeKeyPath;    // 18
    hkPadSpu<const hkTransform*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4 m_shapeScale;             // 40
    hkVector4 m_shapeScaleOffset;       // 50
};

// stand-in: the target of the query and its filter data
struct hknpQueryFilterData {
    uint64_t q0;
    uint64_t q1;
};

struct QueryTarget {
    uint64_t q00;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t q30;                       // 30
};

// stand-in: hknpShapeTagCodec
struct hknpShapeTagCodec {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void decode(uint16_t shapeTag, int context, const void* body, const hknpShape* rootShape,
        const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData);
};

struct hknpCollisionQueryContext;

// stand-in: the dispatcher of shape queries
struct hknpCollisionQueryDispatcher {
    // runs the query against a shape (not bound yet)
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape_TESObjectCELL(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
    const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget, bool swapped,
    void* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)target.m_shape;
    for (hknpStaticCompoundShape::Iterator it(*shape); it.isValid(); it.next()) {
        const hknpShapeInstance& instance = shape->m_instances[it.getIndex()];

        hkTransform queryToInstance;
        queryToInstance.hkTransformf_setMul(queryToTarget, instance.m_transform);

        hkTransform instanceToWorld;
        SetMul(instanceToWorld, *targetInfo.m_shapeToWorld, instance.m_transform);

        const hknpShape* childShape = instance.m_shape;
        hknpShapeQueryInfo instanceInfo = targetInfo;
        instanceInfo.m_shapeKeyPath.appendSubKey(it.getIndex(), shape->m_numShapeKeyBits);
        instanceInfo.m_shapeToWorld = &instanceToWorld;
        instanceInfo.m_shapeAabb = 0;
        instanceInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 scale = instance.m_scale.m_quad;
        __m128 diff = _mm_sub_ps(scale, g_vectorfConstants_3_m128_f32_0.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, g_vectorfConstants_35_m128_f32_0.m_quad)) & 7) != 7) {
            instanceInfo.m_shapeIsScaled = 1;
            instanceInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.m_col[0].m_quad.m128_u32[3] >> 5) & 1;
            instanceInfo.m_shapeScale.m_quad = scale;
            instanceInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
        }

        QueryTarget instanceTarget = target;
        instanceTarget.m_shape = childShape;
        if (context->m_shapeTagCodec)
            context->m_shapeTagCodec->decode(instance.m_shapeTag, 4, targetInfo.m_body, targetInfo.m_rootShape, shape,
                instanceInfo.m_shapeKeyPath.m_key, childShape, &instanceTarget.m_filterData);

        context->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(context, instanceTarget, instanceInfo, query, queryInfo, queryFilterData,
            queryToInstance, swapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsShape_TESObjectCELL

// @f4 0x1403c6cb0
namespace ns_hknpClosestPointFuncs_compoundVsCompound_TESObjectCELL {
struct CollisionContext;
struct ShapeInfo;
struct ShapeTransform;
struct ClosestPointsCollector;

struct CollisionShape
{
    void* vtable;
    uint32_t referenceState;
    uint32_t flags;
    uint16_t dispatchFlags;
    uint8_t dispatchType;
};

struct ClosestPointsQuery
{
    unsigned char queryFilter[0x20];
    CollisionShape* shape;
};

void hknpClosestPointFuncs_getClosestPointsFlipped_TESObjectCELL(CollisionContext* context, const ClosestPointsQuery& query,
                   const ShapeInfo& queryInfo, const CollisionShape* target,
                   const void* targetFilter, const ShapeInfo& targetInfo,
                   const ShapeTransform& queryToTarget, bool swapped, ClosestPointsCollector* collector);

void hknpClosestPointFuncs_compoundVsShape_TESObjectCELL(CollisionContext* context, const ClosestPointsQuery& query,
                   const ShapeInfo& queryInfo, const CollisionShape* target,
                   const void* targetFilter, const ShapeInfo& targetInfo,
                   const ShapeTransform& queryToTarget, bool swapped, ClosestPointsCollector* collector);

void hknpClosestPointFuncs_compoundVsCompound_TESObjectCELL(CollisionContext* context, const ClosestPointsQuery& query,
                  const ShapeInfo& queryInfo, const CollisionShape* target,
                  const void* targetFilter, const ShapeInfo& targetInfo,
                  const ShapeTransform& queryToTarget, bool swapped, ClosestPointsCollector* collector)
{
    if (query.shape->dispatchType > target->dispatchType)
        hknpClosestPointFuncs_getClosestPointsFlipped_TESObjectCELL(context, query, queryInfo, target, targetFilter, targetInfo, queryToTarget, swapped, collector);
    else
        hknpClosestPointFuncs_compoundVsShape_TESObjectCELL(context, query, queryInfo, target, targetFilter, targetInfo, queryToTarget, swapped, collector);
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsCompound_TESObjectCELL

// @f4 0x1403db070
namespace ns_NavMeshArray_GetNavMeshByIndex {
struct BSReadWriteLock
{
    void LockForRead() throw();
    void UnlockRead() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoReadLock
{
    explicit BSAutoReadLock(BSReadWriteLock* l) throw() : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock() throw() { lock->UnlockRead(); }

    BSReadWriteLock* lock;
};

class NavMesh
{
public:
    char pad00[0x30];
    volatile long refCount;     // 0x30
};

struct NavMeshPtr
{
    NavMeshPtr() throw() : pPtr(0) {}
    explicit NavMeshPtr(NavMesh* p) throw() : pPtr(p)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->refCount);
    }
    NavMesh* pPtr;
};

extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

class NavMeshArray
{
public:
    NavMesh** data;         // 0x00
    uint32_t capacity;      // 0x08
    uint32_t pad0c;
    uint32_t size;          // 0x10

    // src: PC_PDB_2019 0x1403db070
    NavMeshPtr GetNavMeshByIndex(uint32_t aiNavMeshIndex);
};

NavMeshPtr NavMeshArray::GetNavMeshByIndex(uint32_t aiNavMeshIndex)
{
    BSAutoReadLock guard(&NavMeshArray_ArrayAccessLock);
    if (aiNavMeshIndex >= size)
        return NavMeshPtr();
    return NavMeshPtr(data[aiNavMeshIndex]);
}
}   // namespace ns_NavMeshArray_GetNavMeshByIndex

// @f4 0x1403db0f0
namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectCELL {
// BSTScatterTableEntry<NiNode*, TESObjectREFR*>: one slot of the hash table.
struct NiNodeTESObjectREFREntry {
    void* key;
    void* value;
    NiNodeTESObjectREFREntry* next;
};

// BSTScatterTableKernel for keys NiNode* and values TESObjectREFR*: the counts of a hash table.
struct NiNodeTESObjectREFREntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    NiNodeTESObjectREFREntry* BSTScatterTableKernel_GetNewEntry_TESObjectCELL(NiNodeTESObjectREFREntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
NiNodeTESObjectREFREntry* NiNodeTESObjectREFREntryKernel::BSTScatterTableKernel_GetNewEntry_TESObjectCELL(NiNodeTESObjectREFREntry* entries)
{
    NiNodeTESObjectREFREntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectCELL

// @f4 0x1403db150
namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectCELL_2 {
// BSTScatterTableEntry<bhkPhysicsSystem*, bhkPhysicsSystem*>: one slot of the hash table.
struct BhkPhysicsSystemBhkPhysicsSystemEntry {
    void* key;
    void* value;
    BhkPhysicsSystemBhkPhysicsSystemEntry* next;
};

// BSTScatterTableKernel for keys bhkPhysicsSystem* and values bhkPhysicsSystem*: the counts of a hash table.
struct BhkPhysicsSystemBhkPhysicsSystemEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BhkPhysicsSystemBhkPhysicsSystemEntry* BSTScatterTableKernel_GetNewEntry_TESObjectCELL_2(BhkPhysicsSystemBhkPhysicsSystemEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BhkPhysicsSystemBhkPhysicsSystemEntry* BhkPhysicsSystemBhkPhysicsSystemEntryKernel::BSTScatterTableKernel_GetNewEntry_TESObjectCELL_2(BhkPhysicsSystemBhkPhysicsSystemEntry* entries)
{
    BhkPhysicsSystemBhkPhysicsSystemEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectCELL_2

// @f4 0x1403db1b0
namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectCELL_3 {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_TESObjectCELL_3(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectCELL_3

// @f4 0x1403db200
namespace ns_NiTPointerListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_GetNext {
// A chain of fixed nodes whose head pointer lives inside another object, so this function is
// handed the address of that pointer rather than the pointer itself. Only the first link slot is
// followed and only the address of the payload is handed back, so nothing here claims what the
// other slot holds or what the payload is; the first argument is never consulted either.
struct Node
{
    Node* links[2];
    unsigned long long payload;
};

void* NiTPointerListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_GetNext(void* context, Node** head)
{
    void* result = &(*head)->payload;
    Node* next = (*head)->links[0];
    *head = next;
    return result;
}
}   // namespace ns_NiTPointerListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_GetNext

// @f4 0x1403db210
namespace ns_BGSEncounterZone_GetNoZone {
extern void* BGSEncounterZone_pNoZone;

void* BGSEncounterZone_GetNoZone()
{
    return BGSEncounterZone_pNoZone;
}
}   // namespace ns_BGSEncounterZone_GetNoZone

// @f4 0x1403db220
namespace ns_TESWorldSpace_GetNorthRotation {
float TESWorldSpace_GetNorthRotation(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x2b8);
}
}   // namespace ns_TESWorldSpace_GetNorthRotation

// @f4 0x1403db230
namespace ns_BSTScatterTableKernel_GetOccupied_TESObjectCELL {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_TESObjectCELL(Node* cur, Node* end)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node*)((char*)cur + 0x18);
    return cur;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_TESObjectCELL

// @f4 0x1403db250
namespace ns_BSTScatterTableKernel_GetOccupied_TESObjectCELL_2 {
// BSTScatterTableKernel_GetOccupied_TESObjectCELL_2: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_TESObjectCELL_2(Entry* a_begin, Entry* a_end)
{
    while (IsEmpty(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_TESObjectCELL_2

// @f4 0x1403db270
namespace ns_BSTScatterTableKernel_GetOccupied_TESObjectCELL_3 {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_TESObjectCELL_3(Node* cur, Node* end)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node*)((char*)cur + 0x18);
    return cur;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_TESObjectCELL_3

// @f4 0x1403db290
namespace ns_BSTScatterTableKernel_GetOccupied_TESObjectCELL_4 {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_TESObjectCELL_4(Node* cur, Node* end)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node*)((char*)cur + 0x18);
    return cur;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_TESObjectCELL_4

// @f4 0x1403db2b0
namespace ns_BSTScatterTableKernel_GetOccupied_TESObjectCELL_5 {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_TESObjectCELL_5(Node* cur, Node* end)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node*)((char*)cur + 0x18);
    return cur;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_TESObjectCELL_5

// @f4 0x1403db2d0
namespace ns_BSTScatterTableKernel_GetOccupied_TESObjectCELL_6 {
// BSTScatterTableKernel_GetOccupied_TESObjectCELL_6: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_TESObjectCELL_6(Entry* a_begin, Entry* a_end)
{
    while (IsEmpty(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_TESObjectCELL_6

// @f4 0x1403db2f0
namespace ns_BGSCombinedCellGeometryDB_Data_GetPhysicsNode {
struct RefCounted
{
    virtual void unk00();
    virtual void release();

    long refCount;
};

struct Holder
{
    char unk00[0x60];
    RefCounted* ptr;
};

void BGSCombinedCellGeometryDB_Data_GetPhysicsNode(Holder* holder, RefCounted** slot)
{
    RefCounted* previous = *slot;
    RefCounted* incoming = holder->ptr;

    if (previous != incoming)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        *slot = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->release();
    }
}
}   // namespace ns_BGSCombinedCellGeometryDB_Data_GetPhysicsNode

// @f4 0x1403db320
namespace ns_BSTSmartPointer_GetPtr_TESObjectCELL {
// Returns the first pointer-sized field of the object. Name unknown.
struct BSTSmartPointer_GetPtr_TESObjectCELL_Holder
{
    void* pFirst;  // 00
};

void* BSTSmartPointer_GetPtr_TESObjectCELL(const BSTSmartPointer_GetPtr_TESObjectCELL_Holder* apHolder)
{
    return apHolder->pFirst;
}
}   // namespace ns_BSTSmartPointer_GetPtr_TESObjectCELL

// @f4 0x1403db330
namespace ns_BSTSmartPointer_GetPtr_TESObjectCELL_2 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTSmartPointer_GetPtr_TESObjectCELL_2(Owner* p) { return p->value; }
}   // namespace ns_BSTSmartPointer_GetPtr_TESObjectCELL_2

// @f4 0x1403db340
namespace ns_BGSCombinedCellGeometryDB_Data_GetRootNode {
struct Object;
struct Local8;

struct Member38_Object
{
	char data[0x20];
	unsigned __int64 u20;
};

struct Object
{
	char pad00[0x38];
	Member38_Object k38;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(void*, unsigned int, unsigned int);
void BSTScatterTableKernel_GetAt_TESObjectCELL_5(void*, unsigned __int64, unsigned int, void*, unsigned __int64);

void BGSCombinedCellGeometryDB_Data_GetRootNode(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	Member38_Object* t = &apThis->k38;
	Local8 kLocal8;
	BSCRC32_GenerateCRC_u_int_u_int_u_int(&kLocal8, auiArg1, 0);
	BSTScatterTableKernel_GetAt_TESObjectCELL_5(t, t->u20, kLocal8.u0, &auiArg1, auiArg2);
}
}   // namespace ns_BGSCombinedCellGeometryDB_Data_GetRootNode

// @f4 0x1403db430
namespace ns_BSTScatterTableDefaultHashPolicy_NiNode_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_NiNode_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&handle, *key, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_NiNode_Hash

// @f4 0x1403db450
namespace ns_BSTScatterTableDefaultHashPolicy_bhkPhysicsSystem_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_bhkPhysicsSystem_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&handle, *key, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_bhkPhysicsSystem_Hash

// @f4 0x1403db470
namespace ns_BSTScatterTableDefaultHashPolicy_Hash_TESObjectCELL {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash_TESObjectCELL(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&handle, *key, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_Hash_TESObjectCELL

// @f4 0x1403db5d0
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_InitialReserve {
struct DispatchView { const void* dispatch; void* receiver; };
extern const char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_InitialReserve(void* self, uint32_t index)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, index, 8);
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_InitialReserve

// @f4 0x1403db720
namespace ns_NiMatrix3_MakeXRotation {
namespace DirectX {
void XMScalarSinCos(float* pSin, float* pCos, float Value);
}

extern "C" const __m128 DirectX_g_XMIdentityR0;
extern "C" const __m128 DirectX_g_XMNegateY;

struct XMMATRIX3_ { __m128 r[3]; };
struct XMMATRIX_ { __m128 r[4]; };
extern "C" const __m128 DirectX_g_XMMaskX;

inline XMMATRIX_ XMMatrixRotationX_(float Angle)
{
    float fSinAngle;
    float fCosAngle;
    DirectX::XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);

    __m128 vSin = _mm_set_ss(fSinAngle);
    __m128 vCos = _mm_set_ss(fCosAngle);
    vCos = _mm_shuffle_ps(vCos, vSin, _MM_SHUFFLE(3, 0, 0, 3));
    XMMATRIX_ M;
    M.r[0] = DirectX_g_XMIdentityR0;
    M.r[1] = vCos;
    vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 1, 2, 0));
    vCos = _mm_mul_ps(vCos, DirectX_g_XMNegateY);
    M.r[2] = vCos;
    M.r[3] = DirectX_g_XMMaskX;
    return M;
}

class NiPoint4 {
public:
    __m128 m_kVector;
};

class NiMatrix3 {
public:
    void MakeXRotation(float fAngle);
    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 0x1403db720
void NiMatrix3::MakeXRotation(float fAngle)
{
    XMMATRIX_ kRot = XMMatrixRotationX_(-fAngle);
    *(XMMATRIX3_*)this = *(XMMATRIX3_*)&kRot;
}
}   // namespace ns_NiMatrix3_MakeXRotation

// @f4 0x1403db790
namespace ns_BSTArray_MoveItems_TESObjectCELL {
struct LOADED_CELL_DATA_AnimatedRefObject;  // LOADED_CELL_DATA::AnimatedRefObject

// BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>
struct LOADED_CELL_DATA_AnimatedRefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void LOADED_CELL_DATA_AnimatedRefObjectArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(LOADED_CELL_DATA::AnimatedRefObject) */);
}
}   // namespace ns_BSTArray_MoveItems_TESObjectCELL

// @f4 0x1403db7c0
namespace ns_BSTArray_MoveItems_TESObjectCELL_2 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_MoveItems_TESObjectCELL(char* apThis, uint32_t auiDest, uint32_t auiSource, uint32_t auiCount)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	pArray->kBase.MoveItems(pArray->kAlloc.data, auiDest, auiSource, auiCount, 0x10);
}
}   // namespace ns_BSTArray_MoveItems_TESObjectCELL_2

// @f4 0x1403db7f0
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_MoveItems {
struct NiPointerTESObjectREFR;  // NiPointer<TESObjectREFR>

// BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>
struct NiPointerTESObjectREFRArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerTESObjectREFRArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<TESObjectREFR>) */);
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_MoveItems

// @f4 0x1403db820
namespace ns_BSTBTreePolicy_MoveToNode_TESObjectCELL {
void BSTBTreePolicy_MoveToNode_TESObjectCELL(int64_t argument1,uint32_t argument2,int64_t argument3,uint64_t argument4,uint32_t argument5)

{

  if (argument5 != 0) {

    memcpy_s((void*)((uint64_t)argument2 * 0x10 + argument1), (size_t)((uint64_t)argument5 << 4), (const void*)((argument4 & 0xffffffff) * 0x10 + argument3), (size_t)((uint64_t)argument5 << 4));

    memcpy_s((void*)(argument1 + ((uint64_t)argument2 + 0x15) * 8), (size_t)((uint64_t)argument5 * 8), (const void*)((argument4 & 0xffffffff) * 8 + 0xa8 + argument3), (size_t)((uint64_t)argument5 * 8));

  }

  return;

}
}   // namespace ns_BSTBTreePolicy_MoveToNode_TESObjectCELL

// @f4 0x1403db8c0
namespace ns_NiTPointerListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_NewItem {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* NiTPointerListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_NewItem()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 24, 0, false);
}
}   // namespace ns_NiTPointerListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_NewItem

// @f4 0x1403db900
namespace ns_BSTBTreePolicy_NewNode_TESObjectCELL {
struct FreeNode;

void* BSTObjectArenaScrapAlloc_Allocate(void* allocator, uint32_t size);

struct FreeNode
{
    uint8_t unk00[0xA0];
    FreeNode* next;
    uint8_t unk00A8[0x50];
    uint32_t unk0F8;
};

struct NodePool
{
    uint8_t unk00[0x0C];
    uint32_t allocatedCount;
    uint8_t unk10[0x08];
    FreeNode* freeList;
};

FreeNode* BSTBTreePolicy_NewNode_TESObjectCELL(NodePool* pool)
{
    FreeNode* node = pool->freeList;

    if (node != 0)
    {
        pool->freeList = node->next;
    }
    else
    {
        node = (FreeNode*)BSTObjectArenaScrapAlloc_Allocate(pool, 0x100);
        pool->allocatedCount += 10;
    }

    node->next = 0;
    node->unk0F8 = 0;
    return node;
}
}   // namespace ns_BSTBTreePolicy_NewNode_TESObjectCELL

// @f4 0x1403db950
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectCELL {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESObjectCELL()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectCELL

// @f4 0x1403db960
namespace ns_BSTScatterTableKernel_NoOpFunctor_NiNode_TESObjectREFR {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiNode_TESObjectREFR()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_NiNode_TESObjectREFR

// @f4 0x1403db970
namespace ns_BSTScatterTableKernel_NoOpFunctor_bhkPhysicsSystem_bhkPhysicsSystem {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_bhkPhysicsSystem_bhkPhysicsSystem()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_bhkPhysicsSystem_bhkPhysicsSystem

// @f4 0x1403db980
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_2 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_2()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_2

// @f4 0x1403db990
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_3 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_3()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_3

// @f4 0x1403db9a0
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_4 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_4()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_4

// @f4 0x1403db9b0
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_5 {
void BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_5()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_5

// @f4 0x1403db9c0
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_PageEnd {
void* BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_PageEnd

// @f4 0x1403db9d0
namespace ns_BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_PageEnd {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_PageEnd(Obj* self) { return (Obj*)((char*)self + 0x3000); }
}   // namespace ns_BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_PageEnd

// @f4 0x1403db9e0
namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_PageEnd {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_PageEnd(Obj* self) { return (Obj*)((char*)self + 0xc00); }
}   // namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_PageEnd

// @f4 0x1403db9f0
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_PageEnd {
void* BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_PageEnd

// @f4 0x1403dba00
namespace ns_BSTObjectArena_PageEnd_TESObjectCELL {
void* BSTObjectArena_PageEnd_TESObjectCELL(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace ns_BSTObjectArena_PageEnd_TESObjectCELL

// @f4 0x1403dba10
namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_PageEnd {
void* BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_PageEnd

// @f4 0x1403dba20
namespace ns_BSTObjectArena_PageEnd_TESObjectCELL_2 {
void* BSTObjectArena_PageEnd_TESObjectCELL_2(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace ns_BSTObjectArena_PageEnd_TESObjectCELL_2

// @f4 0x1403dba30
namespace ns_BSTObjectArena_PageEnd_TESObjectCELL_3 {
void* BSTObjectArena_PageEnd_TESObjectCELL_3(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace ns_BSTObjectArena_PageEnd_TESObjectCELL_3

// @f4 0x1403dba40
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_PageEndT {
void* BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_PageEndT

// @f4 0x1403dba50
namespace ns_BSTObjectArena_PageEndT_TESObjectCELL {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEndT_TESObjectCELL(Obj* self) { return (Obj*)((char*)self + 0xc00); }
}   // namespace ns_BSTObjectArena_PageEndT_TESObjectCELL

// @f4 0x1403dba60
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_PageEndT {
void* BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_PageEndT

// @f4 0x1403dba70
namespace ns_BSTObjectArena_PageEndT_TESObjectCELL_2 {
void* BSTObjectArena_PageEndT_TESObjectCELL_2(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace ns_BSTObjectArena_PageEndT_TESObjectCELL_2

// @f4 0x1403dba80
namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_PageEndT {
void* BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_PageEndT

// @f4 0x1403dba90
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_PageEndT {
void* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_PageEndT

// @f4 0x1403dbaa0
namespace ns_BSTObjectArena_PageEndT_TESObjectCELL_3 {
void* BSTObjectArena_PageEndT_TESObjectCELL_3(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace ns_BSTObjectArena_PageEndT_TESObjectCELL_3

// @f4 0x1403dbab0
namespace ns_BSTObjectArena_PageEndT_TESObjectCELL_4 {
void* BSTObjectArena_PageEndT_TESObjectCELL_4(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace ns_BSTObjectArena_PageEndT_TESObjectCELL_4

// @f4 0x1403dbac0
namespace ns_DecalApplier_ProcessEvent {
extern "C" {
    void TESObjectCELL_UpdateAllDecals(void* param);
}

int32_t DecalApplier_ProcessEvent(void* param_rcx, void** param_rdx)
{
    void* ptr = *param_rdx;

    if (ptr != nullptr)
    {
        TESObjectCELL_UpdateAllDecals(ptr);
        return 0;
    }

    return 0;
}
}   // namespace ns_DecalApplier_ProcessEvent

// @f4 0x1403dbb40
namespace ns_BSTBTreePolicy_QContainsKeyImpl_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5 {
struct BTreeNode
{
    uint32_t keys[8];
    BTreeNode* children[9];
    uint32_t count;
};

struct BTree
{
    uint64_t unk00;
    uint64_t unk08;
    BTreeNode* root;
};

bool BSTBTreePolicy_QContainsKeyImpl_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(BTree* tree, const uint32_t* key)
{
    if (tree->root)
    {
        BTreeNode* node = tree->root;
        bool found = false;
        do
        {
            uint32_t count = node->count;
            uint32_t lo = 0;
            uint32_t hi = count;
            if (count)
            {
                do
                {
                    uint32_t mid = (hi + lo) >> 1;
                    if (*key <= node->keys[mid])
                        hi = mid;
                    else
                        lo = mid + 1;
                } while (lo < hi);
                if (hi < count && node->keys[hi] == *key)
                {
                    found = true;
                    break;
                }
            }
            node = node->children[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace ns_BSTBTreePolicy_QContainsKeyImpl_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5
