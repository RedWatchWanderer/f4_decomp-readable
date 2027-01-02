// Functions of Havok/behavior/custom/generator/bsistatetagging/BSiStateTaggingGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/hkbGeneratorPartitionInfo.h"

// @f4 0x14171c4e0  Havok/behavior/custom/generator/bsistatetagging/BSiStateTaggingGenerator.cpp:36
// src: PDB 1.10.155
enum hkbNodeType {
    HKB_NODE_TYPE_BS_ISTATE_TAGGING_GENERATOR = 0x14
};

// src: RTTI
class hkbNode {
public:
    virtual ~hkbNode();
    hkbNode(hkbNodeType type);

    unsigned char reserved[0x28];   // 0x08
    uint64_t m_userData;                 // 0x30
    unsigned char reserved2[0x18];  // 0x38
};


// src: RTTI
class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode {
public:
    hkbGenerator(hkbNodeType type) : hkbNode(type) {
        m_syncInfo = 0;
        m_userData |= 1;
    }

    hkbGeneratorPartitionInfo m_partitionInfo;  // 0x50
    hkbGeneratorSyncInfo* m_syncInfo;                          // 0x78
};

// src: PDB 1.10.155
class BSiStateTaggingGenerator : public hkbGenerator {
public:
    BSiStateTaggingGenerator();

    unsigned char reserved[0x10];  // 0x80
    hkbGenerator* m_pDefaultGenerator;                  // 0x90
    void* stateB;                  // 0x98
};

BSiStateTaggingGenerator::BSiStateTaggingGenerator()
    : hkbGenerator(HKB_NODE_TYPE_BS_ISTATE_TAGGING_GENERATOR) {
    m_pDefaultGenerator = 0;
    stateB = 0;
}
