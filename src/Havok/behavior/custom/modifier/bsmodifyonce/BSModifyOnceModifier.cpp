// Functions of Havok/behavior/custom/modifier/bsmodifyonce/BSModifyOnceModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x141f6f2c0
namespace ns_BSModifyOnceModifier_ctor_void {
// BSModifyOnceModifier vtable.  src: RTTI (??_7BSModifyOnceModifier@@6B@)
extern "C" char BSModifyOnceModifier_vftable[];

// The base node constructor.  src: traced callee
extern "C" void hkbNode_ctor_hkbNodeType(void* self, uint32_t uArg);

// The modifier that runs its change only once.  src: RTTI (BSModifyOnceModifier)
struct BSModifyOnceModifier {
    void* m_pVTable;          // +0x00
    uint8_t m_pad08[0x28];
    uint64_t m_uFlags30;      // +0x30
    uint8_t m_pad38[0x18];
    uint8_t m_ucField50;      // +0x50
    uint8_t m_pad51[0x0f];
    void* m_pField60;         // +0x60
    uint8_t m_pad68[0x08];
    void* m_pField70;         // +0x70
};

// Initialises the modifier.  src: RTTI (BSModifyOnceModifier)
BSModifyOnceModifier* BSModifyOnceModifier_ctor_void(BSModifyOnceModifier* self)
{
    hkbNode_ctor_hkbNodeType(self, 0x75);

    uint8_t* pucField50 = &self->m_ucField50;
    *pucField50 = 1;

    self->m_pVTable = BSModifyOnceModifier_vftable;
    self->m_pField60 = 0;
    self->m_pField70 = 0;
    self->m_uFlags30 |= 3;
    return self;
}
}   // namespace ns_BSModifyOnceModifier_ctor_void

// @f4 0x141f6f300
namespace ns_BSModifyOnceModifier_ctor_hkFinishLoadedObjectFlag {
// src: RTTI (??_7BSModifyOnceModifier@@6B@ at BSModifyOnceModifier_vftable, the vtable installed here).
extern const void* const BSModifyOnceModifier_vftable;

// hkbModifier as far as this constructor touches it: vtable, the node flags at 0x30 and the node type byte at 0x43.
struct HavokModifierBase
{
	const void* const* m_vtable;  // 00
	uint64_t m_unk08;             // 08
	uint64_t m_unk10;             // 10
	uint64_t m_unk18;             // 18
	uint32_t m_unk20;             // 20
	uint32_t m_unk24;             // 24
	uint64_t m_unk28;             // 28
	uint64_t m_flags;             // 30
	uint64_t m_unk38;             // 38
	uint8_t m_unk40;              // 40
	uint8_t m_unk41;              // 41
	uint8_t m_unk42;              // 42
	uint8_t m_type;               // 43
};

// hkFinishLoadingFlag: Havok's finish-loading constructor tag (m_finishing is non-zero when an object loaded in place
// is being finished).
struct HavokFinishLoadingFlag
{
	int m_finishing;  // 00
};

// The base constructor taking the finish-loading flag.
void hkbNode_ctor_hkFinishLoadedObjectFlag(HavokModifierBase* a_modifier, HavokFinishLoadingFlag a_flag);

// BSModifyOnceModifier: the modifier with nothing of its own touched here.
struct ModifyOnceModifier : HavokModifierBase
{
	ModifyOnceModifier* BSModifyOnceModifier_ctor_hkFinishLoadedObjectFlag(HavokFinishLoadingFlag a_flag);
};

// The finish-loading constructor: builds the base, sets two flag bits, installs this class's vtable and, when
// finishing, writes the node type.
ModifyOnceModifier* ModifyOnceModifier::BSModifyOnceModifier_ctor_hkFinishLoadedObjectFlag(HavokFinishLoadingFlag a_flag)
{
	hkbNode_ctor_hkFinishLoadedObjectFlag(this, a_flag);
	m_flags |= 3;
	m_vtable = &BSModifyOnceModifier_vftable;
	if (a_flag.m_finishing)
		m_type = 0x75;
	return this;
}
}   // namespace ns_BSModifyOnceModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f6f340
namespace ns_BSModifyOnceModifier_dtor {
// A reference-counted engine object with a type tag.  src: reasoned name
struct RefObject {
    void** vtable;      // +0x00
    char pad08[0x3a];
    uint8_t kind;       // +0x42
};

// The modifier that runs its change only once.  src: RTTI (BSModifyOnceModifier)
struct BSModifyOnceModifier {
    void** vtable;      // +0x00
    char pad08[0x58];
    RefObject* first;   // +0x60
    char pad68[0x08];
    RefObject* second;  // +0x70
};

// BSModifyOnceModifier vtable.  src: RTTI
extern "C" void* BSModifyOnceModifier_vftable[];

typedef void (*DeleteObject)(RefObject* object, uint32_t flags);

void hkbNode_dtor(void* self);

// Releases the objects the modifier owns, then destroys the node base.  src: reasoned name
void BSModifyOnceModifier_dtor(BSModifyOnceModifier* self)
{
    *(void**)self = BSModifyOnceModifier_vftable;

    RefObject* object = self->first;
    if (object != NULL && object->kind == 2)
        ((DeleteObject)object->vtable[0])(object, 1);

    object = self->second;
    if (object != NULL && object->kind == 2)
        ((DeleteObject)object->vtable[0])(object, 1);

    hkbNode_dtor(self);
}
}   // namespace ns_BSModifyOnceModifier_dtor

// @f4 0x141f6f3a0
namespace ns_BSModifyOnceModifier_activate {
class hkbBehaviorGraph;
class hkbCharacterSetup;
class hkbNode;

class hkbCharacter {
public:
  char m_state[0x78];
  hkbCharacterSetup *m_setup;
  hkbBehaviorGraph *m_behaviorGraph;
  hkbBehaviorGraph *getBehavior() const throw() { return m_behaviorGraph; }
};

class hkbContext {
public:
  hkbBehaviorGraph *getRootBehavior() const throw() { return m_rootBehavior != 0 ? m_rootBehavior : m_character->getBehavior(); }
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  mutable hkbBehaviorGraph *m_behavior;
};

struct hkbSyncVariableSetup {
  void setRootBehavior(hkbBehaviorGraph &rootBehavior) throw();
  void setCharacterSetup(const hkbCharacterSetup &characterSetup) throw();
  void setCurrentBehavior(hkbBehaviorGraph &currentBehavior) throw();
  char m_data[0x50];
};

struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
};

struct hkbNodeInfo {
  __forceinline void *__cdecl operator new(hk_size_t nbytes) throw() {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
  }
  hkbNodeInfo(hkbNode *nodeClone) throw() {
    m_nodeTemplate = 0;
    m_nodeClone = nodeClone;
    m_behavior = 0;
    m_rootwardmostParentClone = 0;
    m_parentClone = 0;
    m_index = -1;
    m_numParents = 0;
    m_countParents = 0;
    m_flags = FLAG_NONE;
  }
  hkbNode *m_nodeTemplate;
  hkbNode *m_nodeClone;
  hkbBehaviorGraph *m_behavior;
  hkbNode *m_rootwardmostParentClone;
  hkbNode *m_parentClone;
  hkArray<hkbNodeChildInfo> m_activeChildren;
  hkInt16 m_index;
  hkUint8 m_numParents;
  hkUint8 m_countParents;
  enum Flags { FLAG_NONE = 0, FLAG_HAS_ACTIVATE_BEEN_CALLED = 1 << 4 };
  hkFlags<Flags, hkInt8> m_flags;
  void setHasActivateBeenCalled() throw() { m_flags.orWith(FLAG_HAS_ACTIVATE_BEEN_CALLED); }
};

class hkbBindable : public hkReferencedObject {
public:
  virtual void collectBindables(void *);
  virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup &syncVariableSetup, hkbBehaviorGraph &rootBehavior, bool reverse);
  virtual void copyVariableToEnable(hkbSyncVariableSetup &, hkbBehaviorGraph &);
  void *m_variableBindingSet;
  hkArray<hkbBindable *> m_cachedBindables;
  hkBool m_areBindablesCached, m_hasEnableChanged;
};

class hkbNode : public hkbBindable {
public:
  virtual void activate(const hkbContext &context);
  virtual void update(const hkbContext &context, hkReal timestep);
  virtual void handleEvent(const hkbContext &);
  virtual void deactivate(const hkbContext &context);
  __forceinline hkbNodeInfo &createAndAccessNodeInfo() throw() {
    if (m_nodeInfo == 0)
      m_nodeInfo = new hkbNodeInfo(this);
    return *m_nodeInfo;
  }
  hkUint64 m_userData;
  hkStringPtr m_name;
  hkUint16 m_id;
  hkInt8 m_cloneState;
  hkUint8 m_type;
  hkbNodeInfo *m_nodeInfo;
};

class hkbModifier : public hkbNode {
public:
  hkBool m_enable;
  hkBool m_padModifier[3];
};

class hkbModifierUtils {
public:
  static void update(const hkbContext &context, hkbModifier &modifier, float timestep, hkbSyncVariableSetup &syncVariableSetup) throw();
};

class BSModifyOnceModifier : public hkbModifier {
public:
  virtual void activate(const hkbContext &arContext);
  char m_pad[0x60 - 0x58];
  hkbModifier *m_pOnActivateModifier;
  void *m_gap;
  hkbModifier *m_pOnDeactivateModifier;
};

// src: PC_PDB_2019 0x141f6f3a0
void BSModifyOnceModifier::activate(const hkbContext &arContext) {
  if (m_enable && m_pOnActivateModifier && arContext.getRootBehavior() && arContext.m_behavior && arContext.m_character->m_setup) {
    hkbSyncVariableSetup syncVariableSetup;
    syncVariableSetup.setRootBehavior(*arContext.getRootBehavior());
    syncVariableSetup.setCharacterSetup(*arContext.m_character->m_setup);
    syncVariableSetup.setCurrentBehavior(*arContext.m_behavior);
    const hkBool bHasBindings = (m_pOnActivateModifier->copyVariablesToMembers(syncVariableSetup, *arContext.getRootBehavior(), false) != 0);
    m_pOnActivateModifier->activate(arContext);
    m_pOnActivateModifier->createAndAccessNodeInfo().setHasActivateBeenCalled();
    hkbModifierUtils::update(arContext, *m_pOnActivateModifier, 0.0f, syncVariableSetup);
    m_pOnActivateModifier->deactivate(arContext);
    if (bHasBindings)
      m_pOnActivateModifier->copyVariablesToMembers(syncVariableSetup, *arContext.getRootBehavior(), true);
  }
}
}   // namespace ns_BSModifyOnceModifier_activate

// @f4 0x141f6f560
namespace ns_BSModifyOnceModifier_deactivate {
class hkbBehaviorGraph;
class hkbCharacterSetup;
class hkbNode;

class hkbCharacter {
public:
  char m_state[0x78];
  hkbCharacterSetup *m_setup;
  hkbBehaviorGraph *m_behaviorGraph;
  hkbBehaviorGraph *getBehavior() const throw() { return m_behaviorGraph; }
};

class hkbContext {
public:
  hkbBehaviorGraph *getRootBehavior() const throw() { return m_rootBehavior != 0 ? m_rootBehavior : m_character->getBehavior(); }
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  mutable hkbBehaviorGraph *m_behavior;
};

struct hkbSyncVariableSetup {
  void setRootBehavior(hkbBehaviorGraph &rootBehavior) throw();
  void setCharacterSetup(const hkbCharacterSetup &characterSetup) throw();
  void setCurrentBehavior(hkbBehaviorGraph &currentBehavior) throw();
  char m_data[0x50];
};

struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
};

struct hkbNodeInfo {
  __forceinline void *__cdecl operator new(hk_size_t nbytes) throw() {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
  }
  hkbNodeInfo(hkbNode *nodeClone) throw() {
    m_nodeTemplate = 0;
    m_nodeClone = nodeClone;
    m_behavior = 0;
    m_rootwardmostParentClone = 0;
    m_parentClone = 0;
    m_index = -1;
    m_numParents = 0;
    m_countParents = 0;
    m_flags = FLAG_NONE;
  }
  hkbNode *m_nodeTemplate;
  hkbNode *m_nodeClone;
  hkbBehaviorGraph *m_behavior;
  hkbNode *m_rootwardmostParentClone;
  hkbNode *m_parentClone;
  hkArray<hkbNodeChildInfo> m_activeChildren;
  hkInt16 m_index;
  hkUint8 m_numParents;
  hkUint8 m_countParents;
  enum Flags { FLAG_NONE = 0, FLAG_HAS_ACTIVATE_BEEN_CALLED = 1 << 4 };
  hkFlags<Flags, hkInt8> m_flags;
  void setHasActivateBeenCalled() throw() { m_flags.orWith(FLAG_HAS_ACTIVATE_BEEN_CALLED); }
};

class hkbBindable : public hkReferencedObject {
public:
  virtual void collectBindables(void *);
  virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup &syncVariableSetup, hkbBehaviorGraph &rootBehavior, bool reverse);
  virtual void copyVariableToEnable(hkbSyncVariableSetup &, hkbBehaviorGraph &);
  void *m_variableBindingSet;
  hkArray<hkbBindable *> m_cachedBindables;
  hkBool m_areBindablesCached, m_hasEnableChanged;
};

class hkbNode : public hkbBindable {
public:
  virtual void activate(const hkbContext &context);
  virtual void update(const hkbContext &context, hkReal timestep);
  virtual void handleEvent(const hkbContext &);
  virtual void deactivate(const hkbContext &context);
  __forceinline hkbNodeInfo &createAndAccessNodeInfo() throw() {
    if (m_nodeInfo == 0)
      m_nodeInfo = new hkbNodeInfo(this);
    return *m_nodeInfo;
  }
  hkUint64 m_userData;
  hkStringPtr m_name;
  hkUint16 m_id;
  hkInt8 m_cloneState;
  hkUint8 m_type;
  hkbNodeInfo *m_nodeInfo;
};

class hkbModifier : public hkbNode {
public:
  hkBool m_enable;
  hkBool m_padModifier[3];
};

class hkbModifierUtils {
public:
  static void update(const hkbContext &context, hkbModifier &modifier, float timestep, hkbSyncVariableSetup &syncVariableSetup) throw();
};

class BSModifyOnceModifier : public hkbModifier {
public:
  virtual void deactivate(const hkbContext &arContext);
  char m_pad[0x60 - 0x58];
  hkbModifier *m_pOnActivateModifier;
  void *m_gap;
  hkbModifier *m_pOnDeactivateModifier;
};

// src: PC_PDB_2019 0x141f6f560
void BSModifyOnceModifier::deactivate(const hkbContext &arContext) {
  if (m_pOnDeactivateModifier && arContext.getRootBehavior() && arContext.m_behavior && arContext.m_character->m_setup) {
    hkbSyncVariableSetup syncVariableSetup;
    syncVariableSetup.setRootBehavior(*arContext.getRootBehavior());
    syncVariableSetup.setCharacterSetup(*arContext.m_character->m_setup);
    syncVariableSetup.setCurrentBehavior(*arContext.m_behavior);
    const hkBool bHasBindings = (m_pOnDeactivateModifier->copyVariablesToMembers(syncVariableSetup, *arContext.getRootBehavior(), false) != 0);
    m_pOnDeactivateModifier->activate(arContext);
    m_pOnDeactivateModifier->createAndAccessNodeInfo().setHasActivateBeenCalled();
    hkbModifierUtils::update(arContext, *m_pOnDeactivateModifier, 0.0f, syncVariableSetup);
    m_pOnDeactivateModifier->deactivate(arContext);
    if (bHasBindings)
      m_pOnDeactivateModifier->copyVariablesToMembers(syncVariableSetup, *arContext.getRootBehavior(), true);
  }
}
}   // namespace ns_BSModifyOnceModifier_deactivate

// @f4 0x141f6f710
namespace ns_BSModifyOnceModifier_precompute {
class BSModifyOnceModifier;

struct Child {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Run(void* context);
};

// src: RTTI (slot 14 of BSModifyOnceModifier's vtable); the function's name is not known. Passes the call on to both
// child modifiers (+0x60 and +0x70) that are set.
void BSModifyOnceModifier_precompute(BSModifyOnceModifier* object, void* context)
{
    char* bytes = reinterpret_cast<char*>(object);
    Child* first = *reinterpret_cast<Child**>(bytes + 0x60);
    if (first) {
        first->Run(context);
    }
    Child* second = *reinterpret_cast<Child**>(bytes + 0x70);
    if (second) {
        second->Run(context);
    }
}
}   // namespace ns_BSModifyOnceModifier_precompute

// @f4 0x141f6f760
namespace ns_BSModifyOnceModifier_cloneNode {
class DispatchInterface_28 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t BSModifyOnceModifier_ctor_BSModifyOnceModifier_hkbBehaviorGraph(uint64_t, uint64_t, uint64_t);

extern uint32_t hkMemoryRouter_s_memoryRouter;

uint64_t BSModifyOnceModifier_cloneNode(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = hkMemoryRouter_s_memoryRouter;
    const uint64_t callResult1 = reinterpret_cast<uintptr_t>(TlsGetValue(static_cast<DWORD>(value1)));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x58);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_28*>(value3)->Invoke(0x80);
    if (!(callResult2 == 0)) {
        return BSModifyOnceModifier_ctor_BSModifyOnceModifier_hkbBehaviorGraph(callResult2, arg1, arg2);
    }
    return callResult2;
}
}   // namespace ns_BSModifyOnceModifier_cloneNode

// @f4 0x141f6f7c0
namespace ns_BSModifyOnceModifier_isValid {
extern "C" void hkStringPtr_operator_assign_char(void* self, const char* message);
extern "C" const char string_2372[];

struct BSModifyOnceModifier_isValid_Struct {
    uint8_t unk00[0x60];
    void* activateModifier;
    uint8_t unk68[0x8];
    void* deactivateModifier;
};

extern "C" bool BSModifyOnceModifier_isValid(BSModifyOnceModifier_isValid_Struct* self, void* unused, void* logTarget)
{
    if (self->activateModifier == nullptr && self->deactivateModifier == nullptr) {
        hkStringPtr_operator_assign_char(logTarget, string_2372);
    }
    if (self->activateModifier == nullptr && self->deactivateModifier == nullptr) {
        return false;
    }
    return true;
}
}   // namespace ns_BSModifyOnceModifier_isValid

// @f4 0x141f6f810
namespace ns_BSModifyOnceModifier_getMaxNumChildren {
class BSModifyOnceModifier;

// src: RTTI (slot 11 of BSModifyOnceModifier's vtable); the function's name is not known. Returns 2 unless the
// modifier's state (+0x42) is 2 or bit 0 of the flags is set; then 0.
int BSModifyOnceModifier_getMaxNumChildren(BSModifyOnceModifier* object, uint8_t flags)
{
    if (reinterpret_cast<const char*>(object)[0x42] == 2 || (flags & 1)) {
        return 0;
    }
    return 2;
}
}   // namespace ns_BSModifyOnceModifier_getMaxNumChildren

// @f4 0x141f6f830
namespace ns_BSModifyOnceModifier_getChildren {
class hkbNode;
struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
  hkbNodeChildInfo()
      : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false),
        m_stopped(false) {}
};
class hkbNode : public hkReferencedObject {
public:
  struct ChildrenInfo {
    hkArray<hkbNodeChildInfo> &m_childInfos;
  };
  char m_nodePad[0x32];
  char m_enable;
  char m_modPad[0x1d];
};
class hkbModifier : public hkbNode {};
class BSModifyOnceModifier : public hkbModifier {
public:
  hkbModifier *m_pOnActivateModifier;
  void *m_gap;
  hkbModifier *m_pOnDeactivateModifier;
  virtual void getChildren(int flags, ChildrenInfo &childrenInfo);
};

// src: PC_PDB_2019 0x141f6f830
void BSModifyOnceModifier::getChildren(int flags, ChildrenInfo &childrenInfo) {
  if (m_enable == 2 || (flags & 1)) {
    childrenInfo.m_childInfos.setSize(0);
    return;
  }
  if (m_pOnActivateModifier)
    childrenInfo.m_childInfos.expandOne().m_node = m_pOnActivateModifier;
  if (m_pOnDeactivateModifier)
    childrenInfo.m_childInfos.expandOne().m_node = m_pOnDeactivateModifier;
}
}   // namespace ns_BSModifyOnceModifier_getChildren

// @f4 0x141f6f9c0
namespace ns_BSModifyOnceModifier_ctor_BSModifyOnceModifier_hkbBehaviorGraph {
struct Object;
struct Arg1;
class Type2_60;
class Type3_70;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 u30;
	char pad38[0x18];
	unsigned char u50;
	char pad51[0xf];
	unsigned __int64 u60;
	char pad68[0x8];
	unsigned __int64 u70;
};

struct Arg1
{
	char pad00[0x50];
	unsigned char u50;
	char pad51[0xf];
	Type2_60* p60;
	char pad68[0x8];
	Type3_70* p70;
};

class Type2_60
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
	virtual unsigned __int64 V15(unsigned __int64);
};

class Type3_70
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
	virtual unsigned __int64 V15(unsigned __int64);
};

extern void* hkbModifier_vftable[];
extern void* BSModifyOnceModifier_vftable[];
void hkbNode_ctor_hkbNode();

Object* BSModifyOnceModifier_ctor_BSModifyOnceModifier_hkbBehaviorGraph(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	hkbNode_ctor_hkbNode();
	apThis->pVtable = hkbModifier_vftable;
	apThis->u50 = (unsigned char)apArg1->u50;
	apThis->pVtable = BSModifyOnceModifier_vftable;
	Type2_60* v0 = apArg1->p60;
	unsigned __int64 v1;
	if (v0)
	{
	unsigned __int64 r1 = v0->V15(auiArg2);
	v1 = r1;
	}
	else
	{
	v1 = 0;
	}
	apThis->u60 = v1;
	Type3_70* v2 = apArg1->p70;
	unsigned __int64 v3;
	v3 = 0;
	if (v2)
	{
	unsigned __int64 r2 = v2->V15(auiArg2);
	v3 = r2;
	}
	apThis->u30 = apThis->u30 | 3;
	apThis->u70 = v3;
	return apThis;
}
}   // namespace ns_BSModifyOnceModifier_ctor_BSModifyOnceModifier_hkbBehaviorGraph

// @f4 0x141f6fa50
namespace ns_BSModifyOnceModifier_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSModifyOnceModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSModifyOnceModifier_operator_new

// @f4 0x141f6fa80
namespace ns_BSModifyOnceModifier_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void BSModifyOnceModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSModifyOnceModifier_operator_delete

// @f4 0x141f6faf0
namespace ns_BSModifyOnceModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct HavokAllocator
{
    virtual void* BlockAlloc(int size);
    virtual void* BufferAlloc(int& size);
    virtual void BlockFree(void* memory, int size);
};

struct MemoryRouter
{
    HavokAllocator* stack;
    HavokAllocator* temp;
    HavokAllocator* debug;
    HavokAllocator* solver;
    void* frameState[7];
    HavokAllocator* heap;
};

struct HavokObject
{
    void* dispatch;
    uint16_t referenceCount;
    uint16_t allocationSize;
    HavokObject* BSModifyOnceModifier_scalar_deleting_dtor(uint32_t flags);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
void BSModifyOnceModifier_dtor(HavokObject* object);

HavokObject* HavokObject::BSModifyOnceModifier_scalar_deleting_dtor(uint32_t flags)
{
    BSModifyOnceModifier_dtor(this);
    if (flags & 1)
    {
        const uint16_t allocation = allocationSize;
        int size = 0x80;
        if (allocation != 0xffff)
        {
            size = allocation;
        }
        MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->heap->BlockFree(this, size);
    }
    return this;
}
}   // namespace ns_BSModifyOnceModifier_scalar_deleting_dtor
