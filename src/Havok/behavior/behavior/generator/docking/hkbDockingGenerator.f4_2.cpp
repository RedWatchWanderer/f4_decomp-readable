// Functions of Havok/behavior/behavior/generator/docking/hkbDockingGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141ed0330
namespace ns_hkbDockingGenerator_findFirstLeafWardClip {
// src: Havok 2014.1.0 SDK (Common/Base/Container/LocalArray/hkLocalArray.h, hkLocalArray)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T>(capacity) : nullptr);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbContext;
class hkbNode;
struct hkbSyncVariableSetup;
class hkbEvent;

// src: Havok 2013 (Project Anarchy, Behavior/Behavior/Node/hkbNode.h, hkbNodeType)
enum hkbNodeType
{
    HKB_NODE_TYPE_INVALID = 0,
    HKB_NODE_TYPE_BEHAVIOR_GRAPH,
    HKB_NODE_TYPE_BEHAVIOR_REFERENCE_GENERATOR,
    HKB_NODE_TYPE_BLENDER_GENERATOR,
    HKB_NODE_TYPE_CLIP_GENERATOR
};

// src: Havok 2013 (Project Anarchy, Behavior/Behavior/Node/hkbNodeInfo.h, hkbNodeChildInfo)
struct hkbNodeChildInfo
{
    hkbNode* m_node;   // 0x0
    hkbNode* m_nodeClone;   // 0x8
    hkBool m_ignoreEvents;   // 0x10
    hkBool m_reset;   // 0x11
    hkBool m_syncToParent;   // 0x12
    hkBool m_stopped;   // 0x13
};

// src: Havok 2013 (Project Anarchy, Behavior/Behavior/Node/hkbBindable.h, hkbBindable)
class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);
    virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup& syncVariableSetup, hkbBehaviorGraph& rootBehavior, bool reverse);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& syncVariableSetup, hkbBehaviorGraph& rootBehavior);

    void* m_variableBindingSet;   // 0x10
    hkArray<hkbBindable*> m_cachedBindables;   // 0x18
    hkBool m_areBindablesCached;   // 0x28
    hkBool m_hasEnableChanged;   // 0x29
};

// src: Havok 2013 (Project Anarchy, Behavior/Behavior/Node/hkbNode.h, hkbNode)
class hkbNode : public hkbBindable
{
public:
    enum GetChildrenFlagBits
    {
        FLAG_ACTIVE_ONLY = 0x1,
        FLAG_GENERATORS_ONLY = 0x2,
        FLAG_IGNORE_REFERENCED_BEHAVIORS = 0x4
    };
    typedef int GetChildrenFlags;

    struct ChildrenInfo
    {
        ChildrenInfo(hkArray<hkbNodeChildInfo>& childInfos);

        hkArray<hkbNodeChildInfo>& m_childInfos;
    };

    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, hkReal timestep);
    virtual void handleEvent(const hkbContext& context, const hkbEvent e);
    virtual void deactivate(const hkbContext& context);
    virtual int getMaxNumChildren(GetChildrenFlags flags);
    virtual void getChildren(GetChildrenFlags flags, ChildrenInfo& childrenInfo);

    hkbNodeType getType() const { return m_type; }

    hkUlong m_userData;   // 0x30
    hkStringPtr m_name;   // 0x38
    hkUint16 m_id;   // 0x40
    hkInt8 m_cloneState;   // 0x42
    hkEnum<hkbNodeType, hkUint8> m_type;   // 0x43
};

// src: Havok 2013 (Project Anarchy, Behavior/Behavior/Node/hkbNode.inl, hkbNode::ChildrenInfo)
__forceinline hkbNode::ChildrenInfo::ChildrenInfo(hkArray<hkbNodeChildInfo>& childInfos)
    : m_childInfos(childInfos)
{
}

class hkbGenerator : public hkbNode
{
};

class hkbClipGenerator : public hkbGenerator
{
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;
};

// src: Havok 2013 (Project Anarchy, Behavior/Behavior/Character/hkbCharacter.h, hkbCharacter); offsets from the PDB layout
class hkbCharacter : public hkReferencedObject
{
public:
    hkbBehaviorGraph* getBehavior() const { return m_behaviorGraph; }

    hkArray<hkbCharacter*> m_nearbyCharacters;   // 0x10
    hkUlong m_userData;   // 0x20
    hkInt16 m_currentLod;   // 0x28
    hkInt16 m_numTracksInLod;   // 0x2a
    void* m_generatorOutput;   // 0x30
    hkStringPtr m_name;   // 0x38
    void* m_ragdollDriver;   // 0x40
    void* m_ragdollInterface;   // 0x48
    void* m_characterControllerDriver;   // 0x50
    void* m_footIkDriver;   // 0x58
    void* m_handIkDriver;   // 0x60
    void* m_dockingDriver;   // 0x68
    void* m_aiControlDriver;   // 0x70
    void* m_setup;   // 0x78
    hkbBehaviorGraph* m_behaviorGraph;   // 0x80
};

// src: Havok 2013 (Project Anarchy, Behavior/Behavior/Context/hkbContext.h, hkbContext)
class hkbContext
{
public:
    hkbBehaviorGraph* getRootBehavior() const;

    hkbCharacter* m_character;   // 0x0
    hkbBehaviorGraph* m_rootBehavior;   // 0x8
    hkbBehaviorGraph* m_behavior;   // 0x10
};

// src: Havok 2013 (Project Anarchy, Behavior/Behavior/Context/hkbContext.inl, hkbContext::getRootBehavior)
__forceinline hkbBehaviorGraph* hkbContext::getRootBehavior() const
{
    return m_rootBehavior != nullptr ? m_rootBehavior : m_character->getBehavior();
}

// src: Havok 2013 (Project Anarchy, Behavior/Behavior/Generator/Docking/hkbDockingGenerator.h)
class hkbDockingGenerator : public hkbGenerator
{
protected:
    hkbClipGenerator* findFirstLeafWardClip(const hkbContext& context, hkbNode* node) const;
};

hkbClipGenerator* hkbDockingGenerator::findFirstLeafWardClip(const hkbContext& context, hkbNode* node) const
{
    hkbNode* nodeClone = context.getRootBehavior()->getNodeClone(node);

    if (nodeClone == nullptr || nodeClone->getType() != HKB_NODE_TYPE_CLIP_GENERATOR)
    {
        const hkbNode::GetChildrenFlags flags = hkbNode::FLAG_ACTIVE_ONLY | hkbNode::FLAG_IGNORE_REFERENCED_BEHAVIORS;
        int maxChildren = nodeClone->getMaxNumChildren(flags);
        hkLocalArray<hkbNodeChildInfo> childInfos(maxChildren);
        hkbNode::ChildrenInfo children(childInfos);
        nodeClone->getChildren(flags, children);

        if (children.m_childInfos.getSize() != 1)
        {
            for (int i = 0; i < children.m_childInfos.getSize(); i++)
            {
                hkbNode* childClone = context.getRootBehavior()->getNodeClone(children.m_childInfos[i].m_node);

                if (childClone != nullptr && childClone->getType() == HKB_NODE_TYPE_CLIP_GENERATOR)
                {
                    return static_cast<hkbClipGenerator*>(childClone);
                }
            }

            return nullptr;
        }

        return findFirstLeafWardClip(context, children.m_childInfos[0].m_node);
    }

    return static_cast<hkbClipGenerator*>(nodeClone);
}
}   // namespace ns_hkbDockingGenerator_findFirstLeafWardClip

// @f4 0x141ed0700
namespace ns_hkbDockingGenerator_scalar_deleting_dtor {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_referenceCount)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_memSizeAndFlags;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_memSizeAndFlags, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    uint16_t m_memSizeAndFlags;     // 0x08
    uint16_t m_referenceCount;      // 0x0a
};

class hkbGenerator : public hkReferencedObject
{
public:
    virtual ~hkbGenerator();

    char pad10[0x88 - 0x10];
};

template <class T>
struct hkRefPtr
{
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};

class hkbDockingGenerator : public hkbGenerator
{
public:

    // HK_DECLARE_CLASS_ALLOCATOR: frees through the thread's Havok heap.
    void operator delete(void* p, size_t nbytes)
    {
        hkbDockingGenerator* object = static_cast<hkbDockingGenerator*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_referenceCount == 0xFFFF ? (int)nbytes : object->m_referenceCount);
    }

    void* hkbDockingGenerator_scalar_deleting_dtor(uint32_t flags);

    char pad88[0xb8 - 0x88];
    hkRefPtr<hkbGenerator> m_child;     // 0xb8
    char padc0[0xe0 - 0xc0];
};

// src: PC_PDB_2019 0x141ed0700
void* hkbDockingGenerator::hkbDockingGenerator_scalar_deleting_dtor(uint32_t flags)
{
    this->hkbDockingGenerator::~hkbDockingGenerator();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_hkbDockingGenerator_scalar_deleting_dtor
