// Functions of Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x142002190
namespace ns_hkMeshVertexBufferUtil_isContiguous {
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  explicit __forceinline hkLocalArray(int count) : m_initialCapacity(count) {
    this->m_data = count ? hkAllocateStack<T>(count) : 0;
    this->m_capacityAndFlags = count | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
extern const unsigned char hkVertexFormat_s_dataTypeToSize[];
class hkVertexFormat {
public:
    struct Element {
        unsigned char m_dataType, m_numValues, m_usage, m_subUsage, m_flags, m_pad[3];
        int alignedSize() const {
            int size = m_dataType == 8 ? 4 : hkVertexFormat_s_dataTypeToSize[m_dataType]*m_numValues;
            return (size+3)&~3;
        }
    };
};
class hkMeshVertexBuffer {
public:
    struct LockedVertices {
        struct Buffer {
            void *m_start;
            int m_stride;
            hkVertexFormat::Element m_element;
        } m_buffers[32];
        int m_numBuffers, m_numVertices;
        hkBool m_isInterleaved;
    };
};
typedef hkMeshVertexBuffer::LockedVertices LockedVertices;
typedef LockedVertices::Buffer Buffer;
extern bool hkMeshVertexBufferUtil_orderBuffers(const Buffer &,const Buffer &);
extern void hkAlgorithm_quickSortRecursive_hkMeshVertexBufferUtil(Buffer *,int,int,bool (*)(const Buffer &,const Buffer &));
extern void hkString_memCpy(void *,const void *,int);
class hkMeshVertexBufferUtil {
public:
    static hkBool isContiguous(const LockedVertices &,void **,int &);
};
// src: PC_PDB_2019 0x142002190
hkBool hkMeshVertexBufferUtil::isContiguous(const LockedVertices &lockedVertices,void **startOut,int &dataSize) {
    const int count=lockedVertices.m_numBuffers;
    if (count<=0) return false;
    if (count==1) {
        *startOut=lockedVertices.m_buffers[0].m_start;
        dataSize=lockedVertices.m_buffers[0].m_element.alignedSize();
        return true;
    }
    hkLocalArray<Buffer> sorted(count);
    hkString_memCpy(sorted.begin(),lockedVertices.m_buffers,count*sizeof(Buffer));
    if (count>1) hkAlgorithm_quickSortRecursive_hkMeshVertexBufferUtil(sorted.begin(),0,count-1,hkMeshVertexBufferUtil_orderBuffers);
    char *start=static_cast<char *>(sorted[0].m_start);
    char *cursor=start;
    for (int i=0; i<count; ++i) {
        const Buffer &b=lockedVertices.m_buffers[i];
        if (b.m_start!=cursor) return false;
        cursor+=b.m_element.alignedSize();
    }
    dataSize=static_cast<int>(cursor-start);
    *startOut=start;
    return true;
}
}   // namespace ns_hkMeshVertexBufferUtil_isContiguous
