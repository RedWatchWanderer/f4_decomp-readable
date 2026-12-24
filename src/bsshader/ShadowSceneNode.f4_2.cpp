// Functions of bsshader/ShadowSceneNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <intrin.h>
#include <new>
#include <utility>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "NiRefObject.h"

// @f4 0x14280ddc0
namespace ns_BSDeferredDecal_BSDFDecal_ctor_ShadowSceneNode {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
static inline void *allocate(size_t bytes, unsigned alignment, bool aligned) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, alignment, aligned);
}
extern long NiRefObject_ms_uiObjects;
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long references;
  NiRefObject() : references(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
};
template <class T> struct NiPointer {
  T *object;
  NiPointer(T *value) : object(value) {
    if (value)
      _InterlockedIncrement(&value->references);
  }
  NiPointer(const NiPointer &rhs) : object(rhs.object) {
    T *next = rhs.object;
    if (next)
      _InterlockedIncrement(&next->references);
    object = next;
  }
  void set(T *next) {
    T *old = object;
    if (old != next) {
      if (next)
        _InterlockedIncrement(&next->references);
      object = next;
      if (old && !_InterlockedDecrement(&old->references))
        old->DeleteThis();
    }
  }
};
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &p) : x(p.x), y(p.y), z(p.z) {}
};
struct Matrix {
  __m128 row[3];
  Matrix(const Matrix &other) {
    _mm_store_ps((float *)&row[0], _mm_load_ps((const float *)&other.row[0]));
    _mm_store_ps((float *)&row[1], _mm_load_ps((const float *)&other.row[1]));
    _mm_store_ps((float *)&row[2], _mm_load_ps((const float *)&other.row[2]));
  }
};
struct BSMultiBoundShape;
extern void BSMultiBoundShape_ctor(BSMultiBoundShape *);
struct __declspec(novtable) BSMultiBoundShape {
  virtual ~BSMultiBoundShape();
  virtual void DeleteThis();
  long references;
  unsigned shapeState[4];
  BSMultiBoundShape() { BSMultiBoundShape_ctor(this); }
};

struct BSMultiBoundAABB : BSMultiBoundShape {
  virtual ~BSMultiBoundAABB();
  __declspec(align(16)) Point center;
  __declspec(align(16)) Point extents;
  BSMultiBoundAABB(const Point &p, const Point &half)
      : center(p), extents(half) {}
};
struct BSMultiBoundOBB : BSMultiBoundAABB {
  virtual ~BSMultiBoundOBB();
  Matrix rotation;
  BSMultiBoundOBB(const Point &p, const Point &half, const Matrix &m)
      : BSMultiBoundAABB(p, half), rotation(m) {}
};
struct Bound {
  char sceneState[0x18];
  NiPointer<BSMultiBoundShape> shape;
};
extern Bound *BSMultiBound_ctor(void *);
struct Texture;
struct ReleaseQueue {
  char state[24];
};
extern void BSResource_EntryQueue_Push_ModelLoader_5(ReleaseQueue *, Texture *);
struct ReleaseBuckets {
  ReleaseQueue queues[64];
  volatile unsigned current;
  void enqueue(Texture *entry, unsigned ix) {
    BSResource_EntryQueue_Push_ModelLoader_5(&queues[ix % 64], entry);
  }
  void release(Texture *entry) { enqueue(entry, current + 63); }
};
struct ResourceManager {
  char state[0x22700];
  ReleaseBuckets pending;
};
extern ResourceManager *BSTSingletonSDMBase_pinstanceS_23;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Texture *);

struct TextureRef {
  Texture *texture;
  TextureRef() : texture(0) {}
  void take(TextureRef &other) {
    Texture *old = texture;
    if (other.texture != old) {
      TextureRef transferred;
      std::swap(transferred.texture, other.texture);
      *this = transferred;
      if (old) {
        ResourceManager *manager = BSTSingletonSDMBase_pinstanceS_23;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(old))
          manager->pending.release(old);
      }
    }
  }
};
namespace BSDeferredDecal {
struct BSDFDecal : NiRefObject {
  virtual ~BSDFDecal();
  TextureRef textures[10];
  NiPointer<NiRefObject> parent;
  Bound *bound;
  Matrix rotation;
  Point position;
  __declspec(align(16)) Point dimensions;
  float falloff, opacity;
  unsigned short layer;
  unsigned char flags, mode, age, fade;
  unsigned short state;
  unsigned char channel;
  BSDFDecal(const Point &, const Matrix &, float, float, float, TextureRef *,
            unsigned char, unsigned short, NiRefObject *, float, unsigned char,
            unsigned char);
};
} // namespace BSDeferredDecal
// Constructs a deferred decal and its bounding box.
// src: PC_PDB_2019 0x14280ddc0
BSDeferredDecal::BSDFDecal::BSDFDecal(
    const Point &p, const Matrix &m, float width, float height, float depth,
    TextureRef *source, unsigned char decalFlags, unsigned short decalLayer,
    NiRefObject *owner, float attenuation, unsigned char decalChannel,
    unsigned char decalMode)
    : parent(owner), rotation(m), position(p) {
  opacity = 1.f;
  dimensions.x = width;
  dimensions.y = height;
  dimensions.z = depth;
  falloff = attenuation;
  layer = decalLayer;
  flags = decalFlags;
  mode = decalMode;
  age = 0;
  fade = 1;
  state = 0;
  channel = decalChannel;
  // Q14: explicit stride offset keeps SIB base/index order [rdi + r15 + 0x10].
  ptrdiff_t decalDelta =
      reinterpret_cast<char *>(this) - reinterpret_cast<char *>(source);
  for (unsigned i = 0; i < 10; ++i) {
    TextureRef *srcSlot = source + i;
    TextureRef *dstSlot = reinterpret_cast<TextureRef *>(
        reinterpret_cast<char *>(srcSlot) + decalDelta +
        offsetof(BSDFDecal, textures));
    dstSlot->take(*srcSlot);
  }
  if (decalLayer == 0) {
    void *mem = allocate(sizeof(Bound), 0, false);
    bound = mem ? BSMultiBound_ctor(mem) : 0;
    void *storage = allocate(sizeof(BSMultiBoundOBB), 16, true);
    BSMultiBoundOBB *box =
        storage
            ? new (storage)
                  BSMultiBoundOBB(position,
                                  Point(dimensions.x * .5f, dimensions.y * .5f,
                                        dimensions.z * .5f),
                                  rotation)
            : 0;
    bound->shape.set(box);
  } else
    bound = 0;
}
}   // namespace ns_BSDeferredDecal_BSDFDecal_ctor_ShadowSceneNode

// @f4 0x14280e140
namespace ns_BSDeferredDecal_BSDFDecal_ctor_ShadowSceneNode_2 {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
static inline void *allocate(size_t bytes, unsigned alignment, bool aligned) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, alignment, aligned);
}
extern long NiRefObject_ms_uiObjects;
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long references;
  NiRefObject() : references(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
};
template <class T> struct NiPointer {
  T *object;
  NiPointer(const NiPointer &rhs) : object(rhs.object) {
    T *next = rhs.object;
    if (next)
      _InterlockedIncrement(&next->references);
    object = next;
  }
  void set(T *next) {
    T *old = object;
    if (old != next) {
      if (next)
        _InterlockedIncrement(&next->references);
      object = next;
      if (old && !_InterlockedDecrement(&old->references))
        old->DeleteThis();
    }
  }
};
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &p) : x(p.x), y(p.y), z(p.z) {}
};
struct Matrix {
  __m128 row[3];
  Matrix(const Matrix &other) {
    _mm_store_ps((float *)&row[0], _mm_load_ps((const float *)&other.row[0]));
    _mm_store_ps((float *)&row[1], _mm_load_ps((const float *)&other.row[1]));
    _mm_store_ps((float *)&row[2], _mm_load_ps((const float *)&other.row[2]));
  }
};
struct BSMultiBoundShape;
extern void BSMultiBoundShape_ctor(BSMultiBoundShape *);
struct __declspec(novtable) BSMultiBoundShape {
  virtual ~BSMultiBoundShape();
  virtual void DeleteThis();
  long references;
  unsigned shapeState[4];
  BSMultiBoundShape() { BSMultiBoundShape_ctor(this); }
};

struct BSMultiBoundAABB : BSMultiBoundShape {
  virtual ~BSMultiBoundAABB();
  __declspec(align(16)) Point center;
  __declspec(align(16)) Point extents;
  BSMultiBoundAABB(const Point &p, const Point &half)
      : center(p), extents(half) {}
};
struct BSMultiBoundOBB : BSMultiBoundAABB {
  virtual ~BSMultiBoundOBB();
  Matrix rotation;
  BSMultiBoundOBB(const Point &p, const Point &half, const Matrix &m)
      : BSMultiBoundAABB(p, half), rotation(m) {}
};
struct Bound {
  char sceneState[0x18];
  NiPointer<BSMultiBoundShape> shape;
};
extern Bound *BSMultiBound_ctor(void *);
struct Texture;
struct ReleaseQueue {
  char state[24];
};
extern void BSResource_EntryQueue_Push_ModelLoader_5(ReleaseQueue *, Texture *);
struct ReleaseBuckets {
  ReleaseQueue queues[64];
  volatile unsigned current;
  void enqueue(Texture *entry, unsigned ix) {
    BSResource_EntryQueue_Push_ModelLoader_5(&queues[ix % 64], entry);
  }
  void release(Texture *entry) { enqueue(entry, current + 63); }
};
struct ResourceManager {
  char state[0x22700];
  ReleaseBuckets pending;
};
extern ResourceManager *BSTSingletonSDMBase_pinstanceS_23;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Texture *);

struct TextureRef {
  Texture *texture;
  TextureRef() : texture(0) {}
  void take(TextureRef &other) {
    Texture *old = texture;
    if (other.texture != old) {
      TextureRef transferred;
      std::swap(transferred.texture, other.texture);
      *this = transferred;
      if (old) {
        ResourceManager *manager = BSTSingletonSDMBase_pinstanceS_23;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(old))
          manager->pending.release(old);
      }
    }
  }
};
struct DecalData {
  char placement[0x68];
  NiPointer<NiRefObject> parent;
  char attachment[0x1c];
  Point dimensions;
  char materialState[8];
  float falloff;
  char surface[0x28];
  unsigned char flags, blend, channel, modes[3], mode;
  char renderFlags[0xe1 - 0xd3];
  unsigned char fade;
};
namespace BSDeferredDecal {
struct BSDFDecal : NiRefObject {
  virtual ~BSDFDecal();
  TextureRef textures[10];
  NiPointer<NiRefObject> parent;
  Bound *bound;
  Matrix rotation;
  Point position;
  __declspec(align(16)) Point dimensions;
  float falloff, opacity;
  unsigned short layer;
  unsigned char flags, mode, age, fade;
  unsigned short state;
  unsigned char channel;
  BSDFDecal(const Point &, const Matrix &, const DecalData &, TextureRef *,
            unsigned short);
};
} // namespace BSDeferredDecal
// Constructs a deferred decal and its bounds from the creation data.
// src: PC_PDB_2019 0x14280e140
BSDeferredDecal::BSDFDecal::BSDFDecal(const Point &p, const Matrix &m,
                                     const DecalData &data, TextureRef *source,
                                     unsigned short decalLayer)
    : parent(data.parent), rotation(m), position(p),
      dimensions(data.dimensions), falloff(data.falloff), opacity(1.f),
      layer(decalLayer), flags(data.flags), mode(data.mode), age(0),
      fade(data.fade), state(0), channel(data.channel) {
  for (unsigned i = 0; i < 10; ++i)
    textures[i].take(source[i]);
  if (decalLayer == 0) {
    void *mem = allocate(sizeof(Bound), 0, false);
    bound = mem ? BSMultiBound_ctor(mem) : 0;
    void *storage = allocate(sizeof(BSMultiBoundOBB), 16, true);
    BSMultiBoundOBB *box =
        storage
            ? new (storage)
                  BSMultiBoundOBB(position,
                                  Point(dimensions.x * .5f, dimensions.y * .5f,
                                        dimensions.z * .5f),
                                  rotation)
            : 0;
    bound->shape.set(box);
  } else
    bound = 0;
}
}   // namespace ns_BSDeferredDecal_BSDFDecal_ctor_ShadowSceneNode_2

// @f4 0x14280ebb0
namespace ns_ShadowSceneNode_dtor {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0)
            DeleteThis();
    }
};
template<class T> class NiPointer {
public:
    T *m_pObject;
    ~NiPointer() {
        T *object = m_pObject;
        if (object)
            object->DecRefCount();
    }
};
class BSLight : public NiRefObject {};
class BSShadowDirectionalLight : public BSLight {};
class BSFogProperty : public NiRefObject {};
class NiTexture : public NiRefObject {};
namespace BSDeferredDecal { class BSDFDecal : public NiRefObject {}; }
template<class T, class A = BSTArrayHeapAllocator> class BSTArray : public A, public BSTArrayBase {
public:
    ~BSTArray();
    void Clear() {
        T *entries = static_cast<T *>(data);
        if (entries) {
            const unsigned count = size;
            for (unsigned i = 0; i < count; ++i)
                entries[i].~T();
            Deallocate();
            size = 0;
        }
    }
};
class BSShadowLight;
extern void BSTArrayBase_dtor(BSTArrayBase *self);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *self);
template<> inline BSTArray<BSShadowLight *>::~BSTArray() {
    Clear();
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
class NiNode {
public:
    virtual ~NiNode();
    char nodeState[0x138];
};
class ShadowSceneNode : public NiNode {
public:
    char visibleLightCounts[0x18];
    BSTArray<NiPointer<BSLight> > lLightList, lShadowLightList, lAmbientLightList, lLightQueueAdd, lLightQueueRemove;
    BSSpinLock SSNLightQueueCrit;
    BSTArray<NiPointer<BSDeferredDecal::BSDFDecal> > DecalList;
    unsigned __int64 DecalListLock;
    BSLight *pSunLight, *pCloudSunLight;
    BSShadowDirectionalLight *pSunShadowLight;
    BSLight *pLocalSunLight;
    float AverageLightPos[3];
    unsigned char cSceneGraphIndex;
    char lightSettings[11];
    NiPointer<BSFogProperty> spFog;
    class BSPortalGraph *pBSPortalGraph;
    BSTArray<BSShadowLight *> lShadowLightAccum;
    char lightingState[0x320 - 0x258];
    NiPointer<NiTexture> spWetnessEnvMap;
    float fWindMagnitude;
    virtual ~ShadowSceneNode();
};
extern ShadowSceneNode *BSShaderManager_St[];
extern void BSShaderManager_SetShadowSceneNode(int aiIndex, ShadowSceneNode *apSSN);
extern void ShadowSceneNode_RemoveAllLights(ShadowSceneNode *self);

// src: PC_PDB_2019 0x14280ebb0
ShadowSceneNode::~ShadowSceneNode() {
    if (BSShaderManager_St[cSceneGraphIndex] == this)
        BSShaderManager_SetShadowSceneNode(cSceneGraphIndex, 0);
    ShadowSceneNode_RemoveAllLights(this);
    delete pSunLight;
    delete pSunShadowLight;
    lLightQueueAdd.Clear();
    lLightQueueRemove.Clear();
    pBSPortalGraph = 0;
}
}   // namespace ns_ShadowSceneNode_dtor

// @f4 0x142811360
namespace ns_ShadowSceneNode_SetSunLight {
// src: PC_PDB_2019 0x142811360

struct NiColor
{
    float r, g, b;
};

// The engine's allocation service. Its initialisation fence is the last datum of the block, so the service is
// brought up the first time it is asked for and every later request only reads the fence.
class MemoryManager
{
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apuiFence);

public:
    static MemoryManager& Instance();
    void* Allocate(uint64_t auiSize, uint32_t auiAlignment, bool abClear);

    char cbuffer[0x480];       // +0x000
    unsigned int uiinitFence;  // +0x480
};

extern MemoryManager MemoryManager_Instance_cbuffer;

// The colour words a new sun light starts from: three for the diffuse term, three for the specular term.
extern uint32_t NiColor_BLACK;
extern uint32_t NiColor_BLACK_g;
extern uint32_t NiColor_BLACK_b;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_cbuffer.uiinitFence != 2)
        MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer.cbuffer, &MemoryManager_Instance_cbuffer.uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class NiDirectionalLight;

// A light: the diffuse and the specular term are the two three-word colours a shadow scene writes into it.
class NiLight
{
public:
    char cUnk000[0x120];       // +0x000
    uint32_t uiDiffuse[3];     // +0x120
    uint32_t uiSpecular[3];    // +0x12c
    char cUnk138[0x38];        // +0x138
};

// The light a shadow scene takes its sun from. It comes from the allocation service, aligned and cleared.
class NiDirectionalLight : public NiLight
{
public:
    NiDirectionalLight();

    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0x10, true);
    }

    NiPoint3 m_kWorldDir;      // +0x170
    NiColor kEffectColor;      // +0x17c
    char cUnk188[0x8];         // +0x188
};

// A light as the shadow scene keeps it: the light it stands for is handed over through its third virtual function.
class BSLight
{
public:
    BSLight();
    virtual ~BSLight();                                  // +0x000
    virtual void Unk_008();                              // +0x008
    virtual void SetLight(NiDirectionalLight* apLight);  // +0x010

    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0x10, true);
    }
    static void operator delete(void* apBlock);

    char cUnk008[0x190 - 0x8];  // +0x008
};

// The light that casts the shadows of a scene, kept beside the sun light.
class BSShadowDirectionalLight : public BSLight
{
};

class NiNode
{
public:
    virtual ~NiNode();
};

// The scene node lit objects are queued in: it owns the sun light and the shadow light that follows it.
class ShadowSceneNode : public NiNode
{
public:
    void SetSunLight(NiDirectionalLight* apLight);

    char cUnk008[0x1F8 - 0x8];                  // +0x008
    BSLight* pSunLight;                         // +0x1F8
    BSLight* pCloudSunLight;                    // +0x200
    BSShadowDirectionalLight* pSunShadowLight;  // +0x208
};

// The sun light is dropped first, then rebuilt around the light that came in: a light of the caller's, or a fresh
// directional light when the scene is asked to have none, and the shadow light follows the same light.
void ShadowSceneNode::SetSunLight(NiDirectionalLight* apLight)
{
    if (pSunLight)
    {
        delete pSunLight;
        pSunLight = NULL;
    }

    if (apLight)
    {
        pSunLight = new BSLight;
        pSunLight->SetLight(apLight);

        if (pSunShadowLight)
            pSunShadowLight->SetLight(apLight);
    }
    else
    {
        NiDirectionalLight* pNewLight = new NiDirectionalLight;

        pNewLight->uiDiffuse[0] = NiColor_BLACK;
        pNewLight->uiDiffuse[1] = NiColor_BLACK_g;
        pNewLight->uiDiffuse[2] = NiColor_BLACK_b;
        pNewLight->uiSpecular[0] = NiColor_BLACK;
        pNewLight->uiSpecular[1] = NiColor_BLACK_g;
        pNewLight->uiSpecular[2] = NiColor_BLACK_b;

        pSunLight = new BSLight;
        pSunLight->SetLight(pNewLight);
    }
}
}   // namespace ns_ShadowSceneNode_SetSunLight

// @f4 0x142811840
namespace ns_ShadowSceneNode_GetLuminanceAtPoint {
union AlignedPoint {
    NiPoint3 point;
    __m128 packed;
};

struct NiColor { float r, g, b; };

class NiLight {
public:
    char avObject[0x120];
    NiColor m_kAmb, m_kDiff, m_kSpec;
    float m_fDimmer;
};

class BSLight : public NiRefObject {
public:
    char shapeAndBounds[0xa8];
    NiLight *spLight;
    float GetLuminanceAtPoint(const NiPoint3 &apPoint, NiLight *apIgnore);
};

struct LightArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase storage;

    struct IteratorBase { ~IteratorBase() {} };
    struct Iterator : IteratorBase {
        BSLight **current;
        Iterator(BSLight **slot) : current(slot) {}
        BSLight *operator*() const { return *current; }
        Iterator &operator++() { ++current; return *this; }
        bool operator!=(const Iterator &other) const { return current != other.current; }
    };
    BSLight **data() const { return static_cast<BSLight **>(allocator.data); }
    Iterator begin() const { return Iterator(!storage.size ? 0 : data()); }
    Iterator end() const { return Iterator(!storage.size ? 0 : data() + storage.size); }
};

class BSBitFieldHeapAllocator;
template<class Allocator>
class BSBitField {
public:
    Allocator *allocator;
    union { unsigned local; unsigned *words; };
    unsigned size;

    bool test(unsigned bit) const {
        unsigned group = bit >> 5;
        unsigned word = group < size ? (size == 1 ? local : words[group]) : 0;
        return (word & (1u << (bit & 31))) != 0;
    }
};

class ShadowSceneNode {
public:
    char nodeAndVisibility[0x158];
    LightArray lLightList, lShadowLightList;
    char queuesAndDecals[0x70];
    BSLight *pSunLight, *pCloudSunLight, *pSunShadowLight, *pLocalSunLight;

    float GetLuminanceAtPoint(NiPoint3, int &, float &, float &, NiLight *, const BSBitField<BSBitFieldHeapAllocator> *);
};

extern NiTransform BSShaderManager_St_LocalDirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x, BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x;
extern void *BSShaderManager_St_spClipVolumeGeom_m_pObject;
extern const NiPoint3 NiPoint3_UNIT_Y;

// src: PC_PDB_2019 0x142811840
float ShadowSceneNode::GetLuminanceAtPoint(NiPoint3 apPoint, int &inumberlights,
    float &afAmbientLum, float &afDirectionalLum, NiLight *apIgnore,
    const BSBitField<BSBitFieldHeapAllocator> *apShadowLightMask)
{
    float total = 0;
    for (BSLight *light : lLightList) {
        if (light) {
            light->IncRefCount();
            total += light->GetLuminanceAtPoint(apPoint, apIgnore);
            if (total > 0)
                ++inumberlights;
            light->DecRefCount();
        }
    }

    unsigned index = 0;
    for (BSLight *light : lShadowLightList) {
        if (light)
            light->IncRefCount();
        if (light && (!apShadowLightMask || apShadowLightMask->test(index))) {
            total += light->GetLuminanceAtPoint(apPoint, apIgnore);
            if (total > 0)
                ++inumberlights;
        }
        ++index;
        if (light)
            light->DecRefCount();
    }

    const NiPoint3 axis = NiPoint3_UNIT_Y;
    const NiTransform &transform = BSShaderManager_St_spClipVolumeGeom_m_pObject && pLocalSunLight ? BSShaderManager_St_LocalDirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x : BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x;
    BSLight *sun = BSShaderManager_St_spClipVolumeGeom_m_pObject && pLocalSunLight ? pLocalSunLight : pSunLight;
    __m128 scale = _mm_set1_ps(transform.m_fScale);
    AlignedPoint offset;
    offset.point.x = transform.m_Translate.x;
    offset.point.y = transform.m_Translate.y;
    offset.point.z = transform.m_Translate.z;
    AlignedPoint rotated;
    rotated.packed.m128_f32[0] =
        transform.m_Rotate.m_pEntry[0].m_pt[0] * axis.x +
        transform.m_Rotate.m_pEntry[1].m_pt[0] * axis.y +
        transform.m_Rotate.m_pEntry[2].m_pt[0] * axis.z;
    rotated.packed.m128_f32[1] =
        transform.m_Rotate.m_pEntry[0].m_pt[1] * axis.x +
        transform.m_Rotate.m_pEntry[1].m_pt[1] * axis.y +
        transform.m_Rotate.m_pEntry[2].m_pt[1] * axis.z;
    rotated.packed.m128_f32[2] =
        transform.m_Rotate.m_pEntry[0].m_pt[2] * axis.x +
        transform.m_Rotate.m_pEntry[1].m_pt[2] * axis.y +
        transform.m_Rotate.m_pEntry[2].m_pt[2] * axis.z;
    offset.packed = _mm_add_ps(offset.packed, _mm_mul_ps(rotated.packed, scale));
    const NiPoint3 &dir = offset.point;
    afAmbientLum = (dir.x + dir.y + dir.z) * (1.0f / 3.0f);
    if (sun) {
        float intensity = pSunLight->spLight->m_fDimmer;
        NiColor color = sun->spLight->m_kDiff;
        color.r *= intensity;
        color.g *= intensity;
        color.b *= intensity;
        afDirectionalLum = (color.r + color.g + color.b) * (1.0f / 3.0f);
    } else {
        afDirectionalLum = 0;
    }
    return total;
}
}   // namespace ns_ShadowSceneNode_GetLuminanceAtPoint

// @f4 0x142811e30
namespace ns_ShadowSceneNode_UpdateRoomAndPortalVisibility {
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];
extern __declspec(thread) unsigned etMemContextS_2;

struct MemoryContext {
    unsigned previous;
    __forceinline MemoryContext(unsigned id) : previous(etMemContextS_2) { etMemContextS_2 = id; }
    __forceinline ~MemoryContext() { etMemContextS_2 = previous; }
};

struct ScrapFunctor {
    const void* const* vtable;
    void* allocator;
};

class BSScrapArrayAllocator {
public:
    void Deallocate();
    void* allocator;
    void* data;
    uint32_t capacity;
};

extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern void BSTArrayBase_dtor(BSTArrayBase* self);

template <class T>
struct BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
    __forceinline BSScrapArray() {
        allocator = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    __forceinline ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    __forceinline T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    __forceinline void Add(const T& value) {
        ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            T* slot = &static_cast<T*>(data)[index];
            if (slot)
                *slot = value;
        }
    }
    __forceinline void Push(const T& value) {
        ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        if (index != 0xffffffff) {
            T* slot = &static_cast<T*>(data)[index];
            if (slot)
                *slot = value;
        }
    }
    __forceinline void PushDefault() {
        ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        T* slot = &static_cast<T*>(data)[AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T))];
        if (slot)
            *slot = 0;
    }
    __forceinline void RemoveFirst() {
        if (size == 1) {
            size = 0;
        } else {
            MoveItems(data, 0, 1, size - 1, sizeof(T));
            --size;
        }
    }
};

template <class T>
struct NiTListItem {
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template <class T>
struct NiTPointerList {
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    unsigned m_uiCount;
    bool IsEmpty() const { return m_uiCount == 0; }
    NiTListItem<T>* GetHeadPos() const { return m_pkHead; }
    T& GetNext(NiTListItem<T>*& pos) const {
        T& element = pos->m_element;
        pos = pos->m_pkNext;
        return element;
    }
};

class NiCamera;
class NiFrustumPlanes;
class BSOcclusionShape;
class BSOcclusionPlane;
class BSMultiBoundRoom;
class BSPortal;
class BSCompoundFrustum;
class BSPortalGraphEntry;

extern void BSCompoundFrustum_SetCamera(BSCompoundFrustum* self, const NiCamera* apCamera);
extern void BSCompoundFrustum_AddOcclusionShapeIfBaseVisible(BSCompoundFrustum* self, BSOcclusionShape* apShape, const NiFrustumPlanes& aViewPlanes, bool& abAddIntersection);
extern void BSCompoundFrustum_EndGroup(BSCompoundFrustum* self);
extern BSCompoundFrustum* BSCompoundFrustum_Allocate();
extern void BSPortalGraphEntry_AddVisibilityToMap(BSPortalGraphEntry* self, void* apSpace, BSCompoundFrustum* apCompoundFrustum);
extern void BSPortalGraphEntry_AddRoomToAccumList(BSPortalGraphEntry* self, BSMultiBoundRoom* apRoom);
extern BSCompoundFrustum* BSPortalGraphEntry_GetVisibilityFromMap(const BSPortalGraphEntry* self, const void* apSpace);
extern void BSCompoundFrustum_PrethreadOpList(BSCompoundFrustum* self);
extern bool BSCompoundFrustum_ProcessPlane(BSCompoundFrustum* self, BSOcclusionPlane* apPlane);
extern void BSCompoundFrustum_MakeIntoUnion(BSCompoundFrustum* self);
extern void BSCompoundFrustum_StartGroupIntersection(BSCompoundFrustum* self);
extern void BSCompoundFrustum_AddCompoundFrustum(BSCompoundFrustum* self, BSCompoundFrustum* apFrustum);
extern void BSCompoundFrustum_AddPortal(BSCompoundFrustum* self, BSPortal* apPortal, bool);
extern void BSCompoundFrustum_AddOcclusionShapeIfVisible(BSCompoundFrustum* self, BSOcclusionShape* apShape, BSCompoundFrustum* apCompoundFrustum);
extern void BSCompoundFrustum_Reset(BSCompoundFrustum* self);
extern void BSCompoundFrustum_BuildForPortal(BSCompoundFrustum* self, BSCompoundFrustum* apExistingFrustum, BSPortal* apPortal);

class BSCompoundFrustum {
public:
    char pad00[0xc4];
    int iFreeOp;
    int padC8;
    bool bPrethreaded;
};

extern BSCompoundFrustum kTempFrustum;

class BSPortalGraphEntry {
public:
    char pad00[0x68];
    BSCompoundFrustum QBCompoundFrustum;
    bool bExteriorVisible;
};

class BSPortalGraph {
public:
    char pad00[0x10];
    NiTPointerList<BSOcclusionShape*> QOccluderList;
    NiTPointerList<BSPortal*> QPortalList;
};

class BSPortal {
public:
    char pad00[0x108];
    bool bVertexInside[4];
    char pad10c[0x130 - 0x10c];
    BSMultiBoundRoom* pRooms[2];
    void* pKey;
    __forceinline bool AllOutside() const {
        return ((((((bVertexInside[3] == 0) << 1) | (bVertexInside[2] == 0)) << 1 | (bVertexInside[1] == 0)) << 1) |
                (bVertexInside[0] == 0)) == 0xf;
    }
};

class BSMultiBoundRoom {
public:
    char pad00[0x150];
    NiTPointerList<BSPortal*> PortalList;
    NiTPointerList<BSOcclusionShape*> OccluderList;
};

class BSCullingProcess {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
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
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual bool TestBaseVisibility(BSPortal* apPortal);
    void* pad08;
    void* pad10;
    NiCamera* m_pkCamera;
    char pad20[0x150 - 0x20];
    BSPortalGraphEntry* pPortalGraphEntry;
};

class ShadowSceneNode {
public:
    char pad00[0x238];
    BSPortalGraph* pBSPortalGraph;
    void UpdateRoomAndPortalVisibility(BSMultiBoundRoom* apRoom, BSCullingProcess* apCullProc, const NiFrustumPlanes& apPlanes, bool abFirstRoom, bool abSimple);
};

// src: PC_PDB_2019 0x142811e30
void ShadowSceneNode::UpdateRoomAndPortalVisibility(BSMultiBoundRoom* apRoom, BSCullingProcess* apCullProc, const NiFrustumPlanes& apPlanes, bool abFirstRoom, bool abSimple)
{
    MemoryContext context(30);
    BSScrapArray<BSPortal*> lportalStack;
    BSScrapArray<BSMultiBoundRoom*> lroomQueue;
    NiCamera* pCamera = apCullProc->m_pkCamera;
    BSPortalGraphEntry* pEntry = apCullProc->pPortalGraphEntry;
    if (abFirstRoom)
        pEntry->bExteriorVisible = false;
    BSCompoundFrustum* pExterior = &pEntry->QBCompoundFrustum;
    BSCompoundFrustum_SetCamera(pExterior, pCamera);
    bool& bfirstocc = abFirstRoom;
    if (!apRoom) {
        if (!abSimple) {
            BSPortalGraph* pGraph = pBSPortalGraph;
            if (!pGraph->QOccluderList.IsEmpty()) {
                bfirstocc = true;
                NiTListItem<BSOcclusionShape*>* pos = pGraph->QOccluderList.GetHeadPos();
                while (pos) {
                    BSOcclusionShape* pShape = pGraph->QOccluderList.GetNext(pos);
                    if (pShape)
                        BSCompoundFrustum_AddOcclusionShapeIfBaseVisible(pExterior, pShape, apPlanes, bfirstocc);
                }
                if (!bfirstocc)
                    BSCompoundFrustum_EndGroup(pExterior);
            }
        }
        lroomQueue.PushDefault();
    } else {
        BSCompoundFrustum* pFrustum = BSCompoundFrustum_Allocate();
        BSCompoundFrustum_SetCamera(pFrustum, pCamera);
        bfirstocc = true;
        if (!abSimple && !apRoom->OccluderList.IsEmpty()) {
            NiTListItem<BSOcclusionShape*>* pos = apRoom->OccluderList.GetHeadPos();
            while (pos) {
                BSOcclusionShape* pShape = apRoom->OccluderList.GetNext(pos);
                if (pShape)
                    BSCompoundFrustum_AddOcclusionShapeIfBaseVisible(pFrustum, pShape, apPlanes, bfirstocc);
            }
            if (!bfirstocc)
                BSCompoundFrustum_EndGroup(pFrustum);
        }
        BSPortalGraphEntry_AddVisibilityToMap(pEntry, apRoom, pFrustum);
        lroomQueue.Push(apRoom);
    }
    while (lroomQueue.size) {
        BSMultiBoundRoom* pRoom = lroomQueue[0];
        lroomQueue.RemoveFirst();
        NiTPointerList<BSPortal*>* pPortals;
        BSCompoundFrustum* pRoomFrustum;
        if (pRoom) {
            BSPortalGraphEntry_AddRoomToAccumList(pEntry, pRoom);
            pPortals = &pRoom->PortalList;
            pRoomFrustum = BSPortalGraphEntry_GetVisibilityFromMap(pEntry, pRoom);
        } else {
            pEntry->bExteriorVisible = true;
            pRoomFrustum = pExterior;
            pPortals = &pBSPortalGraph->QPortalList;
        }
        BSCompoundFrustum_PrethreadOpList(pRoomFrustum);
        NiTListItem<BSPortal*>* portalPos = pPortals->GetHeadPos();
        while (portalPos) {
            BSPortal* pPortal = pPortals->GetNext(portalPos);
            if (!pPortal)
                continue;
            if (BSPortalGraphEntry_GetVisibilityFromMap(pEntry, pPortal->pKey))
                continue;
            if (!pRoomFrustum->bPrethreaded && !apCullProc->TestBaseVisibility(pPortal))
                continue;
            if (!abSimple && !BSCompoundFrustum_ProcessPlane(pRoomFrustum, (BSOcclusionPlane*)pPortal))
                continue;
            BSMultiBoundRoom* pOther = pPortal->pRooms[0];
            if (pOther == pRoom) {
                pOther = pPortal->pRooms[1];
                if (pOther == pRoom)
                    continue;
            }
            if (pOther != apRoom) {
                lroomQueue.Add(pOther);
                if (abSimple) {
                    if (pOther && !BSPortalGraphEntry_GetVisibilityFromMap(pEntry, pOther))
                        BSPortalGraphEntry_AddVisibilityToMap(pEntry, pOther, BSCompoundFrustum_Allocate());
                } else if (pOther) {
                    BSCompoundFrustum* pFrustum = BSPortalGraphEntry_GetVisibilityFromMap(pEntry, pOther);
                    if (pFrustum && pFrustum->iFreeOp) {
                        BSCompoundFrustum_MakeIntoUnion(pFrustum);
                        if (pRoomFrustum->iFreeOp || !pOther->OccluderList.IsEmpty()) {
                            BSCompoundFrustum_StartGroupIntersection(pFrustum);
                            if (pRoomFrustum->iFreeOp)
                                BSCompoundFrustum_AddCompoundFrustum(pFrustum, pRoomFrustum);
                        }
                        BSCompoundFrustum_AddPortal(pFrustum, pPortal, false);
                        NiTListItem<BSOcclusionShape*>* pos = pOther->OccluderList.GetHeadPos();
                        while (pos)
                            BSCompoundFrustum_AddOcclusionShapeIfVisible(pFrustum, pOther->OccluderList.GetNext(pos), pRoomFrustum);
                        BSCompoundFrustum_EndGroup(pFrustum);
                        if (pRoomFrustum->iFreeOp || !pOther->OccluderList.IsEmpty())
                            BSCompoundFrustum_EndGroup(pFrustum);
                    } else {
                        if (!pFrustum)
                            pFrustum = BSCompoundFrustum_Allocate();
                        BSCompoundFrustum_SetCamera(pFrustum, pCamera);
                        BSCompoundFrustum* pSavedFrustum = pRoomFrustum;
                        if (pRoomFrustum->iFreeOp > 25)
                            pRoomFrustum = 0;
                        if ((pRoomFrustum && pRoomFrustum->iFreeOp) || !pOther->OccluderList.IsEmpty()) {
                            BSCompoundFrustum_StartGroupIntersection(pFrustum);
                            if (pRoomFrustum && pRoomFrustum->iFreeOp) {
                                BSCompoundFrustum_Reset(&kTempFrustum);
                                BSCompoundFrustum_BuildForPortal(&kTempFrustum, pRoomFrustum, pPortal);
                                BSCompoundFrustum_AddCompoundFrustum(pFrustum, &kTempFrustum);
                            }
                        }
                        BSCompoundFrustum_AddPortal(pFrustum, pPortal, false);
                        NiTListItem<BSOcclusionShape*>* pos = pOther->OccluderList.GetHeadPos();
                        while (pos)
                            BSCompoundFrustum_AddOcclusionShapeIfVisible(pFrustum, pOther->OccluderList.GetNext(pos), pRoomFrustum);
                        if ((pRoomFrustum && pRoomFrustum->iFreeOp) || !pOther->OccluderList.IsEmpty()) {
                            if (pFrustum->iFreeOp == 1)
                                BSCompoundFrustum_SetCamera(pFrustum, pCamera);
                            else
                                BSCompoundFrustum_EndGroup(pFrustum);
                        }
                        if (!pRoomFrustum || pRoomFrustum->bPrethreaded || (!pRoomFrustum->iFreeOp && pPortal->AllOutside()))
                            pFrustum->bPrethreaded = true;
                        pRoomFrustum = pSavedFrustum;
                        if (!BSPortalGraphEntry_GetVisibilityFromMap(pEntry, pOther))
                            BSPortalGraphEntry_AddVisibilityToMap(pEntry, pOther, pFrustum);
                    }
                } else {
                    BSPortalGraph* pGraph = pBSPortalGraph;
                    if (!pExterior->iFreeOp) {
                        if (pRoomFrustum->iFreeOp || !pGraph->QOccluderList.IsEmpty()) {
                            BSCompoundFrustum_StartGroupIntersection(pExterior);
                            if (pRoomFrustum->iFreeOp) {
                                BSCompoundFrustum_Reset(&kTempFrustum);
                                BSCompoundFrustum_BuildForPortal(&kTempFrustum, pRoomFrustum, pPortal);
                                BSCompoundFrustum_AddCompoundFrustum(pExterior, &kTempFrustum);
                            }
                        }
                        BSCompoundFrustum_AddPortal(pExterior, pPortal, false);
                        NiTListItem<BSOcclusionShape*>* pos = pGraph->QOccluderList.GetHeadPos();
                        while (pos)
                            BSCompoundFrustum_AddOcclusionShapeIfVisible(pExterior, pGraph->QOccluderList.GetNext(pos), pRoomFrustum);
                        if (pRoomFrustum->iFreeOp || !pGraph->QOccluderList.IsEmpty())
                            BSCompoundFrustum_EndGroup(pExterior);
                        if (!pRoomFrustum->iFreeOp && pPortal->AllOutside())
                            pExterior->bPrethreaded = true;
                    } else {
                        BSCompoundFrustum_MakeIntoUnion(pExterior);
                        if (pRoomFrustum->iFreeOp || !pGraph->QOccluderList.IsEmpty()) {
                            BSCompoundFrustum_StartGroupIntersection(pExterior);
                            if (pRoomFrustum->iFreeOp)
                                BSCompoundFrustum_AddCompoundFrustum(pExterior, pRoomFrustum);
                        }
                        BSCompoundFrustum_AddPortal(pExterior, pPortal, false);
                        NiTListItem<BSOcclusionShape*>* pos = pGraph->QOccluderList.GetHeadPos();
                        while (pos)
                            BSCompoundFrustum_AddOcclusionShapeIfVisible(pExterior, pGraph->QOccluderList.GetNext(pos), pRoomFrustum);
                        BSCompoundFrustum_EndGroup(pExterior);
                        if (pRoomFrustum->iFreeOp || !pGraph->QOccluderList.IsEmpty())
                            BSCompoundFrustum_EndGroup(pExterior);
                    }
                }
            }
            BSPortalGraphEntry_AddVisibilityToMap(pEntry, pPortal->pKey, BSCompoundFrustum_Allocate());
        }
    }
}
}   // namespace ns_ShadowSceneNode_UpdateRoomAndPortalVisibility
