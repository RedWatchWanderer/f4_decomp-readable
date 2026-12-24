// Functions of Havok/behavior/custom/modifier/bsistatemanager/BSiStateManagerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f67dc0
namespace ns_BSIStateManagerModifier_dtor {
class hkMemoryAllocator {
public:
    virtual void f0() throw();
    virtual void f1() throw();
    virtual void f2() throw();
    virtual void f3() throw();
    virtual void bufFree(void* p, int32_t numBytes) throw();
};
struct hkContainerHeapAllocator;
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
static inline hkMemoryAllocator& ContainerHeap() throw() {
    return *(hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc;
}

template <class T>
class hkArray {
public:
    T* data;
    int32_t size;
    int32_t capacityAndFlags;

    hkArray() : data(0), size(0), capacityAndFlags(0x80000000) {}
    ~hkArray() {
        size = 0;
        if (capacityAndFlags >= 0) {
            ContainerHeap().bufFree(data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

struct hkVector4 {
    float x;
    float y;
    float z;
    float w;
};

class hkbModifier_hkbNode_dtor {
public:
    virtual ~hkbModifier_hkbNode_dtor();
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
};

class BSIStateManagerModifier : public hkbModifier_hkbNode_dtor {
public:
    virtual ~BSIStateManagerModifier();
    hkArray<hkVector4> states;
    hkBaseObject tracker;
};

// src: RTTI (vtable name stored first)
BSIStateManagerModifier::~BSIStateManagerModifier()
{
}
}   // namespace ns_BSIStateManagerModifier_dtor

// @f4 0x141f67e80
namespace ns_BSIStateManagerModifier_isValid {
// Havok behavior: a state manager modifier is valid when it lists at least two states, each naming a set state
// machine node and a state that machine has.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

// src: Havok (class name)
struct hkContainerTempAllocator {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};

// src: Havok (class name)
template <class T, class Allocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,          // src: Havok
        DONT_DEALLOCATE_FLAG = 0x80000000    // src: Havok
    };

    ~hkArray() { clearAndDeallocate(); }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get().bufFree(m_data, getCapacity() * int(sizeof(T)));
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
template <class T, unsigned N, class Allocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    hkInplaceArray()
    {
        this->m_data = m_storage;
        this->m_size = 0;
        this->m_capacityAndFlags = N | hkArray<T, Allocator>::DONT_DEALLOCATE_FLAG;
    }

    T m_storage[N];
};

// src: Havok (class name)
class hkStringBuf {
public:
    hkStringBuf()
    {
        m_string.m_size = 1;
        m_string.m_data[0] = 0;
    }

    const char* cString() const { return m_string.m_data; }  // src: Havok

    // src: PC_PDB_2019 0x14175c1a0
    void printf(const char* format, ...);

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;  // src: Havok
};

// src: PC_PDB_2019 (class name)
class hkStringPtr {
public:
    // src: PC_PDB_2019 0x1414b01e0
    hkStringPtr& operator=(const char* string);

    const char* m_stringAndFlag;  // src: Havok
};

// src: PC_PDB_2019 (class name)
class hkbCharacter;

// src: PC_PDB_2019 (class name)
class hkbStateMachine {
public:
    // src: PC_PDB_2019 0x14189bb90
    int getStateIndex(int stateId) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
    uint8_t unk41;
    uint8_t unk42;
    uint8_t m_type;  // src: Havok (the node type; 8 is a state machine)
};

extern const char str_Not_enough_states_set_up_in_manager_shou[];
extern const char str_Generator_set_at_array_index_d_is_not_ac[];
extern const char str_The_State_machine_ID_inside_array_index[];

// src: PC_PDB_2019 (class name)
class BSIStateManagerModifier {
public:
    // One managed state.  src: reasoned name
    struct StateData {
        hkbStateMachine* pStateMachine;  // src: reasoned name
        int stateID;                     // src: reasoned name
        int unk0C;
    };

    // src: PC_PDB_2019 0x141f67e80
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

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
    StateData* stateData;  // src: reasoned name
    int numStates;         // src: reasoned name
};

// src: PC_PDB_2019 0x141f67e80
bool BSIStateManagerModifier::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
    if (numStates < 2) {
        errorString = str_Not_enough_states_set_up_in_manager_shou;
        return false;
    }

    bool valid = true;
    for (int i = 0; valid && i < numStates; i++) {
        valid = false;
        const hkbStateMachine* stateMachine = stateData[i].pStateMachine;
        if (!stateMachine) {
            hkStringBuf error;
            error.printf("State machine at array index %d is not set", i);
            errorString = error.cString();
        } else if (stateMachine->m_type != 8) {
            hkStringBuf error;
            error.printf(str_Generator_set_at_array_index_d_is_not_ac, i);
            errorString = error.cString();
        } else if (stateMachine->getStateIndex(stateData[i].stateID) == -1) {
            hkStringBuf error;
            error.printf(str_The_State_machine_ID_inside_array_index, i);
            errorString = error.cString();
        } else {
            valid = true;
        }
    }
    return valid;
}
}   // namespace ns_BSIStateManagerModifier_isValid

// @f4 0x141f68130
namespace ns_BSIStateManagerModifier_ctor_2 {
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

}   // namespace ns_BSIStateManagerModifier_ctor_2
