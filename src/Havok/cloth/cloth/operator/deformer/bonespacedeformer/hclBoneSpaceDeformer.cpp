// Functions of Havok/cloth/cloth/operator/deformer/bonespacedeformer/hclBoneSpaceDeformer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hclBufferUsageTracker.h"
#include "types/hclTransformSetUsageTracker.h"

// @f4 0x141fb2580  Havok/cloth/cloth/operator/deformer/bonespacedeformer/hclBoneSpaceDeformer.cpp:24
namespace ns_hclBoneSpaceDeformer_flagVerticesWritten {
// src: PC_PDB_2019 0x141fb2580
namespace hclBufferUsage {
    enum Component {
        COMPONENT_POSITION = 0
    };
}


struct FourBlendEntryBlock {
    unsigned short m_vertexIndices[4];
    char m_rest[0x30 - 8];
};

struct ThreeBlendEntryBlock {
    unsigned short m_vertexIndices[5];
    char m_rest[0x30 - 10];
};

struct TwoBlendEntryBlock {
    unsigned short m_vertexIndices[8];
    char m_boneIndices[0x30 - 16];
};

struct OneBlendEntryBlock {
    unsigned short m_vertexIndices[16];
    char m_boneIndices[0x40 - 32];
};

class hclBoneSpaceDeformer {
public:
    void flagVerticesWritten(hclBufferUsageTracker& tracker, unsigned int bufferIndex, hclBufferUsage::Component component) const;

    FourBlendEntryBlock* m_fourBlendEntries_m_data;
    int m_fourBlendEntries_m_size;
    int m_fourBlendEntries_m_capacityAndFlags;
    ThreeBlendEntryBlock* m_threeBlendEntries_m_data;
    int m_threeBlendEntries_m_size;
    int m_threeBlendEntries_m_capacityAndFlags;
    TwoBlendEntryBlock* m_twoBlendEntries_m_data;
    int m_twoBlendEntries_m_size;
    int m_twoBlendEntries_m_capacityAndFlags;
    OneBlendEntryBlock* m_oneBlendEntries_m_data;
    int m_oneBlendEntries_m_size;
    int m_oneBlendEntries_m_capacityAndFlags;
};

void hclBoneSpaceDeformer::flagVerticesWritten(hclBufferUsageTracker& tracker, unsigned int bufferIndex, hclBufferUsage::Component component) const {
    for (int i = 0; i < m_fourBlendEntries_m_size; ++i) {
        for (int j = 0; j < 4; ++j) {
            tracker.flagVertexWritten(bufferIndex, m_fourBlendEntries_m_data[i].m_vertexIndices[j], component);
        }
    }
    for (int i = 0; i < m_threeBlendEntries_m_size; ++i) {
        for (int j = 0; j < 5; ++j) {
            tracker.flagVertexWritten(bufferIndex, m_threeBlendEntries_m_data[i].m_vertexIndices[j], component);
        }
    }
    for (int i = 0; i < m_twoBlendEntries_m_size; ++i) {
        for (int j = 0; j < 8; ++j) {
            tracker.flagVertexWritten(bufferIndex, m_twoBlendEntries_m_data[i].m_vertexIndices[j], component);
        }
    }
    for (int i = 0; i < m_oneBlendEntries_m_size; ++i) {
        for (int j = 0; j < 16; ++j) {
            tracker.flagVertexWritten(bufferIndex, m_oneBlendEntries_m_data[i].m_vertexIndices[j], component);
        }
    }
}
}   // namespace ns_hclBoneSpaceDeformer_flagVerticesWritten

// @f4 0x141fb2710  Havok/cloth/cloth/operator/deformer/bonespacedeformer/hclBoneSpaceDeformer.cpp:76
namespace ns_hclBoneSpaceDeformer_flagTransformsRead {
// src: PC_PDB_2019 0x141fb2710
namespace hclTransformSetUsage {
    enum Component {
        COMPONENT_TRANSFORM = 0
    };
}


struct FourBlendEntryBlock {
    unsigned short m_vertexIndices[4];
    unsigned short m_boneIndices[16];
    char m_padding[0x30 - 40];
};

struct ThreeBlendEntryBlock {
    unsigned short m_vertexIndices[5];
    unsigned short m_boneIndices[15];
    char m_padding[0x30 - 40];
};

struct TwoBlendEntryBlock {
    unsigned short m_vertexIndices[8];
    unsigned short m_boneIndices[16];
};

struct OneBlendEntryBlock {
    unsigned short m_vertexIndices[16];
    unsigned short m_boneIndices[16];
};

class hclBoneSpaceDeformer {
public:
    void flagTransformsRead(hclTransformSetUsageTracker& tracker, unsigned int transformSetIndex) const;

    FourBlendEntryBlock* m_fourBlendEntries_m_data;
    int m_fourBlendEntries_m_size;
    int m_fourBlendEntries_m_capacityAndFlags;
    ThreeBlendEntryBlock* m_threeBlendEntries_m_data;
    int m_threeBlendEntries_m_size;
    int m_threeBlendEntries_m_capacityAndFlags;
    TwoBlendEntryBlock* m_twoBlendEntries_m_data;
    int m_twoBlendEntries_m_size;
    int m_twoBlendEntries_m_capacityAndFlags;
    OneBlendEntryBlock* m_oneBlendEntries_m_data;
    int m_oneBlendEntries_m_size;
    int m_oneBlendEntries_m_capacityAndFlags;
};

void hclBoneSpaceDeformer::flagTransformsRead(hclTransformSetUsageTracker& tracker, unsigned int tsetIndex) const {
    for (int i = 0; i < m_fourBlendEntries_m_size; ++i) {
        for (int j = 0; j < 16; ++j) {
            tracker.flagTransformRead(tsetIndex, m_fourBlendEntries_m_data[i].m_boneIndices[j], hclTransformSetUsage::COMPONENT_TRANSFORM);
        }
    }
    for (int i = 0; i < m_threeBlendEntries_m_size; ++i) {
        for (int j = 0; j < 15; ++j) {
            tracker.flagTransformRead(tsetIndex, m_threeBlendEntries_m_data[i].m_boneIndices[j], hclTransformSetUsage::COMPONENT_TRANSFORM);
        }
    }
    for (int i = 0; i < m_twoBlendEntries_m_size; ++i) {
        for (int j = 0; j < 16; ++j) {
            tracker.flagTransformRead(tsetIndex, m_twoBlendEntries_m_data[i].m_boneIndices[j], hclTransformSetUsage::COMPONENT_TRANSFORM);
        }
    }
    for (int i = 0; i < m_oneBlendEntries_m_size; ++i) {
        for (int j = 0; j < 16; ++j) {
            tracker.flagTransformRead(tsetIndex, m_oneBlendEntries_m_data[i].m_boneIndices[j], hclTransformSetUsage::COMPONENT_TRANSFORM);
        }
    }
}
}   // namespace ns_hclBoneSpaceDeformer_flagTransformsRead
