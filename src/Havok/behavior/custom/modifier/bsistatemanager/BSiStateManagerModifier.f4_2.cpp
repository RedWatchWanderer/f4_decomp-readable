// Functions of Havok/behavior/custom/modifier/bsistatemanager/BSiStateManagerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141f68130
namespace ns_BSIStateManagerModifier_ctor_BSIStateManagerModifier {
class hkbNodeInfo;
class hkbNode {
public:
    virtual ~hkbNode();
    unsigned char bindableState[40];
    uint64_t m_userData;
    hkStringPtr m_name;
    unsigned short m_id;
    signed char m_cloneState;
    unsigned char m_type;
    hkbNodeInfo* m_nodeInfo;
protected: hkbNode(const hkbNode&);
};
class hkbModifier : public hkbNode {
public:
    hkbModifier(const hkbModifier& m):hkbNode(m),m_enable(m.m_enable){}
    virtual ~hkbModifier();
    hkBool m_enable;
};
class __declspec(novtable) hkbStateListener : public hkReferencedObject {};
class hkbGenerator;
class BSIStateManagerModifier : public hkbModifier {
public:
    struct BSiStateData { hkbGenerator* m_pStateMachine;int m_StateID,m_iStateToSetAs; };
    class BSIStateManagerStateListener : public hkbStateListener {
    public:
        BSIStateManagerStateListener():m_pStateManager(0){}
        virtual ~BSIStateManagerStateListener();
        BSIStateManagerModifier* m_pStateManager;
    };
    virtual ~BSIStateManagerModifier();
    int m_iStateVar;
    hkArray<BSiStateData,hkContainerHeapAllocator> m_stateData;
    BSIStateManagerStateListener m_myStateListener;
protected:
    BSIStateManagerModifier(const BSIStateManagerModifier& arToCopy);
};
// src: PC_PDB_2019 0x141f68130
BSIStateManagerModifier::BSIStateManagerModifier(const BSIStateManagerModifier& arToCopy):hkbModifier(arToCopy),m_iStateVar(arToCopy.m_iStateVar),m_stateData() {
    m_myStateListener.m_pStateManager=this;
    m_stateData=arToCopy.m_stateData;
    m_userData|=3;
}

}   // namespace ns_BSIStateManagerModifier_ctor_BSIStateManagerModifier
