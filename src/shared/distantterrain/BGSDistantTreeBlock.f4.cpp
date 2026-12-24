// Functions of shared/distantterrain/BGSDistantTreeBlock in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <new>
#include <math.h>

// @f4 0x1407af600
namespace ns_BGSBttDB_DBTraits_Create {
extern __declspec(thread) uint32_t etMemContextS_2;

struct Args {
    void* p;
    uint32_t v;
};

void BSResourceNiBinaryStream_ctor_BSResourceNiBinaryStream(void* stream, void* a, bool b, bool c);
void BSResourceNiBinaryStream_dtor(void* stream);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, bool aligned);
void MemoryManager_UpdateInitState(void* heap, void* state);
void* BGSDistantTreeBlock_ctor(void* block, void* a, uint32_t b);
void BGSDistantTreeBlock_Read(void* block, void* stream);
void BGSDistantTreeBlock_OnLoadFinished(void* block);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct ContextGuard {
    uint32_t saved;
    ContextGuard(uint32_t value) throw() : saved(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextGuard() throw() { etMemContextS_2 = saved; }
};

void BGSBttDB_DBTraits_Create(void* a, void* b, Args* args, void** out)
{
    char stream[48];
    ContextGuard guard(0x53);
    BSResourceNiBinaryStream_ctor_BSResourceNiBinaryStream(stream, a, (0x9c0) != 0, 0);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* block = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x88, 0, false);
    if (block)
        block = BGSDistantTreeBlock_ctor(block, args->p, args->v);
    *out = block;
    BGSDistantTreeBlock_Read(block, stream);
    BGSDistantTreeBlock_OnLoadFinished(*out);
    BSResourceNiBinaryStream_dtor(stream);
}
}   // namespace ns_BGSBttDB_DBTraits_Create

// @f4 0x1407afe80
namespace ns_BGSDistantTreeBlock_ClearTrees {
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContext() { etMemContextS_2 = previous; }
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void DecRefCount() {
        unsigned remaining = _InterlockedDecrement(&m_uiRefCount);
        if (remaining == 0)
            DeleteThis();
    }
};

class NiAVObject : public NiRefObject {
public:
    virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk0A(); virtual void Unk0B(); virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E(); virtual void Unk0F(); virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14(); virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19(); virtual void Unk1A(); virtual void Unk1B(); virtual void Unk1C(); virtual void Unk1D(); virtual void Unk1E(); virtual void Unk1F(); virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28(); virtual void Unk29(); virtual void Unk2A(); virtual void Unk2B(); virtual void Unk2C(); virtual void Unk2D(); virtual void Unk2E(); virtual void Unk2F(); virtual void Unk30(); virtual void Unk31(); virtual void Unk32(); virtual void Unk33(); virtual void Unk34(); virtual void Unk35(); virtual void Unk36(); virtual void Unk37(); virtual void Unk38(); virtual void Unk39(); virtual void Unk3A(); virtual void Unk3B(); virtual void Unk3C(); virtual void Unk3D(); virtual void Unk3E(); virtual void Unk3F(); virtual void Unk40(); virtual void Unk41(); virtual void Unk42(); virtual void Unk43(); virtual void Unk44(); virtual void Unk45(); virtual void Unk46();
    virtual void SetAppCulled(bool abAppCulled);
};

class NiNode : public NiRefObject {
public:
    virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk0A(); virtual void Unk0B(); virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E(); virtual void Unk0F(); virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14(); virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19(); virtual void Unk1A(); virtual void Unk1B(); virtual void Unk1C(); virtual void Unk1D(); virtual void Unk1E(); virtual void Unk1F(); virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28(); virtual void Unk29(); virtual void Unk2A(); virtual void Unk2B(); virtual void Unk2C(); virtual void Unk2D(); virtual void Unk2E(); virtual void Unk2F(); virtual void Unk30(); virtual void Unk31(); virtual void Unk32(); virtual void Unk33(); virtual void Unk34(); virtual void Unk35(); virtual void Unk36(); virtual void Unk37(); virtual void Unk38(); virtual void Unk39(); virtual void Unk3A(); virtual void Unk3B(); virtual void Unk3C();
    virtual void DetachChild(NiAVObject* apChild);
};
extern NiNode* BGSTerrainManager_spTreeNode;

template <class T> class NiPointer {
public:
    T* m_pObject;
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* pObject) {
        if (m_pObject != pObject) {
            T* old = m_pObject;
            m_pObject = pObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~BSTArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
    void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    T& operator[](unsigned i) { return static_cast<T*>(data)[i]; }
};

extern void BSTScatterTableKernel_NoOpFunctor_u_int_BGSDistantTreeBlock_InstanceData(void* apKey, void* apValue);

template <class K, class V> struct BSTHashMap {
    struct Entry {
        K key;
        V value;
        Entry* next;
    };
    unsigned __int64 pad00;
    unsigned pad08, capacity, free, lastFree;
    Entry* sentinel;
    void* allocator;
    Entry* entries;

    void Clear() {
        if (entries) {
            Entry* e = entries;
            unsigned n = capacity;
            while (n) {
                --n;
                if (e->next) {
                    BSTScatterTableKernel_NoOpFunctor_u_int_BGSDistantTreeBlock_InstanceData(&e->key, &e->value);
                    e->next = 0;
                }
                ++e;
            }
        } else {
            capacity = 0;
        }
        free = capacity;
        lastFree = capacity;
    }
};

class BGSTerrainNode;

class BGSDistantTreeBlock {
public:
    struct InstanceData;
    struct TreeGroup {
        NiPointer<NiAVObject> spGeometry;
        BSTArray<void*> Instances;

        static void operator delete(void* block) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(block, false);
        }
    };

    BSTArray<TreeGroup*> TreeGroups;
    BSTHashMap<unsigned, InstanceData*> InstanceMap;
    BSTHashMap<unsigned, TreeGroup*> NextGroup;
    BGSTerrainNode* pNode;
    bool bDoneLoading;
    bool bAttached;
    bool bAllVisible;

    void ClearTrees();
};

// src: PC_PDB_2019 0x1407afe80
void BGSDistantTreeBlock::ClearTrees() {
    MemoryContext context(0x53);
    for (unsigned i = 0; i < TreeGroups.size; ++i) {
        if (TreeGroups[i]->spGeometry)
            TreeGroups[i]->spGeometry->SetAppCulled(false);
        TreeGroups[i]->Instances.Clear();
        if (BGSTerrainManager_spTreeNode && TreeGroups[i]->spGeometry) {
            BGSTerrainManager_spTreeNode->DetachChild(TreeGroups[i]->spGeometry);
            TreeGroups[i]->spGeometry = 0;
        }
        delete TreeGroups[i];
    }
    TreeGroups.Clear();
    InstanceMap.Clear();
}
}   // namespace ns_BGSDistantTreeBlock_ClearTrees

// @f4 0x1407b00b0
namespace ns_BGSDistantTreeBlock_Attach {
class NiAVObject;
class NiNode;
class BSTriShape;
class BSGeometry;
class NiShadeProperty;
class NiExtraData;
class NiTimeController;
class NiStream;
class NiCloningProcess;
class NiCullingProcess;
class NiCollisionObject;
class BSFixedString;
struct NiRTTI;

// src: modding community, intrusive ownership of scene graph objects
template <class T>
class NiPointer
{
public:
    T* get() const { return object; }
    T* operator->() const { return object; }

    NiPointer& operator=(T* replacement)
    {
        T* previous = object;
        if (previous != replacement)
        {
            if (replacement)
                replacement->IncRefCount();
            object = replacement;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

private:
    T* object;
};

// src: modding community, scene object and streaming interface
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual NiObject* AsSwitchNode();
    virtual NiObject* AsFadeNode();
    virtual NiObject* AsMultiBoundNode();
    virtual BSGeometry* AsGeometry();
    virtual NiObject* AsTriBasedGeom();
    virtual NiObject* AsTriStrips();
    virtual BSTriShape* AsTriShape();
    virtual NiObject* AsSegmentedTriShape();
    virtual NiObject* AsSubIndexTriShape();
    virtual NiObject* AsDynamicTriShape();
    virtual NiObject* AsParticles();
    virtual NiObject* AsParticleSystem();
    virtual NiObject* AsLight();
    virtual NiObject* AsBhkNiCollisionObject();
    virtual NiObject* AsBhkBlendCollisionObject();
    virtual NiObject* AsBhkAttachmentCollisionObject();
    virtual NiObject* AsBhkRigidBody();
    virtual NiObject* AsBhkLimitedHingeConstraint();
    virtual NiObject* AsBhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip() const;
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObject* GetGroup() const;
    virtual void SetGroup(NiObject*);
    virtual bool IsControllerManager() const;
};

class NiObjectNET : public NiObject
{
protected:
    const char* name;
    NiTimeController* controllers;
    NiExtraData** extraData;
    uint16_t extraDataSize;
    uint16_t extraDataCapacity;
};

struct NiMatrix3
{
    NiPoint3 row0;
    NiPoint3 row1;
    NiPoint3 row2;
};

struct NiTransform
{
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

struct NiBound
{
    NiPoint3 center;
    float radius;
};

// src: reasoned from the scene update calls and their initialization
class NiUpdateData
{
public:
    void Reset()
    {
        time = 0.0f;
        firstObject = 0;
        lastObject = 0;
        flags = 0;
    }

    float time;
    NiAVObject* firstObject;
    NiAVObject* lastObject;
    unsigned int flags;
};

class NiAVObject : public NiObjectNET
{
public:
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(void*);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetTreeRenderProperty(NiShadeProperty*);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateWorldBound();
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void DetachParent();
    virtual void UpdateUpwardPass();
    virtual void OnVisible(NiCullingProcess&);
    virtual void PurgeRendererData();
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);

    void Update(NiUpdateData&);

protected:
    NiNode* parent;
    unsigned int parentIndex;

public:
    NiTransform local;

protected:
    NiTransform world;
    NiTransform previousWorld;
    NiBound worldBound;
    NiCollisionObject* collisionObject;
    uint64_t flags;
    void* userData;
    void* renderData;
    void* visibilityData;
    void* worldBoundData;
};

class NiNode : public NiAVObject
{
public:
    virtual void AttachChild(NiAVObject*, bool);
};

class NiShadeProperty;

class BSGeometry : public NiAVObject
{
public:
    NiBound modelBound;
    void* skinInstance;
    NiPointer<NiShadeProperty> alphaProperty;
    NiPointer<NiShadeProperty> shaderProperty;
};

class BSMultiStreamInstanceTriShape : public BSGeometry
{
public:
    BSMultiStreamInstanceTriShape(BSTriShape* prototype, unsigned int vertexFlags) throw(); // Q14: construction has no cleanup frame

    static void* operator new(size_t, unsigned int alignment) throw()
    {
        return MemoryManager::Instance().Allocate(0x1b0, alignment, true);
    }
};

class NiShadeProperty : public NiObjectNET
{
public:
    virtual unsigned int GetPropertyType() const;
    virtual void UpdateProperty(NiUpdateData&);
    virtual bool IsShaderProperty() const;
    virtual void* GetRenderPasses(BSGeometry*);
    virtual void* GetMaterial() const;
    virtual void SetupGeometry(BSGeometry*);
};

class BSShaderProperty : public NiShadeProperty
{
public:
    void SetFlag(unsigned int flag, bool enabled);
};

class BSDistantTreeShaderProperty : public BSShaderProperty
{
public:
    BSDistantTreeShaderProperty() throw(); // Q14: construction has no cleanup frame

    static void* operator new(size_t) throw()
    {
        return MemoryManager::Instance().Allocate(0x88, 0, false);
    }
};

class BGSDistantObjectBlock;
class BGSDistantTreeBlock;
class BGSTerrainChunk;
class BGSTerrainManager;

// src: reasoned from terrain nodes' child links and tile coordinates
class BGSTerrainNode
{
    BGSTerrainNode* parent;
    BGSTerrainNode* southwest;
    BGSTerrainNode* southeast;
    BGSTerrainNode* northwest;
    BGSTerrainNode* northeast;
    BGSTerrainManager* manager;
    BGSTerrainChunk* terrainChunk;
    BGSDistantObjectBlock* objectBlock;
    BGSDistantTreeBlock* treeBlock;

public:
    int16_t cellX;
    int16_t cellY;
};

// src: PC_PDB_2019 BSTArray allocator and count layout
template <class T>
class BSTArray : private BSTArrayHeapAllocator, private BSTArrayBase
{
public:
    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int index) { return static_cast<T*>(data)[index]; }
};

// src: PC_PDB_2019 map fields of the distant tree block
template <class Key, class Value>
struct DistantTreeMap
{
    struct Entry;
    Entry* entries;
    Entry* sentinel;
    Entry* freeEntry;
    uint64_t capacity;
    uint64_t freeCount;
    uint64_t nextFreeIndex;
};

// src: PC_PDB_2019 0x1407b00b0
class BGSDistantTreeBlock
{
public:
    void Attach();

private:
    struct InstanceData;
    struct TreeGroup
    {
        NiPointer<BSMultiStreamInstanceTriShape> shape;
        BSTArray<InstanceData> instances;
        unsigned int visibleCount;
        bool visible;
        uint8_t typeIndex;
    };

    struct TreeType
    {
        const char* modelPath;
        const char* texturePath;
        NiBound modelBound;
        BSTriShape* shape;
    };

    static TreeType* GetTreeType(unsigned int index);

    void SetupInstanceVB(TreeGroup& group);

    BSTArray<TreeGroup*> TreeGroups;
    DistantTreeMap<unsigned int, InstanceData*> InstanceMap;
    DistantTreeMap<unsigned int, TreeGroup*> NextGroup;
    BGSTerrainNode* pNode;
    bool bDoneLoading;
    bool bAttached;
    bool bAllVisible;

    static TreeType* BGSDistantTreeBlock_TreeTypes;
};

extern unsigned int BGSDistantTreeBlock_TreeTypes_iSize;
extern const float CELL_WIDTH_FLOAT;
extern NiShadeProperty* BGSDistantTreeBlock_spSharedAlpha;
extern NiNode* BGSTerrainManager_spTreeNode;
extern NiAVObject* BGSTerrainManager_spLODRoot;

inline BGSDistantTreeBlock::TreeType* BGSDistantTreeBlock::GetTreeType(unsigned int index)
{
    if (index >= BGSDistantTreeBlock_TreeTypes_iSize)
        return BGSDistantTreeBlock_TreeTypes;
    return &BGSDistantTreeBlock_TreeTypes[index];
}

// src: reasoned from the thread-local allocation context
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(unsigned int context) : previous(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~ScopedMemoryContext()
    {
        etMemContextS_2 = previous;
    }

private:
    unsigned int previous;
};

// src: PC_PDB_2019 0x1407b00b0
void BGSDistantTreeBlock::Attach()
{
    NiUpdateData foobar, bar, foo;
    ScopedMemoryContext context(0x53);
    if (bDoneLoading && !bAttached)
    {
        for (unsigned int index = 0; index < TreeGroups.GetSize(); ++index)
        {
            TreeGroup& group = *TreeGroups[index];
            const TreeType* type = GetTreeType(group.typeIndex);
            BSMultiStreamInstanceTriShape* shape = new (16u) BSMultiStreamInstanceTriShape(type->shape, 0xe1);
            group.shape = shape;

            BGSTerrainNode* terrain = pNode;
            NiPoint3 translation;
            translation.x = static_cast<float>(terrain->cellX) * CELL_WIDTH_FLOAT;
            translation.y = static_cast<float>(terrain->cellY) * CELL_WIDTH_FLOAT;
            translation.z = 0.0f;
            shape = group.shape.get();
            shape->local.translate.x = translation.x;
            shape->local.translate.z = translation.z;
            shape->local.translate.y = translation.y;

            BSShaderProperty* shader = new BSDistantTreeShaderProperty;
            shader->SetFlag(0x24, true);
            SetupInstanceVB(group);

            shape = group.shape.get();
            if (shader)
                shader->SetupGeometry(shape);
            shape->shaderProperty = shader;
            group.shape->SetTreeRenderProperty(BGSDistantTreeBlock_spSharedAlpha);
            BGSTerrainManager_spTreeNode->AttachChild(group.shape.get(), true);

            foobar.Reset();
            group.shape->Update(foobar);
            bar.Reset();
            BGSTerrainManager_spLODRoot->Update(bar);
            foo.Reset();
            group.shape->Update(foo);
        }
        bAttached = true;
    }
}
}   // namespace ns_BGSDistantTreeBlock_Attach

// @f4 0x1407b04b0
namespace ns_BGSDistantTreeBlock_Read {
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryScope {
  unsigned saved;
  MemoryScope() : saved(etMemContextS_2) { etMemContextS_2 = 83; }
  ~MemoryScope() { etMemContextS_2 = saved; }
};
class NiBinaryStream {
public:
  virtual ~NiBinaryStream();
  virtual operator bool() const;
  virtual void Seek(ptrdiff_t);
  virtual size_t GetPosition() const;
  struct BufferInfo;
  virtual void GetBufferInfo(BufferInfo &);
  virtual size_t DoRead(void *, size_t);
  size_t m_uiAbsoluteCurrentPos;
  template <class T> void read(T &value) {
    m_uiAbsoluteCurrentPos += DoRead(&value, sizeof(value));
  }
};
struct NiPoint2 {
  float x, y;
  NiPoint2() {}
  NiPoint2(float fX, float fY) : x(fX), y(fY) {}
  NiPoint2 &operator-=(const NiPoint2 &r) { x -= r.x; y -= r.y; return *this; }
};
class BGSTerrainNode {
public:
  char pad00[0x48];
  short sCellX;
  short sCellY;
};
extern unsigned short BSUtilities_ConvertFloatToHalf(float afValue);
class BGSDistantTreeBlock {
public:
  struct InstanceData {
    unsigned uiFormID;
    unsigned short usX, usY, usZ;
    unsigned short usRotZ;
    unsigned short usScale;
    unsigned char ucFlags;
  };
  struct StoredInstanceData {
    NiPoint2 kPos;
    float fZ;
    float fRotZ;
    float fScale;
    unsigned uiFormID;
    unsigned uiPad;
    unsigned char ucFlags;
  };
  char pad00[0x78];
  BGSTerrainNode *pNode;
  void ClearTrees();
  void AddTree(unsigned uiType, const InstanceData &arInstance);
  void Read(NiBinaryStream &arInputFile);
};

static const float fCELL_SIZE = 4096.0f;
// src: PC_PDB_2019 0x1407b04b0
void BGSDistantTreeBlock::Read(NiBinaryStream &arInputFile) {
  MemoryScope scope;
  ClearTrees();
  unsigned uinumGroups = 0;
  arInputFile.read(uinumGroups);
  for (unsigned i = 0; i < uinumGroups; ++i) {
    unsigned uitype;
    arInputFile.read(uitype);
    unsigned uisize;
    arInputFile.read(uisize);
    for (unsigned j = 0; j < uisize; ++j) {
      StoredInstanceData stored_instance;
      arInputFile.read(stored_instance);
      stored_instance.kPos -= NiPoint2(pNode->sCellX * fCELL_SIZE, pNode->sCellY * fCELL_SIZE);
      InstanceData instance;
      instance.usX = BSUtilities_ConvertFloatToHalf(stored_instance.kPos.x);
      instance.usY = BSUtilities_ConvertFloatToHalf(stored_instance.kPos.y);
      instance.usZ = BSUtilities_ConvertFloatToHalf(stored_instance.fZ);
      instance.usScale = BSUtilities_ConvertFloatToHalf(stored_instance.fScale);
      instance.usRotZ = BSUtilities_ConvertFloatToHalf(stored_instance.fRotZ);
      instance.uiFormID = stored_instance.uiFormID;
      instance.ucFlags = stored_instance.ucFlags;
      AddTree(uitype, instance);
    }
  }
}
}   // namespace ns_BGSDistantTreeBlock_Read

// @f4 0x1407b0bb0
namespace ns_BGSDistantTreeBlock_DeallocateStaticData {
// src: modding community, the intrusive scene object pointer.
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    operator T*() const { return object; }

    NiPointer& operator=(T* replacement)
    {
        T* previous = object;
        if (previous != replacement)
        {
            object = replacement;
            if (previous)
                previous->DecRefCount();
            if (replacement)
                replacement->IncRefCount();
        }
        return *this;
    }

private:
    T* object;
};

// src: modding community, the engine's resizable array.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    uint32_t GetSize() const { return this->size; }

    void Clear()
    {
        T* items = static_cast<T*>(this->data);
        if (items)
        {
            if (this->size)
                DestructItems(items, this->size);

            this->Deallocate();
            this->size = 0;
        }
    }

private:
    static void DestructItems(T* items, uint32_t count)
    {
        size_t remaining = count;
        do
        {
            items->~T();
            ++items;
        } while (--remaining);
    }
};

// src: PC_PDB_2019 0x1407b0bb0
class BGSDistantTreeBlock
{
public:
    struct TreeType;
    static void DeallocateStaticData();
};

// src: PC_PDB_2019, the element type used by AddType.
struct BGSDistantTreeBlock::TreeType
{
    const char* modelPath;
    float width;
    float height;
    float centerX;
    float centerY;
    float textureWidth;
    float textureHeight;
    NiPointer<NiRefObject> renderResource;
};

class TESWorldSpace;

extern BSTArray<BGSDistantTreeBlock::TreeType, BSTArrayHeapAllocator> BGSDistantTreeBlock_TreeTypes;
extern NiPointer<NiRefObject> BGSDistantTreeBlock_spSharedAlpha;
extern NiPointer<NiRefObject> BGSDistantTreeBlock_spAtlasTexture;
extern TESWorldSpace* BSDistantTreeShader_spTextureAtlas;
extern bool BGSDistantTreeBlock_bStaticDataLoaded;

// src: reasoned name, restores the thread's allocation context on scope exit.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t context) : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~ScopedMemoryContext()
    {
        etMemContextS_2 = previousContext;
    }

private:
    uint32_t previousContext;
};

// src: PC_PDB_2019 0x1407b0bb0
void BGSDistantTreeBlock::DeallocateStaticData()
{
    {
        const uint32_t distantTreeContext = 0x53;
        ScopedMemoryContext context(distantTreeContext);

        for (uint32_t index = 0; index < BGSDistantTreeBlock_TreeTypes.GetSize(); ++index)
            BGSDistantTreeBlock_TreeTypes[index].renderResource = nullptr;

        BGSDistantTreeBlock_TreeTypes.Clear();
        BGSDistantTreeBlock_spSharedAlpha = nullptr;
        BGSDistantTreeBlock_spAtlasTexture = nullptr;
    }

    BSDistantTreeShader_spTextureAtlas = nullptr;
    BGSDistantTreeBlock_bStaticDataLoaded = false;
}
}   // namespace ns_BGSDistantTreeBlock_DeallocateStaticData

// @f4 0x1407b0cf0
namespace ns_BGSDistantTreeBlock_AllocateStaticData {
extern __declspec(thread) int etMemContextS_2;        // thread-local load marker

extern "C" unsigned char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern "C" unsigned MemoryManager_Instance_uiinitFence;                 // MemoryManager uiinitFence
extern "C" unsigned char BGSDistantTreeBlock_bStaticDataLoaded;            // BGSDistantTreeBlock::bStaticDataLoaded

// NiTFlags<unsigned short>  // src: PDB 1.10.155
struct NiTFlagsU16
{
    NiTFlagsU16() {}
    NiTFlagsU16(unsigned short a) : Flags(a) {}
    unsigned short Flags;
};

class NiTexture : public NiRefObject
{
};

extern "C" NiTexture* BSDistantTreeShader_spTextureAtlas;               // BSDistantTreeShader::spTextureAtlas

// NiObjectNET  // src: PDB 1.10.155
class NiObjectNET : public NiRefObject
{
protected:
    NiObjectNET();
    char pad10[0x18];
};

class NiProperty : public NiObjectNET
{
};

// NiAlphaProperty  // src: PDB 1.10.155
class NiAlphaProperty : public NiProperty
{
public:
    __forceinline NiAlphaProperty() : m_uFlags(0xec), m_ucAlphaTestRef(0) {}

    NiTFlagsU16 m_uFlags;               // +0x28
     unsigned char  m_ucAlphaTestRef;     // +0x2a
};

// NiPointer<T>  // src: PDB 1.10.155
template <typename T>
struct NiPointer
{
    T* m_pObject;

    NiPointer() : m_pObject(nullptr) {}

    NiPointer& operator=(const NiPointer& rhs)
    {
        T* pNew = rhs.m_pObject;
        if (m_pObject != pNew)
        {
            T* pOld = m_pObject;
            if (pNew != nullptr)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld != nullptr)
                pOld->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            if (pObject != nullptr)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld != nullptr)
                pOld->DecRefCount();
        }
        return *this;
    }
};

extern "C" NiPointer<NiTexture> BGSDistantTreeBlock_spAtlasTexture;        // BGSDistantTreeBlock::spAtlasTexture
extern "C" NiPointer<NiAlphaProperty> BGSDistantTreeBlock_spSharedAlpha;   // BGSDistantTreeBlock::spSharedAlpha

// BSResource::Stream  // src: PDB 1.10.155
namespace BSResource
{
struct Stream;

// Slot 0 of the stream's vtable is its ref-count release.
struct StreamVTable
{
    void (__fastcall *release)(Stream* self, __int64 flags);
};

struct Stream
{
    StreamVTable* vtable;   // 0x00
    char pad0008[4];        // 0x08
    unsigned int uiFlags;   // 0x0C
};
}

// BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct BSTSmartPointerStream
{
    BSResource::Stream* pPtr;

    BSTSmartPointerStream() : pPtr(nullptr) {}
};

struct BSResourceNiBinaryStream
{
    char data[0x30];
};

// TESWorldSpace vtable order through slot 58  // src: PDB 1.10.155
class TESWorldSpace
{
public:
    virtual void v00() = 0; // +0x000
    virtual void v01() = 0; // +0x008
    virtual void v02() = 0; // +0x010
    virtual void v03() = 0; // +0x018
    virtual void v04() = 0; // +0x020
    virtual void v05() = 0; // +0x028
    virtual void v06() = 0; // +0x030
    virtual void v07() = 0; // +0x038
    virtual void v08() = 0; // +0x040
    virtual void v09() = 0; // +0x048
    virtual void v10() = 0; // +0x050
    virtual void v11() = 0; // +0x058
    virtual void v12() = 0; // +0x060
    virtual void v13() = 0; // +0x068
    virtual void v14() = 0; // +0x070
    virtual void v15() = 0; // +0x078
    virtual void v16() = 0; // +0x080
    virtual void v17() = 0; // +0x088
    virtual void v18() = 0; // +0x090
    virtual void v19() = 0; // +0x098
    virtual void v20() = 0; // +0x0a0
    virtual void v21() = 0; // +0x0a8
    virtual void v22() = 0; // +0x0b0
    virtual void v23() = 0; // +0x0b8
    virtual void v24() = 0; // +0x0c0
    virtual void v25() = 0; // +0x0c8
    virtual void v26() = 0; // +0x0d0
    virtual void v27() = 0; // +0x0d8
    virtual void v28() = 0; // +0x0e0
    virtual void v29() = 0; // +0x0e8
    virtual void v30() = 0; // +0x0f0
    virtual void v31() = 0; // +0x0f8
    virtual void v32() = 0; // +0x100
    virtual void v33() = 0; // +0x108
    virtual void v34() = 0; // +0x110
    virtual void v35() = 0; // +0x118
    virtual void v36() = 0; // +0x120
    virtual void v37() = 0; // +0x128
    virtual void v38() = 0; // +0x130
    virtual void v39() = 0; // +0x138
    virtual void v40() = 0; // +0x140
    virtual void v41() = 0; // +0x148
    virtual void v42() = 0; // +0x150
    virtual void v43() = 0; // +0x158
    virtual void v44() = 0; // +0x160
    virtual void v45() = 0; // +0x168
    virtual void v46() = 0; // +0x170
    virtual void v47() = 0; // +0x178
    virtual void v48() = 0; // +0x180
    virtual void v49() = 0; // +0x188
    virtual void v50() = 0; // +0x190
    virtual void v51() = 0; // +0x198
    virtual void v52() = 0; // +0x1a0
    virtual void v53() = 0; // +0x1a8
    virtual void v54() = 0; // +0x1b0
    virtual void v55() = 0; // +0x1b8
    virtual void v56() = 0; // +0x1c0
    virtual unsigned int GetFormEditorIDLength() = 0; // +0x1d0 - 8 = slot 57
    virtual const char* GetFormEditorID() = 0;         // +0x1d0 slot 58
};

// BGSDistantTreeBlock  // src: PDB 1.10.155
class BGSDistantTreeBlock
{
public:
    static void AllocateStaticData(TESWorldSpace* apWorld);  // src: PC_PDB_2019 0x1407b0cf0
};

void BGSTerrainUtils_BuildTreeTypeListFileName(char* apFileName, unsigned aSize, const char* apEditorID);  // BGSTerrainUtils::BuildTreeTypeListFileName
void BGSTerrainUtils_BuildTreeTextureFileName(char* apFileName, unsigned aSize, const char* apEditorID);  // BGSTerrainUtils::BuildTreeTextureFileName
int BSResource_GetOrCreateStream(const char* apName, BSTSmartPointerStream* arStream, bool abFlag, void* apExtra);  // BSResource::GetOrCreateStream
void BSTextureDB_Demand(const char* apName, NiPointer<NiTexture>* arTexture, bool abA, bool abB, int aiReadLevel, bool abC, bool abD, bool abE);  // BSTextureDB::Demand
void BSResourceNiBinaryStream_ctor_BSResourceNiBinaryStream(BSResourceNiBinaryStream* self, BSTSmartPointerStream* stream, bool abA, bool abB);  // BSResourceNiBinaryStream::BSResourceNiBinaryStream
void BGSDistantTreeBlock_ReadTypes(BSResourceNiBinaryStream* stream);  // BGSDistantTreeBlock::ReadTypes
void MemoryManager_UpdateInitState(void* buffer, void* fence);  // MemoryManager::UpdateInitState
void* MemoryManager_Allocate(void* pool, unsigned size, int align, bool clear);  // MemoryManager::Allocate
void BSResourceNiBinaryStream_dtor(BSResourceNiBinaryStream* stream);  // BSResourceNiBinaryStream::~BSResourceNiBinaryStream

// Saves the thread-local allocation tag on construction.
struct AllocationTagScope
{
    int saved;
    AllocationTagScope(int aTag) : saved(etMemContextS_2) { etMemContextS_2 = aTag; }
};

void BGSDistantTreeBlock::AllocateStaticData(TESWorldSpace* apWorld)  // src: PC_PDB_2019 0x1407b0cf0
{
    AllocationTagScope scope(0x53);

    char ptypesFile[272];
    BGSTerrainUtils_BuildTreeTypeListFileName(ptypesFile, 0x104, apWorld->GetFormEditorID());

    BSTSmartPointerStream spstream;
    if (BSResource_GetOrCreateStream(ptypesFile + 5, &spstream, false, nullptr) == 0)
    {
        char ptextureAtlas[272];
        BGSTerrainUtils_BuildTreeTextureFileName(ptextureAtlas, 0x104, apWorld->GetFormEditorID());

        NiPointer<NiTexture> sptex;
        BSTextureDB_Demand(ptextureAtlas, &sptex, true, false, 3, false, true, true);

        BGSDistantTreeBlock_spAtlasTexture = sptex;
        BSDistantTreeShader_spTextureAtlas = BGSDistantTreeBlock_spAtlasTexture.m_pObject;
        if (BGSDistantTreeBlock_spAtlasTexture.m_pObject != nullptr)
        {
            BSResourceNiBinaryStream nibinaryStream;
            BSResourceNiBinaryStream_ctor_BSResourceNiBinaryStream(&nibinaryStream, &spstream, true, false);
            BGSDistantTreeBlock_ReadTypes(&nibinaryStream);

            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

            void* pMem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x30, 0, false);
            NiAlphaProperty* pAlpha;
            if (pMem != nullptr)
                pAlpha = new (pMem) NiAlphaProperty;
            else
                pAlpha = nullptr;

            BGSDistantTreeBlock_spSharedAlpha = pAlpha;
            BGSDistantTreeBlock_spSharedAlpha.m_pObject->m_uFlags.Flags |= 0x200;
            BGSDistantTreeBlock_spSharedAlpha.m_pObject->m_uFlags.Flags &= ~1u;
            BGSDistantTreeBlock_spSharedAlpha.m_pObject->m_ucAlphaTestRef = 0x80;
            NiAlphaProperty* pSharedAlpha = BGSDistantTreeBlock_spSharedAlpha.m_pObject;
            pSharedAlpha->m_uFlags.Flags &= 0xf3ff;
            pSharedAlpha->m_uFlags.Flags |= 0x1000;

            BSResourceNiBinaryStream_dtor(&nibinaryStream);
        }

        NiTexture* pRelease = sptex.m_pObject;
        if (pRelease != nullptr)
            pRelease->DecRefCount();
    }

    BSResource::Stream* pStream = spstream.pPtr;
    BGSDistantTreeBlock_bStaticDataLoaded = 1;
    if (pStream != nullptr)
    {
        unsigned int flags = pStream->uiFlags;
        unsigned int expected;
        unsigned int desired;
        do
        {
            expected = flags;
            desired = flags - 0x1000u;
            flags = (unsigned int)_InterlockedCompareExchange(
                (long*)&pStream->uiFlags, (long)desired, (long)expected);
        } while (flags != expected);

        if ((desired & 0xFFFFF000u) == 0)
            pStream->vtable->release(pStream, 1);
    }

    etMemContextS_2 = scope.saved;
}
}   // namespace ns_BGSDistantTreeBlock_AllocateStaticData

// @f4 0x1407b1290
namespace ns_BGSDistantTreeBlock_SetupInstanceVB {
// src: PC_PDB_2019 0x1407b1290

class ScrapHeap
{
public:
    void* Allocate(size_t bytes, size_t alignment);
    void Deallocate(void* memory);
};

extern "C" unsigned int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" __declspec(thread) unsigned int etMemContextS_2;
class MemoryManager
{
public:
    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    ScrapHeap* GetThreadScrapHeap();
protected:
    static void UpdateInitState(char*, unsigned int*);
};

class ScopedMemoryContext
{
public:
    ScopedMemoryContext(unsigned int next) : previous(etMemContextS_2) { etMemContextS_2 = next; }
    ~ScopedMemoryContext() { etMemContextS_2 = previous; }
private:
    unsigned int previous;
};

namespace BSUtilities
{
    float BSUtilities_ConvertHalfToFloat(unsigned short);
    unsigned short BSUtilities_ConvertFloatToHalf(float);
    inline float ConvertHalfToFloat(unsigned short value) { return BSUtilities_ConvertHalfToFloat(value); }
    inline unsigned short ConvertFloatToHalf(float value) { return BSUtilities_ConvertFloatToHalf(value); }
}

class BSMultiStreamInstanceTriShape
{
    struct VirtualTable
    {
        void* inherited[70];
        unsigned int (*addGroup)(BSMultiStreamInstanceTriShape*, unsigned int, unsigned short*, unsigned int, float);
    };
    const VirtualTable* table;

public:
    unsigned int AddGroup(unsigned int count, unsigned short* data, unsigned int stride, float bound)
    {
        return table->addGroup(this, count, data, stride, bound);
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
};

template<class T> class NiPointer
{
public:
    T* operator->() const { return object; }
private:
    T* object;
};

struct TreeTypeData
{
    unsigned int id;
    float width, height;
    unsigned char other[28];
};
extern "C" TreeTypeData* BGSDistantTreeBlock_TreeTypes;
extern "C" unsigned int BGSDistantTreeBlock_TreeTypes_iSize;

class BGSDistantTreeBlock
{
public:
    struct InstanceData
    {
        unsigned int id;
        unsigned short x, y, z, rotation, scale;
        bool hidden;
        unsigned char padding;
    };
    struct TreeGroup
    {
        NiPointer<BSMultiStreamInstanceTriShape> spGeometry;
        BSTArray<InstanceData, BSTArrayHeapAllocator> Instances;
        unsigned int uiNum;
        bool bShaderPropertyUpToDate;
        unsigned char ucTreeType;
    };
private:
    void SetupInstanceVB(TreeGroup& aGroup);
    unsigned char blockData[0x82];
    bool bAllVisible;
    unsigned char tail[5];
};

static_assert(sizeof(BGSDistantTreeBlock::InstanceData) == 16, "packed instance");
static_assert(sizeof(BGSDistantTreeBlock::TreeGroup) == 40, "group layout");
static_assert(sizeof(BGSDistantTreeBlock) == 136, "block layout");

void BGSDistantTreeBlock::SetupInstanceVB(TreeGroup& aGroup)
{
    ScopedMemoryContext context(83);
    const unsigned int count = aGroup.Instances.size < 75 ? aGroup.Instances.size : 75;
    ScrapHeap* heap = MemoryManager::GetSingleton()->GetThreadScrapHeap();
    unsigned short* data = static_cast<unsigned short*>(heap->Allocate(size_t(count) * 32, 8));
    float largestScale = 0.1f;
    for (unsigned int i = 0; i < count; ++i)
    {
        const InstanceData& instance = aGroup.Instances[i];
        unsigned short* target = data + i * 16;
        bool hidden = bAllVisible ? false : instance.hidden;
        target[0] = instance.x;
        target[1] = instance.y;
        target[2] = instance.z;
        target[3] = static_cast<unsigned short>(hidden ? 0u : instance.scale);
        target[4] = BSUtilities::ConvertFloatToHalf(cosf(BSUtilities::ConvertHalfToFloat(instance.rotation)));
        target[5] = BSUtilities::ConvertFloatToHalf(sinf(BSUtilities::ConvertHalfToFloat(instance.rotation)));
        target[6] = target[7] = 0;
        memset(target + 7, 0, 8 * sizeof(unsigned short));
        const float scale = BSUtilities::ConvertHalfToFloat(instance.scale);
        largestScale = largestScale > scale ? largestScale : scale;
    }
    const TreeTypeData& tree = aGroup.ucTreeType >= BGSDistantTreeBlock_TreeTypes_iSize ? BGSDistantTreeBlock_TreeTypes[0] : BGSDistantTreeBlock_TreeTypes[aGroup.ucTreeType];
    float width = tree.width;
    float height = tree.height;
    float extent = height > width ? height : width;
    aGroup.spGeometry->AddGroup(count, data, 16, extent * largestScale);
    heap->Deallocate(data);
    aGroup.bShaderPropertyUpToDate = true;
}
}   // namespace ns_BGSDistantTreeBlock_SetupInstanceVB

// @f4 0x1407b5210
namespace ns_BSResource_Streamer_ConsumeToSchedule_BGSDistantTreeBlock {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint8_t pad00[0x18];
    StreamRequest* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_BGSDistantTreeBlock(void* queue);
extern void BSResource_Streamer_ScheduleRequest_BGSDistantTreeBlock(void* streamer, BSResource::StreamRequest* req);

namespace BSResource {

struct Streamer {
    StreamRequest* aTable[0x800];
    uint8_t padTable[0x10000];
    uint8_t kQueue[0xe400];
    LightLock kLock;
    uint8_t padLock[0x94];
    StreamRequest* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x1407b5210
bool Streamer::ConsumeToSchedule(StreamRequest** appDeadHead) {
    AutoLightLock guard(kLock);
    bool bScheduled = false;

    for (StreamRequest* pReq = BSTLocklessQueue_PtrMultiProdCons_Next_BGSDistantTreeBlock(kQueue); pReq != 0; pReq = BSTLocklessQueue_PtrMultiProdCons_Next_BGSDistantTreeBlock(kQueue)) {
        _mm_mfence();
        Entry* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                BSResource_Streamer_ScheduleRequest_BGSDistantTreeBlock(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x7ff);
                uint32_t slot = 0x800;
                uint32_t probes = 0x800;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x7ff;
                    --probes;
                } while (slot == 0x800);
                bScheduled = true;
                StreamRequest** ppSlot = &aTable[slot];
                pReq->ppSlot = ppSlot;
                *ppSlot = pReq;
                ++uiActiveCount;
                continue;
            }
        }
        pReq->pNextDead = *appDeadHead;
        *appDeadHead = pReq;
    }

    return bScheduled;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_ConsumeToSchedule_BGSDistantTreeBlock

// @f4 0x1407b5560
namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BGSDistantTreeBlock {
// src: PDB 1.10.155

class BSFixedString {
public:
    const char* data;
    BSFixedString();
    ~BSFixedString();
};

class BGSDistantTreeBlock;
namespace BGSBttDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase {};

template <class DBTraitsT>
class EntryDB {};

template <class DBTraitsT, class EntryDBT>
struct EntryDBTraits {
    struct CArgs {
        uint64_t a;
        uint32_t b;
        uint32_t pad0c;
        BSFixedString name;
        __forceinline CArgs() : a(0), b(0) {}
    };
};

template <class DataT, class ArgsT>
class Entry : public EntryBase {};

template <class EntryT, class EntryDBT>
class RHandleType {};

template <class HandleT, unsigned int N>
class Streamer {
public:
    typedef Entry<BGSDistantTreeBlock*, EntryDBTraits<BGSBttDB::DBTraits, EntryDB<BGSBttDB::DBTraits>>::CArgs> EntryT;
    typedef EntryDBTraits<BGSBttDB::DBTraits, EntryDB<BGSBttDB::DBTraits>>::CArgs ArgsT;
    EntryT* PopBestRequest(ArgsT& args);
};

template <class EntryT>
class EntryQueue {
public:
    uint8_t unk00[0x18];
    void Push(EntryT* pEntry);
};

class EntryDBBaseUtil {
public:
    enum TryFailAction {
        kAction0 = 0,
        kAction1 = 1
    };
    static TryFailAction TryFailEntryAction(EntryBase* pEntry);
};

template <class EntryT, unsigned int N>
struct EntryBucketQueue {
    EntryQueue<EntryT> buckets[N];
    volatile uint32_t uiStep;
    __forceinline void Push(EntryT* pEntry) {
        uint32_t s = uiStep + (N - 1U);
        buckets[static_cast<size_t>(s) & (N - 1U)].Push(pEntry);
    }
};

template <class TraitsT>
class EntryDBBase {
public:
    typedef Entry<BGSDistantTreeBlock*, typename TraitsT::CArgs> EntryT;
    uint8_t unk00[0x100];
    Streamer<RHandleType<EntryT, EntryDB<BGSBttDB::DBTraits>>, 1024> streamer;
    uint8_t unk101[140800 - 0x101];
    EntryBucketQueue<EntryT, 128> loadQueue;

    void EmptyLoadQueue();
};
}

template <>
void BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>>::EmptyLoadQueue() {
    typedef EntryDBTraits<BGSBttDB::DBTraits, EntryDB<BGSBttDB::DBTraits>>::CArgs ArgsT;
    ArgsT args;
    while (EntryT* entry = streamer.PopBestRequest(args)) {
        if (EntryDBBaseUtil::TryFailEntryAction(entry) == EntryDBBaseUtil::kAction1) {
            loadQueue.Push(entry);
        }
    }
}
}   // namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BGSDistantTreeBlock

// @f4 0x1407b5d90
namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_BGSDistantTreeBlock {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* data;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apPtr) {
        if (apPtr->DecRef() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : _p(0) {}
    ~BSTSmartPointer() {
        if (_p) {
            RefManager::Release(_p);
        }
    }
    T* operator->() const { return _p; }
    T* _p;
};

namespace BSResource {

class StreamBase {
public:
    virtual ~StreamBase();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual bool DoGetName(BSFixedString& arOut) const;

    uint32_t DecRef() {
        uint32_t cur = uiFlags;
        uint32_t prev;
        uint32_t next;
        do {
            prev = cur;
            next = cur - 0x1000;
            cur = static_cast<uint32_t>(_InterlockedCompareExchange(
                &uiFlags,
                static_cast<long>(next),
                static_cast<long>(prev)));
        } while (cur != prev);
        return next & 0xFFFFF000U;
    }

    uint32_t uiTotalSize;
    volatile long uiFlags;
};

class Stream : public StreamBase {};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct EntryBase {
    ID NameID;
    volatile uint32_t Ctrl;
    BSTSmartPointer<Stream> pStream;
};

template <class DataT, class CArgsT>
class Entry : public EntryBase {
public:
    Entry* pNext;
    DataT Data;
    uint32_t UserFlags;
};

template <class EntryT>
struct EntryQueue {
    void Push(EntryT* apEntry);

    uint32_t Lock;
    EntryT* pHead;
    EntryT** ppTail;
};

template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};

struct EntryDBBaseUtil {
    enum LoadFromQueueAction : int32_t {
        kNone = 0,
        kRequeue = 1,
        kLoad = 2
    };

    LoadFromQueueAction LoadEntryFromQueueAction(
        const char* apName,
        EntryBase* apEntry,
        BSTSmartPointer<Stream>& aspStream,
        bool abAllowCancel);
    static LoadFromQueueAction PostLoadEntryFromQueueAction(EntryBase* apEntry);

    void* pRootLocation;
    uint32_t ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

template <class Traits>
class EntryDB;

template <class UTraits, class DB>
struct EntryDBTraits {
    typedef UTraits UDBTraits;
    typedef typename UTraits::DataType DataType;

    struct CArgs {
        typename UTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};

}  // namespace BSResource

class BGSTerrainNode;
class BGSDistantTreeBlock;

namespace BGSBttDB {
struct DBTraits {
    typedef BGSDistantTreeBlock* DataType;
    class ArgsType {
    public:
        BGSTerrainNode* pNode;
        uint32_t uiLevel;
    };
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char* apName,
        const ArgsType& arArgs,
        DataType& arData);
};
}  // namespace BGSBttDB

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[17568];
    EntryBucketQueue<EntryType, 128> LoadQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x1407b5d90
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs& arArgs,
    bool abSkipIfBusy) {
    BSTSmartPointer<Stream> pcurr;
    const char* pName = arArgs.NameText.QString();
    bool bLoaded = false;
    LoadFromQueueAction eAction = LoadEntryFromQueueAction(pName, apEntry, pcurr, abSkipIfBusy);
    if (eAction == kRequeue) {
        LoadQueue.Push(apEntry);
    } else if (eAction == kLoad) {
        BSFixedString streamName;
        if (!pName && pcurr->DoGetName(streamName)) {
            pName = streamName.QString();
        }
        BGSBttDB::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data);
        if (PostLoadEntryFromQueueAction(apEntry) == kRequeue) {
            LoadQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_BGSDistantTreeBlock

// @f4 0x1407b60e0
namespace ns_BSResource_Streamer_PopBestRequest_BGSDistantTreeBlock {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString& operator=(const BSFixedString& rhs);
};

struct CArgs {
    uint64_t f0;
    uint32_t f8;
    BSFixedString str;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_BGSDistantTreeBlock(void* streamer, BSResource::StreamRequest** appDeadHead);
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_BGSDistantTreeBlock(void* streamer, BSResource::StreamRequest** appDeadHead);
extern void* BSFixedString_operator_assign_BSFixedString(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove_BGSDistantTreeBlock(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_BGSDistantTreeBlock(void* streamer, BSResource::StreamRequest*& arpDeadHead);

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign_BSFixedString(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x4000];
    StreamRequest aRequests[1];
    uint8_t padMid[0x183c0];
    CArgs aArgs[1024];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopBestRequest(CArgs* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x1407b60e0
Entry* Streamer::PopBestRequest(CArgs* apArgs) {
    Entry* pResult = 0;
    StreamRequest* pDeadHead = 0;

    BSResource_Streamer_ConsumeToSchedule_BGSDistantTreeBlock(this, &pDeadHead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_BGSDistantTreeBlock(this, &pDeadHead);
            if (pReq) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest* right = pReq->pRight;
                    StreamRequest* cur = pReq;
                    StreamRequest* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest* parent = (StreamRequest*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove_BGSDistantTreeBlock(pReq);
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_BGSDistantTreeBlock(this, &pDeadHead));

    BSResource_Streamer_ReleaseRequestList_BGSDistantTreeBlock(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopBestRequest_BGSDistantTreeBlock

// @f4 0x1407b6390
namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_BGSDistantTreeBlock {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString& operator=(const BSFixedString& rhs);
};

struct CArgs {
    uint64_t f0;
    uint32_t f8;
    BSFixedString str;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_BGSDistantTreeBlock(void* streamer, BSResource::StreamRequest** appDeadHead);
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_BGSDistantTreeBlock(void* streamer, BSResource::StreamRequest** appDeadHead);
extern void* BSFixedString_operator_assign_BSFixedString(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove_BGSDistantTreeBlock(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_BGSDistantTreeBlock(void* streamer, BSResource::StreamRequest*& arpDeadHead);

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign_BSFixedString(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x4000];
    StreamRequest aRequests[1];
    uint8_t padMid[0x183c0];
    CArgs aArgs[1024];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x1407b6390
Entry* Streamer::PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs* apArgs) {
    Entry* pResult = 0;
    StreamRequest* pDeadHead = 0;

    BSResource_Streamer_ConsumeToSchedule_BGSDistantTreeBlock(this, &pDeadHead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_BGSDistantTreeBlock(this, &pDeadHead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= auiPriority) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest* right = pReq->pRight;
                    StreamRequest* cur = pReq;
                    StreamRequest* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest* parent = (StreamRequest*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove_BGSDistantTreeBlock(pReq);
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_BGSDistantTreeBlock(this, &pDeadHead));

    BSResource_Streamer_ReleaseRequestList_BGSDistantTreeBlock(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_BGSDistantTreeBlock

// @f4 0x1407b6e60
namespace ns_BSResource_Streamer_ReleaseRequestList_BGSDistantTreeBlock {
class BGSDistantTreeBlock;
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BGSBttDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<BGSDistantTreeBlock*, EntryDBTraits<BGSBttDB::DBTraits, EntryDB<BGSBttDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BGSBttDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BGSBttDB::DBTraits> {
public:
    uint8_t unk00[0x22700];
    EntryBucketQueue<TargetEntry, 128> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x4200];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BGSBttDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_95;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_95;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        uint64_t UserArgs[2];
        BSFixedString NameText;
    };
    uint8_t unk00[0x4000];
    ReqT aRequests[M];
    uint8_t unkGap1[0x4200];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequestList(ReqT*& apHead);
};
}

// src: PC_PDB_2019 0x1407b6e60
template <>
void BSResource::Streamer<BSResource::TargetHandle, 1024>::ReleaseRequestList(
    BSResource::StreamerTraits<BSResource::TargetHandle, 1024>::StreamRequest*& apHead)
{
    typedef BSResource::StreamerTraits<BSResource::TargetHandle, 1024>::StreamRequest ReqT;
    ReqT* pCur = apHead;
    while (pCur) {
        ReqT* pNext = pCur->pNext;
        ReleaseRequestImpl(pCur);
        pCur = pNext;
    }
    apHead = 0;
}
}   // namespace ns_BSResource_Streamer_ReleaseRequestList_BGSDistantTreeBlock

// @f4 0x1407b75f0
namespace ns_BSResource_Streamer_Request_BGSDistantTreeBlock {
namespace BSStringPool { class Entry; }

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arOther);
    BSStringPool::Entry* pData;
};

class BGSDistantTreeBlock;

namespace BGSBttDB {
    struct DBTraits {
        // Field names are guesses; the layout comes from the copy in the request function.
        struct ArgsType {
            ArgsType(const ArgsType& arOther) : uiUnknown00(arOther.uiUnknown00), uiUnknown08(arOther.uiUnknown08) {}

            unsigned long long uiUnknown00;   // meaning unknown
            unsigned int uiUnknown08;         // meaning unknown
        };
    };
}

class FileStream {
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual unsigned long long GetSize();     // guess
};

namespace BSResource {
    template<class Traits> class EntryDB;
    template<class Value, class Args> class Entry;

    template<class Traits, class DB> struct EntryDBTraits {
        struct CArgs {
            CArgs() {}
            CArgs(const CArgs& arOther) : Args(arOther.Args), Name(arOther.Name) {}

            typename Traits::ArgsType Args;
            BSFixedString Name;
        };
    };

    typedef EntryDBTraits<BGSBttDB::DBTraits, EntryDB<BGSBttDB::DBTraits> > BttTraits;

    template<class Value>
    class Entry<Value, BttTraits::CArgs> {
    public:
        Value pValue;                      // meaning unknown
        unsigned long long uiUnknown08;    // meaning unknown
        FileStream* pStream;
    };

    template<class EntryType, class DB> class RHandleType {};
}

namespace BSResource {
    template<class Handle, unsigned int N> struct StreamerTraits {
        struct __declspec(align(64)) StreamRequest {
            long long iUnknown00;             // meaning unknown
            long long iUnknown08;             // meaning unknown
            unsigned long long uiUnknown10;   // meaning unknown
            unsigned long long uiUnknown18;   // meaning unknown
            unsigned long long uiUnknown20;   // meaning unknown
            unsigned long long uiUnknown28;   // meaning unknown
            unsigned long long uiUnknown30;   // meaning unknown
            void* pEntry;
        };
    };

    template<class Handle, unsigned int N> class Streamer;
}

namespace BSTLocklessQueue {
    template<class T, unsigned int N, unsigned int M> class PtrMultiProdCons {
    public:
        T* apTable[N];
        __declspec(align(128)) unsigned int uiUnknown0;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown1;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown2;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown3;   // meaning unknown

        T* Next();
        void Add(T* apItem);
    };

    template<class Ptr, class T, unsigned int N, unsigned int M> class ObjQueueBase {
    public:
        T aEntries[N];
        Ptr kFree;
        Ptr kUsed;
    };

    template<class T, unsigned int N, unsigned int M>
    class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, 2 * N, M>, T, N, M> {};
}

namespace BSResource {
    typedef RHandleType<Entry<BGSDistantTreeBlock*, BttTraits::CArgs>, EntryDB<BGSBttDB::DBTraits> > TreeHandle;

    template<>
    class __declspec(align(128)) Streamer<TreeHandle, 1024> {
    public:
        typedef StreamerTraits<TreeHandle, 1024>::StreamRequest StreamRequest;
        typedef BttTraits::CArgs CArgs;

        bool Request(Entry<BGSDistantTreeBlock*, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs);

        StreamRequest* pTableA[2048];
        BSTLocklessQueue::ObjMultiProdCons<StreamRequest, 1024, 0> Queue;
        CArgs CArgsA[1024];
        unsigned int SchedProtect;
        StreamRequest RescheduleSearchRequest;
        long IDGen;
    };
}

// src: PC_PDB_2019 0x1407b75f0
bool BSResource::Streamer<BSResource::TreeHandle, 1024>::Request(Entry<BGSDistantTreeBlock*, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs)
{
    StreamRequest* pRequest = Queue.kUsed.Next();
    bool bResult = false;
    if (pRequest) {
        new (&CArgsA[static_cast<unsigned int>(pRequest - Queue.aEntries)]) CArgs(arArgs);

        unsigned int uiID = _InterlockedIncrement(&IDGen);
        unsigned long long uiSize = apEntry->pStream ? apEntry->pStream->GetSize() : 0;

        pRequest->pEntry = apEntry;
        pRequest->uiUnknown30 = 0;
        pRequest->iUnknown00 = (static_cast<unsigned long long>(aPriority) << 32) | (uiSize >> 32);
        pRequest->iUnknown08 = (uiSize << 32) | uiID;
        Queue.kFree.Add(pRequest);
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSResource_Streamer_Request_BGSDistantTreeBlock

// @f4 0x142a67220
namespace ns_init_uDistantTreeBlockCacheSizePerCell {
// src: PC_PDB_2019 0x142a67220: uDistantTreeBlockCacheSizePerCell. One definition, two functions: its dynamic initializer 0x142a67220 and its atexit
// destructor 0x142bbe9c0.
SettingT<INISettingCollection> uDistantTreeBlockCacheSizePerCell("uDistantTreeBlockCacheSizePerCell:TerrainManager", 1u);
}   // namespace ns_init_uDistantTreeBlockCacheSizePerCell

// @f4 0x142bbe9c0
namespace ns_atexit_uDistantTreeBlockCacheSizePerCell {
// src: PC_PDB_2019 0x142a67220: uDistantTreeBlockCacheSizePerCell. One definition, two functions: its dynamic initializer 0x142a67220 and its atexit
// destructor 0x142bbe9c0.
SettingT<INISettingCollection> uDistantTreeBlockCacheSizePerCell("uDistantTreeBlockCacheSizePerCell:TerrainManager", 1u);
}   // namespace ns_atexit_uDistantTreeBlockCacheSizePerCell
