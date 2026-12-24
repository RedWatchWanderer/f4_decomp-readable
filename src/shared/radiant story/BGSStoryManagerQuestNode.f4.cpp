// Functions of shared/radiant story/BGSStoryManagerQuestNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x1407f7080
namespace ns_BGSStoryManagerQuestNode_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// The base of the forms' parts.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A string from the string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    const char* data;
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESMagicTargetForm {
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    void* data;
};
// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
};
// The keyword lookups of a form.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    void* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    void* terminal;
};

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;
};

// A list of conditions.  src: PC_PDB_2019 (class name)
class TESCondition {
public:
    // src: PC_PDB_2019 (bound name)
    TESCondition();
    ~TESCondition();
    void* head;
};
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);
// A BSTArray on the heap.  src: PC_PDB_2019 (class name BSTArray)
struct NodeArray {
    NodeArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};
// The end marks of the quest node's two maps (both hold 0xDEADBEEF).  src: reasoned
extern uint32_t BSTScatterTableKernel_deadbeef_TESQuest_uint;
extern uint32_t BSTScatterTableKernel_deadbeef_TESQuest_float;

// A node of the story manager's tree.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSStoryManagerTreeForm : public TESForm {
public:
    BGSStoryManagerTreeForm() : lastVisitorID(0) {}
    virtual ~BGSStoryManagerTreeForm();
    uint32_t lastVisitorID;   // +20
};
// A branch, quest or event node.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSStoryManagerNodeBase : public BGSStoryManagerTreeForm {
public:
    BGSStoryManagerNodeBase() { InitializeData(); }
    virtual ~BGSStoryManagerNodeBase();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();
    BGSStoryManagerNodeBase* parent;       // +28
    BGSStoryManagerNodeBase* prevSibling;  // +30
    uint32_t maxQuests;                    // +38
    uint32_t flags;                        // +3C
    TESCondition conditions;               // +40
};
// A quest node: the quests the story manager may start.  src: PC_PDB_2019 (class name and layout)
class BGSStoryManagerQuestNode : public BGSStoryManagerNodeBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSStoryManagerQuestNode();
    virtual ~BGSStoryManagerQuestNode();

    NodeArray Children;                              // +48  (of TESQuest pointers)
    BSTHashMap<&BSTScatterTableKernel_deadbeef_TESQuest_uint> PerQuestFlags;        // +60  (TESQuest* to uint32_t)
    BSTHashMap<&BSTScatterTableKernel_deadbeef_TESQuest_float> PerQuestHoursUntilReset; // +90  (TESQuest* to float)
    uint32_t uiNumQuestsToStart;                     // +C0
    NodeArray ChildrenLastRunA;                      // +C8  (of float)
};

// Builds an empty quest node.
// src: PC_PDB_2019 0x1407f7080
BGSStoryManagerQuestNode::BGSStoryManagerQuestNode()
{
    flags |= 0x20000;
    formType = 0x75;
    uiNumQuestsToStart = 1;
}
}   // namespace ns_BGSStoryManagerQuestNode_ctor

// @f4 0x142bc2150
namespace ns_atexit_sSMQuestNodeFactory {
// Destroys the global ConcreteFormFactory<BGSStoryManagerQuestNode, 117>: clears the factory slot of form type 117 (0x75), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSStoryManagerQuestNode;  // src: RTTI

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

// The global factory for BGSStoryManagerQuestNode (form type 117).
extern ConcreteFormFactory<BGSStoryManagerQuestNode, 117> sSMQuestNodeFactory;

// Destroys the global factory at shutdown.
void atexit_sSMQuestNodeFactory()
{
    sSMQuestNodeFactory.ConcreteFormFactory<BGSStoryManagerQuestNode, 117>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sSMQuestNodeFactory
