// Functions of Havok/behavior/custom/modifier/bslimbcycle/BSLimbCycle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "havok_base.h"

// @f4 0x141f68de0
namespace ns_BSLimbCycleModifier_ctor_void {
// src: RTTI (BSLimbCycleModifier : hkbModifier : hkbNode) and Havok's class shape. Constructor: the node part for
// node type 0x7f, modifier enabled, then an empty pointer, three empty events (id -1), an empty array
// and a cleared flag word.

class hkbNode;
void hkbNode_ctor_hkbNodeType(hkbNode* node, int nodeType) throw();   // hkbNode(hkbNodeType)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(int nodeType) { hkbNode_ctor_hkbNodeType(this, nodeType); }
    virtual ~hkbNode();

    char unk08[0x50 - 0x08];
};

// src: Havok (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(int nodeType) : hkbNode(nodeType) { m_enable = true; }

    bool m_enable;   // 50
};

// src: Havok (hkArray<T>)
template <class T>
struct hkArray
{
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (hkbEventProperty)
struct hkbEventProperty141f68de0
{
    hkbEventProperty141f68de0() : m_id(-1), m_payload(0) {}

    int32_t m_id;        // 00
    void* m_payload;     // 08
};

// src: RTTI (BSLimbCycleModifier)
class BSLimbCycleModifier : public hkbModifier
{
public:
    BSLimbCycleModifier();
    virtual ~BSLimbCycleModifier();

    void* unk58;                             // 58
    hkbEventProperty141f68de0 startEvent;    // 60
    hkbEventProperty141f68de0 middleEvent;   // 70
    hkbEventProperty141f68de0 endEvent;      // 80
    hkArray<float> cycles;         // 90
    uint16_t flags;                // a0
};

BSLimbCycleModifier::BSLimbCycleModifier() : hkbModifier(0x7f), unk58(0), flags(0)
{
}
}   // namespace ns_BSLimbCycleModifier_ctor_void

// @f4 0x141f68e60
namespace ns_BSLimbCycleModifier_ctor_hkFinishLoadedObjectFlag {
// src: RTTI (BSLimbCycleModifier : hkbModifier : hkbNode) and Havok's serialization shape: the
// hkFinishLoadedObjectFlag constructor. Rebuilds the node part (hkbNode_ctor_hkFinishLoadedObjectFlag), resets the runtime array (+0x90)
// and flag word (+0xa0), and when the object is being finished, sets the node type 0x7f (+0x43).

// src: Havok (hkFinishLoadedObjectFlag)
struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

class hkbNode;
void hkbNode_ctor_hkFinishLoadedObjectFlag(hkbNode* node, hkFinishLoadedObjectFlag flag) throw();   // hkbNode(hkFinishLoadedObjectFlag)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag) { hkbNode_ctor_hkFinishLoadedObjectFlag(this, flag); }
    virtual ~hkbNode();

    char unk08[0x43 - 0x08];
    uint8_t m_type;   // 43
    char unk44[0x50 - 0x44];
};

// src: Havok (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    bool m_enable;   // 50
};

// src: Havok (hkArray<T>)
template <class T>
struct hkArray141f68e60
{
    hkArray141f68e60() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (hkbEventProperty; the finish constructor leaves it as loaded)
struct hkbEventProperty141f68e60
{
    hkbEventProperty141f68e60(hkFinishLoadedObjectFlag flag) {}

    int32_t m_id;        // 00
    void* m_payload;     // 08
};

// src: RTTI (BSLimbCycleModifier)
class BSLimbCycleModifier : public hkbModifier
{
public:
    BSLimbCycleModifier(hkFinishLoadedObjectFlag flag);
    virtual ~BSLimbCycleModifier();

    void* unk58;                             // 58
    hkbEventProperty141f68e60 startEvent;    // 60
    hkbEventProperty141f68e60 middleEvent;   // 70
    hkbEventProperty141f68e60 endEvent;      // 80
    hkArray141f68e60<float> cycles;          // 90
    uint16_t flags;                          // a0
};

BSLimbCycleModifier::BSLimbCycleModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag), startEvent(flag), middleEvent(flag), endEvent(flag), flags(0)
{
    if (flag.m_finishing)
        m_type = 0x7f;
}
}   // namespace ns_BSLimbCycleModifier_ctor_hkFinishLoadedObjectFlag
