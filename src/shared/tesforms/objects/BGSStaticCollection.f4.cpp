// Functions of shared/tesforms/objects/BGSStaticCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include <new>
#include <intrin.h>
#include <emmintrin.h>
#include "NiRefObject.h"
#include "Setting.h"

// @f4 0x1402fce40
namespace ns_BGSStaticCollection_InitItemImpl {
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

extern __declspec(thread) uint32_t etMemContextS_2;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

int BSsprintf_char_u_int64_char(char* apBuffer, size_t auiSize, const char* apFormat, ...);

class TESFile {
public:
    bool GetSmallFile() const;

    char pad00[0x70];
    char cFileName[0x104];
};

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

template <class Key, class Value>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

extern char BSTScatterTableKernel_deadbeef_72[];

template <class Key, class Value>
class BSTScatterTableBase {
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    class iterator {
    public:
        iterator(Entry* apTable, uint32_t auiSize) : pCur(0), pEnd(0)
        {
            if (apTable) {
                pCur = apTable;
                pEnd = apTable + auiSize;
                while (pCur < pEnd ? !pCur->pNext : false)
                    ++pCur;
            }
        }
        iterator(Entry* apEnd) : pCur(apEnd), pEnd(0) {}
        iterator& operator++()
        {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }
        bool operator!=(const iterator& aRhs) const { return pCur != aRhs.pCur; }
        Entry* operator->() const { return pCur; }

        Entry* pCur;
        Entry* pEnd;
    };

    ~BSTScatterTableBase();
    BSTScatterTableBase() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator((Entry*)BSTScatterTableKernel_deadbeef_72), pTable(0) {}

    iterator begin() { return iterator(pTable, uiSize); }
    iterator end() { return iterator(pTable ? pTable + uiSize : 0); }

    template <class F>
    __forceinline void ForEach(F& arFunctor)
    {
        iterator it = begin();
        iterator e = end();
        int result = 1;
        for (; it != e && result == 1; ++it)
            result = arFunctor(it->key, it->value);
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;
    uint64_t unk18;
    Entry* pTable;
};

template <class T>
class BSSimpleList;

class TESBoundObject;

template <class Key, class Value>
class BSTScatterTable_BSTScatterTableBase_dtor_BGSStaticCollection : public BSTScatterTableBase<Key, Value> {
public:
    ~BSTScatterTable_BSTScatterTableBase_dtor_BGSStaticCollection();
};

template <class Key, class Value>
class BSTHashMap {
public:
    BSTHashMap() {}

    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    uint64_t unk00;
    BSTScatterTable_BSTScatterTableBase_dtor_BGSStaticCollection<Key, Value> table;
};

class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex);
    void SetInitialized(bool abInitialized);

    char pad08[0x08];
    uint32_t uiFormFlags;
    uint32_t uiFormID;
};

class BGSModelMaterialSwap {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void SetModel(const char* apModel);
};

class BGSStaticCollection;

inline bool TestBit(uint32_t auiFlags, int aiBit) { return (auiFlags >> aiBit) & 1; }


class BGSStaticCollection : public TESForm {
public:
    struct REF_COL_DATA;
    typedef BSTHashMap<TESBoundObject*, BSSimpleList<REF_COL_DATA>*> DataMap;

    struct CopyDataFunctor {
        __declspec(noalias) BSContainer::ForEachResult lambda_ecc785d9_operator_call(TESBoundObject* apObject, BSSimpleList<REF_COL_DATA>* apList);
        BSContainer::ForEachResult operator()(TESBoundObject* apObject, BSSimpleList<REF_COL_DATA>* apList) { return lambda_ecc785d9_operator_call(apObject, apList); }

        BGSStaticCollection* pThis;
    };

    virtual void InitItemImpl();

    char pad18[0x68 - 0x18];
    BGSModelMaterialSwap modelSwap;
    char pad70[0xa8 - 0x70];
    DataMap* pDataMap;
};


// src: PC_PDB_2019 0x1402fce40
void BGSStaticCollection::InitItemImpl()
{
    MemoryContextScope context(0x62);
    if (TestBit(uiFormFlags, 3))
        return;
    char cid[0x104];
    TESFile* pFile = GetFile(0);
    const char* pFileName = pFile ? pFile->cFileName : "NONE";
    uint32_t uiMask = pFile && pFile->GetSmallFile() ? 0xfff : 0xffffff;
    BSsprintf_char_u_int64_char(cid, 0x104, "SCOL\\%s\\CM%08X.NIF", pFileName, uiFormID & uiMask);
    modelSwap.SetModel(cid);
    if (pDataMap) {
        DataMap* pOld = pDataMap;
        pDataMap = new DataMap;
        CopyDataFunctor func = { this };
        pOld->table.ForEach(func);
        delete pOld;
    }
    SetInitialized(true);
}
}   // namespace ns_BGSStaticCollection_InitItemImpl

// @f4 0x1402ff190
namespace ns_lambda_e6d70c67_operator_call {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// ---------------------------------------------------------------------------------------------------------------
// Engine memory

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);

static inline void* AllocateFromManager(size_t size, unsigned alignment, bool aligned)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, alignment, aligned);
}

// ---------------------------------------------------------------------------------------------------------------
// Havok memory

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

static inline hkMemoryAllocator& ContainerAllocator() { return hkContainerHeapAllocator_s_alloc; }

struct hkLifoAllocator : hkMemoryAllocator {
    void* allocateFromNewSlab(int numBytes);             // allocateFromNewSlab
    void slowBlockFree(void* p, int numBytes);     // slowBlockFree

    inline void* fastBlockAlloc(int numBytesIn)
    {
        int numBytes = (numBytesIn + 127) & ~127;
        void* ret = m_cur;
        void* nextCur = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextCur <= m_end) {
            m_cur = nextCur;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }

    inline void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
    void* m_cachedEmptySlab;
    hkMemoryAllocator* m_slabAllocator;
    hkMemoryAllocator* m_largeAllocator;
    hkMemoryAllocator* m_internalAllocator;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct hkMemoryRouter {
    static inline hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    hkLifoAllocator m_stack;
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
};

// ---------------------------------------------------------------------------------------------------------------
// Havok reference counting

struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void firstVirtualTableFunction();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    inline void addReference()
    {
        if (m_memSizeAndFlags) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_word;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&m_word, newValue, oldValue) != oldValue);
        }
    }

    inline void removeReference()
    {
        if (m_memSizeAndFlags) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_word;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&m_word, newValue, oldValue) != oldValue);
            if ((newValue & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        long m_word;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

// ---------------------------------------------------------------------------------------------------------------
// Havok containers

template <class T>
struct hkArrayBase {
    static const int CAPACITY_MASK = 0x3fffffff;
    static const int DONT_DEALLOCATE_FLAG = (int)0x80000000;

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        T* data = m_data;
        for (int i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        m_size = 0;
    }

    T& expandOne()
    {
        if (m_size == getCapacity()) {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        }
        ::new (m_data + m_size) T();
        return m_data[m_size++];
    }

    template <class A>
    void pushBack(const A& a)
    {
        if (m_size == getCapacity()) {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        }
        ::new (m_data + m_size) T(a);
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
struct hkArray : hkArrayBase<T> {
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
    __forceinline ~hkArray()
    {
        this->clear();
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0) {
            ContainerAllocator().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        }
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

template <class T>
struct hkLocalArray : hkArray<T> {
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        if (capacity) {
            this->m_data = static_cast<T*>(hkMemoryRouter::getInstance().m_stack.fastBlockAlloc(capacity * sizeof(T)));
        } else {
            this->m_data = 0;
        }
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data) {
            this->clear();
        }
        void* memory = m_localMemory;
        int numBytes = (m_initialCapacity * sizeof(T) + 127) & ~127;
        hkMemoryRouter::getInstance().m_stack.fastBlockFree(memory, numBytes);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

// ---------------------------------------------------------------------------------------------------------------
// Havok math

extern __declspec(align(16)) const float hkVector4fComparison_maskToComparison_4_BGSStaticCollection[4];
extern __declspec(align(16)) const float hkVector4fComparison_maskToComparison_8_BGSStaticCollection[4];
extern __declspec(align(16)) const float hkVector4fComparison_maskToComparison_16_BGSStaticCollection[4];
extern const float fHk2BSScaleSC_BGSStaticCollection;

struct hkVector4f {
    hkVector4f() {}

    inline float getComponent(const float* mask) const
    {
        __m128 selected = _mm_and_ps(_mm_load_ps(mask), m_quad);
        selected = _mm_or_ps(_mm_shuffle_ps(selected, selected, 0x4e), selected);
        selected = _mm_or_ps(_mm_shuffle_ps(selected, selected, 0xb1), selected);
        return _mm_cvtss_f32(selected);
    }

    __m128 m_quad;
};

// ---------------------------------------------------------------------------------------------------------------
// Havok physics data

class hknpShape : public hkReferencedObject {
};
class hknpCompressedMeshShape : public hknpShape {
};

struct hkStringPtr {
    void* m_stringAndFlag;
};
void hkStringPtr_dtor(hkStringPtr* self);          // ~hkStringPtr

void hknpBodyCinfo_ctor_void(void* self);                 // hknpBodyCinfo::hknpBodyCinfo

struct hknpBodyCinfo {
    hknpBodyCinfo() { hknpBodyCinfo_ctor_void(this); }
    ~hknpBodyCinfo()
    {
        hkReferencedObject* frame = m_localFrame;
        if (frame)
            frame->removeReference();
        m_localFrame = 0;
        hkStringPtr_dtor(&m_name);
    }

    hknpShape* m_shape;
    unsigned m_reservedBodyId;
    unsigned m_motionId;
    unsigned char m_qualityId;
    unsigned short m_materialId;
    unsigned m_collisionFilterInfo;
    unsigned m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    unsigned long long m_userData;
    __m128 m_position;
    __m128 m_orientation;
    unsigned long long m_spuFlags;
    hkReferencedObject* m_localFrame;
};

struct hknpMaterial;
void hknpMaterial_ctor_void(hknpMaterial* self);                                  // hknpMaterial::hknpMaterial
hknpMaterial& hknpMaterial_operator_assign(hknpMaterial* self, const hknpMaterial& that);   // hknpMaterial::operator=

struct hknpMaterial {
    hknpMaterial() { hknpMaterial_ctor_void(this); }
    hknpMaterial& operator=(const hknpMaterial& that) { return hknpMaterial_operator_assign(this, that); }

    unsigned long long m_fields[10];
};

struct hkReferencedObjectPtr {
    hkReferencedObjectPtr(hkReferencedObject* p)
    {
        if (p)
            p->addReference();
        m_pntr = p;
    }
    hkReferencedObject* m_pntr;
};

class hknpPhysicsSystemData;
hknpPhysicsSystemData* hknpPhysicsSystemData_ctor_void(void* self);   // hknpPhysicsSystemData::hknpPhysicsSystemData

class hknpPhysicsSystemData : public hkReferencedObject {
public:
    hkArrayBase<hknpMaterial> m_materials;
    hkArrayBase<char> m_motionProperties;
    hkArrayBase<char> m_motionCinfos;
    hkArrayBase<hknpBodyCinfo> m_bodyCinfos;
    hkArrayBase<char> m_constraintCinfos;
    hkArrayBase<hkReferencedObjectPtr> m_referencedObjects;
    void* m_name;
};

extern hknpCompressedMeshShape* bhkUtilFunctions_GenerateCombinedShape_hkLocalArray_hknpBodyCinfo_hkVector4f(void* arCombinedBodies, hkVector4f& arCombinedBodyPosOUT);

// ---------------------------------------------------------------------------------------------------------------
// Scene graph

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    inline void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    inline void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t m_uiRefCount;
};

class NiObjectNET : public NiObject {
public:
    char m_reserved[0x50];
};
struct NiPoint3 {
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    float x;
    float y;
    float z;
};

class NiAVObject : public NiObjectNET {
public:
    NiPoint3 m_translate;
};
class NiNode : public NiAVObject {
public:
    NiNode(unsigned int uiArrayLength);
};

class NiCollisionObject : public NiObject {
};
class bhkPhysicsSystem;

void NiAVObject_SetCollisionObject(NiAVObject* self, NiCollisionObject* pkCollisionObject);   // NiAVObject::SetCollisionObject
bool NiObjectNET_AddExtraData_NiExtraData(NiObjectNET* self, NiExtraData* pkExtra);                   // NiObjectNET::AddExtraData
bhkPhysicsSystem* bhkPhysicsSystem_ctor_hknpPhysicsSystemData(void* mem, hknpPhysicsSystemData* data);
NiCollisionObject* bhkNPCollisionObject_ctor(void* mem, unsigned flags, bhkPhysicsSystem* system);
NiExtraData* BSXFlags_ctor_int(void* mem, unsigned value);

template <class T>
struct NiPointer {
    NiPointer(T* p) : m_pObject(p)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& other)
    {
        m_pObject = other.m_pObject;
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;
};

struct NodeArena {
    NiPointer<NiNode>* BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Reserve();   // Reserve
};

// ---------------------------------------------------------------------------------------------------------------
// The lambda and its helpers

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

template <class T>
struct BSTArrayIterator {
    BSTArrayIterator(T* p) : m_ptr(p) {}
    BSTArrayIterator& operator++()
    {
        ++m_ptr;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return m_ptr != other.m_ptr; }
    T& operator*() const { return *m_ptr; }

    T* m_ptr;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class Item;
class StaticCollection;

struct CollectLambda {
    unsigned* aLayer;
    BSTArray<Item*>* items;
};

struct CombineLambda {
    hkLocalArray<hknpBodyCinfo>* combinedStaticBodies;
    NodeArena* arena;
    int lambda_2e21cd35_operator_call(Item* item);
};

struct BuildLambda {
    StaticCollection* collection;
    NodeArena* arena;
    hknpMaterial* material;
};

void BSTObjectArena_ForEach_lambda_cbeb122f(StaticCollection* collection, CollectLambda* functor);

// src: PC_PDB_2019 0x1402ff190
int lambda_e6d70c67_operator_call(BuildLambda* self, unsigned aLayer)
{
    BSTArray<Item*> items;
    CollectLambda collect = { &aLayer, &items };
    BSTObjectArena_ForEach_lambda_cbeb122f(self->collection, &collect);

    hkLocalArray<hknpBodyCinfo> combinedStaticBodies(items.size);
    CombineLambda combine = { &combinedStaticBodies, self->arena };
    Item** it = items.size == 0 ? 0 : static_cast<Item**>(items.data);
    Item** end = items.size == 0 ? 0 : static_cast<Item**>(items.data) + items.size;
    Item*** cursor = &it;
    for (; *cursor != end; ++*cursor) {
        if (combine.lambda_2e21cd35_operator_call(**cursor) != 1)
            break;
    }

    if (combinedStaticBodies.m_size) {
        hkVector4f combinedBodyPos;
        hknpCompressedMeshShape* colA = bhkUtilFunctions_GenerateCombinedShape_hkLocalArray_hknpBodyCinfo_hkVector4f(&combinedStaticBodies, combinedBodyPos);
        if (colA) {
            NiNode* nodeMemory = static_cast<NiNode*>(AllocateFromManager(0x140, 16, true));
            NiPointer<NiNode> node(new (nodeMemory) NiNode(0));

            void* dataMemory = hkMemoryRouter::getInstance().m_heap->blockAlloc(0x78);
            hknpPhysicsSystemData* data = dataMemory ? hknpPhysicsSystemData_ctor_void(dataMemory) : 0;

            hknpBodyCinfo& cinfo = data->m_bodyCinfos.expandOne();
            cinfo.m_shape = colA;
            cinfo.m_collisionFilterInfo = aLayer;
            colA->addReference();
            data->m_referencedObjects.pushBack(colA);
            colA->removeReference();
            colA->removeReference();

            data->m_materials.expandOne() = *self->material;

            void* systemMemory = AllocateFromManager(0x28, 0, false);
            bhkPhysicsSystem* system = systemMemory ? bhkPhysicsSystem_ctor_hknpPhysicsSystemData(systemMemory, data) : 0;
            data->removeReference();

            void* collisionMemory = AllocateFromManager(0x30, 0, false);
            NiPointer<NiCollisionObject> collision(collisionMemory ? bhkNPCollisionObject_ctor(collisionMemory, 0, system) : 0);
            NiAVObject_SetCollisionObject(node.m_pObject, collision.m_pObject);

            void* extraMemory = AllocateFromManager(0x20, 0, false);
            NiObjectNET_AddExtraData_NiExtraData(node.m_pObject, extraMemory ? BSXFlags_ctor_int(extraMemory, 2) : 0);

            NodeArena* arena = self->arena;
            NiPoint3 translate;
            translate.x = combinedBodyPos.getComponent(hkVector4fComparison_maskToComparison_4_BGSStaticCollection) * fHk2BSScaleSC_BGSStaticCollection;
            translate.y = combinedBodyPos.getComponent(hkVector4fComparison_maskToComparison_8_BGSStaticCollection) * fHk2BSScaleSC_BGSStaticCollection;
            translate.z = combinedBodyPos.getComponent(hkVector4fComparison_maskToComparison_16_BGSStaticCollection) * fHk2BSScaleSC_BGSStaticCollection;
            node.m_pObject->m_translate = translate;

            NiPointer<NiNode>* slot = arena->BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Reserve();
            if (slot) {
                new (slot) NiPointer<NiNode>(node);
                slot->m_pObject = node.m_pObject;
            }
        }
    }
    return 1;
}
}   // namespace ns_lambda_e6d70c67_operator_call

// @f4 0x1403009e0
namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_DemandUserCreate_lambda_fc72efbd {

class NiNode : public NiRefObject {
};

class BSFadeNode : public NiNode {
};

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}

    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPtr) {
        return operator=(arPtr.m_pObject);
    }
};

namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase {
        uint8_t pad00[0x20];
    };

    struct EntryDBBaseUtil {
        enum RequestAction {
            kAction_None = 0,
            kAction_Create = 1
        };

        static RequestAction DemandUserCreateAction(EntryBase* apEntry);
        static void PostDemandEntryAction(EntryBase* apEntry);
    };

    template <class TTraits>
    class EntryDB {};

    template <class TTraits, class TDB>
    struct EntryDBTraits {
        struct CArgs {};
    };

    template <class TData, class TArgs>
    class Entry : public EntryBase {
    public:
        TData data;
    };

    template <class TEntry, class TDB>
    class RHandleType {
    public:
        TEntry* pEntry;
    };
}

struct BGSStaticCollectionCreateModel;

class BGSStaticCollection {
protected:
    BSFadeNode* Build3D(bool abArg1, bool abArg2) const;

    friend struct BGSStaticCollectionCreateModel;
};

struct BGSStaticCollectionCreateModel {
    const BGSStaticCollection* pThis;
    bool bArg2;
    bool bArg1;

    void operator()(NiPointer<NiNode>& arObject) const {
        arObject = pThis->Build3D(bArg1, bArg2);
    }
};

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelEntryDB;
typedef BSResource::Entry<
    NiPointer<NiNode>,
    BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelEntryDB>::CArgs
> ModelEntry;
typedef BSResource::RHandleType<ModelEntry, ModelEntryDB> ModelHandle;

// src: PC_PDB_2019 0x1403009e0
bool BSResource_EntryDB_BSModelDB_DBTraits_DemandUserCreate_lambda_fc72efbd(
    ModelEntryDB*,
    const ModelHandle& arHandle,
    const BGSStaticCollectionCreateModel& arCreate) {
    bool bResult = false;
    if (arHandle.pEntry) {
        if (BSResource::EntryDBBaseUtil::DemandUserCreateAction(arHandle.pEntry) ==
            BSResource::EntryDBBaseUtil::kAction_Create) {
            NiPointer<NiNode> spObject;
            arCreate(spObject);
            arHandle.pEntry->data = spObject;
            BSResource::EntryDBBaseUtil::PostDemandEntryAction(arHandle.pEntry);
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_DemandUserCreate_lambda_fc72efbd

// @f4 0x140301c60
namespace ns_ConcreteObjectFormFactory_BGSStaticCollection_37_69_9_ctor {
// The constructor of ConcreteObjectFormFactory<BGSStaticCollection, 37, 69, 9>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 37 (0x25); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSStaticCollection;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_140301c60 {
public:
    IFormFactory_140301c60(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_140301c60();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_140301c60* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_140301c60 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_140301c60(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<BGSStaticCollection, 37, 69, 9>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSStaticCollection_37_69_9_ctor

// @f4 0x142b63700
namespace ns_atexit_sStaticCollFactory {
// Destroys the global ConcreteFormFactory<BGSStaticCollection, 37>: clears the factory slot of form type 37 (0x25), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSStaticCollection;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSStaticCollection (form type 37).
extern ConcreteFormFactory<BGSStaticCollection, 37> sStaticCollFactory;

// Destroys the global factory at shutdown.
void atexit_sStaticCollFactory()
{
    sStaticCollFactory.ConcreteFormFactory<BGSStaticCollection, 37>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sStaticCollFactory
