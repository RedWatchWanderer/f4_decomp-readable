// Functions of Havok/behavior/utilities/generator/animatedskeleton/hkbAnimatedSkeletonGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141f430b0
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbAnimatedSkeletonGenerator_generate {
#define g_vectorfConstants g_vectorfConstants_2

extern unsigned long hkMonitorStream_m_instance;
extern const char string_92[];
struct hkMonitorStream {
    struct TimerCommand {
        const char *name;
        unsigned ticks;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->name = name;
            entry->ticks = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

class hkbContext;
class hkaSkeleton {
public:
  char referencePoseAndFloats[88];
  hkArray<hkStringPtr> m_floatSlots;
};
class hkaAnimatedSkeleton {
public:
  struct Operations {
    void *controlMethods[5];
    void (*sampleAndCombineAnimations)(hkaAnimatedSkeleton *,hkQsTransformf *,float *);
  } *methods;
  char animationControls[40];
  const hkaSkeleton *m_skeleton;
};
class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity,m_numData,m_dataOffset,m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags,m_type;
  };
  struct Tracks {
    int m_numBytes,m_numTracks;
    char masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  } *m_tracks;
  bool hasTrack(int id) const {
    return m_tracks->m_numTracks>id && !(m_tracks->m_trackHeaders[id].m_flags&16);
  }
  hkQsTransformf *transforms(int id) {
    return reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(m_tracks)+m_tracks->m_trackHeaders[id].m_dataOffset);
  }
  int getNumPoseLocal() const {return m_tracks->m_trackHeaders[2].m_numData;}
};
class hkbAnimatedSkeletonGenerator {
  char generatorState[128];
  hkRefPtr<hkaAnimatedSkeleton> m_animatedSkeleton;
public:
  virtual void generate(const hkbContext&,const hkbGeneratorOutput **,hkbGeneratorOutput&,float) const;
};
// src: PC_PDB_2019 0x141f430b0
void hkbAnimatedSkeletonGenerator::generate(const hkbContext& context,const hkbGeneratorOutput **activeChildrenOutput,hkbGeneratorOutput &output,float timeOffset) const {
  output.transforms(0)->setIdentity();
  if ((output.hasTrack(2)?output.getNumPoseLocal():0)>0) {
    hkMonitorStream::getInstance().timer("TthkbAnimatedSkeletonGenerator::generate");
    hkLocalArray<float> tmpFloatSlots(m_animatedSkeleton->m_skeleton->m_floatSlots.getSize());
    tmpFloatSlots.setSize(m_animatedSkeleton->m_skeleton->m_floatSlots.getSize());
    m_animatedSkeleton->methods->sampleAndCombineAnimations(m_animatedSkeleton,output.transforms(2),tmpFloatSlots.begin());
    int count=output.hasTrack(2)?output.getNumPoseLocal()+1:0;
    float *weights=reinterpret_cast<float*>(output.transforms(2)+output.getNumPoseLocal());
    for (int i=0;i<count;++i) weights[i]=1.0f;
    output.m_tracks->m_trackHeaders[2].m_onFraction=1.0f;
    hkMonitorStream::getInstance().timer(string_92);
  }
  output.m_tracks->m_trackHeaders[0].m_onFraction=1.0f;
  if (output.hasTrack(1)) {
    output.transforms(1)->setIdentity();
    output.m_tracks->m_trackHeaders[1].m_onFraction=1.0f;
  }
}
}   // namespace ns_hkbAnimatedSkeletonGenerator_generate
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f43560
namespace ns_hkbAnimatedSkeletonGenerator_dtor {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable volatile long m_refCountWord;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};
class hkaAnimatedSkeleton : public hkReferencedObject {};
class hkbGenerator {
public:
    virtual ~hkbGenerator();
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
};
class __declspec(novtable) hkbAnimatedSkeletonGenerator : public hkbGenerator {
public:
    virtual ~hkbAnimatedSkeletonGenerator();
    hkRefPtr<hkaAnimatedSkeleton> m_animatedSkeleton;   // 88
};

// src: PC_PDB_2019 0x141f43560
hkbAnimatedSkeletonGenerator::~hkbAnimatedSkeletonGenerator() {
}
}   // namespace ns_hkbAnimatedSkeletonGenerator_dtor
