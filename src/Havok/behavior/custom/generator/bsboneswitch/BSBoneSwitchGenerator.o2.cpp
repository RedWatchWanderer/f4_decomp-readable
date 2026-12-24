// Functions of Havok/behavior/custom/generator/bsboneswitch/BSBoneSwitchGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stddef.h>

// @f4 0x141f5e640
namespace ns_BSBoneSwitchGenerator_ctor_void {
class hkbNode_ctor_hkbNodeType_ {
public:
    explicit hkbNode_ctor_hkbNodeType_(int nodeType) throw();
    virtual void Update();
protected:
    unsigned char nodeState[0x28];
    uint64_t flags;                 // 0x30
    unsigned char nodeTail[0x18];
};

class GeneratorState_hkbGeneratorPartitionInfo_ctor_void {
public:
    GeneratorState_hkbGeneratorPartitionInfo_ctor_void() throw();
private:
    unsigned char state[0x28];
};

// src: RTTI.
class hkbGenerator : public hkbNode_ctor_hkbNodeType_ {
protected:
    explicit hkbGenerator(int nodeType) throw() : hkbNode_ctor_hkbNodeType_(nodeType), output(0) {}
private:
    GeneratorState_hkbGeneratorPartitionInfo_ctor_void generatorState;
    void* output;
    unsigned char generatorPadding[0x10];
};

struct BoneArray {
    BoneArray() throw() : data(0), size(0), capacityFlags(0x80000000u) {}
    void* data;
    uint32_t size;
    uint32_t capacityFlags;
};

// src: RTTI.
class BSBoneSwitchGenerator : public hkbGenerator {
public:
    BSBoneSwitchGenerator();
private:
    void* defaultGenerator;
    BoneArray children;
};

BSBoneSwitchGenerator::BSBoneSwitchGenerator()
    : hkbGenerator(0x11), defaultGenerator(0)
{
    flags |= 1;
}
}   // namespace ns_BSBoneSwitchGenerator_ctor_void

// @f4 0x141f5e6b0
namespace ns_BSBoneSwitchGenerator_ctor_hkFinishLoadedObjectFlag {
struct hkbGeneratorPartitionInfo
{
    uint8_t data[0x30];
};

struct hkbGenerator
{
    const void** vtable;
    uint8_t data[0x4f];
    uint8_t flags;
};

struct BSBoneSwitchGenerator : hkbGenerator
{
    uint8_t data90[0x10];
    hkbGeneratorPartitionInfo partitionInfo;
    uint8_t data80[0x10];
    hkbGenerator* m_pDefaultGenerator;
    uint8_t children[0x18];

    BSBoneSwitchGenerator(hkFinishLoadedObjectFlag aFlag);
};

extern const void* hkbGenerator_vftable[];
extern const void* BSBoneSwitchGenerator_vftable[];

void hkbNode_ctor_hkFinishLoadedObjectFlag(hkbGenerator* obj, hkFinishLoadedObjectFlag aFlag);
void hkbGeneratorPartitionInfo_ctor_void(hkbGeneratorPartitionInfo* obj);

// src: PC_PDB_2019 0x141f5e6b0
BSBoneSwitchGenerator::BSBoneSwitchGenerator(hkFinishLoadedObjectFlag aFlag)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(this, aFlag);
    this->vtable = hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor_void(reinterpret_cast<hkbGeneratorPartitionInfo*>(reinterpret_cast<uint8_t*>(this) + 0x50));
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(this) + 0x30) |= 1;
    bool finishing = aFlag.m_finishing != 0;
    this->vtable = BSBoneSwitchGenerator_vftable;
    if (finishing)
        reinterpret_cast<uint8_t*>(this)[0x43] = 0x11;
}
}   // namespace ns_BSBoneSwitchGenerator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f5e860
namespace ns_BSBoneSwitchGenerator_collectBindables {
class BSBoneSwitchGenerator;

// src: reasoned. The node visitor handed down the behavior graph; vtable slot 0 visits one node.
class NodeVisitor {
public:
    virtual void Visit(BSBoneSwitchGenerator* node);
};

// src: reasoned. A child generator; vtable slot 4 passes a visitor through it.
class ChildGenerator {
public:
    virtual ~ChildGenerator();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Accept(NodeVisitor& visitor);
};

// src: RTTI (.?AVBSBoneSwitchGenerator@@); fields from this function
class BSBoneSwitchGenerator {
public:
    virtual ~BSBoneSwitchGenerator();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    ChildGenerator** children;  // 98 (array storage)
    int32_t childCount;         // A0
};

// src: RTTI (slot 4 of BSBoneSwitchGenerator's vtable) and a reasoned name. Visits the generator, then passes the
// visitor through each of its child generators.
void Accept(BSBoneSwitchGenerator* generator, NodeVisitor& visitor)
{
    visitor.Visit(generator);
    int64_t count = generator->childCount;
    for (int64_t i = 0; i < count; ++i) {
        generator->children[i]->Accept(visitor);
    }
}
}   // namespace ns_BSBoneSwitchGenerator_collectBindables

// @f4 0x141f5e8e0
namespace ns_BSBoneSwitchGenerator_activate {
struct Local8;
class Object;
struct Arg1;

struct Local8
{
	char pad00[0x8];
};

class Object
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
	virtual void V13(unsigned __int64, void*);
};

struct Arg1
{
	unsigned __int64 u0;
};

void hkStringPtr_ctor_void(void*);
void hkStringPtr_dtor(void*);

void BSBoneSwitchGenerator_activate(Object* apThis, Arg1* apArg1)
{
	Local8 kLocal8;
	hkStringPtr_ctor_void(&kLocal8);
	apThis->V13(apArg1->u0, &kLocal8);
	hkStringPtr_dtor(&kLocal8);
}
}   // namespace ns_BSBoneSwitchGenerator_activate

// @f4 0x141f5e930
namespace ns_BSBoneSwitchGenerator_getMaxNumChildren {
class BSBoneSwitchGenerator;

// src: RTTI (slot 11 of BSBoneSwitchGenerator's vtable); the function's name is not known. Returns the child count at
// +0xA0, plus one when the default generator (+0x90) is set.
int BSBoneSwitchGenerator_getMaxNumChildren(BSBoneSwitchGenerator* object)
{
    const char* bytes = reinterpret_cast<const char*>(object);
    return (*reinterpret_cast<void* const*>(bytes + 0x90) != 0) + *reinterpret_cast<const int*>(bytes + 0xA0);
}
}   // namespace ns_BSBoneSwitchGenerator_getMaxNumChildren

// @f4 0x141f5e950
namespace ns_BSBoneSwitchGenerator_getChildren {
struct hkbVariableBindingSet;
class hkbBindable : public hkReferencedObject {
  hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
  hkArray<hkbBindable *> m_cachedBindables;
  hkBool m_areBindablesCached, m_hasEnableChanged;
};
struct hkbNodeInfo;
class hkbNode;
struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
  hkbNodeChildInfo() : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false), m_stopped(false) {}
};
class hkbNode : public hkbBindable {
public:
  hkUint64 m_userData;
  hkStringPtr m_name;
  hkUint16 m_id;
  hkInt8 m_cloneState;
  hkUint8 m_type;
  hkbNodeInfo *m_nodeInfo;
  struct ChildrenInfo {
    hkArray<hkbNodeChildInfo> &m_childInfos;
  };
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual int getMaxNumChildren(int flags);
  virtual void getChildren(int flags, ChildrenInfo &childrenInfo);
};
struct hkbGeneratorPartitionInfo {
  hkUint32 m_boneMask[8], m_partitionMask;
  hkInt16 m_numBones, m_numMaxPartitions;
};
struct hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode {
public:
  hkbGeneratorPartitionInfo m_partitionInfo;
  hkbGeneratorSyncInfo *m_syncInfo;
  char m_pad[4];
};
struct hkbBoneWeightArray;
struct BSBoneSwitchGeneratorBoneData : hkbBindable {
  hkbGenerator *m_pGenerator;
  hkRefPtr<hkbBoneWeightArray> m_spBoneWeight;
};
class BSBoneSwitchGenerator : public hkbGenerator {
  unsigned char unknown88[8];
  hkbGenerator *m_pDefaultGenerator;
  hkArray<BSBoneSwitchGeneratorBoneData *> m_ChildrenA;

public:
  virtual void getChildren(int flags, ChildrenInfo &childrenInfo);
};

// src: PC_PDB_2019 0x141f5e950
void BSBoneSwitchGenerator::getChildren(int flags, ChildrenInfo &childrenInfo) {
  int numChildren = getMaxNumChildren(flags);
  childrenInfo.m_childInfos.setSize(numChildren);
  int index = 0;
  if (m_pDefaultGenerator) {
    hkbNodeChildInfo &info = childrenInfo.m_childInfos[index];
    info.m_node = m_pDefaultGenerator;
    info.m_syncToParent = false;
    ++index;
  }
  const long long n = m_ChildrenA.getSize();
  for (long long i = 0; i < n; ++i) {
    hkbNodeChildInfo &info = childrenInfo.m_childInfos[index];
    info.m_node = m_ChildrenA.begin()[i]->m_pGenerator;
    info.m_syncToParent = false;
    ++index;
  }
}
}   // namespace ns_BSBoneSwitchGenerator_getChildren

// @f4 0x141f5ed10
namespace ns_BSBoneSwitchGenerator_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread's memory router

struct Allocator {
    virtual void Unused0();
    virtual void* BlockAlloc(int size);
};

struct BSBoneSwitchGenerator_141f5ed10;

void* BSBoneSwitchGenerator_ctor_BSBoneSwitchGenerator(void* memory, const BSBoneSwitchGenerator_141f5ed10* source);

// src: RTTI (slot 15 of BSBoneSwitchGenerator's vtable); the function's name is not known. Clones the generator: a
// 0xB0-byte block from the thread's heap, copy-constructed with BSBoneSwitchGenerator_ctor_BSBoneSwitchGenerator (null when out of memory).
void* BSBoneSwitchGenerator_cloneNode(const BSBoneSwitchGenerator_141f5ed10* object)
{
    char* router = static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    void* memory = (*reinterpret_cast<Allocator**>(router + 0x58))->BlockAlloc(0xB0);
    if (memory) {
        return BSBoneSwitchGenerator_ctor_BSBoneSwitchGenerator(memory, object);
    }
    return 0;
}
}   // namespace ns_BSBoneSwitchGenerator_cloneNode

// @f4 0x141f5ed60
namespace ns_BSBoneSwitchGenerator_generate {
struct Arg2;

struct Arg2
{
	unsigned __int64 u0;
};

void hkbGeneratorOutputUtils_copyGeneratorOutput(unsigned __int64, unsigned __int64);
void BSBoneSwitchGeneratorUtils_generateInternal(unsigned __int64, Arg2*, unsigned __int64);

void BSBoneSwitchGenerator_generate(unsigned __int64 auiArg0, void*, Arg2* apArg2, unsigned __int64 auiArg3)
{
	hkbGeneratorOutputUtils_copyGeneratorOutput(apArg2->u0, auiArg3);
	BSBoneSwitchGeneratorUtils_generateInternal(auiArg0, apArg2, auiArg3);
}
}   // namespace ns_BSBoneSwitchGenerator_generate

// @f4 0x141f5edb0
namespace ns_BSBoneSwitchGenerator_canRecycleOutput {
class BSBoneSwitchGenerator;

bool BSBoneSwitchGenerator_canRecycleOutput(const BSBoneSwitchGenerator*)
{
    return false;
}
}   // namespace ns_BSBoneSwitchGenerator_canRecycleOutput

// @f4 0x141f5edc0
namespace ns_BSBoneSwitchGenerator_updateSync {
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern void* hkbBehaviorGraph_getNodeClone(void* graph, void* generator);
extern void* hkbGeneratorSyncInfo_ctor_void(void* info);
extern void hkString_memCpy(void* destination, const void* source, size_t size);
struct GeneratorSyncContext { void* character; void* rootBehavior; };
// src: reasoned name; copies a selected generator's sync state and clears its mirrored flag.
void UpdateBoneSwitchGeneratorSync(void* generator, const GeneratorSyncContext* context)
{
    void* root = context->rootBehavior;
    void* graph;
    if (root)
        graph = root;
    else
        graph = *reinterpret_cast<void**>(static_cast<char*>(context->character) + 0x80);
    if (graph) {
        if (!root)
            root = *reinterpret_cast<void**>(static_cast<char*>(context->character) + 0x80);
        char* state = static_cast<char*>(generator);
        void* clone = hkbBehaviorGraph_getNodeClone(root, *reinterpret_cast<void**>(state + 0x90));
        const void* source = *reinterpret_cast<void**>(static_cast<char*>(clone) + 0x78);
        if (!*reinterpret_cast<void**>(state + 0x78)) {
            void* router = TlsGetValue(hkMemoryRouter_s_memoryRouter);
            void* allocator = *reinterpret_cast<void**>(static_cast<char*>(router) + 0x58);
            typedef void* (*Allocate)(void*, size_t);
            void* info = ((Allocate)(*static_cast<void***>(allocator))[1])(allocator, 0xa8);
            if (info)
                info = hkbGeneratorSyncInfo_ctor_void(info);
            *reinterpret_cast<void**>(state + 0x78) = info;
        }
        void* info = *reinterpret_cast<void**>(state + 0x78);
        hkString_memCpy(info, source, 0xa8);
        *(static_cast<char*>(info) + 0x8e) = 0;
    }
}
}   // namespace ns_BSBoneSwitchGenerator_updateSync
