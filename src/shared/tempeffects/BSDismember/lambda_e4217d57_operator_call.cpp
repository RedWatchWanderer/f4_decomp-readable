#define BSTARRAY_SPECIAL_MEMBERS
#define BSTALIGNEDHEAPARRAYALLOCATOR_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define NDEBUG
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include "MemoryManager.h"
#include <new>
#include <emmintrin.h>
#include <intrin.h>
#include <DirectXMath.h>

// The game's global allocation functions use the memory manager.
inline void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
inline void operator delete(void *memory) { MemoryManager::Instance().Deallocate(memory, false); }

inline BSFixedString::operator const char *() const { return QString(); }
inline const __m128 &Row(const NiPoint4 &row) { return reinterpret_cast<const __m128 &>(row); }
inline __m128 &Row(NiPoint4 &row) { return reinterpret_cast<__m128 &>(row); }

// A point that fills one SIMD register.
__declspec(align(16)) class AlignedPoint3 : public NiPoint3 {
public:
    AlignedPoint3() {}
    AlignedPoint3(const __m128 &v) { _mm_store_ps(&x, v); }
    const AlignedPoint3 &operator=(const AlignedPoint3 &pt) { _mm_store_ps(&x, _mm_load_ps(&pt.x)); return *this; }
    operator __m128() const { return _mm_load_ps(&x); }
    AlignedPoint3 operator-() const { return AlignedPoint3(_mm_sub_ps(_mm_setzero_ps(), *this)); }
    // Kept copies the game calls for the last piece: the SIMD assignment and the negation.
    const AlignedPoint3 &NiPoint3A_operator_assign(const AlignedPoint3 &pt) { _mm_store_ps(&x, _mm_load_ps(&pt.x)); return *this; }
    AlignedPoint3 NiPoint3A_operator_sub() const { return AlignedPoint3(_mm_sub_ps(_mm_setzero_ps(), *this)); }
    float pad;
};

// The engine's scaled rigid transform: rows, translation, scale.
class NiTransform {
public:
    NiTransform() : m_fScale(1.0f) {}
    NiTransform(const NiTransform &other) {
        _mm_store_ps(m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(other.m_Rotate.m_pEntry[0].m_pt));
        _mm_store_ps(m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(other.m_Rotate.m_pEntry[1].m_pt));
        _mm_store_ps(m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(other.m_Rotate.m_pEntry[2].m_pt));
        m_fScale = 1.0f;
        _mm_store_ps(&m_Translate.x, _mm_load_ps(&other.m_Translate.x));
    }
    NiTransform &operator=(const NiTransform &other) {
        m_Rotate = other.m_Rotate;
        m_Translate.x = other.m_Translate.x;
        m_Translate.y = other.m_Translate.y;
        m_Translate.z = other.m_Translate.z;
        m_fScale = other.m_fScale;
        return *this;
    }
    const __m128 &TranslationAndScale() const { return reinterpret_cast<const __m128 &>(m_Translate); }

    NiMatrix3 m_Rotate;     // 0x00
    NiPoint3 m_Translate;   // 0x30
    float m_fScale;         // 0x3C
};
class BSSubIndexTriShape;
struct DismemberCSData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    __m128 boundMin;   // 0x60
    __m128 boundMax;   // 0x70
    uint32_t unk80;
    unsigned limbIndexCount;   // 0x84
    unsigned stumpIndexCount;   // 0x88
    unsigned limbCapIndexCount;   // 0x8C
    unsigned stumpCapIndexCount;   // 0x90
    unsigned limbCuffIndexCount;   // 0x94
    uint32_t unk98;
    unsigned hitBone;   // 0x9C
    unsigned DismembermentComputeOutput_BoneUsage[8];   // 0xA0
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t OriginalVertexDesc;
    void * NewVertexDesc;   // 0xE0
    uint64_t unkE8;
    void * pNewVertexBuffer;   // 0xF0
    unsigned NewVertexBufferSize;   // 0xF8
    uint32_t unkFC;
    uint64_t pOutputStructuredBuffer;
    void * pNewBodyIndexBuffer;   // 0x108
    unsigned NewBodyIndexBufferSize;   // 0x110
    uint32_t unk114;
    void * pNewLimbIndexBuffer;   // 0x118
    uint64_t unk120;
    void * pNewStumpIndexBuffer;   // 0x128
    void * pNewLimbStumpIndexBuffer;   // 0x130
    void * pNewBodyMeatCuffIndexBuffer;   // 0x138
    void * pNewLimbMeatCuffIndexBuffer;   // 0x140
    uint64_t unk148;
    NiTransform SharedXForm;   // 0x150
    NiTransform OriginOffset;   // 0x190
    __m128 CutPos;   // 0x1D0
    __m128 CutNormal;   // 0x1E0
    NiPointer<BSSubIndexTriShape> pOriginalTri;   // 0x1F0
};
class BSGeometrySegmentData : public NiRefObject {
public:
    uint32_t unk10;
    uint32_t unk14;
    uint64_t pSegments;
    uint64_t pSegmentDrawData;
    uint64_t unk28;
    uint32_t uiTotalNumSegments;
    unsigned segmentCount;   // 0x34
};
class BSShaderProperty : public NiRefObject {
public:
    virtual void GetRTTI();
    virtual void Vfunc18();
    virtual void Vfunc20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Type();
    virtual void Update();
    virtual void SetupGeometry(BSSubIndexTriShape *geometry);
};
struct BoneNode : NiRefObject {
    BSFixedString name;   // 0x10
    uint64_t unk18[11];
    NiTransform world;   // 0x70
};
struct Instance {
    uint64_t unk00;
    uint64_t unk08;
    BoneNode **BoneA_pBuffer;   // 0x10
    uint64_t unk18;
    unsigned BoneA_iSize;   // 0x20
    int32_t unk24;
    NiTransform **BoneTransA_pBuffer;   // 0x28
};
class NiObjectNET : public NiRefObject {
protected:
    NiObjectNET();
public:
    const BSFixedString &GetName() const { return name; }

    BSFixedString name;   // 0x10
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
};
class BSGeometry : public NiObjectNET {
public:
    virtual void GetRTTI();
    virtual void Vfunc18();
    virtual void Vfunc20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty(void *property);
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild(BSSubIndexTriShape *child, bool firstAvailable);
    virtual BSGeometrySegmentData *GetSegmentData();
    virtual void SetSegmentData(BSGeometrySegmentData *data);
    BSShaderProperty *QShaderProperty() const { return property; }
    BSSubIndexTriShape *parent;   // 0x28
    NiTransform m_kLocal;   // 0x30
    uint64_t unk70[22];
    NiPoint3 boundCenter;   // 0x120
    uint32_t kModelBound_m_iRadiusAsInt;
    uint64_t unk130;
    NiPointer<BSShaderProperty> property;   // 0x138
    Instance *spSkinInstance;   // 0x140
};
class BSSubIndexTriShape : public BSGeometry {};
struct BoneReference {
    BoneReference() : iBone(-1) {}
    NiPointer<BoneNode> spBaseObj;   // 0x00
    int iBone;   // 0x08
};

// The bone name map: a B-tree whose nodes come from the scrap heap.
struct BoneMapEntry {
    BSFixedString kName;   // 0x00
    uint64_t unk08[5];
};
class ScrapHeap;
class BSTObjectArenaScrapAlloc {
public:
    void *Allocate(unsigned size) const;
private:
    ScrapHeap* scrapHeap;   // 0x00
};
template <class Key, class Value, class MemoryPolicy> struct BSTHashMapTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef MemoryPolicy MPol;
};
template <class Traits> class BSTHashMapBase : public Traits::MPol {
public:
    BSTHashMapBase() {}
    bool SetAtIfNotPresent(const typename Traits::KeyType &key, const typename Traits::ValueType &value) { return SetAtIfNotPresentImpl(key, value); }
};
template <class Key, class Value, class EntryType, class Alloc, unsigned PageSize, unsigned Flags> class BSTBTreePolicy {
public:
    struct Node {
        EntryType Entries;   // 0x00
        Node *children[2];   // 0x30
        uint64_t unk40[5];
        unsigned uiUsedEntries;   // 0x68
    };
    enum InsertMode { REPLACE_PRESENT, KEEP_PRESENT };
    struct NoOpFunctor {};
    template <class Functor> struct PreviousValueInvokedDetect {
        PreviousValueInvokedDetect(Functor &functor) : rHandler(functor), uiUniqueKey(1) {}
        Functor &rHandler;
        unsigned uiUniqueKey;
    };
    struct EntryAccum {
        EntryAccum() : Entry(static_cast<const char *>(0)), pNode(0) {}
        void MoveToNode(Node *node) {
            new (&node->Entries.kName) Key(Entry);
            node->children[1] = pNode;
        }
        Key Entry;
        Node *pNode;
    };
    bool SetAtIfNotPresentImpl(const Key &key, const Value &value) {
        NoOpFunctor functor;
        return InsertEntryAtRoot(key, value, functor, KEEP_PRESENT);
    }
private:
    template <class Functor> bool InsertEntryAtRoot(const Key &key, const Value &value, Functor &functor, InsertMode mode) {
        if (!pRoot) {
            pRoot = NewNode();
            pRoot->children[0] = 0;
        }
        return InsertEntry(pRoot, key, value, functor, mode);
    }
public:
    template <class Functor> bool InsertEntry(Node *&top, const Key &key, const Value &value, Functor &functor, InsertMode mode) {
        EntryAccum accum;
        Node *node = top;
        unsigned splits = 0;
        PreviousValueInvokedDetect<Functor> detect(functor);
        bool inserted = BSTBTreePolicy_InsertEntry_BSFixedString_BSDismember_BoneMapEntry_PreviousValueInvokedDetect(this, node, splits, accum, key, value, detect, mode == KEEP_PRESENT);
        if (splits) {
            Node *parent = NewNode();
            parent->uiUsedEntries = 1;
            parent->children[0] = node;
            accum.MoveToNode(parent);
            top = parent;
        }
        uiActiveEntry += detect.uiUniqueKey;
        return inserted;
    }
    Node *NewNode() {
        Node *node = pAvailNodes;
        if (node)
            pAvailNodes = node->children[0];
        else {
            node = static_cast<Node *>(arena.Allocate(PageSize));
            uiAllocatedSize += 6;
        }
        node->children[0] = 0;
        node->uiUsedEntries = 0;
        return node;
    }
    Alloc arena;   // 0x00
    unsigned uiActiveEntry;   // 0x08
    unsigned uiAllocatedSize;   // 0x0C
    Node *pRoot;   // 0x10
    Node *pAvailNodes;   // 0x18
};
template <class Key, class Value, class EntryType, class Alloc, unsigned PageSize, unsigned Flags> class BSTBTree
    : public BSTHashMapBase<BSTHashMapTraits<Key, Value, BSTBTreePolicy<Key, Value, EntryType, Alloc, PageSize, Flags> > > {
};
typedef BSTBTree<BSFixedString, unsigned, BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0> BoneNameMap;
typedef BSTBTreePolicy<BSFixedString, unsigned, BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0> BoneNamePolicy;
extern bool BSTBTreePolicy_InsertEntry_BSFixedString_BSDismember_BoneMapEntry_PreviousValueInvokedDetect(BoneNamePolicy *, BoneNamePolicy::Node *, unsigned &, BoneNamePolicy::EntryAccum &, const BSFixedString &, const unsigned &,
    BoneNamePolicy::PreviousValueInvokedDetect<BoneNamePolicy::NoOpFunctor> &, bool);

// The clone maps of a cloning process.
class NiObject;
inline unsigned NextPowerOfTwo(unsigned value) {
    unsigned result = 1;
    unsigned bits = 31;
    while (result < value && bits-- != 0)
        result <<= 1;
    return result;
}
template <class Key, class Value> struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Key, class Value, template <class, class> class Storage> struct BSTScatterTableEntry : public Storage<Key, Value> {
    BSTScatterTableEntry *next;
};
template <class EntryType> struct BSTScatterTableHeapAllocator {
    BSTScatterTableHeapAllocator() {}
    void Free(EntryType *table) const { MemoryManager::Instance().Deallocate(table, false); }
    EntryType *Allocate(unsigned count) const;
};
template <class Key, class Value, template <class, class> class Storage, class Hash, class Alloc, unsigned MinSize> struct BSTScatterTableTraits {
    typedef Alloc AllocatorType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryT;
};
template <class Traits> class BSTScatterTableKernel {
protected:
    typedef typename Traits::EntryT EntryT;
    BSTScatterTableKernel() : capacity(0), freeCount(0), lastFree(0), terminator(QTerminatorAddr()) {}
    static EntryT *QTerminatorAddr();
    unsigned unk00;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    EntryT *terminator;
};
template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
protected:
    BSTScatterTableBase(unsigned size) : entries(0) {
        if (size) {
            this->capacity = NextPowerOfTwo(size);
            this->freeCount = this->capacity;
            this->lastFree = this->capacity;
            entries = allocator.Allocate(this->capacity);
            for (unsigned i = 0; i < this->capacity; ++i)
                entries[i].next = 0;
        }
    }
    ~BSTScatterTableBase() {
        if (entries) {
            typename Traits::EntryT *entry = entries;
            for (unsigned i = this->capacity; i != 0; ++entry) {
                --i;
                if (entry->next)
                    entry->next = 0;
            }
            allocator.Free(entries);
            entries = 0;
        }
        this->capacity = 0;
        this->freeCount = 0;
        this->lastFree = 0;
    }
private:
    typename Traits::AllocatorType allocator;
    typename Traits::EntryT *entries;
};
template <class Key, class Value, template <class, class> class Storage, template <class> class Hash, template <class> class Alloc, unsigned MinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Storage, Hash<Key>, Alloc<BSTScatterTableEntry<Key, Value, Storage> >, MinSize> > {
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Storage, Hash<Key>, Alloc<BSTScatterTableEntry<Key, Value, Storage> >, MinSize> > Base;
protected:
    BSTScatterTable(unsigned size) : Base(size) {}
};
template <class Key, class Value, template <class, class> class Table> class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > > {
public:
    BSTHashMap() {}
};
// The clone maps start with 256 entries.
template <class Key, class Value> struct NiTCloneTable
    : public BSTScatterTable<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 256> {
    NiTCloneTable(unsigned size = 0) : BSTScatterTable<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 256>(size) {}
};
typedef BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage> >, 256> CloneMapTraits;
typedef BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage> >, 256> ProcessMapTraits;
template <class Value> class NiTCloneMap : public BSTHashMap<NiObject *, Value, NiTCloneTable> {
public:
    NiTCloneMap() {}
};
extern const unsigned BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256, BSTScatterTableKernel_deadbeef_NiObject_bool_256;
template <> inline CloneMapTraits::EntryT *BSTScatterTableKernel<CloneMapTraits>::QTerminatorAddr() {
    return const_cast<EntryT *>(reinterpret_cast<const EntryT *>(&BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256));
}
template <> inline ProcessMapTraits::EntryT *BSTScatterTableKernel<ProcessMapTraits>::QTerminatorAddr() {
    return const_cast<EntryT *>(reinterpret_cast<const EntryT *>(&BSTScatterTableKernel_deadbeef_NiObject_bool_256));
}
extern uint8_t NiObjectNET_ms_cAppendCharacter;
extern const NiPoint3 NiPoint3_UNIT_ALL;
enum CopyType { COPY_NONE, COPY_EXACT, COPY_UNIQUE };
extern CopyType NiObjectNET_ms_eCopyType;
class NiCloningProcess {
public:
    // Q14: the scale is copied field by field so all five constructor copies stay inside the inline budget.
    NiCloningProcess() : m_eCopyType(NiObjectNET_ms_eCopyType), m_cAppendChar(NiObjectNET_ms_cAppendCharacter) { Scale.x = NiPoint3_UNIT_ALL.x; Scale.y = NiPoint3_UNIT_ALL.y; Scale.z = NiPoint3_UNIT_ALL.z; }
    static CopyType GetDefaultCopyType() { return NiObjectNET_ms_eCopyType; }
    static unsigned char GetDefaultAppendCharacter() { return NiObjectNET_ms_cAppendCharacter; }
    static const NiPoint3 &GetDefaultScale() { return NiPoint3_UNIT_ALL; }
    void SetScale(float size) { Scale.x = Scale.y = Scale.z = size; }

    uint64_t unk00;
    NiTCloneMap<NiObject *> cloneMap;   // 0x08
    uint64_t unk30;
    NiTCloneMap<bool> processMap;   // 0x38
    CopyType m_eCopyType;   // 0x60
    unsigned char m_cAppendChar;   // 0x64
    NiPoint3 Scale;   // 0x68
};
class BSCloningProcess : public NiCloningProcess {
public:
    BSCloningProcess(float size) {
        SetScale(size);
    }
};

// A string with 4096 characters of its own storage.
class FixedLengthMemoryManagementPol {};
template <class Char, unsigned Size, class Policy> class BSStringT {
public:
    int SPrintF(const Char *format, ...);
    operator const Char *() const { return text ? text : ""; }
protected:
    Char local[Size];
    Char *text;
    unsigned short length, capacity;
};
typedef BSStringT<char, 4096, FixedLengthMemoryManagementPol> NameBufferBase;
class NameBuffer : public NameBufferBase {
public:
    NameBuffer() { text = 0; length = 0; capacity = 0; }
    ~NameBuffer() { if (text) text = 0; }
};
// The same buffer where the game calls its constructor (0x14029f670) and destructor (0x14029ff50) out of line.
class BSStaticStringT_4096_ctor : public NameBufferBase {
public:
    BSStaticStringT_4096_ctor();
    void BSStaticStringT_4096_dtor();
};

class NiExtraData : public NiRefObject {
public:
    NiExtraData();
    BSFixedString name;   // 0x10
};
extern void NiExtraData_SetName(NiExtraData *, const BSFixedString *);
extern BSFixedString BSDismembermentLimbExtraData_sTag, BSDismembermentExtraData_sTag, FixedStrings_strStumpGeomName;
class BSDismembermentLimbExtraData : public NiExtraData {
public:
    enum GEOMETRY_TYPE { STUMP, LIMB, LIMB_CAP, STUMP_CAP, MEAT_CUFF };
    BSDismembermentLimbExtraData(int limbIndex, GEOMETRY_TYPE geometry) : iValue(limbIndex), eGeometryType(geometry) {
        NiExtraData_SetName(this, &BSDismembermentLimbExtraData_sTag);
    }
    static const BSFixedString &Tag() { return BSDismembermentLimbExtraData_sTag; }
    virtual ~BSDismembermentLimbExtraData();
    int iValue;   // 0x18
    GEOMETRY_TYPE eGeometryType;   // 0x1C
};
class NiProperty;
// The flags word of a scene object; each class packs its own fields into it.
template <class T, class Owner> class NiTFlags {
public:
    NiTFlags() : bits(0) {}
    void SetBit(bool set, T mask) {
        if (set)
            bits |= mask;
        else
            bits &= ~mask;
    }
    void SetField(T value, T mask, T position) { bits = (bits & ~mask) | (value << position); }
private:
    T bits;
};
class NiAlphaProperty : public NiObjectNET {
public:
    enum AlphaFunction { ALPHA_ONE, ALPHA_ZERO, ALPHA_SRCCOLOR, ALPHA_INVSRCCOLOR, ALPHA_DESTCOLOR, ALPHA_INVDESTCOLOR, ALPHA_SRCALPHA, ALPHA_INVSRCALPHA };
    enum TestFunction { TEST_ALWAYS, TEST_LESS, TEST_EQUAL, TEST_LESSEQUAL, TEST_GREATER, TEST_NOTEQUAL, TEST_GREATEREQUAL, TEST_NEVER };
    NiAlphaProperty() {
        SetAlphaBlending(false);
        SetSrcBlendMode(ALPHA_SRCALPHA);
        SetDestBlendMode(ALPHA_INVSRCALPHA);
        m_uFlags.SetBit(false, 0x200);
        m_uFlags.SetField(TEST_ALWAYS, 0x1c00, 10);
        m_ucAlphaTestRef = 0;
    }
    virtual ~NiAlphaProperty();
    void SetAlphaBlending(bool enable) { m_uFlags.SetBit(enable, 0x1); }
    void SetSrcBlendMode(AlphaFunction mode) { m_uFlags.SetField(mode, 0x1e, 1); }
    void SetDestBlendMode(AlphaFunction mode) { m_uFlags.SetField(mode, 0x1e0, 5); }
    void SetAlphaTesting(bool enable) { m_uFlags.SetBit(enable, 0x200); }
    void SetTestMode(TestFunction mode) { m_uFlags.SetField(mode, 0x1c00, 10); }
private:
    NiTFlags<unsigned short, NiProperty> m_uFlags;   // 0x28
    unsigned char m_ucAlphaTestRef;   // 0x2A
};

// One severed piece queued for the game thread.
namespace BSDismember {
struct SeveredLimbData {
    SeveredLimbData() {}
    SeveredLimbData(const SeveredLimbData &other) : spLimb(other.spLimb), kSharedBoneXForm(other.kSharedBoneXForm),
        kOriginOffset(other.kOriginOffset) {
        _mm_store_ps(&f3CutPos.x, _mm_load_ps(&other.f3CutPos.x));
        _mm_store_ps(&f3CutDir.x, _mm_load_ps(&other.f3CutDir.x));
        bMeatCollar = other.bMeatCollar;
    }
    NiPointer<BSSubIndexTriShape> spLimb;   // 0x00
    NiTransform kSharedBoneXForm;   // 0x10
    NiTransform kOriginOffset;   // 0x50
    AlignedPoint3 f3CutPos;   // 0x90
    AlignedPoint3 f3CutDir;   // 0xA0
    bool bMeatCollar;   // 0xB0
};
}
using BSDismember::SeveredLimbData;
struct SeveredLimbList : BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator, BSTArrayBase {
    unsigned BSTArray_Add_BSDismember(const SeveredLimbData &item) {
        BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(this);
        unsigned index = AddUninitialized(functor, iAllocSize, sizeof(SeveredLimbData));
        if (index != ~0u)
            BSTArray_ConstructItems_SeveredLimbData(index, 1, item);
        return index;
    }
    void BSTArray_ConstructItems_SeveredLimbData(unsigned index, unsigned count, const SeveredLimbData &item) {
        SeveredLimbData *items = static_cast<SeveredLimbData *>(pBuffer) + index;
        for (unsigned i = 0; i < count; ++i, ++items)
            new (items) SeveredLimbData(item);
    }
};
// The objects attached for one body part.
struct LimbObjectList : BSTArrayHeapAllocator, BSTArrayBase {
    unsigned Add(BSSubIndexTriShape *object) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        unsigned index = AddUninitialized(functor, capacity, sizeof(NiPointer<BSSubIndexTriShape>));
        if (index != ~0u)
            new (static_cast<NiPointer<BSSubIndexTriShape> *>(data) + index) NiPointer<BSSubIndexTriShape>(object);
        return index;
    }
};
struct BSDismembermentExtraData {
    uint64_t unk00[3];
    LimbObjectList limbObjects[26];   // 0x18
};

// The cut a visitor applies to every geometry of a piece.
struct CutParameters {
    NiTransform localTransform;   // 0x00
    NiTransform worldTransform;   // 0x40
    NiPoint3 origin, center, normal, planeOrigin, planeNormal;   // 0x80
    void *material;   // 0xC0
    float radius, nearLimit, farLimit;   // 0xC8
    bool inverted;   // 0xD4
};
struct CutSettings {
    NiMatrix3 CreationData_ReferencePose_m_Rotate;   // 0x00
    uint64_t unk30[4];
    void *CreationData_spDismemberBone;   // 0x50
    uint64_t unk58[5];
    uint32_t CreationData_fCutOffset;
    float CreationData_fCutRadius;   // 0x84
    float CreationData_fTessellationFactor;   // 0x88
    int CreationData_eLimb;   // 0x8C
    uint32_t CreationData_eDismemberCause;
    unsigned CreationData_uiSeg;   // 0x94
    uint8_t unk98[3];
    bool CreationData_bExplode;   // 0x9B
    uint8_t unk9C[2];
    bool CreationData_bNoBodyStump;   // 0x9E
};
struct CutVisitor {
    CutParameters *arHitData;
    bool *abMeatCollar;
    const CutSettings *arShaderData;
};
struct CutPlane {
    uint8_t unk0000[0x8440];
    AlignedPoint3 RefPoseBinormal;   // 0x8440
    AlignedPoint3 RefPoseTangent;   // 0x8450
};
struct BuildContext {
    AlignedPoint3 *center;
    CutSettings *target;
    NiPoint3 *extent;
    BoneNameMap *boneNames;
    CutPlane *cutPlane;
    const char *namePrefix;
    SeveredLimbList *output;
    int operator()(DismemberCSData *task) const;
};

extern const __m128 xmm_3f0000003f0000003f0000003f000000;
extern char BSGraphics_gRenderer;
extern bool NiMatrix3_Inverse_Workshop(const NiMatrix3 *, NiMatrix3 *);
extern void BSSkin_Instance_GetFlattenedBoneReference(Instance *, unsigned, BoneReference *);
extern BoneNode *BSFlattenedBoneTree_GetOrCreateBoneNode_int(BoneNode *, int, bool *);
extern void BSDismember_DismemberCSData_DeleteBuffers(DismemberCSData *);
extern void BSDismember_DismemberCSData_scalar_deleting_dtor(DismemberCSData *, int);
extern void *BSGraphics_Renderer_CreateTriShape_IndexBuffer(void *, void *, void *, void *);
extern void BSGraphics_Renderer_InvalidateBuffer(void *, void *);
extern BSSubIndexTriShape *BSSubIndexTriShape_ctor_uint64(void *, void *, void *, unsigned, unsigned, unsigned);
extern void NiBound_ComputeFromData(NiPoint3 *, unsigned, const NiPoint3 *);
extern void BSSubIndexTriShape_AdjustSegmentData(BSSubIndexTriShape *, unsigned, unsigned, unsigned, bool);
extern void BSGeometrySegmentData_EnableAllSegments(BSGeometrySegmentData *);
extern void BSGeometry_SetSkinInstance(BSSubIndexTriShape *, Instance *);
extern NiRefObject *NiObject_Clone_NiCloningProcess(NiRefObject *, NiCloningProcess *);
extern void NiObjectNET_SetName_2(BSSubIndexTriShape *, BSFixedString &&);
extern void BSSubIndexTriShape_SetCustomIndexBuffer(BSSubIndexTriShape *, unsigned, void *);
extern unsigned BSGeometrySegmentData_GetSubSegmentCount(BSGeometrySegmentData *, unsigned);
extern void BSGeometrySegmentData_DisableSegment(BSGeometrySegmentData *, unsigned, int, uint8_t);
extern void *NiControllerManager_GetNiControllerManager(BSSubIndexTriShape *);
extern void NiObjectNET_RemoveExtraData(BSSubIndexTriShape *, const BSFixedString *), NiObjectNET_AddExtraData(BSSubIndexTriShape *, NiExtraData *);
extern BSDismembermentExtraData *NiObjectNET_GetOrCreateExtraData_lambda_d2df51ce(BSSubIndexTriShape *, const BSFixedString *, bool *);
extern void BSDismembermentExtraData_AddObjectForBodyPart(BSDismembermentExtraData *, int, BSSubIndexTriShape *);
inline BSDismembermentExtraData *NiObjectNET_GetOrCreateExtraDataType_BSDismembermentExtraData(BSSubIndexTriShape *geometry) {
    bool created;
    return NiObjectNET_GetOrCreateExtraData_lambda_d2df51ce(geometry, &BSDismembermentExtraData_sTag, &created);
}
extern void BSShaderProperty_SetFlag(BSShaderProperty *, unsigned, bool);
// NiPointer members the game calls out of line for the last piece: two pointer reads and the assignment.
inline BSSubIndexTriShape *NiPointer_BSSubIndexTriShape_operator_cast_BSSubIndexTriShape(const NiPointer<BSSubIndexTriShape> *pointer) { return *pointer; }
inline BSGeometrySegmentData *NiPointer_BSGeometrySegmentData_operator_cast_BSGeometrySegmentData(const NiPointer<BSGeometrySegmentData> *pointer) { return *pointer; }
inline void NiPointer_BSSubIndexTriShape_operator_assign_BSDismember(NiPointer<BSSubIndexTriShape> *pointer, const NiPointer<BSSubIndexTriShape> *other) { *pointer = *other; }
extern void BSVisit_TraverseScenegraphGeometries_lambda_d67a0c70(BSSubIndexTriShape *, CutVisitor *);
// Clips every geometry below a piece against the cut.
inline void ClipPiece(BSSubIndexTriShape *piece, CutParameters &cut, const CutSettings *settings, bool clipped) {
    CutVisitor visitor = {&cut, &clipped, settings};
    BSVisit_TraverseScenegraphGeometries_lambda_d67a0c70(piece, &visitor);
}
extern void NiPointer_BSSubIndexTriShape_operator_assign_BSDismember_2(NiPointer<BSSubIndexTriShape> *, BSSubIndexTriShape *);

inline DirectX::XMMATRIX RotationToXMMATRIX(const NiMatrix3 &m) {
    return DirectX::XMMATRIX(_mm_load_ps(m.m_pEntry[0].m_pt), _mm_load_ps(m.m_pEntry[1].m_pt), _mm_load_ps(m.m_pEntry[2].m_pt),
                             DirectX::g_XMIdentityR3);
}
inline AlignedPoint3 Apply(const NiTransform &t, const AlignedPoint3 &v) {
    __m128 scale = _mm_shuffle_ps(t.TranslationAndScale(), t.TranslationAndScale(), 0xff);
    __m128 x = DirectX::XMVectorMultiply(_mm_load_ps(t.m_Rotate.m_pEntry[0].m_pt), DirectX::XMVectorSplatX(v));
    __m128 y = DirectX::XMVectorMultiply(_mm_load_ps(t.m_Rotate.m_pEntry[1].m_pt), DirectX::XMVectorSplatY(v));
    __m128 z = DirectX::XMVectorMultiply(_mm_load_ps(t.m_Rotate.m_pEntry[2].m_pt), DirectX::XMVectorSplatZ(v));
    return AlignedPoint3(_mm_add_ps(DirectX::XMVectorMultiply(_mm_add_ps(_mm_add_ps(y, x), z), scale), t.TranslationAndScale()));
}
// src: PC_PDB_2019 0x1402b4b90
int BuildContext::operator()(DismemberCSData *task) const {
    NiPointer<BSSubIndexTriShape> &source = task->pOriginalTri;
    {
      BSSubIndexTriShape *geometry = source;
      Instance *skin = geometry->spSkinInstance;
      if (geometry->parent) {
          // Compute the cut bounds before connecting the selected skin bones.
          AlignedPoint3 cutPosition(task->CutPos);
          AlignedPoint3 cutNormal(task->CutNormal);
          if (*center == NiPoint3::ZERO) {
              NiMatrix3 inverse;
              if (!NiMatrix3_Inverse_Workshop(&target->CreationData_ReferencePose_m_Rotate, &inverse)) {
                  Row(inverse.m_pEntry[0]) = _mm_setzero_ps();
                  Row(inverse.m_pEntry[1]) = _mm_setzero_ps();
                  Row(inverse.m_pEntry[2]) = _mm_setzero_ps();
              }
              DirectX::XMMATRIX rotation = RotationToXMMATRIX(inverse);
              __m128 minimum = DirectX::XMVector3Transform(task->boundMin, rotation);
              __m128 maximum = DirectX::XMVector3Transform(task->boundMax, rotation);
              __m128 midpoint = DirectX::XMVectorAdd(minimum, DirectX::XMVectorMultiply(DirectX::XMVectorSubtract(maximum, minimum), xmm_3f0000003f0000003f0000003f000000));
              DirectX::XMStoreFloat3A(reinterpret_cast<DirectX::XMFLOAT3A *>(center), midpoint);
              DirectX::XMStoreFloat3A(reinterpret_cast<DirectX::XMFLOAT3A *>(extent), DirectX::XMVectorAbs(DirectX::XMVectorSubtract(minimum, maximum)));
              *center = Apply(geometry->m_kLocal, *center);
              *center = Apply(task->OriginOffset, *center);
          }
          for (unsigned bone = 0; bone < 256; bone++) {
              if (!(task->DismembermentComputeOutput_BoneUsage[bone >> 5] & (1u << (bone & 31))) || bone >= skin->BoneA_iSize)
                  continue;
              BoneReference reference;
              BSSkin_Instance_GetFlattenedBoneReference(skin, bone, &reference);
              BoneNode *found = reference.spBaseObj;
              if (reference.iBone >= 0 && found) {
                  bool created = false;
                  found = BSFlattenedBoneTree_GetOrCreateBoneNode_int(found, reference.iBone, &created);
              }
              NiPointer<BoneNode> node(found);
              skin->BoneA_pBuffer[bone] = node;
              skin->BoneTransA_pBuffer[bone] = node ? &node->world : 0;
              boneNames->SetAtIfNotPresent(node->name, 0);
          }
          // Build the skinned geometry used as the source for the detached pieces.
          NiPointer<BSSubIndexTriShape> mesh;
          if (task->NewVertexBufferSize > 0 && task->hitBone != 255) {
              BSCloningProcess cloning(1.0f);
              cloning.SetScale(1.0f);
              cloning.m_eCopyType = COPY_EXACT;
              void *buffers = BSGraphics_Renderer_CreateTriShape_IndexBuffer(&BSGraphics_gRenderer, task->pNewVertexBuffer, task->NewVertexDesc, task->pNewStumpIndexBuffer);
              BSGraphics_Renderer_InvalidateBuffer(&BSGraphics_gRenderer, task->pNewVertexBuffer);
              BSGraphics_Renderer_InvalidateBuffer(&BSGraphics_gRenderer, task->pNewStumpIndexBuffer);
              void *memory = MemoryManager::Instance().Allocate(0x190, 16, true);
              mesh = memory ? BSSubIndexTriShape_ctor_uint64(memory, buffers, task->NewVertexDesc, task->NewVertexBufferSize, task->limbIndexCount / 3, 1) : 0;
              AlignedPoint3 lower(task->boundMin);
              AlignedPoint3 upper(task->boundMax);
              NiPoint3 bounds[2];
              bounds[0] = lower;
              bounds[1] = upper;
              NiBound_ComputeFromData(&mesh->boundCenter, 2, bounds);
              BSSubIndexTriShape_AdjustSegmentData(mesh, 0, 255, mesh->GetSegmentData()->segmentCount, false);
              BSGeometrySegmentData_EnableAllSegments(mesh->GetSegmentData());
              BSGeometry_SetSkinInstance(mesh, skin);
              BSShaderProperty *property = static_cast<BSShaderProperty *>(NiObject_Clone_NiCloningProcess(geometry->property, &cloning));
              if (property)
                  property->SetupGeometry(mesh);
              mesh->property = property;
              NameBuffer buffer;
              buffer.SPrintF("%s_%s", FixedStrings_strStumpGeomName.QString(), static_cast<const char *>(geometry->GetName()));
              NiObjectNET_SetName_2(mesh, BSFixedString(buffer));
          }
          NiPointer<BSGeometrySegmentData> originalData(geometry->GetSegmentData());
          NiPointer<BSGeometrySegmentData> meshData(mesh ? mesh->GetSegmentData() : 0);
          if (task->NewBodyIndexBufferSize && !target->CreationData_bNoBodyStump) {
              BSSubIndexTriShape_SetCustomIndexBuffer(source, task->NewBodyIndexBufferSize, task->pNewBodyIndexBuffer);
              BSGraphics_Renderer_InvalidateBuffer(&BSGraphics_gRenderer, task->pNewBodyIndexBuffer);
          } else {
              for (unsigned i = 0; i < BSGeometrySegmentData_GetSubSegmentCount(originalData, target->CreationData_uiSeg); ++i)
                  BSGeometrySegmentData_DisableSegment(originalData, target->CreationData_uiSeg, i, false);
          }
          // Existing geometry can already carry a dismemberment attachment.
          void *existing = NiControllerManager_GetNiControllerManager(geometry);
          if (!target->CreationData_bNoBodyStump && task->limbIndexCount > 0 && mesh && !existing) {
              BSCloningProcess cloning(1.0f);
              cloning.SetScale(1.0f);
              cloning.m_eCopyType = COPY_EXACT;
              NiPointer<BSSubIndexTriShape> piece(static_cast<BSSubIndexTriShape *>(NiObject_Clone_NiCloningProcess(mesh, &cloning)));
              BSDismembermentLimbExtraData *extra = new BSDismembermentLimbExtraData(target->CreationData_eLimb, BSDismembermentLimbExtraData::LIMB);
              NiObjectNET_RemoveExtraData(piece, &BSDismembermentLimbExtraData::Tag());
              NiObjectNET_AddExtraData(piece, extra);
              BSDismembermentExtraData *attached = NiObjectNET_GetOrCreateExtraDataType_BSDismembermentExtraData(geometry);
              BSDismembermentExtraData_AddObjectForBodyPart(attached, target->CreationData_eLimb, piece);
              BSShaderProperty *shader = piece->QShaderProperty();
              BSShaderProperty_SetFlag(shader, 25, true);
              BSShaderProperty_SetFlag(shader, 47, true);
              piece->SetSegmentData(meshData);
              BSSubIndexTriShape_SetCustomIndexBuffer(piece, task->limbIndexCount, task->pNewStumpIndexBuffer);
              BSGraphics_Renderer_InvalidateBuffer(&BSGraphics_gRenderer, task->pNewStumpIndexBuffer);
              BSSubIndexTriShape_AdjustSegmentData(piece, 0, 255, task->limbIndexCount / 3, true);
              CutParameters cut;
              cut.origin = cutPosition;
              cut.center = NiPoint3(*center);
              cut.normal = cutNormal;
              cut.planeOrigin = NiPoint3(cutPlane->RefPoseBinormal);
              cut.planeNormal = NiPoint3(cutPlane->RefPoseTangent);
              cut.radius = (extent->z + extent->y) * 0.5f;
              cut.nearLimit = target->CreationData_fCutRadius;
              cut.material = target->CreationData_spDismemberBone;
              cut.farLimit = target->CreationData_fTessellationFactor;
              cut.localTransform = task->SharedXForm;
              cut.worldTransform = task->OriginOffset;
              cut.inverted = false;
              ClipPiece(piece, cut, target, false);
              geometry->parent->AttachChild(piece, true);
          }
          if (!target->CreationData_bExplode && task->stumpIndexCount > 0 && !existing) {
              BSCloningProcess cloning(1.0f);
              cloning.SetScale(1.0f);
              cloning.m_eCopyType = COPY_EXACT;
              NiPointer<BSSubIndexTriShape> remaining(static_cast<BSSubIndexTriShape *>(NiObject_Clone_NiCloningProcess(geometry, &cloning)));
              NiObjectNET_RemoveExtraData(remaining, &BSDismembermentExtraData_sTag);
              BSDismembermentExtraData *attached = NiObjectNET_GetOrCreateExtraDataType_BSDismembermentExtraData(geometry);
              attached->limbObjects[target->CreationData_eLimb].Add(remaining);
              remaining->SetSegmentData(originalData);
              BSSubIndexTriShape_SetCustomIndexBuffer(remaining, task->stumpIndexCount, task->pNewLimbIndexBuffer);
              BSGraphics_Renderer_InvalidateBuffer(&BSGraphics_gRenderer, task->pNewLimbIndexBuffer);
              BSSubIndexTriShape_AdjustSegmentData(remaining, target->CreationData_uiSeg, 255, task->stumpIndexCount / 3, true);
              NameBuffer buffer;
              buffer.SPrintF("%s_%s", namePrefix, static_cast<const char *>(geometry->GetName()));
              NiObjectNET_SetName_2(remaining, BSFixedString(buffer));
              BSDismembermentLimbExtraData *extra = new BSDismembermentLimbExtraData(target->CreationData_eLimb, BSDismembermentLimbExtraData::STUMP);
              NiObjectNET_RemoveExtraData(remaining, &BSDismembermentLimbExtraData::Tag());
              NiObjectNET_AddExtraData(remaining, extra);
              SeveredLimbData record;
              record.spLimb = remaining;
              record.f3CutPos = cutPosition;
              record.f3CutDir = -cutNormal;
              record.kSharedBoneXForm = task->SharedXForm;
              record.kOriginOffset = task->OriginOffset;
              record.bMeatCollar = false;
              output->BSTArray_Add_BSDismember(record);
          }
          if (!target->CreationData_bExplode && task->limbCapIndexCount > 0 && mesh && !existing) {
              BSCloningProcess cloning(1.0f);
              cloning.SetScale(1.0f);
              cloning.m_eCopyType = COPY_EXACT;
              NiPointer<BSSubIndexTriShape> piece(static_cast<BSSubIndexTriShape *>(NiObject_Clone_NiCloningProcess(mesh, &cloning)));
              BSShaderProperty *shader = piece->QShaderProperty();
              BSShaderProperty_SetFlag(shader, 25, true);
              BSShaderProperty_SetFlag(shader, 47, true);
              BSDismembermentLimbExtraData *extra = new BSDismembermentLimbExtraData(target->CreationData_eLimb, BSDismembermentLimbExtraData::LIMB_CAP);
              NiObjectNET_RemoveExtraData(piece, &BSDismembermentLimbExtraData::Tag());
              NiObjectNET_AddExtraData(piece, extra);
              BSDismembermentExtraData *attached = NiObjectNET_GetOrCreateExtraDataType_BSDismembermentExtraData(geometry);
              BSDismembermentExtraData_AddObjectForBodyPart(attached, target->CreationData_eLimb, piece);
              piece->SetSegmentData(meshData);
              BSSubIndexTriShape_SetCustomIndexBuffer(piece, task->limbCapIndexCount, task->pNewLimbStumpIndexBuffer);
              BSGraphics_Renderer_InvalidateBuffer(&BSGraphics_gRenderer, task->pNewLimbStumpIndexBuffer);
              BSSubIndexTriShape_AdjustSegmentData(piece, 0, 255, task->limbCapIndexCount / 3, true);
              SeveredLimbData record;
              record.spLimb = piece;
              record.f3CutPos = cutPosition;
              record.f3CutDir = -cutNormal;
              record.kSharedBoneXForm = task->SharedXForm;
              record.kOriginOffset = task->OriginOffset;
              record.bMeatCollar = false;
              output->BSTArray_Add_BSDismember(record);
          }
          if (!target->CreationData_bNoBodyStump && task->stumpCapIndexCount > 0 && mesh && !existing) {
              BSCloningProcess cloning(1.0f);
              cloning.SetScale(1.0f);
              cloning.m_eCopyType = COPY_EXACT;
              NiPointer<BSSubIndexTriShape> piece(static_cast<BSSubIndexTriShape *>(NiObject_Clone_NiCloningProcess(mesh, &cloning)));
              BSDismembermentExtraData *attached = NiObjectNET_GetOrCreateExtraDataType_BSDismembermentExtraData(geometry);
              BSDismembermentExtraData_AddObjectForBodyPart(attached, target->CreationData_eLimb, piece);
              piece->SetSegmentData(meshData);
              BSSubIndexTriShape_SetCustomIndexBuffer(piece, task->stumpCapIndexCount, task->pNewBodyMeatCuffIndexBuffer);
              BSGraphics_Renderer_InvalidateBuffer(&BSGraphics_gRenderer, task->pNewBodyMeatCuffIndexBuffer);
              BSSubIndexTriShape_AdjustSegmentData(piece, 0, 255, task->stumpCapIndexCount / 3, true);
              BSShaderProperty *shader = piece->QShaderProperty();
              BSShaderProperty_SetFlag(shader, 27, true);
              BSShaderProperty_SetFlag(shader, 40, true);
              NiAlphaProperty *alpha = new NiAlphaProperty;
              alpha->SetAlphaBlending(true);
              alpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
              alpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
              piece->AttachProperty(alpha);
              CutParameters cut;
              cut.origin = cutPosition;
              cut.center = NiPoint3(*center);
              cut.normal = cutNormal;
              cut.planeOrigin = NiPoint3(cutPlane->RefPoseBinormal);
              cut.planeNormal = NiPoint3(cutPlane->RefPoseTangent);
              cut.radius = (extent->z + extent->y) * 0.5f;
              cut.nearLimit = target->CreationData_fCutRadius;
              cut.material = target->CreationData_spDismemberBone;
              cut.localTransform = task->SharedXForm;
              cut.worldTransform = task->OriginOffset;
              cut.inverted = false;
              ClipPiece(piece, cut, target, true);
              NameBuffer buffer;
              buffer.SPrintF("MeatCuff_%s", static_cast<const char *>(geometry->GetName()));
              NiObjectNET_SetName_2(piece, BSFixedString(buffer));
              BSDismembermentLimbExtraData *extra = new BSDismembermentLimbExtraData(target->CreationData_eLimb, BSDismembermentLimbExtraData::STUMP_CAP);
              NiObjectNET_RemoveExtraData(piece, &BSDismembermentLimbExtraData::Tag());
              NiObjectNET_AddExtraData(piece, extra);
              geometry->parent->AttachChild(piece, true);
          }
          if (!target->CreationData_bExplode && task->limbCuffIndexCount > 0 && mesh && !existing) {
              BSCloningProcess cloning(1.0f);
              cloning.SetScale(1.0f);
              cloning.m_eCopyType = COPY_EXACT;
              NiPointer<BSSubIndexTriShape> reference(static_cast<BSSubIndexTriShape *>(NiObject_Clone_NiCloningProcess(mesh.operator->(), &cloning)));
              BSDismembermentExtraData *attached = NiObjectNET_GetOrCreateExtraDataType_BSDismembermentExtraData(geometry);
              BSDismembermentExtraData_AddObjectForBodyPart(attached, target->CreationData_eLimb, NiPointer_BSSubIndexTriShape_operator_cast_BSSubIndexTriShape(&reference));
              BSSubIndexTriShape *piece = reference.operator->();
              piece->SetSegmentData(NiPointer_BSGeometrySegmentData_operator_cast_BSGeometrySegmentData(&meshData));
              BSSubIndexTriShape_SetCustomIndexBuffer(piece, task->limbCuffIndexCount, task->pNewLimbMeatCuffIndexBuffer);
              BSGraphics_Renderer_InvalidateBuffer(&BSGraphics_gRenderer, task->pNewLimbMeatCuffIndexBuffer);
              BSSubIndexTriShape_AdjustSegmentData(piece, 0, 255, task->limbCuffIndexCount / 3, true);
              BSShaderProperty *shader = piece->QShaderProperty();
              BSShaderProperty_SetFlag(shader, 27, true);
              BSShaderProperty_SetFlag(shader, 40, true);
              NiAlphaProperty *alpha = new NiAlphaProperty;
              alpha->SetAlphaBlending(true);
              alpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
              alpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
              piece->AttachProperty(alpha);
              BSStaticStringT_4096_ctor buffer;
              buffer.SPrintF("MeatCuff_%s", static_cast<const char *>(geometry->GetName()));
              NiObjectNET_SetName_2(piece, BSFixedString(buffer));
              BSDismembermentLimbExtraData *extra = new BSDismembermentLimbExtraData(target->CreationData_eLimb, BSDismembermentLimbExtraData::MEAT_CUFF);
              NiObjectNET_RemoveExtraData(piece, &BSDismembermentLimbExtraData::Tag());
              NiObjectNET_AddExtraData(piece, extra);
              {
              SeveredLimbData record;
              NiPointer_BSSubIndexTriShape_operator_assign_BSDismember(&record.spLimb, &reference);
              record.f3CutPos.NiPoint3A_operator_assign(cutPosition);
              record.f3CutDir.NiPoint3A_operator_assign(cutNormal.NiPoint3A_operator_sub());
              record.kSharedBoneXForm = task->SharedXForm;
              record.kOriginOffset = task->OriginOffset;
              record.bMeatCollar = true;
              output->BSTArray_Add_BSDismember(record);
              }
              buffer.BSStaticStringT_4096_dtor();
          }
      }
    }
    NiPointer_BSSubIndexTriShape_operator_assign_BSDismember_2(&source, 0);
    BSDismember_DismemberCSData_DeleteBuffers(task);
    BSDismember_DismemberCSData_scalar_deleting_dtor(task, 1);
    return 1;
}
