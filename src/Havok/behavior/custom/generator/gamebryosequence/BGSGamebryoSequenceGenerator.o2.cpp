// Functions of Havok/behavior/custom/generator/gamebryosequence/BGSGamebryoSequenceGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include <cstring>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14171d6d0
namespace ns_BGSGamebryoSequenceTrigger_ctor_void {
struct LumHandle {
    uint32_t field0;
    uint32_t field4;
    uint32_t field8;
    uint32_t fieldC;
    uint64_t field10;
};
LumHandle* BGSGamebryoSequenceTrigger_ctor_void(LumHandle* handle) {
    memset(&handle->field0, 0, 4);
    handle->field10 = 0;
    handle->field8 = 0xffffffff;
    return handle;
}
}   // namespace ns_BGSGamebryoSequenceTrigger_ctor_void

// @f4 0x14171d6f0
namespace ns_BGSGamebryoSequenceTrigger_ctor_float_int {
// src: PC_PDB_2019 0x14171d6f0  BGSGamebryoSequenceTrigger::BGSGamebryoSequenceTrigger(float afTime, int aiEventID)
struct hkbEventBase { int m_iEventId; int m_pad; void* m_pEvent; };
struct hkbEventProperty : hkbEventBase { hkbEventProperty(int id) { m_iEventId = id; m_pEvent = 0; } };
struct BGSGamebryoSequenceTrigger {
    float m_fTime;
    hkbEventProperty m_Event;
    BGSGamebryoSequenceTrigger(float afTime, int aiEventID);
};
BGSGamebryoSequenceTrigger::BGSGamebryoSequenceTrigger(float afTime, int aiEventID)
    : m_fTime(afTime), m_Event(aiEventID) {}
}   // namespace ns_BGSGamebryoSequenceTrigger_ctor_float_int

// @f4 0x14171d840
namespace ns_BGSGamebryoSequenceTrigger_ctor_BGSGamebryoSequenceTrigger {
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    uint16_t MemSize() const { return ((const uint16_t*)&memSizeAndRefCount)[1]; }

    void addReference() {
        if (MemSize()) {
            uint32_t old;
            uint32_t value;
            do {
                old = memSizeAndRefCount;
                value = (old & 0xffff0000) | ((old + 1) & 0xffff);
            } while ((uint32_t)_InterlockedCompareExchange((long*)&memSizeAndRefCount, value, old) != old);
        }
    }
    void removeReference() {
        if (MemSize()) {
            uint32_t old;
            uint32_t value;
            do {
                old = memSizeAndRefCount;
                value = (old & 0xffff0000) | ((old - 1) & 0xffff);
            } while ((uint32_t)_InterlockedCompareExchange((long*)&memSizeAndRefCount, value, old) != old);
            if ((uint16_t)value == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t memSizeAndRefCount;
};

struct RefSlot {
    uint32_t key;
    uint32_t pad04;
    uint32_t extra;
    uint32_t pad0c;
    hkReferencedObject* object;
};

RefSlot* BGSGamebryoSequenceTrigger_ctor_BGSGamebryoSequenceTrigger(RefSlot* self, const RefSlot* src)
{
    self->key = src->key;
    self->extra = src->extra;
    self->object = 0;
    hkReferencedObject* obj = src->object;
    if (obj) {
        obj->addReference();
    }
    hkReferencedObject* old = self->object;
    if (old) {
        old->removeReference();
    }
    self->object = obj;
    return self;
}
}   // namespace ns_BGSGamebryoSequenceTrigger_ctor_BGSGamebryoSequenceTrigger

// @f4 0x14171d8e0
namespace ns_BGSGamebryoSequenceGenerator_ctor_void {
// src: RTTI (BGSGamebryoSequenceGenerator : hkbGenerator : hkbNode) and Havok's class shape. Constructor: the
// generator part for node type 0xf, the sequence part (+0x88, stored before the final vtable, so it is a base),
// then the playback defaults: not looping, rate 1, no events, an empty array, start time -FLT_MAX, and the node
// flags at +0x30 cleared.

class hkbNode;
void hkbNode_ctor_hkbNodeType(hkbNode* node, int nodeType) throw();   // hkbNode(hkbNodeType)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(int nodeType) { hkbNode_ctor_hkbNodeType(this, nodeType); }
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t flags;   // 30
    char unk38[0x50 - 0x38];
};

struct Member
{
    Member() { hkbGeneratorPartitionInfo_ctor_void(); }
    void hkbGeneratorPartitionInfo_ctor_void() throw();

    char unk00[0x28];
};

// src: Havok (hkbGenerator)
class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(int nodeType) : hkbNode(nodeType), unk78(0) { flags |= 1; }
    virtual ~hkbGenerator();

    Member unk50;          // 50
    void* unk78;                    // 78
};

struct SequenceData
{
    SequenceData() : sequence(0) {}

    char unk80[0x88 - 0x80];
    void* sequence;   // 88
};

// src: Havok (hkArray<T>)
template <class T>
struct hkArray14171d8e0
{
    hkArray14171d8e0() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct Playback
{
    Playback() : looping(false), rate(1.0f), active(false), eventIndex(0) {}

    bool looping;                        // 00
    float rate;                          // 04
    bool active;                         // 08
    int32_t eventIndex;                  // 0c
};

struct Timing
{
    Timing() : startTime(-3.402823466e+38f), unkB4(false), unkB5(true) {}

    float startTime;                     // 00
    bool unkB4;                          // 04
    bool unkB5;                          // 05
};

// src: RTTI (BGSGamebryoSequenceGenerator)
class BGSGamebryoSequenceGenerator : public hkbGenerator, public SequenceData
{
public:
    BGSGamebryoSequenceGenerator();
    virtual ~BGSGamebryoSequenceGenerator();

    Playback playback;          // 90
    hkArray14171d8e0<void*> events;      // a0
    Timing timing;              // b0
};

BGSGamebryoSequenceGenerator::BGSGamebryoSequenceGenerator()
    : hkbGenerator(0xf)
{
    flags = 0;
}
}   // namespace ns_BGSGamebryoSequenceGenerator_ctor_void

// @f4 0x14171db00
namespace ns_BGSGamebryoSequenceGenerator_generate {
extern hkVector4f g_vectorfConstants_2_m128_f32_0;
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

// stand-in: hkbGeneratorOutput
class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags, m_type;
  };
  struct Tracks {
    int m_numBytes, m_numTracks;
    char masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  } *m_tracks;
  bool m_deleteTracks;

  bool hasTrack(int id) const {
    return m_tracks->m_numTracks > id && !(m_tracks->m_trackHeaders[id].m_flags & 16);
  }
  int getNumPoseLocal() const {
    if (hasTrack(2)) return m_tracks->m_trackHeaders[2].m_numData;
    return 0;
  }
  int getNumBoneWeights() const {
    if (hasTrack(2)) return m_tracks->m_trackHeaders[2].m_numData + 1;
    return 0;
  }
  const hkQsTransformf &getWorldFromModel() const {
    return *reinterpret_cast<const hkQsTransformf *>((&m_tracks->m_trackHeaders[0].m_dataOffset)[0] + reinterpret_cast<const char *>(m_tracks));
  }
  hkQsTransformf &accessWorldFromModel() {
    return *reinterpret_cast<hkQsTransformf *>((&m_tracks->m_trackHeaders[0].m_dataOffset)[0] + reinterpret_cast<char *>(m_tracks));
  }
  __forceinline void clearPoseData() {
    if (hasTrack(2)) {
      const int numPoseLocal = getNumPoseLocal();
      char *base = reinterpret_cast<char *>(m_tracks);
      hkQsTransformf *poseLocal = reinterpret_cast<hkQsTransformf *>(base + m_tracks->m_trackHeaders[2].m_dataOffset);
      hkString::memSet16(poseLocal, &g_vectorfConstants_2_m128_f32_0, (sizeof(hkQsTransformf) * numPoseLocal) >> 4);

      const int numBoneWeights = getNumBoneWeights();
      float *boneWeights = reinterpret_cast<float *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[2].m_dataOffset
          + m_tracks->m_trackHeaders[2].m_numData * sizeof(hkQsTransformf));
      hkString::memSet4(boneWeights, 0, (sizeof(float) * numBoneWeights) >> 2);
    }
  }
};


class hkbCharacter {
public:
  char m_state[0x30];
  hkbGeneratorOutput *m_generatorOutput;
  hkbGeneratorOutput *getGeneratorOutput() const { return m_generatorOutput; }
};

class hkbContext {
public:
  hkbCharacter *m_character;
};

class BGSGamebryoSequenceGenerator {
public:
  virtual void generate(const hkbContext &context, const hkbGeneratorOutput **activeChildrenOutput, hkbGeneratorOutput &output,
                        hkReal timeOffset) const;
};

// src: PC_PDB_2019 0x14171db00
void BGSGamebryoSequenceGenerator::generate(const hkbContext &context, const hkbGeneratorOutput **activeChildrenOutput,
                                            hkbGeneratorOutput &output, hkReal timeOffset) const
{
  hkMonitorStream::getInstance().timer("TtBGSGamebryoSequenceGenerator::generate");
  output.accessWorldFromModel() = context.m_character->getGeneratorOutput()->getWorldFromModel();
  output.m_tracks->m_trackHeaders[0].m_onFraction = 1.0f;
  output.clearPoseData();
  hkMonitorStream::getInstance().timer(string_92);
}
}   // namespace ns_BGSGamebryoSequenceGenerator_generate

// @f4 0x14171dc80
namespace ns_BGSGamebryoSequenceGenerator_activate {
// src: reasoned layout: a counter at +0xb0 and a flag at +0xb4
struct State {
    char unk000[0xb0];
    unsigned int count;  // b0
    bool dirty;          // b4
};

// src: reasoned; clears the counter and marks the state dirty. Name unknown.
void BGSGamebryoSequenceGenerator_activate(State* state)
{
    state->count = 0;
    state->dirty = true;
}
}   // namespace ns_BGSGamebryoSequenceGenerator_activate

// @f4 0x14171df90
namespace ns_BGSGamebryoSequenceGenerator_deactivate {
class hkReferencedObject  // src: RTTI (Havok)
{
public:
	virtual ~hkReferencedObject();
	virtual const void* getClassType() const;
	virtual void calcContentStatistics() const;
	virtual void deleteThisReferencedObject() const;  // 18

	void removeReference() const
	{
		if (memSizeAndFlags != 0) {
			long oldValue;
			long newValue;
			do {
				oldValue = *reinterpret_cast<const long*>(&memSizeAndFlags - 1);
				newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
			} while (_InterlockedCompareExchange(const_cast<long*>(reinterpret_cast<const long*>(&memSizeAndFlags - 1)), newValue, oldValue) != oldValue);
			if ((newValue & 0xFFFF) == 0)
				deleteThisReferencedObject();
		}
	}

	uint16_t referenceCount;   // 08
	uint16_t memSizeAndFlags;  // 0A
};

template <class T>
class hkRefPtr
{
public:
	~hkRefPtr()
	{
		if (pntr)
			pntr->removeReference();
		pntr = 0;
	}

	T* pntr;
};

struct SequenceEntry
{
	uint64_t                     unk00;     // 00
	uint64_t                     unk08;     // 08
	hkRefPtr<hkReferencedObject> sequence;  // 10
};

template <class T>
inline void DestructArray(T* a_data, int a_count)
{
	for (int i = a_count - 1; i >= 0; --i)
		a_data[i].~T();
}

struct GeneratorObserver
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void OnReset(void* a_generator);  // 10
};

extern GeneratorObserver* IGamebryoSequenceGeneratorHolderSingleton_pInstance;

class SequenceGenerator
{
public:
	void BGSGamebryoSequenceGenerator_deactivate();

	uint8_t        unk00[0xA0];
	SequenceEntry* entries;           // A0
	int32_t        size;              // A8
	int32_t        capacityAndFlags;  // AC
	struct State
	{
		void Reset()
		{
			elapsed = -3.402823466e+38f;
			active = false;
		}

		float elapsed;  // 00
		bool  active;   // 04
	};
	State          state;             // B0
};

void SequenceGenerator::BGSGamebryoSequenceGenerator_deactivate()
{
	state.Reset();
	SequenceEntry* data = entries;
	int count = size;
	for (int i = count - 1; i >= 0; --i)
		data[i].~SequenceEntry();
	size = 0;
	if (IGamebryoSequenceGeneratorHolderSingleton_pInstance)
		IGamebryoSequenceGeneratorHolderSingleton_pInstance->OnReset(this);
}
}   // namespace ns_BGSGamebryoSequenceGenerator_deactivate
