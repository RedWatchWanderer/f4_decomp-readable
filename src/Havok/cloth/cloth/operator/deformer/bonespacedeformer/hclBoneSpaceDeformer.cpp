// Functions of Havok/cloth/cloth/operator/deformer/bonespacedeformer/hclBoneSpaceDeformer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fb2580
namespace ns_hclBoneSpaceDeformer_flagVerticesWritten {
// src: PC_PDB_2019 0x141fb2580
namespace hclBufferUsage {
    enum Component {
        COMPONENT_POSITION = 0
    };
}

class hclBufferUsageTracker {
public:
    void flagVertexWritten(unsigned int bufferIndex, unsigned int vertexIndex, hclBufferUsage::Component component);
};

struct Entry4 {
    unsigned short m_vertexIndices[4];
    char m_rest[0x30 - 8];
};

struct Entry5 {
    unsigned short m_vertexIndices[5];
    char m_rest[0x30 - 10];
};

struct Entry8 {
    unsigned short m_vertexIndices[8];
    char m_rest[0x30 - 16];
};

struct Entry16 {
    unsigned short m_vertexIndices[16];
    char m_rest[0x40 - 32];
};

class hclBoneSpaceDeformer {
public:
    void flagVerticesWritten(hclBufferUsageTracker& tracker, unsigned int bufferIndex, hclBufferUsage::Component component) const;

    Entry4* m_entries4Data;
    int m_entries4Size;
    int m_entries4Cap;
    Entry5* m_entries5Data;
    int m_entries5Size;
    int m_entries5Cap;
    Entry8* m_entries8Data;
    int m_entries8Size;
    int m_entries8Cap;
    Entry16* m_entries16Data;
    int m_entries16Size;
    int m_entries16Cap;
};

void hclBoneSpaceDeformer::flagVerticesWritten(hclBufferUsageTracker& tracker, unsigned int bufferIndex, hclBufferUsage::Component component) const {
    for (int i = 0; i < m_entries4Size; ++i) {
        for (int j = 0; j < 4; ++j) {
            tracker.flagVertexWritten(bufferIndex, m_entries4Data[i].m_vertexIndices[j], component);
        }
    }
    for (int i = 0; i < m_entries5Size; ++i) {
        for (int j = 0; j < 5; ++j) {
            tracker.flagVertexWritten(bufferIndex, m_entries5Data[i].m_vertexIndices[j], component);
        }
    }
    for (int i = 0; i < m_entries8Size; ++i) {
        for (int j = 0; j < 8; ++j) {
            tracker.flagVertexWritten(bufferIndex, m_entries8Data[i].m_vertexIndices[j], component);
        }
    }
    for (int i = 0; i < m_entries16Size; ++i) {
        for (int j = 0; j < 16; ++j) {
            tracker.flagVertexWritten(bufferIndex, m_entries16Data[i].m_vertexIndices[j], component);
        }
    }
}
}   // namespace ns_hclBoneSpaceDeformer_flagVerticesWritten

// @f4 0x141fb2710
namespace ns_hclBoneSpaceDeformer_flagTransformsRead {
// src: PC_PDB_2019 0x141fb2710
namespace hclTransformSetUsage {
    enum Component {
        COMPONENT_TRANSFORM = 0
    };
}

class hclTransformSetUsageTracker {
public:
    void flagTransformRead(unsigned int transformSetIndex, unsigned int transformIndex, hclTransformSetUsage::Component component);
};

struct Entry4 {
    unsigned short m_vertexIndices[4];
    unsigned short m_transformIndices[16];
    char m_rest[0x30 - 40];
};

struct Entry5 {
    unsigned short m_vertexIndices[5];
    unsigned short m_transformIndices[15];
    char m_rest[0x30 - 40];
};

struct Entry8 {
    unsigned short m_vertexIndices[8];
    unsigned short m_transformIndices[16];
};

struct Entry16 {
    unsigned short m_vertexIndices[16];
    unsigned short m_transformIndices[16];
};

class hclBoneSpaceDeformer {
public:
    void flagTransformsRead(hclTransformSetUsageTracker& tracker, unsigned int transformSetIndex) const;

    Entry4* m_entries4Data;
    int m_entries4Size;
    int m_entries4Cap;
    Entry5* m_entries5Data;
    int m_entries5Size;
    int m_entries5Cap;
    Entry8* m_entries8Data;
    int m_entries8Size;
    int m_entries8Cap;
    Entry16* m_entries16Data;
    int m_entries16Size;
    int m_entries16Cap;
};

void hclBoneSpaceDeformer::flagTransformsRead(hclTransformSetUsageTracker& tracker, unsigned int transformSetIndex) const {
    for (int i = 0; i < m_entries4Size; ++i) {
        for (int j = 0; j < 16; ++j) {
            tracker.flagTransformRead(transformSetIndex, m_entries4Data[i].m_transformIndices[j], hclTransformSetUsage::COMPONENT_TRANSFORM);
        }
    }
    for (int i = 0; i < m_entries5Size; ++i) {
        for (int j = 0; j < 15; ++j) {
            tracker.flagTransformRead(transformSetIndex, m_entries5Data[i].m_transformIndices[j], hclTransformSetUsage::COMPONENT_TRANSFORM);
        }
    }
    for (int i = 0; i < m_entries8Size; ++i) {
        for (int j = 0; j < 16; ++j) {
            tracker.flagTransformRead(transformSetIndex, m_entries8Data[i].m_transformIndices[j], hclTransformSetUsage::COMPONENT_TRANSFORM);
        }
    }
    for (int i = 0; i < m_entries16Size; ++i) {
        for (int j = 0; j < 16; ++j) {
            tracker.flagTransformRead(transformSetIndex, m_entries16Data[i].m_transformIndices[j], hclTransformSetUsage::COMPONENT_TRANSFORM);
        }
    }
}
}   // namespace ns_hclBoneSpaceDeformer_flagTransformsRead
