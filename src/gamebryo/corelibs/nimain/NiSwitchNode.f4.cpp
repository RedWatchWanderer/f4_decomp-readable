// Functions of gamebryo/corelibs/nimain/NiSwitchNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <stddef.h>
#include <intrin.h>

// @f4 0x141ba71e0  gamebryo/corelibs/nimain/NiSwitchNode.cpp:377
namespace ns_NiSwitchNode_CreateClone {
extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };

extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct NiTPrimitiveArray_unsigned_int{char fields[0x12];unsigned short m_usSize;void NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize(unsigned short);};
struct NiSwitchNode{char fields[0x140];unsigned short m_uFlags;unsigned m_iIndex;char rest[8];NiTPrimitiveArray_unsigned_int children;char tail[0xc];NiSwitchNode();static void* operator new(size_t n){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(n,16,true);}void NiNode_CopyMembers(NiSwitchNode*,void*);NiSwitchNode* NiSwitchNode_CreateClone(void*);};
NiSwitchNode* NiSwitchNode::NiSwitchNode_CreateClone(void* kCloning){Context context(0x3b);NiSwitchNode* pkObject=new NiSwitchNode;pkObject->children.NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize(children.m_usSize);NiNode_CopyMembers(pkObject,kCloning);pkObject->m_uFlags=m_uFlags;pkObject->m_iIndex=m_iIndex;return pkObject;}
}   // namespace ns_NiSwitchNode_CreateClone

// @f4 0x141ba74e0  gamebryo/corelibs/nimain/NiSwitchNode.cpp:395
namespace ns_NiSwitchNode_CreateObject {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects.  src: RTTI
// src: RTTI
class NiSwitchNode : public NiObject {
public:
    // NiSwitchNode::NiSwitchNode  // src: modding community (Buffout 4 PDB)
    NiSwitchNode* NiSwitchNode_ctor();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* NiSwitchNode::CreateObject()
{
    MemoryContextScope context(59);
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x170, 0x10, true);  // sizeof(NiSwitchNode)
    if (memory) {
        return static_cast<NiSwitchNode*>(memory)->NiSwitchNode_ctor();
    }
    return 0;
}
}   // namespace ns_NiSwitchNode_CreateObject

// @f4 0x141ba76c0  gamebryo/corelibs/nimain/NiSwitchNode.cpp:54
class NiAVObject;
template <class T> class NiPointer;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    volatile long refCount;
};

template <class T> class NiPointer
{
public:
    T* m_pObject;

    ~NiPointer()
    {
        T* current = m_pObject;
        if (current != 0)
        {
            long remainingReferences = _InterlockedDecrement(&current->refCount);
            if (remainingReferences == 0)
                current->DeleteThis();
        }
    }
    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = m_pObject;
        T* incoming = other.m_pObject;
        if (previous != incoming)
        {
            T* assigned = incoming;
            if (incoming != 0)
                _InterlockedIncrement(&incoming->refCount);
            m_pObject = assigned;
            if (previous != 0)
            {
                if (_InterlockedDecrement(&previous->refCount) == 0)
                    previous->DeleteThis();
            }
        }
        return *this;
    }
};

class NiSwitchNode
{
public:
    virtual void DetachChild(NiAVObject* child, NiPointer<NiAVObject>& result);

private:
    unsigned char inheritedSceneData[0x120];
    NiAVObject** m_kChildren_m_pBase;
    unsigned short m_kChildren_m_usMaxSize;
    unsigned short m_kChildren_m_usSize;
    unsigned short m_kChildren_m_usESize;
    unsigned short m_kChildren_m_usGrowBy;
    uint64_t childManagement;
    uint16_t m_uFlags;
    int m_iIndex;
    float m_fSavedTime;
    unsigned int m_uiRevID;
    void* revisionArrayType;
    unsigned int* m_kChildRevID_m_pBase;         // src: PDB 1.10.155 m_kChildRevID
    unsigned short m_kChildRevID_m_usMaxSize;
    unsigned short m_kChildRevID_m_usSize;
    unsigned short m_kChildRevID_m_usESize;
};

void NiNode_DetachChild_NiPointer(NiSwitchNode* node, NiAVObject* child, NiPointer<NiAVObject>* result);

// src: PC_PDB_2019 0x141ba76c0
void NiSwitchNode::DetachChild(NiAVObject* child, NiPointer<NiAVObject>& result)
{
    NiPointer<NiAVObject> spObject;
    m_uiRevID = 1;
    unsigned int count = m_kChildren_m_usSize;
    unsigned int i = 0;
    if (count != 0)
    {
        NiAVObject** entries = m_kChildren_m_pBase;
        do
        {
            if (child == entries[i])
            {
                if (i < m_kChildRevID_m_usSize)
                {
                    unsigned int oldRev = m_kChildRevID_m_pBase[i];
                    m_kChildRevID_m_pBase[i] = 0;
                    if (oldRev != 0)
                        --m_kChildRevID_m_usESize;
                    const unsigned int last = static_cast<unsigned short>(m_kChildRevID_m_usSize - 1);
                    if (i == last)
                        m_kChildRevID_m_usSize = last;
                }
                break;
            }
        } while (++i < count);
    }
    spObject.m_pObject = 0;
    NiNode_DetachChild_NiPointer(this, child, &spObject);

    const unsigned int active = static_cast<unsigned int>(m_iIndex);
    if (static_cast<int>(active) > -1)
    {
        if (static_cast<int>(active) >= m_kChildren_m_usSize || m_kChildren_m_pBase[active] == 0)
            m_iIndex = -1;
    }

    result = spObject;
}
