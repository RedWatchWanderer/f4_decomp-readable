// Functions of shared/tempeffects/BSDismemberUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include <emmintrin.h>
#include <new>
#include <stdint.h>
#include "BSScrapArray.h"
#include <functional>
#include "MemoryManager.h"
#include <vector>
#include "BSSpinLock.h"

// @f4 0x1402991b0
namespace ns_lambda_3917b636_operator_call_BSDismemberUtils {
extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_operator_call_BSDismemberUtils(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BSDismemberUtils

// @f4 0x140299200
namespace ns_lambda_4b841932_operator_call_BSDismemberUtils {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BSDismemberUtils(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_BSDismemberUtils

// @f4 0x140299250
namespace ns_BSDismember_GetReferencePoseForBone_Actor_BSFixedString_NiTransform {
struct NiNode;
struct NiAVObject;
struct __declspec(align(16)) NiPoint4 {
    NiPoint4& operator=(const NiPoint4& src) { Set(src.x, src.y, src.z, src.w); return *this; }
    void Set(float fX, float fY, float fZ, float fW) { x = fX; y = fY; z = fZ; w = fW; }
    float x, y, z, w;
};
struct NiMatrix3 {
    NiPoint4 m_pEntry[3];
};
struct NiTransform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct NiAVObject : NiRefObject {
    char pad[0x60];
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

struct NiUpdateData {
    float fTime;
    void* pCamera;
    void* pReserved;
    int uiFlags;
    NiUpdateData() throw() : fTime(0.0f), pCamera(0), pReserved(0), uiFlags(0) {}
};

struct ArgsType {
    void* pExtra;
    unsigned char uiLow : 5;
    unsigned char bFlag : 1;
    unsigned char uiHigh : 2;
    ArgsType() throw() : pExtra(0) { uiLow = 0; bFlag = 1; }
};

struct NiNodePtr {
    NiNode* p;
    NiNodePtr() : p(0) {}
    ~NiNodePtr() throw() {
        if (p) {
            NiRefObject* o = (NiRefObject*)p;
            unsigned int newRefCount = _InterlockedDecrement(&o->m_uiRefCount);
            if (newRefCount == 0) o->DeleteThis();
        }
    }
};

struct Actor;
const char* TESObjectREFR_GetModel(void* actor);

void BSModelDB_Demand_char_NiPointer_NiNode_BSModelDB_DBTraits_ArgsType(const char* path, NiNode*& out, ArgsType& args);
void NiAVObject_Update(NiNode* node, NiUpdateData& data);
NiAVObject* BSUtilities_GetObjectByName(NiNode* root, const BSFixedString& name, bool a, bool b);

// src: PC_PDB_2019 0x140299250
bool BSDismember_GetReferencePoseForBone_Actor_BSFixedString_NiTransform(Actor* apActor, const BSFixedString& arBoneName, NiTransform& arReferencePose) throw()
{
    bool result = false;
    if (apActor) {
        NiNodePtr spskeleton;
        const char* model = TESObjectREFR_GetModel(apActor);
        ArgsType argstype;
        BSModelDB_Demand_char_NiPointer_NiNode_BSModelDB_DBTraits_ArgsType(model, spskeleton.p, argstype);
        NiUpdateData update;
        NiAVObject_Update(spskeleton.p, update);
        NiAVObject* bone = BSUtilities_GetObjectByName(spskeleton.p, arBoneName, true, true);
        if (bone) {
            arReferencePose = bone->m_kLocal;
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BSDismember_GetReferencePoseForBone_Actor_BSFixedString_NiTransform

// @f4 0x1402993d0
namespace ns_BSDismember_CalculateBoneOriginOffset_Actor {
class NiAVObject;
class NiNode;
class BSGeometry;

class TESObjectREFR {
public:
    virtual void UnidentifiedVirtual00();
    virtual void UnidentifiedVirtual01();
    virtual void UnidentifiedVirtual02();
    virtual void UnidentifiedVirtual03();
    virtual void UnidentifiedVirtual04();
    virtual void UnidentifiedVirtual05();
    virtual void UnidentifiedVirtual06();
    virtual void UnidentifiedVirtual07();
    virtual void UnidentifiedVirtual08();
    virtual void UnidentifiedVirtual09();
    virtual void UnidentifiedVirtual0A();
    virtual void UnidentifiedVirtual0B();
    virtual void UnidentifiedVirtual0C();
    virtual void UnidentifiedVirtual0D();
    virtual void UnidentifiedVirtual0E();
    virtual void UnidentifiedVirtual0F();
    virtual void UnidentifiedVirtual10();
    virtual void UnidentifiedVirtual11();
    virtual void UnidentifiedVirtual12();
    virtual void UnidentifiedVirtual13();
    virtual void UnidentifiedVirtual14();
    virtual void UnidentifiedVirtual15();
    virtual void UnidentifiedVirtual16();
    virtual void UnidentifiedVirtual17();
    virtual void UnidentifiedVirtual18();
    virtual void UnidentifiedVirtual19();
    virtual void UnidentifiedVirtual1A();
    virtual void UnidentifiedVirtual1B();
    virtual void UnidentifiedVirtual1C();
    virtual void UnidentifiedVirtual1D();
    virtual void UnidentifiedVirtual1E();
    virtual void UnidentifiedVirtual1F();
    virtual void UnidentifiedVirtual20();
    virtual void UnidentifiedVirtual21();
    virtual void UnidentifiedVirtual22();
    virtual void UnidentifiedVirtual23();
    virtual void UnidentifiedVirtual24();
    virtual void UnidentifiedVirtual25();
    virtual void UnidentifiedVirtual26();
    virtual void UnidentifiedVirtual27();
    virtual void UnidentifiedVirtual28();
    virtual void UnidentifiedVirtual29();
    virtual void UnidentifiedVirtual2A();
    virtual void UnidentifiedVirtual2B();
    virtual void UnidentifiedVirtual2C();
    virtual void UnidentifiedVirtual2D();
    virtual void UnidentifiedVirtual2E();
    virtual void UnidentifiedVirtual2F();
    virtual void UnidentifiedVirtual30();
    virtual void UnidentifiedVirtual31();
    virtual void UnidentifiedVirtual32();
    virtual void UnidentifiedVirtual33();
    virtual void UnidentifiedVirtual34();
    virtual void UnidentifiedVirtual35();
    virtual void UnidentifiedVirtual36();
    virtual void UnidentifiedVirtual37();
    virtual void UnidentifiedVirtual38();
    virtual void UnidentifiedVirtual39();
    virtual void UnidentifiedVirtual3A();
    virtual void UnidentifiedVirtual3B();
    virtual void UnidentifiedVirtual3C();
    virtual void UnidentifiedVirtual3D();
    virtual void UnidentifiedVirtual3E();
    virtual void UnidentifiedVirtual3F();
    virtual void UnidentifiedVirtual40();
    virtual void UnidentifiedVirtual41();
    virtual void UnidentifiedVirtual42();
    virtual void UnidentifiedVirtual43();
    virtual void UnidentifiedVirtual44();
    virtual void UnidentifiedVirtual45();
    virtual void UnidentifiedVirtual46();
    virtual void UnidentifiedVirtual47();
    virtual void UnidentifiedVirtual48();
    virtual void UnidentifiedVirtual49();
    virtual void UnidentifiedVirtual4A();
    virtual void UnidentifiedVirtual4B();
    virtual void UnidentifiedVirtual4C();
    virtual void UnidentifiedVirtual4D();
    virtual void UnidentifiedVirtual4E();
    virtual void UnidentifiedVirtual4F();
    virtual void UnidentifiedVirtual50();
    virtual void UnidentifiedVirtual51();
    virtual void UnidentifiedVirtual52();
    virtual void UnidentifiedVirtual53();
    virtual void UnidentifiedVirtual54();
    virtual void UnidentifiedVirtual55();
    virtual void UnidentifiedVirtual56();
    virtual void UnidentifiedVirtual57();
    virtual void UnidentifiedVirtual58();
    virtual void UnidentifiedVirtual59();
    virtual void UnidentifiedVirtual5A();
    virtual void UnidentifiedVirtual5B();
    virtual void UnidentifiedVirtual5C();
    virtual void UnidentifiedVirtual5D();
    virtual void UnidentifiedVirtual5E();
    virtual void UnidentifiedVirtual5F();
    virtual void UnidentifiedVirtual60();
    virtual void UnidentifiedVirtual61();
    virtual void UnidentifiedVirtual62();
    virtual void UnidentifiedVirtual63();
    virtual void UnidentifiedVirtual64();
    virtual void UnidentifiedVirtual65();
    virtual void UnidentifiedVirtual66();
    virtual void UnidentifiedVirtual67();
    virtual void UnidentifiedVirtual68();
    virtual void UnidentifiedVirtual69();
    virtual void UnidentifiedVirtual6A();
    virtual void UnidentifiedVirtual6B();
    virtual void UnidentifiedVirtual6C();
    virtual void UnidentifiedVirtual6D();
    virtual void UnidentifiedVirtual6E();
    virtual void UnidentifiedVirtual6F();
    virtual void UnidentifiedVirtual70();
    virtual void UnidentifiedVirtual71();
    virtual void UnidentifiedVirtual72();
    virtual void UnidentifiedVirtual73();
    virtual void UnidentifiedVirtual74();
    virtual void UnidentifiedVirtual75();
    virtual void UnidentifiedVirtual76();
    virtual void UnidentifiedVirtual77();
    virtual void UnidentifiedVirtual78();
    virtual void UnidentifiedVirtual79();
    virtual void UnidentifiedVirtual7A();
    virtual void UnidentifiedVirtual7B();
    virtual void UnidentifiedVirtual7C();
    virtual void UnidentifiedVirtual7D();
    virtual void UnidentifiedVirtual7E();
    virtual void UnidentifiedVirtual7F();
    virtual void UnidentifiedVirtual80();
    virtual void UnidentifiedVirtual81();
    virtual void UnidentifiedVirtual82();
    virtual void UnidentifiedVirtual83();
    virtual void UnidentifiedVirtual84();
    virtual void UnidentifiedVirtual85();
    virtual void UnidentifiedVirtual86();
    virtual void UnidentifiedVirtual87();
    virtual void UnidentifiedVirtual88();
    virtual void UnidentifiedVirtual89();
    virtual void UnidentifiedVirtual8A();
    virtual NiAVObject* Get3D(bool firstPerson);
};

struct NiTransform {
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
};

struct NiBound {
    NiPoint3 center;
    float radius;
};

class NiAVObject {
public:
    virtual void UnidentifiedVirtual00();
    virtual void UnidentifiedVirtual01();
    virtual void UnidentifiedVirtual02();
    virtual void UnidentifiedVirtual03();
    virtual NiNode* IsNode();
    virtual void UnidentifiedVirtual05();
    virtual void UnidentifiedVirtual06();
    virtual void UnidentifiedVirtual07();
    virtual BSGeometry* IsGeometry();

    uint32_t refCount;
    const char* name;
    void* controller;
    void* extraData;
    NiNode* parent;
    NiTransform local;
    NiTransform world;
    NiTransform previousWorld;
    NiBound worldBound;
    void* collisionObject;
    uint64_t flags;
    void* userData;
    float fadeAmount;
    float lastUpdated;
};

class NiChildArray {
public:
    virtual ~NiChildArray();

    NiAVObject** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
    uint16_t growBy;
};

class NiNode : public NiAVObject {
public:
    NiChildArray children;
};

enum VisitResult {
    kContinue,
    kStop,
};

struct ReferenceGeometryVisitor {
    TESObjectREFR*& reference;
};

void BSDismember_CalculateBoneOriginOffset_Actor_BSGeometry(TESObjectREFR* reference, BSGeometry* geometry);
VisitResult BSVisit_TraverseScenegraphGeometries_lambda_96ea360c(NiAVObject* object, ReferenceGeometryVisitor& visitor);

// src: reasoned name from the reference's scene geometry traversal.
void VisitReferenceGeometry(TESObjectREFR* reference)
{
    NiAVObject* root = reference->Get3D(false);
    VisitResult result = kContinue;
    ReferenceGeometryVisitor visitor = {reference};

    if (!root)
        return;

    if (BSGeometry* geometry = root->IsGeometry()) {
        BSDismember_CalculateBoneOriginOffset_Actor_BSGeometry(visitor.reference, geometry);
        return;
    }

    if (NiNode* node = root->IsNode()) {
        unsigned int size = node->children.size;
        for (unsigned int index = 0; index < size; ++index) {
            if (result == kStop)
                break;

            NiAVObject* child = node->children.data[index];
            result = BSVisit_TraverseScenegraphGeometries_lambda_96ea360c(child, visitor);
        }
    }
}
}   // namespace ns_BSDismember_CalculateBoneOriginOffset_Actor

// @f4 0x1402994a0
namespace ns_BSDismember_CalculateBoneOriginOffset_Actor_BSGeometry {
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T *begin() { return !size ? 0 : static_cast<T *>(this->data); }
  T *end() { return !size ? 0 : static_cast<T *>(this->data) + size; }
  template <class F> void ForEach(F &f) {
    for (T *it = begin(), *last = end(); it != last; ++it)
      if (f(*it) != 1)
        break;

  }
};

class __declspec(align(16)) NiPoint4 {
public:
  NiPoint4 &operator=(const NiPoint4 &src) {
    Set(src.x, src.y, src.z, src.w);
    return *this;
  }
  void Set(float fX, float fY, float fZ, float fW) {
    x = fX;
    y = fY;
    z = fZ;
    w = fW;
  }
  float x, y, z, w;
};
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
};
class NiTransform {
public:
  NiTransform() : m_fScale(1.0f) {}
  bool IsIdentity() const;
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};

class NiAVObject;
class Actor;

class BSSkinInstance {
public:
  void *vtable;
  unsigned int refCount;
  BSTArray<NiAVObject *> kBones;
  char pad28[0x60 - 0x28];
  NiTransform kRootParentToSkin;
};
class BSGeometry {
public:
  char pad0[0x140];
  BSSkinInstance *spSkinInstance;
};

struct BoneOriginVisitor {
  Actor *const &apActor;
  BSSkinInstance *const &pskin;
  unsigned int &currboneindex;
  int operator()(NiAVObject *const &apBone) const;
};
extern int lambda_db6fec29_operator_call(const BoneOriginVisitor &aVisitor, NiAVObject *const &apBone);
inline int BoneOriginVisitor::operator()(NiAVObject *const &apBone) const { return lambda_db6fec29_operator_call(*this, apBone); }

namespace BSDismember {
void CalculateBoneOriginOffset(Actor *apActor, BSGeometry *apGeometry);
}

// src: PC_PDB_2019 0x1402994a0
void BSDismember::CalculateBoneOriginOffset(Actor *apActor, BSGeometry *apGeometry) {
  BSSkinInstance *pskin = apGeometry->spSkinInstance;
  if (apActor) {
    if (pskin) {
      NiTransform pivotoffset;
      pivotoffset = pskin->kRootParentToSkin;
      if (pivotoffset.IsIdentity()) {
        unsigned int currboneindex = 0;
        BoneOriginVisitor visitor = {apActor, pskin, currboneindex};
        pskin->kBones.ForEach(visitor);
      }
    }
  }
}
}   // namespace ns_BSDismember_CalculateBoneOriginOffset_Actor_BSGeometry

// @f4 0x140299630
namespace ns_BSDismember_CalculateValidDismembermentLocations_Actor_bool {
class Context
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual void V65();
    virtual void V66();
    virtual void V67();
    virtual void V68();
    virtual void V69();
    virtual void V70();
    virtual void V71();
    virtual void V72();
    virtual void V73();
    virtual void V74();
    virtual void V75();
    virtual void V76();
    virtual void V77();
    virtual void V78();
    virtual void V79();
    virtual void V80();
    virtual void V81();
    virtual void V82();
    virtual void V83();
    virtual void V84();
    virtual void V85();
    virtual void V86();
    virtual void V87();
    virtual void V88();
    virtual void V89();
    virtual void V90();
    virtual void V91();
    virtual void V92();
    virtual void V93();
    virtual void V94();
    virtual void V95();
    virtual void V96();
    virtual void V97();
    virtual void V98();
    virtual void V99();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual void V113();
    virtual void V114();
    virtual void V115();
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    virtual void V120();
    virtual void V121();
    virtual void V122();
    virtual void V123();
    virtual void V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void V136();
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual void V140();
    virtual void* GetTarget() throw();     // 0x468
};

void BSTObjectArenaScrapAllocBase_ctor(void* self) throw();

class ChunkQueue
{
public:
    ~ChunkQueue() throw();

    char head[8];
    void* first;
    void** cursor;
    void* second;
    __m128i zero;
    void* tail;
    uint32_t count;
};

struct Capture
{
    Capture(bool* f, Context** c) throw() : flag(f), context(c) {}
    bool* flag;
    Context** context;
};

void BSVisit_TraverseScenegraphGeometries_lambda_7f50d6b8(void* target, ChunkQueue** queue) throw();
void BSTObjectArena_ForEach_lambda_c15769e4(ChunkQueue* queue, const Capture& capture) throw();

void BSDismember_CalculateValidDismembermentLocations_Actor_bool(Context* context, bool flag)
{
    uint64_t storage[8];
    ChunkQueue* queue = (ChunkQueue*)storage;
    BSTObjectArenaScrapAllocBase_ctor(queue->head);
    queue->first = 0;
    queue->cursor = &queue->first;
    queue->second = 0;
    queue->zero = _mm_setzero_si128();
    queue->tail = 0;
    queue->count = 0;
    ChunkQueue* pointer = queue;
    BSVisit_TraverseScenegraphGeometries_lambda_7f50d6b8(context->GetTarget(), &pointer);
    BSTObjectArena_ForEach_lambda_c15769e4(queue, Capture(&flag, &context));
    queue->ChunkQueue::~ChunkQueue();
}
}   // namespace ns_BSDismember_CalculateValidDismembermentLocations_Actor_bool

// @f4 0x1402996e0
namespace ns_BSDismember_CalculateValidDismembermentLocations_Actor_NiAVObject {
struct ItemBlock
{
    void* items[0x20];
    ItemBlock* next;
};

struct Collection
{
    void* unk00;
    ItemBlock* head;
    ItemBlock** headRef;
    void* unk18;
    void* unk20;
    void* unk28;
    void** current;
    uint32_t count;
};

extern "C" void BSTObjectArenaScrapAllocBase_ctor(Collection* collection);
extern "C" void BSVisit_TraverseScenegraphGeometries_lambda_40041bb6(void* source, Collection** result);
extern "C" void BSDismember_CalculateValidDismembermentLocations_Actor_BSGeometry(void* context, void* item);
extern "C" void BSTObjectArena_dtor_BSDismemberUtils(Collection* collection);

// src: PC_PDB_2019 0x1402996e0
void BSDismember_CalculateValidDismembermentLocations_Actor_NiAVObject(void* context, void* source)
{
    Collection collection;
    BSTObjectArenaScrapAllocBase_ctor(&collection);
    collection.head = nullptr;
    collection.headRef = &collection.head;
    collection.unk18 = nullptr;
    collection.unk20 = nullptr;
    collection.unk28 = nullptr;
    collection.current = nullptr;
    collection.count = 0;

    Collection* result = &collection;
    BSVisit_TraverseScenegraphGeometries_lambda_40041bb6(source, &result);

    ItemBlock* block = collection.head;
    uint32_t remaining = collection.count;
    void** it = collection.current;
    void** end = (void**)((char*)block + 0x100);

    while (remaining != 0)
    {
        void* item = *it;
        --remaining;
        BSDismember_CalculateValidDismembermentLocations_Actor_BSGeometry(context, item);
        ++it;
        if (it >= end)
        {
            block = block->next;
            if (block)
            {
                it = (void**)block;
                end = (void**)((char*)block + 0x100);
            }
        }
    }

    BSTObjectArena_dtor_BSDismemberUtils(&collection);
}
}   // namespace ns_BSDismember_CalculateValidDismembermentLocations_Actor_NiAVObject

// @f4 0x1402997c0
namespace ns_BSDismember_CalculateValidDismembermentLocations_Actor_BSGeometry {
class Arg1;
struct Local18;
struct Localm38;
struct Type3_0;
struct Result0;
struct Type5_10;
struct Type6_10;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual Result0* V59();
};

struct Local18
{
	Type3_0* p0;
};

struct Localm38
{
	void* p0;
	void* p8;
	void* p10;
	void* p18;
	void* p20;
	void* p28;
};

struct Type3_0
{
	char pad00[0x10];
	Type6_10* p10;
};

struct Result0
{
	char pad00[0x10];
	Type5_10* p10;
};

struct Type5_10
{
	char pad00[0x60];
	unsigned char u60;
};

struct Type6_10
{
	char pad00[0x60];
	unsigned char u60;
};

unsigned __int64 Actor_GetBodyPartData(unsigned __int64);
void BGSBodyPartData_ForEachPart_lambda_fd9da5dd(unsigned __int64, void*);

Type3_0* BSDismember_CalculateValidDismembermentLocations_Actor_BSGeometry(unsigned __int64 auiArg0, Arg1* apArg1)
{
	Localm38 kLocalm38;
	Local18 kLocal18;
	Result0* r0 = apArg1->V59();
	kLocalm38.p0 = &kLocal18;
	kLocal18.p0 = (Type3_0*)r0;
	kLocalm38.p8 = &auiArg0;
	kLocalm38.p10 = &apArg1;
	kLocalm38.p18 = &auiArg0;
	kLocalm38.p20 = &kLocal18;
	kLocalm38.p28 = &kLocalm38;
	Type3_0* v4;
	v4 = (Type3_0*)r0;
	if (r0)
	{
	Type5_10* v0 = (Type5_10*)r0->p10;
	Type3_0* v3;
	v3 = (Type3_0*)v0;
	if (!v0 || !v0->u60)
	{
	unsigned __int64 r1 = Actor_GetBodyPartData(auiArg0);
	BGSBodyPartData_ForEachPart_lambda_fd9da5dd(r1, &kLocalm38.p18);
	Type3_0* v1 = (Type3_0*)kLocal18.p0;
	Type6_10* v2 = (Type6_10*)v1->p10;
	if (v2)
	{
	v2->u60 = 1;
	}
	v3 = (Type3_0*)v1;
	}
	v4 = (Type3_0*)v3;
	}
	return v4;
}
}   // namespace ns_BSDismember_CalculateValidDismembermentLocations_Actor_BSGeometry

// @f4 0x140299870
namespace ns_BSDismember_CalculateBoneOriginOffset_TESRace_BSGeometry_SEX {
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T *begin() { return !size ? 0 : static_cast<T *>(this->data); }
  T *end() { return !size ? 0 : static_cast<T *>(this->data) + size; }
  template <class F> void ForEach(F &f) {
    for (T *it = begin(), *last = end(); it != last; ++it)
      if (f(*it) != 1)
        break;

  }
};

class __declspec(align(16)) NiPoint4 {
public:
  NiPoint4 &operator=(const NiPoint4 &src) {
    Set(src.x, src.y, src.z, src.w);
    return *this;
  }
  void Set(float fX, float fY, float fZ, float fW) {
    x = fX;
    y = fY;
    z = fZ;
    w = fW;
  }
  float x, y, z, w;
};
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
};
class NiTransform {
public:
  NiTransform() : m_fScale(1.0f) {}
  bool IsIdentity() const;
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};

class NiAVObject;
class TESRace;
enum SEX {};

class BSSkinInstance {
public:
  void *vtable;
  unsigned int refCount;
  BSTArray<NiAVObject *> kBones;
  char pad28[0x60 - 0x28];
  NiTransform kRootParentToSkin;
};
class BSGeometry {
public:
  char pad0[0x140];
  BSSkinInstance *spSkinInstance;
};

struct BoneOriginVisitor {
  TESRace *const &apRace;
  const SEX &aeGender;
  BSSkinInstance *const &pskin;
  unsigned int &currboneindex;
  int operator()(NiAVObject *const &apBone) const;
};
extern int lambda_aae1f05c_operator_call(const BoneOriginVisitor &aVisitor, NiAVObject *const &apBone);
inline int BoneOriginVisitor::operator()(NiAVObject *const &apBone) const { return lambda_aae1f05c_operator_call(*this, apBone); }

namespace BSDismember {
void CalculateBoneOriginOffset(TESRace *apRace, BSGeometry *apGeometry, SEX aeGender);
}

// src: PC_PDB_2019 0x140299870
void BSDismember::CalculateBoneOriginOffset(TESRace *apRace, BSGeometry *apGeometry, SEX aeGender) {
  BSSkinInstance *pskin = apGeometry->spSkinInstance;
  if (apRace) {
    if (pskin) {
      NiTransform pivotoffset;
      pivotoffset = pskin->kRootParentToSkin;
      if (pivotoffset.IsIdentity()) {
        unsigned int currboneindex = 0;
        BoneOriginVisitor visitor = {apRace, aeGender, pskin, currboneindex};
        pskin->kBones.ForEach(visitor);
      }
    }
  }
}
}   // namespace ns_BSDismember_CalculateBoneOriginOffset_TESRace_BSGeometry_SEX

// @f4 0x14029a330
namespace ns_BSDismember_FindSkinnedBoneIndex {
struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

struct Context {
    void** result;
    Object** object;
};

struct NameInfo {
    const char* name;
    uint32_t unk08;
};

struct Scratch {
    char buffer[0x1000];
    NameInfo info;
};

struct String {
    const char* text;
};

extern "C" const char string_2;
extern "C" void* BSFlattenedBoneTree_Find_BSFlattenedBoneTree(void* allocator, int count);
extern "C" int lambda_8f881acc_operator_call(Context* context, const void* value);
extern "C" const char* BSFixedString_QString(const char* name);
extern "C" void BSStringT_char_4096_FixedLengthMemoryManagementPol_SPrintF(char* buffer, const char* format, const char* value);
extern "C" void* BSFixedString_ctor_char(String* self, const char* text);
extern "C" void BSFixedString_dtor(String* self);

int BSDismember_FindSkinnedBoneIndex(Object* object, const char* name)
{
    String value;
    void* result = BSFlattenedBoneTree_Find_BSFlattenedBoneTree(object->unk48, 1);
    Context context;
    context.result = &result;
    context.object = &object;
    int status = lambda_8f881acc_operator_call(&context, name);
    if (status != -1)
        return status;

    Scratch scratch;
    scratch.info.name = 0;
    scratch.info.unk08 = 0;
    const char* source = BSFixedString_QString(name);
    BSStringT_char_4096_FixedLengthMemoryManagementPol_SPrintF(scratch.buffer, "%s_skin", source);
    const char* chosen = scratch.info.name != 0 ? scratch.info.name : &string_2;
    void* built = BSFixedString_ctor_char(&value, chosen);
    int outcome = lambda_8f881acc_operator_call(&context, built);
    BSFixedString_dtor(&value);
    return outcome;
}
}   // namespace ns_BSDismember_FindSkinnedBoneIndex

// @f4 0x14029a720
namespace ns_BSDismember_ExtractVertexData {
struct Object;

struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010[0x10];
    uint8_t unknown020[0x10];
    uint8_t unknown030[0x10];
    uint8_t unknown040[0x10];
    uint8_t unknown050[0x10];
    uint8_t unknown060[0x10];
    uint8_t unknown070[0x10];
    uint8_t unknown080[0x1];
    uint8_t unknown081[0x1];
    uint8_t unknown082[0x1];
    uint8_t unknown083[0xd];
    uint16_t unknown090;
};

void BSGraphics_Utility_UnpackVertexData(void*, uint16_t, uint64_t, uint8_t*, uint8_t*, uint8_t*, uint8_t*, uint8_t*, uint8_t*, Object*, uint8_t*, uint8_t*, uint8_t*, uint8_t*, uint8_t*);  // BSGraphics::Utility::UnpackVertexData (src: PDB 1.10.155)

namespace BSDismember {
    void ExtractVertexData(void*, uint16_t, uint64_t, Object*);
}

// src: PDB 1.10.155 (function name, parameter names)
void BSDismember::ExtractVertexData(void* vertices, uint16_t index, uint64_t vertexDesc, Object* vD)
{
    vD->unknown090 = index;
    BSGraphics_Utility_UnpackVertexData(vertices, index, vertexDesc, vD->unknown020, vD->unknown060, vD->unknown070, vD->unknown030, vD->unknown040, vD->unknown050, vD, vD->unknown010, vD->unknown080, vD->unknown081, vD->unknown082, vD->unknown083);
}
}   // namespace ns_BSDismember_ExtractVertexData

// @f4 0x14029b0b0
namespace ns_BSDismember_StoreTriData {
struct Vec3
{
    float x;
    float y;
    float z;

    Vec3& operator=(const Vec3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct Vec4
{
    float x;
    float y;
    float z;
    float w;
};

// One input vertex of a triangle.
struct Vertex_14029b0b0
{
    Vec4 vectorA;             // 0x00
    Vec4 vectorB;             // 0x10
    Vec3 point0;              // 0x20
    char pad2C[0x30 - 0x2C];
    Vec3 point1;              // 0x30
    char pad3C[0x40 - 0x3C];
    Vec3 point2;              // 0x40
    char pad4C[0x50 - 0x4C];
    Vec3 point3;              // 0x50
    char pad5C[0x60 - 0x5C];
    unsigned __int64 value60;           // 0x60
    char pad68[0x80 - 0x68];
    unsigned char color[4];             // 0x80
    char pad84[0x90 - 0x84];
    unsigned short key;                 // 0x90
    char pad92[0xA0 - 0x92];
    unsigned short slot;                // 0xA0
    char padA2[0xB0 - 0xA2];
    unsigned int valueB0;               // 0xB0
};

// Vertex and index storage for up to 0x800 vertices, one array per attribute.
struct TriangleBatch
{
    Vec3 points[4][0x800];    // 0x000000
    unsigned __int64 values[0x800];     // 0x018000
    char pad1C000[0x20000 - 0x1C000];
    Vec4 vectors[2][0x800];   // 0x020000
    unsigned char colors[0x800][4];     // 0x030000
    unsigned int extras[0x800];         // 0x032000
    unsigned short indices[0x1800];     // 0x034000
    unsigned short keys[0x800];         // 0x037000
    char pad38000[0x346000 - 0x38000];
    unsigned short triangleTags[0x800]; // 0x346000
    unsigned short indexCount;          // 0x347000
    unsigned short vertexCount;         // 0x347002
};

void BSDismember_StoreTriData(Vertex_14029b0b0* first, Vertex_14029b0b0* second, Vertex_14029b0b0* third,
                   TriangleBatch* batch, unsigned char tag)
{
    unsigned short foundThird = 0xFFFF;
    unsigned short foundSecond = 0xFFFF;
    unsigned short foundFirst = 0xFFFF;
    for (unsigned short i = 0; i < batch->vertexCount; ++i)
    {
        if (first->key != 0xFFFF && batch->keys[i] == first->key)
            foundFirst = i;
        else if (first->slot != 0xFFFF)
            foundFirst = first->slot;

        if (second->key != 0xFFFF && batch->keys[i] == second->key)
            foundSecond = i;
        else if (second->slot != 0xFFFF)
            foundSecond = second->slot;

        if (third->key != 0xFFFF && batch->keys[i] == third->key)
            foundThird = i;
        else if (third->slot != 0xFFFF)
            foundThird = third->slot;
    }

    if (foundFirst != 0xFFFF)
    {
        batch->indices[batch->indexCount] = foundFirst;
    }
    else if (batch->vertexCount < 0x800)
    {
        batch->points[0][batch->vertexCount] = first->point0;
        batch->points[1][batch->vertexCount] = first->point1;
        batch->points[2][batch->vertexCount] = first->point2;
        batch->points[3][batch->vertexCount] = first->point3;
        batch->vectors[0][batch->vertexCount] = first->vectorA;
        batch->values[batch->vertexCount] = first->value60;
        batch->vectors[1][batch->vertexCount] = first->vectorB;
        batch->colors[batch->vertexCount][0] = first->color[0];
        batch->colors[batch->vertexCount][1] = first->color[1];
        batch->colors[batch->vertexCount][2] = first->color[2];
        batch->colors[batch->vertexCount][3] = first->color[3];
        batch->extras[batch->vertexCount] = first->valueB0;
        batch->keys[batch->vertexCount] = first->key;
        first->slot = batch->vertexCount;
        batch->indices[batch->indexCount] = first->slot;
        ++batch->vertexCount;
    }
    ++batch->indexCount;

    if (foundSecond != 0xFFFF)
    {
        batch->indices[batch->indexCount] = foundSecond;
    }
    else if (batch->vertexCount < 0x800)
    {
        batch->points[0][batch->vertexCount] = second->point0;
        batch->points[1][batch->vertexCount] = second->point1;
        batch->points[2][batch->vertexCount] = second->point2;
        batch->points[3][batch->vertexCount] = second->point3;
        batch->vectors[0][batch->vertexCount] = second->vectorA;
        batch->values[batch->vertexCount] = second->value60;
        batch->vectors[1][batch->vertexCount] = second->vectorB;
        batch->colors[batch->vertexCount][0] = second->color[0];
        batch->colors[batch->vertexCount][1] = second->color[1];
        batch->colors[batch->vertexCount][2] = second->color[2];
        batch->colors[batch->vertexCount][3] = second->color[3];
        batch->extras[batch->vertexCount] = second->valueB0;
        batch->keys[batch->vertexCount] = second->key;
        second->slot = batch->vertexCount;
        batch->indices[batch->indexCount] = second->slot;
        ++batch->vertexCount;
    }
    ++batch->indexCount;

    if (foundThird != 0xFFFF)
    {
        batch->indices[batch->indexCount] = foundThird;
    }
    else if (batch->vertexCount < 0x800)
    {
        batch->points[0][batch->vertexCount] = third->point0;
        batch->points[1][batch->vertexCount] = third->point1;
        batch->points[2][batch->vertexCount] = third->point2;
        batch->points[3][batch->vertexCount] = third->point3;
        batch->vectors[0][batch->vertexCount] = third->vectorA;
        batch->values[batch->vertexCount] = third->value60;
        batch->vectors[1][batch->vertexCount] = third->vectorB;
        batch->colors[batch->vertexCount][0] = third->color[0];
        batch->colors[batch->vertexCount][1] = third->color[1];
        batch->colors[batch->vertexCount][2] = third->color[2];
        batch->colors[batch->vertexCount][3] = third->color[3];
        batch->extras[batch->vertexCount] = third->valueB0;
        batch->keys[batch->vertexCount] = third->key;
        third->slot = batch->vertexCount;
        batch->indices[batch->indexCount] = third->slot;
        ++batch->vertexCount;
    }
    ++batch->indexCount;

    batch->triangleTags[batch->indexCount / 3 - 1] = tag;
}
}   // namespace ns_BSDismember_StoreTriData

// @f4 0x14029d840
namespace ns_lambda_fd9da5dd_operator_call {
// The target vtable a heap-stored callable starts with, the memory manager's
// instance buffer and its init fence.
extern const unsigned char std_Func_impl_vftable_13[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

class Actor;
class BSFlattenedBoneTree;
class NiNode;
class ProcessBone;
struct BGSBodyPart;
struct BonePartVisitor;
struct BoneSegmentVisitor;
struct BoneVisitorFunction;
struct FuncTarget;

void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* initFence);                               // MemoryManager::UpdateInitState   // src: PDB 1.10.155
void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned int alignment, bool aligned);    // MemoryManager::Allocate         // src: PDB 1.10.155
NiNode* Actor_GetNodeFromBodyPart(Actor* apActor, unsigned char cLimb);                               // Actor::GetNodeFromBodyPart      // src: PDB 1.10.155
BSFlattenedBoneTree* BSFlattenedBoneTree_Find_BSFlattenedBoneTree(NiNode* apRoot, int iFirstPerson);                   // BSFlattenedBoneTree::Find       // src: PDB 1.10.155
int BSFlattenedBoneTree_GetBoneIndex(BSFlattenedBoneTree* apTree, const BSFixedString* apBoneName);          // BSFlattenedBoneTree::GetBoneIndex  // src: PDB 1.10.155
void BSFlattenedBoneTree_ForEachChild(BSFlattenedBoneTree* apTree, int iBoneIndex, BoneVisitorFunction* pfn); // BSFlattenedBoneTree::ForEachChild<std::function<...> >  // src: PDB 1.10.155
void lambda_2a0e6c0b_operator_call(ProcessBone* apProcessBone, NiNode* apNode, unsigned int uiSegmentId); // <lambda_2a0e6c0b...>::operator()  // src: PDB 1.10.155
void BSVisit_TraverseScenegraphNodes_lambda_b23c6cc7(NiNode* apRoot, const BoneSegmentVisitor* pVisitor);                   // BSVisit::TraverseScenegraphNodes<...>  // src: PDB 1.10.155

// A scene graph node; only its name is read here.  // src: PDB 1.10.155
class NiNode
{
public:
    void* apVtbl;              // 0x00
    unsigned int m_uiRefCount; // 0x08
    unsigned int pad0C;        // 0x0C
    BSFixedString m_kName;     // 0x10
};

// A skinned mesh's segment table: how many segments it has and whether the
// dismemberment code treats it as a single one.  // src: PDB 1.10.155
class BSGeometrySegmentData
{
public:
    struct Segment;
    struct DrawData;

    void* apVtbl;                             // 0x00
    unsigned int m_uiRefCount;                // 0x08
    unsigned int pad0C;                       // 0x0C
    void* spSharedData;                       // 0x10
    Segment* pSegments;                       // 0x18
    DrawData* pSegmentDrawData;               // 0x20
    unsigned int uiNumDraws;                  // 0x28
    unsigned int uiNumSegments;               // 0x2C
    unsigned int uiTotalNumSegments;          // 0x30
    unsigned int uiTotalNumPrimitives;        // 0x34
    unsigned int uiSegToZeroMap;              // 0x38
    bool bSegmentsChanged;                    // 0x3C
    bool bIgnoreSegments;                     // 0x3D
};

// One body part's damage and dismemberment data.  // src: PDB 1.10.155
struct PART_DATA
{
    unsigned char pad00[0x94];              // 0x00: damage, debris and impact data
    unsigned __int8 cFlags;                 // 0x94
    unsigned __int8 cType;                  // 0x95
    unsigned char pad96[0x0A];              // 0x96: the remaining counts
    unsigned __int8 cGeometrySegmentIndex;  // 0xA0
};

// A body part of the actor's body part table.  // src: PDB 1.10.155
struct BGSBodyPart
{
    unsigned char pad00[0x80];  // 0x00: names, hit reaction data and the models
    PART_DATA Data;             // 0x80
};

// The bone stand-in the visitors of the dismemberment code capture.  // src: PC_PDB_2019
class ProcessBone
{
public:
    BSGeometrySegmentData** psegdata;  // 0x00
    Actor** apActor;                   // 0x08
    void** apGeometry;                 // 0x10
};

// What the body part visitor captures.  // src: PC_PDB_2019
struct BonePartVisitor
{
    Actor** apActor;                 // 0x00
    BSGeometrySegmentData** psegdata; // 0x08
    ProcessBone* pProcessBone;       // 0x10
};

// What the scene graph walk captures.  // src: PC_PDB_2019
struct BoneSegmentVisitor
{
    ProcessBone* pProcessBone;  // 0x00
    unsigned int* pSegmentId;   // 0x08
};

// Actor's vtable as far as this visitor needs it: the 3D getter.  // src: CommonLibF4
struct ActorVtbl
{
    void* apSlots[0x8B];                                               // 0x000
    NiNode* (*pGet3D)(Actor* apActor, bool abFirstPerson);             // 0x458
};

// The 0x20-byte function wrapper the bone walk fills: small-object storage and
// the heap target it points at.  // src: PDB 1.10.155
struct BoneVisitorFunction
{
    void* apStorage[3];  // 0x00
    FuncTarget* pTarget; // 0x18
};

// What the bone visitor the walk stores captures: the bone stand-in, the segment
// the part's geometry uses and the wrapper itself.  // src: PC_PDB_2019
struct BoneVisitorLambda
{
    ProcessBone* pProcessBone;    // 0x00
    unsigned int* pSegmentId;     // 0x08
    BoneVisitorFunction* pfn;     // 0x10
};

// The wrapper's target vtable: copy, move, call, type and the self-deleter.
// src: PDB 1.10.155
struct FuncTargetVtbl
{
    void* apCopy;                                                         // 0x00
    void* apMove;                                                         // 0x08
    void* apCall;                                                         // 0x10
    void* apType;                                                         // 0x18
    void (*pDeleteThis)(FuncTarget* pTarget, bool abDeallocate);          // 0x20
};

// The vtable of the callable base class (std::_Func_base), which its constructor sets first.
extern "C" const unsigned char std_Func_base_vftable_3[];

// std::_Func_base: the heap block a function wrapper points at starts with its vtable.  // src: PDB 1.10.155
struct FuncTarget
{
    FuncTarget() : apVtbl((const FuncTargetVtbl*)std_Func_base_vftable_3) {}

    const FuncTargetVtbl* apVtbl;    // 0x00
};

// std::_Func_impl up to its own vtable.
struct BoneVisitorTargetHeader : FuncTarget
{
    BoneVisitorTargetHeader() { apVtbl = (const FuncTargetVtbl*)std_Func_impl_vftable_13; }
};

// std::_Callable_obj: the stored lambda.
struct BoneVisitorCallee
{
    BoneVisitorCallee(const BoneVisitorLambda& arLambda) : kObject(arLambda) {}

    BoneVisitorLambda kObject;       // 0x00
};

// std::allocator: empty.
struct BoneVisitorAllocator
{
    BoneVisitorAllocator() {}
    BoneVisitorAllocator(const BoneVisitorAllocator&) {}
};

// The callable the walk stores: the lambda and the allocator it came from.  // src: PDB 1.10.155
struct BoneVisitorTarget : BoneVisitorTargetHeader
{
    BoneVisitorTarget(const BoneVisitorLambda& arLambda, const BoneVisitorAllocator& arAllocator)
        : kCallee(arLambda), kAllocator(arAllocator)
    {
    }

    BoneVisitorCallee kCallee;       // 0x08: the callable the walk stores
    BoneVisitorAllocator kAllocator; // 0x20: to 0x28, the size the wrapper asks for
};

// Checks one body part for dismemberment: finds the bone it hangs from and walks
// that bone's children with the segment the part's geometry uses.
// src: PC_PDB_2019 0x14029d840 (<lambda_fd9da5dd8443d2262bef46937ec3954a>::operator())
char lambda_fd9da5dd_operator_call(BonePartVisitor* this_, const BGSBodyPart* apBodyPart)
{
    unsigned char cFlags = apBodyPart->Data.cFlags;
    if ((cFlags & 1) != 0 && (cFlags & 0x10) == 0)
    {
        unsigned int segmentid = apBodyPart->Data.cGeometrySegmentIndex;
        NiNode* pNode = Actor_GetNodeFromBodyPart(*this_->apActor, apBodyPart->Data.cType);
        if (pNode != nullptr)
        {
            BSGeometrySegmentData* psegdata = *this_->psegdata;
            unsigned int uiNumSegments = psegdata->bIgnoreSegments ? 1 : psegdata->uiNumSegments;
            if (uiNumSegments > segmentid)
            {
                NiNode* pGeometry = (*(ActorVtbl**)*this_->apActor)->pGet3D(*this_->apActor, false);
                BSFlattenedBoneTree* pBoneTree = BSFlattenedBoneTree_Find_BSFlattenedBoneTree(pGeometry, 1);
                BoneVisitorFunction fn;
                if (pBoneTree != nullptr)
                {
                    BoneVisitorLambda kLambda;
                    kLambda.pProcessBone = this_->pProcessBone;
                    kLambda.pSegmentId = &segmentid;
                    kLambda.pfn = &fn;
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    BoneVisitorAllocator kAllocator;
                    void* pMemory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(BoneVisitorTarget), 0, false);
                    if (pMemory == nullptr)
                    {
                        std::_Xbad_alloc();
                        __debugbreak();
                    }
                    FuncTarget* pTarget = ::new (pMemory) BoneVisitorTarget(kLambda, kAllocator);
                    fn.pTarget = pTarget;
                    lambda_2a0e6c0b_operator_call(this_->pProcessBone, pNode, segmentid);
                    int iBoneIndex = BSFlattenedBoneTree_GetBoneIndex(pBoneTree, &pNode->m_kName);
                    BSFlattenedBoneTree_ForEachChild(pBoneTree, iBoneIndex, &fn);
                    if (fn.pTarget != nullptr)
                        fn.pTarget->apVtbl->pDeleteThis(fn.pTarget, fn.pTarget != (FuncTarget*)&fn);
                }
                else
                {
                    BoneSegmentVisitor* pVisitor = (BoneSegmentVisitor*)&fn;   // the walk reuses the wrapper's storage
                    pVisitor->pProcessBone = this_->pProcessBone;
                    pVisitor->pSegmentId = &segmentid;
                    BSVisit_TraverseScenegraphNodes_lambda_b23c6cc7(pNode, pVisitor);
                }
            }
        }
    }
    return 1;
}
}   // namespace ns_lambda_fd9da5dd_operator_call

// @f4 0x14029da10
namespace ns_lambda_58e31d7c_operator_call {
struct Context
{
    char pad[0x347158];
    uint32_t current;               // 0x347158
};

struct Table;

bool BSGeometrySegmentData_IsSubSegmentCuttable(Table* table, uint32_t id, uint32_t current);
int BSGeometrySegmentData_FindFirstEmptyCutOffsetEntry(Table* table, uint32_t id, uint32_t value);
void BSGeometrySegmentData_SetValidCutOffset(Table* table, uint32_t id, uint32_t current, int index, float amount);
void BSDismember_ProcessSegmentFaceCut(Context* ctx, uint32_t a, uint32_t b, uint32_t c, uint32_t* out);
bool BSDismember_ValidateMeatCapData(Context* ctx);

struct Lambda
{
    Context** ctx;        // 0x00
    Table** table;        // 0x08
    uint32_t* id;                  // 0x10
    Table** table2;       // 0x18
    float* amount;                 // 0x20
    bool* found;                   // 0x28

    int lambda_58e31d7c_operator_call(uint32_t value);
};

int Lambda::lambda_58e31d7c_operator_call(uint32_t value)
{
    int result = 1;
    (*ctx)->current = value;
    if (BSGeometrySegmentData_IsSubSegmentCuttable(*table, *id, (*ctx)->current))
    {
        uint32_t unused;
        BSDismember_ProcessSegmentFaceCut(*ctx, 0, 0, 0, &unused);
        Context* c = *ctx;
        if (BSDismember_ValidateMeatCapData(c))
        {
            int index = BSGeometrySegmentData_FindFirstEmptyCutOffsetEntry(*table, *id, value);
            if (index != -1)
                BSGeometrySegmentData_SetValidCutOffset(*table2, *id, (*ctx)->current, index, *amount);
            else
                *found = true;
            result = 0;
        }
    }
    return result;
}
}   // namespace ns_lambda_58e31d7c_operator_call

// @f4 0x14029db30
namespace ns_lambda_df3f751e_operator_call {
extern "C" void* BSFlattenedBoneTree_GetBoneNode_int(void* self, uint32_t id);
extern "C" void lambda_2a0e6c0b_operator_call(void* a, void* b, uint32_t c);
extern "C" void BSFlattenedBoneTree_ForEachChild(void* self, uint32_t id, void* arg);

struct Cls {
    void* unk00;
    uint32_t* unk08;
    void* unk10;
};

extern "C" void lambda_df3f751e_operator_call(Cls* self, void* a, uint32_t id)
{
    void* p = BSFlattenedBoneTree_GetBoneNode_int(a, id);
    if (p != nullptr && *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x100) != nullptr) {
        lambda_2a0e6c0b_operator_call(self->unk00, p, *self->unk08);
    }
    BSFlattenedBoneTree_ForEachChild(a, id, self->unk10);
}
}   // namespace ns_lambda_df3f751e_operator_call

// @f4 0x14029dbc0
namespace ns_lambda_b23c6cc7_operator_call {
uint64_t lambda_2a0e6c0b_operator_call(uint64_t, uint64_t, uint32_t);

uint32_t lambda_b23c6cc7_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x100);
    if (value1 == 0) {
        return 0;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value2);
    lambda_2a0e6c0b_operator_call(value3, arg2, value4);
    return 0;
}
}   // namespace ns_lambda_b23c6cc7_operator_call

// @f4 0x14029dc00
namespace ns_lambda_7f50d6b8_operator_call {
class DispatchInterface_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BSTObjectArena_Reserve_BSDismemberUtils(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern uint64_t FixedStrings_strSkinnedDecalNode;

uint32_t lambda_7f50d6b8_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult191 = reinterpret_cast<DispatchInterface_13*>(arg2)->Invoke();
    if (!(callResult191 == 0)) {
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(callResult191 + 0x28);
        const uint64_t value341 = FixedStrings_strSkinnedDecalNode;
        const uint64_t value411 = *reinterpret_cast<const uint64_t*>(value301 + 0x10);
        if (!(value411 == value341)) {
            const uint64_t value471 = *reinterpret_cast<const uint64_t*>(arg1);
            const uint64_t callResult501 = BSTObjectArena_Reserve_BSDismemberUtils(value471, value341, value301);
            if (!(callResult501 == 0)) {
                *reinterpret_cast<uint64_t*>(callResult501) = callResult191;
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult191)->value);
            }
        }
    }
    return 0;
}
}   // namespace ns_lambda_7f50d6b8_operator_call

// @f4 0x14029dc80
namespace ns_lambda_c15769e4_operator_call {
uint64_t BSDismember_CalculateBoneOriginOffset_Actor(uint64_t);
uint64_t BSDismember_CalculateValidDismembermentLocations_Actor_BSGeometry(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback_1e)(uint64_t);
typedef uint64_t (*MemberCallback_2f)(uint64_t);
typedef uint64_t (*MemberCallback_49)(uint64_t);
uint64_t BSGeometrySegmentSharedData_ClearValidCutOffsets(uint64_t);

uint32_t lambda_c15769e4_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value191 = *reinterpret_cast<const uint8_t*>(value101);
    if (!(value191 == 0)) {
        const uint64_t value241 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t value271 = *reinterpret_cast<const uint64_t*>(value241);
        const uint64_t callResult301 = (*reinterpret_cast<const MemberCallback_1e*>(value271 + 0x1d8))(value241);
        if (!(callResult301 == 0)) {
            const uint64_t value411 = *reinterpret_cast<const uint64_t*>(arg2);
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value411);
            const uint64_t callResult471 = (*reinterpret_cast<const MemberCallback_2f*>(value441 + 0x1d8))(value411);
            const uint64_t value531 = *reinterpret_cast<const uint64_t*>(callResult471 + 0x10);
            if (!(value531 == 0)) {
                BSGeometrySegmentSharedData_ClearValidCutOffsets(value531);
            }
            const uint64_t value671 = *reinterpret_cast<const uint64_t*>(arg2);
            const uint64_t value701 = *reinterpret_cast<const uint64_t*>(value671);
            const uint64_t callResult731 = (*reinterpret_cast<const MemberCallback_49*>(value701 + 0x1d8))(value671);
            const uint64_t value791 = *reinterpret_cast<const uint64_t*>(callResult731 + 0x10);
            if (!(value791 == 0)) {
                *reinterpret_cast<uint8_t*>(value791 + 0x60) = 0;
            }
        }
    }
    const uint64_t value921 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value961 = *reinterpret_cast<const uint64_t*>(value921);
    BSDismember_CalculateBoneOriginOffset_Actor(value961);
    const uint64_t value1041 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value1081 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value1111 = *reinterpret_cast<const uint64_t*>(value1041);
    BSDismember_CalculateValidDismembermentLocations_Actor_BSGeometry(value1111, value1081);
    return 1;
}
}   // namespace ns_lambda_c15769e4_operator_call

// @f4 0x14029dd20
namespace ns_lambda_40041bb6_operator_call {
class DispatchInterface_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BSTObjectArena_Reserve_BSDismemberUtils(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint32_t lambda_40041bb6_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult191 = reinterpret_cast<DispatchInterface_13*>(arg2)->Invoke();
    if (!(callResult191 == 0)) {
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t callResult331 = BSTObjectArena_Reserve_BSDismemberUtils(value301);
        if (!(callResult331 == 0)) {
            *reinterpret_cast<uint64_t*>(callResult331) = callResult191;
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult191)->value);
        }
    }
    return 0;
}
}   // namespace ns_lambda_40041bb6_operator_call

// @f4 0x14029dd80
namespace ns_lambda_97616fed_operator_call {
extern "C" {
    void BSDismember_CalculateValidDismembermentLocations_Actor_BSGeometry(void* param_rcx, void* param_rdx);
}

int32_t lambda_97616fed_operator_call(void* param_rcx, void* param_rdx)
{
    void* param_rcx_deref_1 = *(void**)param_rcx;
    void* param_rdx_deref = *(void**)param_rdx;
    void* param_rcx_deref_2 = *(void**)param_rcx_deref_1;

    BSDismember_CalculateValidDismembermentLocations_Actor_BSGeometry(param_rcx_deref_2, param_rdx_deref);

    return 1;
}
}   // namespace ns_lambda_97616fed_operator_call

// @f4 0x14029e070
namespace ns_lambda_ddd42e68_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_ddd42e68_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_ddd42e68_operator_call

// @f4 0x14029e0f0
namespace ns_lambda_36ad7138_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_36ad7138_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_36ad7138_operator_call

// @f4 0x14029e180
namespace ns_lambda_a509bc0d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_a509bc0d_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_a509bc0d_operator_call

// @f4 0x14029e1a0
namespace ns_lambda_a509bc0d_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_a509bc0d_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_a509bc0d_helper_func_cdecl

// @f4 0x14029e1f0
namespace ns_lambda_388f7aff_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_388f7aff_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_388f7aff_operator_call

// @f4 0x14029e240
namespace ns_lambda_388f7aff_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_388f7aff_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_388f7aff_helper_func_cdecl

// @f4 0x14029e400
namespace ns_BSTObjectArena_Add_BSSubIndexTriShape {
extern "C" void* BSTObjectArena_Reserve_BSDismemberUtils(void* self);

struct BSTObjectArena_Add_BSSubIndexTriShape_Struct {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct BSTObjectArena_Add_BSSubIndexTriShape_Ref {
    void* unk00;
    volatile long refCount;
};

extern "C" uint32_t BSTObjectArena_Add_BSSubIndexTriShape(BSTObjectArena_Add_BSSubIndexTriShape_Struct* self, void* value)
{
    void** slot = reinterpret_cast<void**>(BSTObjectArena_Reserve_BSDismemberUtils(self));
    if (slot != nullptr) {
        *slot = value;
        if (value != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<BSTObjectArena_Add_BSSubIndexTriShape_Ref*>(value)->refCount);
        }
    }
    return self->unk38 - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSSubIndexTriShape

// @f4 0x14029e440
namespace ns_BSTObjectArena_Allocate_BSDismember_DismembermentData_InitParams {
void* BSTObjectArena_Reserve_BSDismemberUtils_2();
void BSDismember_DismembermentData_ctor(void*, void*);

void BSTObjectArena_Allocate_BSDismember_DismembermentData_InitParams(void*, void* object)
{
    void* result = BSTObjectArena_Reserve_BSDismemberUtils_2();
    if (result != 0) {
        BSDismember_DismembermentData_ctor(result, object);
    }
}
}   // namespace ns_BSTObjectArena_Allocate_BSDismember_DismembermentData_InitParams

// @f4 0x14029e470
namespace ns_ArrayPartitionRecursive_BSDismemberUtils {
// src: PC_PDB_2019 0x14029e470

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { return static_cast<T*>(Allocator::data)[aiIndex]; }
};

namespace BSDismember {
	struct SortedBoneData {
		unsigned char ucIndex;
		float fAveragedWeight;
	};
}

struct BoneWeightFunctor {
	bool operator()(const BSDismember::SortedBoneData& arLeft, const BSDismember::SortedBoneData& arRight) const
	{
		return arLeft.fAveragedWeight < arRight.fAveragedWeight;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot))
			--uiHigh;
		while (uiLow < uiHigh && !arFunctor(arArray[uiLow], kPivot))
			++uiLow;
		if (uiLow < uiHigh) {
			unsigned __int64* pFirst = (unsigned __int64*)&arArray[uiLow];
			unsigned __int64* pSecond = (unsigned __int64*)&arArray[uiHigh];
			unsigned __int64 kTemp = *pFirst;
			*pFirst = *pSecond;
			*pSecond = kTemp;
		}
	}
	unsigned __int64* pFirst = (unsigned __int64*)&arArray[aiLowIndex];
	unsigned __int64* pSecond = (unsigned __int64*)&arArray[uiHigh];
	unsigned __int64 kTemp = *pFirst;
	*pFirst = *pSecond;
	*pSecond = kTemp;
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BSDismember::SortedBoneData, BoneWeightFunctor, BSScrapArrayAllocator>(BSTArray<BSDismember::SortedBoneData, BSScrapArrayAllocator>&, const BoneWeightFunctor&, unsigned int, unsigned int);
}   // namespace ns_ArrayPartitionRecursive_BSDismemberUtils

// @f4 0x14029e590
namespace ns_ArrayQuickSortRecursive_BSDismemberUtils {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_BSDismemberUtils(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_BSDismemberUtils(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_BSDismemberUtils(sorter, data, low, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_BSDismemberUtils(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_BSDismemberUtils

// @f4 0x14029e620
namespace ns_BSTArray_ConstructItems_u_int_u_int_BSDismember_ConnectedTRI {
// addr: 0x14029e620
// src: reasoned

void __fastcall BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BSTArray_u_int_BSScrapArrayAllocator(void* dst, const void* src);

struct ConnectedTRI {
    uint64_t uiMyTriID;
    char data8[32];
    uint8_t bVisited;
};

struct ConnectedTRIArray {
    void* pad0;
    ConnectedTRI* pBuffer;
};

void __fastcall BSTArray_ConstructItems_u_int_u_int_BSDismember_ConnectedTRI(ConnectedTRIArray* pArray, uint32_t aiStartIndex, uint32_t aiCount, const ConnectedTRI* apItem)
{
    ConnectedTRI* pCurrent = &pArray->pBuffer[aiStartIndex];
    if (aiCount != 0) {
        uint64_t count = aiCount;
        do {
            if (pCurrent != nullptr) {
                pCurrent->uiMyTriID = apItem->uiMyTriID;
                BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BSTArray_u_int_BSScrapArrayAllocator(pCurrent->data8, apItem->data8);
                pCurrent->bVisited = apItem->bVisited;
            }
            ++pCurrent;
            --count;
        } while (count != 0);
    }
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_BSDismember_ConnectedTRI

// @f4 0x14029e760
namespace ns_BSTArray_NiTransform_BSTArrayHeapAllocator_ForEach_lambda_2964c14f {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_2964c14f_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_NiTransform_BSTArrayHeapAllocator_ForEach_lambda_2964c14f(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_2964c14f_operator_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_NiTransform_BSTArrayHeapAllocator_ForEach_lambda_2964c14f

// @f4 0x14029e7d0
namespace ns_BSTObjectArena_ForEach_lambda_58e31d7c {
namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

class BSGeometrySegmentData
{
public:
    bool IsSubSegmentCuttable(unsigned int auiSegment, unsigned int auiSubSegment) const;
    unsigned int FindFirstEmptyCutOffsetEntry(unsigned int auiSegment, unsigned int auiSubSegment);
    void SetValidCutOffset(unsigned int auiSegment, unsigned int auiSubSegment,
                           unsigned int auiEntry, float afOffset) const;
};

namespace BSDismember
{
    struct MeatCapData
    {
        unsigned char data[0x347158];
    };

    class DismembermentData
    {
    public:
        MeatCapData kMeatCapData;
        unsigned int uiSubSegment;
    };

    bool ProcessSegmentFaceCut(DismembermentData*, bool, bool, bool, bool&);
    bool ValidateMeatCapData(MeatCapData*);
}

struct lambda_58e31d7c1dd6056d2cf2741969a949de
{
    BSDismember::DismembermentData*& rpDismembermentData;
    BSGeometrySegmentData*& rpSegmentData;
    unsigned int& ruiSegment;
    BSGeometrySegmentData*& rpValidCutData;
    float& rfCutOffset;
    bool& rbNoFreeCutOffset;

    __forceinline BSContainer::ForEachResult operator()(unsigned int auiSubSegment) const
    {
        rpDismembermentData->uiSubSegment = auiSubSegment;
        if (rpSegmentData->IsSubSegmentCuttable(ruiSegment, rpDismembermentData->uiSubSegment)) {
            bool bFaceCut;
            BSDismember::ProcessSegmentFaceCut(rpDismembermentData, false, false, false, bFaceCut);
            // Q14: Name the meat cap before validation.
            BSDismember::MeatCapData& rMeatCapData = rpDismembermentData->kMeatCapData;
            if (BSDismember::ValidateMeatCapData(&rMeatCapData)) {
                const unsigned int uiEntry =
                    rpSegmentData->FindFirstEmptyCutOffsetEntry(ruiSegment, auiSubSegment);
                if (uiEntry != static_cast<unsigned int>(-1))
                    rpValidCutData->SetValidCutOffset(
                        ruiSegment, rpDismembermentData->uiSubSegment, uiEntry, rfCutOffset);
                else
                    rbNoFreeCutOffset = true;
                return BSContainer::kStop;
            }
        }
        return BSContainer::kContinue;
    }
};

template <unsigned int Alignment>
class BSTObjectArenaScrapAlignAlloc
{
    void* pAllocator;
};

template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : public Allocator
{
    struct Page
    {
        T aItems[PageSize];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

public:
    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& aFunctor) const;
};

// src: PC_PDB_2019 0x14029e7d0
template <>
template <>
BSContainer::ForEachResult BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::
    ForEach(const lambda_58e31d7c1dd6056d2cf2741969a949de& aFunctor) const
{
    const Page* pPage = pHead;
    unsigned int uiRemaining = Size;
    const unsigned int* pItem = reinterpret_cast<const unsigned int*>(pCurrHeadPos);
    const unsigned int* pEnd = pPage->aItems + 32;
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (uiRemaining--) {
        if (eResult != BSContainer::kContinue)
            break;
        eResult = aFunctor(*pItem);
        ++pItem;
        if (pItem >= pEnd) {
            pPage = pPage->pNext;
            if (pPage) {
                pItem = pPage->aItems;
                pEnd = pPage->aItems + 32;
            }
        }
    }
    return eResult;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_58e31d7c

// @f4 0x14029e970
namespace ns_BSTObjectArena_ForEach_lambda_97616fed {
struct ChunkPage {
    uint64_t items[32];
    ChunkPage* next;
};

extern "C" void BSDismember_CalculateValidDismembermentLocations_Actor_BSGeometry(void* obj, uint64_t item);

struct ChunkQueue {
    uint64_t u00;
    ChunkPage* headPage;
    uint64_t u10;
    uint64_t u18;
    uint64_t u20;
    uint64_t u28;
    uint64_t* headPtr;
    uint32_t count;

    uint32_t BSTObjectArena_ForEach_lambda_97616fed(void*** visitor);
};

// Iterates over queued items across 256-byte pages and invokes BSDismember_CalculateValidDismembermentLocations_Actor_BSGeometry for each.
// src: reasoned name
uint32_t ChunkQueue::BSTObjectArena_ForEach_lambda_97616fed(void*** visitor) {
    ChunkPage* page = headPage;
    uint32_t rem = count;
    uint64_t* cur = headPtr;
    uint64_t* pageEnd = page->items + 32;
    while (rem) {
        --rem;
        BSDismember_CalculateValidDismembermentLocations_Actor_BSGeometry(**visitor, *cur);
        ++cur;
        if (cur >= pageEnd) {
            page = page->next;
            if (page) {
                cur = page->items;
                pageEnd = page->items + 32;
            }
        }
    }
    return 1;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_97616fed

// @f4 0x14029ea10
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_aae1f05c {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_aae1f05c_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_aae1f05c(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_aae1f05c_operator_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_aae1f05c

// @f4 0x14029ea80
namespace ns_BSTObjectArena_ForEach_lambda_c15769e4 {
// addr: 0x14029ea80
// src: PC_PDB_2019 0x14029ea80
// src: public symbol name, PC_PDB_2019 0x14029ea80

struct Shared
{
    uint8_t pad00[0x60];
    uint8_t bFlag;
    void BSGeometrySegmentSharedData_ClearValidCutOffsets() throw();
};

struct SegData
{
    uint8_t pad00[0x10];
    Shared* pShared;
};

struct Geom
{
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
    virtual SegData* GetSegments();
};

struct Block
{
    Geom* items[32];
    Block* pNext;
};

struct Ref;
struct Actor;
void BSDismember_CalculateBoneOriginOffset_Actor(Ref* a) throw();
void BSDismember_CalculateValidDismembermentLocations_Actor_BSGeometry(Actor* a, Geom* g) throw();

struct Lambda
{
    bool* pFlag;
    Ref** ppActor;
};

struct Arena
{
    uint64_t pad00;
    Block* pHead;
    uint8_t pad10[0x20];
    Geom** pCurr;
    uint32_t uiSize;
};

int BSTObjectArena_ForEach_lambda_c15769e4(Arena* self, const Lambda* f) throw()
{
    Block* pBlock = self->pHead;
    uint32_t n = self->uiSize;
    Geom** p = self->pCurr;
    Geom** pEnd = pBlock->items + 32;
    while (n != 0)
    {
        n--;
        if (*f->pFlag)
        {
            if ((*p)->GetSegments())
            {
                SegData* s = (*p)->GetSegments();
                if (s->pShared)
                    s->pShared->BSGeometrySegmentSharedData_ClearValidCutOffsets();
                s = (*p)->GetSegments();
                if (s->pShared)
                    s->pShared->bFlag = 0;
            }
        }
        BSDismember_CalculateBoneOriginOffset_Actor(*f->ppActor);
        BSDismember_CalculateValidDismembermentLocations_Actor_BSGeometry((Actor*)*f->ppActor, *p);
        p++;
        if (p >= pEnd)
        {
            pBlock = pBlock->pNext;
            if (pBlock)
            {
                p = pBlock->items;
                pEnd = pBlock->items + 32;
            }
        }
    }
    return 1;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_c15769e4

// @f4 0x14029eb70
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_db6fec29 {
struct Entry;
struct Visitor;

struct EntryArray {
    Entry** entries;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    Entry** At(uint32_t index) const
    {
        Entry** entry = 0;
        if (size)
            entry = entries + index;
        return entry;
    }
};

int32_t lambda_db6fec29_operator_call(Visitor* visitor, Entry** entry);

// Visits every entry; stops and returns the result as soon as one is not 1 (continue).
int32_t BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_db6fec29(EntryArray* array, Visitor* visitor)
{
    int32_t result = 1;
    Entry** it = array->At(0);
    Entry** end = array->At(array->size);
    for (; it != end; ++it) {
        result = lambda_db6fec29_operator_call(visitor, it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_db6fec29

// @f4 0x14029ec60
namespace ns_BSFlattenedBoneTree_ForEachChild {
namespace BSContainer
{
    enum ForEachResult { kAbort = 0, kContinue = 1 };
}

class BSFlattenedBoneTree
{
public:
    struct FlattenedBone
    {
        char pad00[0x82];
        uint16_t firstChild;     // 0x82
        uint16_t childCount;    // 0x84
        uint16_t nextSibling;    // 0x86
        char pad88[0xa0 - 0x88];
    };

    template <class F>
    BSContainer::ForEachResult ForEachChild(int aBoneIndex, const F& arFunctor) const;

    char pad00[0x148];
    FlattenedBone* pBoneA;      // 0x148
};

// src: PC_PDB_2019 0x14029ec60
template <class F>
BSContainer::ForEachResult BSFlattenedBoneTree::ForEachChild(int aBoneIndex, const F& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    const FlattenedBone& bone = pBoneA[aBoneIndex];
    int count = bone.childCount;
    if (count)
    {
        uint16_t child = bone.firstChild;
        for (int i = 0; i < count; ++i)
        {
            const FlattenedBone& current = pBoneA[(int16_t)child];
            result = arFunctor(*this, (int16_t)child);
            if (result == BSContainer::kAbort)
                break;
            child = current.nextSibling;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSFlattenedBoneTree::ForEachChild<std::function<BSContainer::ForEachResult (const BSFlattenedBoneTree&, int)> >(int, const std::function<BSContainer::ForEachResult (const BSFlattenedBoneTree&, int)>&) const;
}   // namespace ns_BSFlattenedBoneTree_ForEachChild

// @f4 0x14029ed20
namespace ns_BGSBodyPartData_ForEachPart_lambda_fd9da5dd {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

extern const unsigned char std_Func_impl_vftable_13[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

struct NiNode
{
    uint8_t reserved00[0x10];
    uint8_t kName[8];
};

struct ActorRef;
struct ActorVtable
{
    void* reservedSlots[139];
    NiNode* (*GetRootNode)(ActorRef* actor, int mode);
};

struct ActorRef
{
    ActorVtable* vtable;
};

struct BSGeometrySegmentData
{
    uint8_t reserved00[0x2c];
    uint32_t uiNumSegments;
    uint8_t reserved30[0xd];
    uint8_t bIgnoreSegments;
};

struct ProcessBoneCallable;
struct BGSBodyPart;

struct DismembermentFunctor
{
    ActorRef** apActor;
    BSGeometrySegmentData** psegdata;
    ProcessBoneCallable* processBone;
    inline void operator()(BGSBodyPart* part) const;
};

struct BGSBodyPart
{
    uint8_t reserved00[0x114];
    uint8_t cFlags;
    uint8_t cType;
    uint8_t reserved116[0xa];
    uint8_t cGeometrySegmentIndex;
};

struct DismembermentFunctor;

struct BGSBodyPartData
{
    uint8_t reserved00[0x58];
    BGSBodyPart* pPartArray[26];

    void ForEachPart(DismembermentFunctor* arFunctor);
};

struct BoneTree;

struct BoneFunctionImpl;
struct BoneTreeFunction;

struct BoneFunctionVtable
{
    void* reservedSlots[4];
    void (*_Delete_this)(BoneFunctionImpl* impl, bool deallocate);
};

struct BoneFunctionBase
{
    const BoneFunctionVtable* vtable;

    BoneFunctionBase(const BoneFunctionVtable* vtable_) : vtable(vtable_) {}
    BoneFunctionBase() : vtable(nullptr) {}
};

struct BoneTreeFunction;

struct BoneCallable
{
    ProcessBoneCallable* processBone;
    const unsigned int* segmentIndex;
    BoneTreeFunction* function;

    BoneCallable(ProcessBoneCallable* processBone_, const unsigned int* segmentIndex_, BoneTreeFunction* function_)
        : processBone(processBone_), segmentIndex(segmentIndex_), function(function_)
    {
    }
};

struct BoneFunctionImpl : BoneFunctionBase
{
    ProcessBoneCallable* processBone;
    const unsigned int* segmentIndex;
    BoneTreeFunction* function;

    BoneFunctionImpl() {}
    BoneFunctionImpl(BoneCallable callable)
        : BoneFunctionBase((const BoneFunctionVtable*)std_Func_impl_vftable_13), processBone(callable.processBone), segmentIndex(callable.segmentIndex), function(callable.function)
    {
    }
};

struct BoneTreeFunction
{
    uint8_t space[0x18];
    BoneFunctionImpl* impl;
};

struct FallbackVisitor
{
    ProcessBoneCallable* processBone;
    const unsigned int* segmentIndex;
};

NiNode* Actor_GetNodeFromBodyPart(ActorRef* actor, unsigned int limb) throw(); // Q14:
BoneTree* BSFlattenedBoneTree_Find_BSFlattenedBoneTree(NiNode* rootNode, int mode) throw(); // Q14:
void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* initFence) throw(); // Q14:
void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned int alignment, bool aligned) throw(); // Q14:
void lambda_2a0e6c0b_operator_call(ProcessBoneCallable* processBone, NiNode* node, unsigned int segmentIndex) throw(); // Q14:
int BSFlattenedBoneTree_GetBoneIndex(BoneTree* boneTree, const uint8_t* name) throw(); // Q14:
int BSFlattenedBoneTree_ForEachChild(BoneTree* boneTree, int boneIndex, BoneTreeFunction* function) throw(); // Q14:
void BSVisit_TraverseScenegraphNodes_lambda_b23c6cc7(NiNode* node, FallbackVisitor* visitor) throw(); // Q14:

inline void DismembermentFunctor::operator()(BGSBodyPart* part) const
{
    uint8_t cFlags = part->cFlags;
    if ((cFlags & 1) != 0 && (cFlags & 0x10) == 0)
    {
        unsigned int cType = part->cType;
        unsigned int cGeometrySegmentIndex = part->cGeometrySegmentIndex;
        NiNode* nodeFromBodyPart = Actor_GetNodeFromBodyPart(*this->apActor, cType);
        if (nodeFromBodyPart != nullptr)
        {
            BSGeometrySegmentData* segmentData = *this->psegdata;
            unsigned int uiNumSegments = 1;
            if (segmentData->bIgnoreSegments == 0)
                uiNumSegments = segmentData->uiNumSegments;
            if (uiNumSegments > cGeometrySegmentIndex)
            {
                NiNode* rootNode = (*this->apActor)->vtable->GetRootNode(*this->apActor, 0);
                BoneTree* boneTree = BSFlattenedBoneTree_Find_BSFlattenedBoneTree(rootNode, 1);
                if (boneTree != nullptr)
                {
                    ProcessBoneCallable* processBone = this->processBone;
                    BoneTreeFunction function;
                    BoneFunctionImpl stackImpl;
                    stackImpl.vtable = (const BoneFunctionVtable*)std_Func_impl_vftable_13;
                    stackImpl.processBone = processBone;
                    stackImpl.segmentIndex = &cGeometrySegmentIndex;
                    stackImpl.function = &function;
                    BoneTreeFunction* functionPtr = &function;
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    BoneFunctionImpl* impl = (BoneFunctionImpl*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x28, 0, false);
                    if (impl == nullptr)
                    {
                        std::_Xbad_alloc();
                        __debugbreak();
                    }
                    impl = new (impl) BoneFunctionImpl(stackImpl);
                    function.impl = impl;
                    lambda_2a0e6c0b_operator_call(this->processBone, nodeFromBodyPart, cGeometrySegmentIndex);
                    int boneIndex = BSFlattenedBoneTree_GetBoneIndex(boneTree, nodeFromBodyPart->kName);
                    BSFlattenedBoneTree_ForEachChild(boneTree, boneIndex, functionPtr);
                    if (function.impl != nullptr)
                        function.impl->vtable->_Delete_this(function.impl, function.impl != (BoneFunctionImpl*)function.space);
                }
                else
                {
                    FallbackVisitor visitor;
                    visitor.processBone = this->processBone;
                    visitor.segmentIndex = &cGeometrySegmentIndex;
                    BSVisit_TraverseScenegraphNodes_lambda_b23c6cc7(nodeFromBodyPart, &visitor);
                }
            }
        }
    }
}

// src: PC_PDB_2019 0x14029ed20
void BGSBodyPartData::ForEachPart(DismembermentFunctor* arFunctor)
{
    for (unsigned int i = 0; i < 26; ++i)
    {
        if (pPartArray[i])
        {
            (*arFunctor)(pPartArray[i]);
        }
    }
}
}   // namespace ns_BGSBodyPartData_ForEachPart_lambda_fd9da5dd

// @f4 0x14029ef10
namespace ns_QuickSort_BSDismemberUtils {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_BSDismemberUtils(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_BSDismemberUtils(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_BSDismemberUtils(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_BSDismemberUtils(list, context, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_BSDismemberUtils(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                ArrayQuickSortRecursive_BSDismemberUtils(list, context, pivot + 1, last);
        }
    }
}
}   // namespace ns_QuickSort_BSDismemberUtils

// @f4 0x14029ef90
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_40041bb6 {
class NiNode;
class BSGeometry;
class BSSubIndexTriShape;

// src: RTTI / vtable layout (slot 4 IsNode, slot 8 IsGeometry, slot 13 IsSubIndexTriShape return this in the
// matching classes)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual BSGeometry* IsGeometry();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();

    long m_uiRefCount;  // 08 (NiRefObject)
};

class BSGeometry : public NiAVObject
{
};

class BSSubIndexTriShape : public BSGeometry
{
};

class NiNode : public NiAVObject
{
public:
    char pad10[0x110];          // NiAVObject data, not used here
    void* childrenVtable;       // 120 NiTObjectArray<NiPointer<NiAVObject>>
    NiAVObject** children;      // 128
    uint16_t childrenCapacity;  // 130
    uint16_t childrenSize;      // 132
};

// src: Gamebryo NiPointer (smart pointer that holds a reference)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }

    T* m_pObject;
};

template <unsigned int ALIGN>
struct BSTObjectArenaScrapAlignAlloc
{
};

// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, PAGE>; only what this function uses)
template <class T, class Allocator, unsigned int PAGE>
class BSTObjectArena
{
public:
    template <class Arg>
    void Add(Arg arg)
    {
        void* pSlot = Reserve();
        if (pSlot)
            new (pSlot) T(arg);
    }

private:
    void* Reserve();
};

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };

    typedef BSTObjectArena<NiPointer<BSSubIndexTriShape>, BSTObjectArenaScrapAlignAlloc<16>, 32> SubIndexArena;

    // The geometry visitor of this instantiation (BSDismemberUtils): collects every sub-index tri shape.
    struct CollectSubIndexTriShapes
    {
        BSVisitControl operator()(BSGeometry* apGeometry) const
        {
            BSSubIndexTriShape* pShape = apGeometry->IsSubIndexTriShape();
            if (pShape)
                rArena.Add(pShape);
            return kContinue;
        }

        SubIndexArena& rArena;
    };

    // src: PC_PDB_2019 (BSVisit::TraverseScenegraphGeometries, depth-first walk calling the visitor on each geometry)
    template <class Visitor>
    BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, const Visitor& visitor)
    {
        BSVisitControl result = kContinue;
        if (apAVObject) {
            BSGeometry* pGeometry = apAVObject->IsGeometry();
            if (pGeometry) {
                result = visitor(pGeometry);
            } else {
                NiNode* pNode = apAVObject->IsNode();
                if (pNode) {
                    uint32_t count = pNode->childrenSize;
                    for (uint32_t i = 0; i < count; ++i) {
                        if (result == kStop)
                            break;
                        NiAVObject* pChild = pNode->children[i];
                        result = TraverseScenegraphGeometries(pChild, visitor);
                    }
                }
            }
        }
        return result;
    }

    template BSVisitControl TraverseScenegraphGeometries<CollectSubIndexTriShapes>(NiAVObject* apAVObject,
        const CollectSubIndexTriShapes& visitor);
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_40041bb6

// @f4 0x1402a2210
namespace ns_std_Func_impl_Copy_BSDismemberUtils {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* std_Func_impl_vftable_13[];

Object* std_Func_impl_Copy_BSDismemberUtils(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		apWhere = MemoryManager_Instance_cbuffer.Allocate(0x28, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = std_Func_impl_vftable_13;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_BSDismemberUtils

// @f4 0x1402a2290
namespace ns_std_Func_impl_Delete_this_BSDismemberUtils {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_df3f751e...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambdadf3f751eFuncImpl
{
    virtual Lambdadf3f751eFuncImpl* _Copy(void* where) = 0;
    virtual Lambdadf3f751eFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdadf3f751eFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdadf3f751eFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BSDismemberUtils

// @f4 0x1402a22f0
namespace ns_std_Func_impl_Do_call_BSFlattenedBoneTree_int {
struct Arg2;
struct Result0;
struct Object;
struct Type3_10;

struct Arg2
{
	unsigned int u0;
};

struct Result0
{
	char pad00[0x100];
	unsigned __int64 u100;
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	Type3_10* p10;
	unsigned __int64 u18;
};

struct Type3_10
{
	unsigned int u0;
};

Result0* BSFlattenedBoneTree_GetBoneNode_int(unsigned __int64, unsigned int);
void lambda_2a0e6c0b_operator_call(unsigned __int64, Result0*, unsigned int);
void BSFlattenedBoneTree_ForEachChild(unsigned __int64, unsigned int, unsigned __int64);

void std_Func_impl_Do_call_BSFlattenedBoneTree_int(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	unsigned int v0 = apArg2->u0;
	Result0* r0 = BSFlattenedBoneTree_GetBoneNode_int(auiArg1, v0);
	Result0* v1 = r0;
	if (v1)
	{
	if (v1->u100)
	{
	lambda_2a0e6c0b_operator_call(apThis->u8, v1, apThis->p10->u0);
	}
	}
	BSFlattenedBoneTree_ForEachChild(auiArg1, v0, apThis->u18);
}
}   // namespace ns_std_Func_impl_Do_call_BSFlattenedBoneTree_int

// @f4 0x1402a2380
namespace ns_std_Func_impl_Get_BSDismemberUtils {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSDismemberUtils(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSDismemberUtils

// @f4 0x1402a2390
namespace ns_std_Func_class_Local_BSDismemberUtils {
class NiPointer {
public:
    bool std_Func_class_Local_BSDismemberUtils();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_BSDismemberUtils()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_BSDismemberUtils

// @f4 0x1402a23a0
namespace ns_std_Func_impl_Move_BSDismemberUtils {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* std_Func_impl_vftable_13[];

Object* std_Func_impl_Move_BSDismemberUtils(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		apWhere = MemoryManager_Instance_cbuffer.Allocate(0x28, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = std_Func_impl_vftable_13;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_BSDismemberUtils

// @f4 0x1402a2430
namespace ns_std_Func_impl_Target_type_BSDismemberUtils {
// src: reasoned name

extern unsigned char lambda_df3f751e_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSDismemberUtils()
{
    return lambda_df3f751e_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSDismemberUtils

// @f4 0x1402a2440
namespace ns_std_Func_class_Tidy_BSDismemberUtils {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSDismemberUtils(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSDismemberUtils

// @f4 0x1402a2470
namespace ns_std_allocator_allocate_BSDismemberUtils {
// std_allocator_allocate_BSDismemberUtils: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_BSDismemberUtils(size_t a_count);
};

Item* Allocator::std_allocator_allocate_BSDismemberUtils(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_BSDismemberUtils

// @f4 0x1402a24e0
namespace ns_BSTArray_NiTransform_BSTArrayHeapAllocator_begin {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_NiTransform_BSTArrayHeapAllocator_begin(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_NiTransform_BSTArrayHeapAllocator_begin

// @f4 0x1402a2500
namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_begin {
struct S_1402a2500 { char pad0[8]; void* p; char pad10[8]; uint32_t flag; };
void** BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_begin(S_1402a2500* self, void** out)
{
    if (!self->flag) { *out = 0; return out; }
    *out = self->p;
    return out;
}
}   // namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_begin

// @f4 0x1402a2520
namespace ns_std_allocator_deallocate_BSDismemberUtils {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSDismemberUtils(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSDismemberUtils

// @f4 0x1402a2560
namespace ns_BSTArray_NiTransform_BSTArrayHeapAllocator_end {
struct Iterator {
    Iterator(void** item) : item(item) {}

    void** item;
};

struct PointerArray {
    void** items;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    Iterator BSTArray_NiTransform_BSTArrayHeapAllocator_end();
};

// The position past the last item, or an empty iterator for an empty array.
Iterator PointerArray::BSTArray_NiTransform_BSTArrayHeapAllocator_end()
{
    if (size == 0)
        return Iterator(nullptr);
    return Iterator(items + size);
}
}   // namespace ns_BSTArray_NiTransform_BSTArrayHeapAllocator_end

// @f4 0x1402a2590
namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_end {
struct S_1402a2590 { char pad0[8]; char* base; char pad10[8]; uint32_t count; };
char** BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_end(S_1402a2590* self, char** out)
{
    uint32_t n = self->count;
    if (!n) { *out = 0; return out; }
    uint64_t k = (uint64_t)n * 48;
    *out = self->base + k;
    return out;
}
}   // namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_end

// @f4 0x1429bf7a0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDismemberUtils {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDismemberUtils();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDismemberUtils() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDismemberUtils);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDismemberUtils

// @f4 0x1429bf7d0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSDismemberUtils {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSDismemberUtils(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSDismemberUtils

// @f4 0x1429bf7e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDismemberUtils {
extern void atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismemberUtils();
extern void atexit_atonexit(void (*cleanup)());

void init_BSResource_StreamerTraits_MaxKeyValue_BSDismemberUtils() {
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismemberUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDismemberUtils

// @f4 0x1429bf7f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDismemberUtils_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismemberUtils_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSDismemberUtils_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismemberUtils_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDismemberUtils_2

// @f4 0x1429bf800
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDismemberUtils_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismemberUtils_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSDismemberUtils_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismemberUtils_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDismemberUtils_3

// @f4 0x1429bf810
namespace ns_init_DEG_15_BSDismemberUtils {
extern float DEG_1_BSDismemberUtils;
extern float real_41700000;
extern float DEG_15_BSDismemberUtils;

void init_DEG_15_BSDismemberUtils()
{
	DEG_15_BSDismemberUtils = real_41700000 * DEG_1_BSDismemberUtils;
}
}   // namespace ns_init_DEG_15_BSDismemberUtils

// @f4 0x1429bf830
namespace ns_init_DEG_1_BSDismemberUtils {
extern float DEG_TO_RAD_BSDismemberUtils;
extern float DEG_1_BSDismemberUtils;

void init_DEG_1_BSDismemberUtils()
{
    DEG_1_BSDismemberUtils = DEG_TO_RAD_BSDismemberUtils;
}
}   // namespace ns_init_DEG_1_BSDismemberUtils

// @f4 0x1429bf850
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSDismemberUtils {
extern unsigned char EmptyIdentifierSC_BSDismemberUtils[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSDismemberUtils()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BSDismemberUtils, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSDismemberUtils

// @f4 0x1429bf860
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSDismemberUtils {
extern float fHk2BSScaleSC_BSDismemberUtils;
extern float fBS2HkScaleSC_BSDismemberUtils;

float init_bhkConvert_fBS2HkScaleSC_BSDismemberUtils()
{
    fBS2HkScaleSC_BSDismemberUtils = 1.0f / fHk2BSScaleSC_BSDismemberUtils;
    return 1.0f / fHk2BSScaleSC_BSDismemberUtils;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSDismemberUtils

// @f4 0x1429bf880
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSDismemberUtils {
extern float DEG_15_BSDismemberUtils;
extern float fMaxAngleToConsiderForwardC_BSDismemberUtils;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSDismemberUtils()
{
    fMaxAngleToConsiderForwardC_BSDismemberUtils = DEG_15_BSDismemberUtils;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSDismemberUtils

// @f4 0x1429bf8a0
namespace ns_init_Movement_Constants_fSmallAngleS_BSDismemberUtils {
extern float DEG_1_BSDismemberUtils;
extern float fSmallAngleS_BSDismemberUtils;

void init_Movement_Constants_fSmallAngleS_BSDismemberUtils()
{
    fSmallAngleS_BSDismemberUtils = DEG_1_BSDismemberUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSDismemberUtils

// @f4 0x1429bf8c0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSDismemberUtils {
extern float DEG_1_BSDismemberUtils;
extern float fSmallAngleSpeedS_BSDismemberUtils;

void init_Movement_Constants_fSmallAngleSpeedS_BSDismemberUtils()
{
    fSmallAngleSpeedS_BSDismemberUtils = DEG_1_BSDismemberUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSDismemberUtils

// @f4 0x1429bf8e0
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSDismemberUtils {
extern "C" float fBS2HkScaleSC_BSDismemberUtils;
extern "C" float vBS2HkScaleSC_BSDismemberUtils;
extern "C" float vBS2HkScaleSC_m128_f32_1_BSDismemberUtils;
extern "C" float vBS2HkScaleSC_m128_f32_2_BSDismemberUtils;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BSDismemberUtils()
{
    float v = fBS2HkScaleSC_BSDismemberUtils;
    vBS2HkScaleSC_BSDismemberUtils = v;
    vBS2HkScaleSC_m128_f32_1_BSDismemberUtils = v;
    vBS2HkScaleSC_m128_f32_2_BSDismemberUtils = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSDismemberUtils

// @f4 0x1429bf910
namespace ns_init_bhkConvert_vHk2BSScaleSC_BSDismemberUtils {
extern "C" float fHk2BSScaleSC_BSDismemberUtils;
extern "C" float vHk2BSScaleSC_BSDismemberUtils;
extern "C" float vHk2BSScaleSC_m128_f32_1_BSDismemberUtils;
extern "C" float vHk2BSScaleSC_m128_f32_2_BSDismemberUtils;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BSDismemberUtils()
{
    float v = fHk2BSScaleSC_BSDismemberUtils;
    vHk2BSScaleSC_BSDismemberUtils = v;
    vHk2BSScaleSC_m128_f32_1_BSDismemberUtils = v;
    vHk2BSScaleSC_m128_f32_2_BSDismemberUtils = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BSDismemberUtils

// @f4 0x142b61dd0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDismemberUtils {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDismemberUtils

// @f4 0x142b61e30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismemberUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismemberUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismemberUtils

// @f4 0x142b61e40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismemberUtils_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismemberUtils_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismemberUtils_2

// @f4 0x142b61e50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismemberUtils_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismemberUtils_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDismemberUtils_3
