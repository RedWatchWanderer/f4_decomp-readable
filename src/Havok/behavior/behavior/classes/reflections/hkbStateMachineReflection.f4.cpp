// Functions of Havok/behavior/behavior/classes/reflections/hkbStateMachineReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141de72d0
namespace ns_finishLoadedObjecthkbStateMachineTransitionInfoArray {
// Flag Havok passes while it finishes loading an object.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbStateMachine
{
public:
    class TransitionInfoArray
    {
    public:
        TransitionInfoArray(hkFinishLoadedObjectFlag flag);
    };
};

// src: PC_PDB_2019 0x141de72d0
void finishLoadedObjecthkbStateMachineTransitionInfoArray(hkbStateMachine::TransitionInfoArray* p,
                                                          bool finishing)
{
    if (p)
        new (p) hkbStateMachine::TransitionInfoArray(hkFinishLoadedObjectFlag(finishing));
}
}   // namespace ns_finishLoadedObjecthkbStateMachineTransitionInfoArray

// @f4 0x141de7360
namespace ns_finishLoadedObjecthkbStateMachineStateInfo {
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkStringPtr { public: hkStringPtr(hkFinishLoadedObjectFlag f); const char* m_stringAndFlag; };
template <class T> class hkRefPtr { public: hkRefPtr(hkFinishLoadedObjectFlag) {} T* m_pntr; };
template <class T>
class hkArray {
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class hkReferencedObject : public hkBaseObject {
public:
    hkReferencedObject(hkFinishLoadedObjectFlag) {}
    uint16_t m_memSizeAndFlags, m_referenceCount;
    uint32_t pad0c;
};
class hkbVariableBindingSet;
class hkbBindable : public hkReferencedObject {
public:
    hkbBindable(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_variableBindingSet(flag) {}
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;   // 10
    hkArray<hkbBindable*> m_cachedBindables;                // 18
    bool m_areBindablesCached;                              // 28
    bool m_hasEnableChanged;
};
class hkbStateMachine {
public:
    class StateInfo : public hkbBindable {
    public:
        StateInfo(hkFinishLoadedObjectFlag flag) : hkbBindable(flag), m_name(flag) {}
        virtual ~StateInfo();
        uint64_t m_listeners[2];      // 30
        uint64_t m_enterNotify;       // 40
        uint64_t m_exitNotify;        // 48
        uint64_t m_transitions;       // 50
        uint64_t m_generator;         // 58
        hkStringPtr m_name;           // 60
    };
};

// unnamed (anonymous) finishLoadedObject callback for hkbStateMachine::StateInfo
void finishLoadedObjecthkbStateMachineStateInfo(void* p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    ::new (p) hkbStateMachine::StateInfo(f);
}
}   // namespace ns_finishLoadedObjecthkbStateMachineStateInfo
