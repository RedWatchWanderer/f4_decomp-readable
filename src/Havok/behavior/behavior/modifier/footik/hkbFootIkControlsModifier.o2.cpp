// Functions of Havok/behavior/behavior/modifier/footik/hkbFootIkControlsModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141ed7a00
namespace ns_hkbFootIkControlsModifier_activate {
struct Source
{
    uint64_t unk00;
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
    void* unk58;
};

struct Result
{
    void* data;
    uint32_t count;
};

Result* hkbFootIkDriver_getInternalLegData(void* object);
void hkbFootIkControlsModifierUtils_setLegOutputProperties(void* dest, void* data, uint32_t count);

void hkbFootIkControlsModifier_activate(void* dest, Source** source)
{
    void* object = (*source)->unk58;
    if (object)
    {
        Result* result = hkbFootIkDriver_getInternalLegData(object);
        hkbFootIkControlsModifierUtils_setLegOutputProperties(dest, result->data, result->count);
    }
}
}   // namespace ns_hkbFootIkControlsModifier_activate

// @f4 0x141ed7a40
namespace ns_hkbFootIkControlsModifier_update {
class hkbNode {
public:
  virtual ~hkbNode();
  char m_nodeState[0x48];
};
class hkbSymbolIdMap : public hkReferencedObject {
public:
  virtual int getExternalId(int) const;
};
class hkbBehaviorGraph {
public:
  char m_graphData[240];
  hkbSymbolIdMap *m_eventIdMap;
  char m_runtimeData[191];
  hkbNode *getNodeTemplate(const hkbNode *) const;
};
class hkbEventPayload : public hkReferencedObject {};
class hkbEvent {
public:
  int m_id;
  hkbEventPayload *m_payload;
  hkbNode *m_sender;
};
class hkbEventProperty {
public:
  int m_id;
  hkbEventPayload *m_payload;
};
class hkbEventQueue {
public:
  void enqueue(const hkbEvent &);
};
extern void hkQueue_hkbEvent_enqueue(void *, const hkbEvent &);
class hkbFootIkDriver;
struct LegArray {
  void *m_data;
  int m_size;
};
extern const LegArray &hkbFootIkDriver_getInternalLegData(hkbFootIkDriver *self);
class hkbCharacter {
public:
  char m_characterData[0x58];
  hkbFootIkDriver *m_footIkDriver;
  char m_pad[0x20];
  hkbBehaviorGraph *m_behaviorGraph;
  char m_runtimeData[48];
  hkbEventQueue *m_eventQueue;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior, *m_behavior;
  void *m_nodeToIndexMap;
  hkbEventQueue *m_eventQueue;
  __forceinline hkbBehaviorGraph *root() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
  __forceinline hkbEventQueue *events() const {
    return m_eventQueue ? m_eventQueue : m_character->m_eventQueue;
  }
};
class hkbModifier : public hkbNode {
public:
  hkBool m_enable;
  char pad[7];
};
class hkbFootIkControlsModifier : public hkbModifier {
public:
  struct Leg {
    char pad[0x10];
    hkbEventProperty m_ungroundedEvent;
    float m_verticalError;
    hkBool m_hitSomething;
    hkBool m_isPlantedMS;
    char pad2[10];
    __forceinline bool shouldSend() const { return m_isPlantedMS && !m_hitSomething && m_ungroundedEvent.m_id != -1; }
  };
  char m_controlPad[8];
  char m_controlData[0x50];
  hkArray<Leg> m_legs;
  virtual void update(const hkbContext &, float);
};
extern void hkbFootIkControlsModifierUtils_setLegOutputProperties(hkbFootIkControlsModifier &mod, void *internalLegData, int numInternalLegData);

static __forceinline void sendEventProperty(const hkbContext &context, hkbEventQueue *queue, const hkbNode *node, const hkbEventProperty &prop)
{
  hkbSymbolIdMap *map = context.m_behavior->m_eventIdMap;
  hkbBehaviorGraph *root = context.root();
  hkbNode *sender = root->getNodeTemplate(node);
  hkbEvent event = {prop.m_id, prop.m_payload, sender};
  if (map)
    event.m_id = map->getExternalId(prop.m_id);
  hkQueue_hkbEvent_enqueue(queue, event);
}

// src: PC_PDB_2019 0x141ed7a40
void hkbFootIkControlsModifier::update(const hkbContext &context, float timestep)
{
  hkbFootIkDriver *driver = context.m_character->m_footIkDriver;
  if (driver) {
    const LegArray &legs = hkbFootIkDriver_getInternalLegData(driver);
    hkbFootIkControlsModifierUtils_setLegOutputProperties(*this, legs.m_data, legs.m_size);
  }
  hkbEventQueue *queue = context.events();
  const int numLegs = m_legs.getSize();
  for (int i = 0; i < numLegs; ++i) {
    Leg *leg = &m_legs[i];
    if (leg->shouldSend())
      sendEventProperty(context, queue, this, leg->m_ungroundedEvent);
  }
}
}   // namespace ns_hkbFootIkControlsModifier_update

// @f4 0x141ed7b60
namespace ns_hkbFootIkControlsModifier_modify {
extern "C" unsigned long hkMonitorStream_m_instance;

class hkMonitorStream {
public:
    struct TimerCommand {
        const char* m_name;
        hkUint32 m_time;
        hkUint32 m_time1;

        void setTime() { m_time = static_cast<hkUint32>(__rdtsc()); }
    };

    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }

    void addTimerCommand(const char* name)
    {
        if (m_end < m_capacityMinusCommandSize) {
            TimerCommand* command = reinterpret_cast<TimerCommand*>(m_end);
            command->m_name = name;
            command->setTime();
            m_end = reinterpret_cast<char*>(command + 1);
        }
    }

private:
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinusCommandSize;
};

class hkbGeneratorOutput;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;

class hkbFootIkDriver {
public:
    struct InternalLegData;
};

// hkbFootIkDriver's internal leg data accessor.
const hkArray<hkbFootIkDriver::InternalLegData>& hkbFootIkDriver_getInternalLegData(const hkbFootIkDriver* driver);

class hkbCharacter : public hkReferencedObject {
public:
    const hkbFootIkDriver* getFootIkDriver() const { return m_footIkDriver; }

private:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUlong m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
};

class hkbContext {
public:
    const hkbCharacter& getCharacter() const { return *m_character; }

private:
    hkbCharacter* m_character;
};

class hkbFootIkControlsModifier {
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& output);
};

class hkbFootIkControlsModifierUtils {
public:
    static void modifyInternal(hkbFootIkControlsModifier& modifier, hkbGeneratorOutput& output,
                               const hkbFootIkDriver::InternalLegData* legData, int numLegs);
};

// src: PC_PDB_2019 0x141ed7b60
void hkbFootIkControlsModifier::modify(const hkbContext& context, hkbGeneratorOutput& output)
{
    hkMonitorStream::getInstance().addTimerCommand("TtFootIkControlsModifier");

    const hkbFootIkDriver::InternalLegData* legData = nullptr;
    int numLegs = 0;
    if (const hkbFootIkDriver* driver = context.getCharacter().getFootIkDriver()) {
        legData = hkbFootIkDriver_getInternalLegData(driver).begin();
        numLegs = hkbFootIkDriver_getInternalLegData(driver).getSize();
    }
    hkbFootIkControlsModifierUtils::modifyInternal(*this, output, legData, numLegs);

    hkMonitorStream::getInstance().addTimerCommand("Et");
}
}   // namespace ns_hkbFootIkControlsModifier_modify

// @f4 0x141ed7c40
namespace ns_hkbFootIkControlsModifier_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141ed7c40 hkbFootIkControlsModifier::hkbFootIkControlsModifier
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbNode {
public:
  virtual ~hkbNode();
  char pad[0x3b];
  char m_flagByte; // 0x43
  char pad2[0xc];
  hkbNode(hkFinishLoadedObjectFlag f);
};
class hkbModifier : public hkbNode {
public:
  virtual ~hkbModifier();
  char m_enable; // 0x50
  hkbModifier(hkFinishLoadedObjectFlag f) : hkbNode(f) { }
};
struct hkQuaternionf { __m128 q; };
extern const __declspec(align(16)) hkQuaternionf g_vectorfConstants_32_m128_f32_0;
class __declspec(align(16)) hkbFootIkControlsModifier : public hkbModifier {
public:
  virtual ~hkbFootIkControlsModifier();
  char pad3[0x78];        // 0x58..0xd0
  hkQuaternionf m_alignWithGroundRotation; // 0xd0
  hkbFootIkControlsModifier(hkFinishLoadedObjectFlag f);
};
hkbFootIkControlsModifier::hkbFootIkControlsModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  _mm_store_ps((float*)&m_alignWithGroundRotation, _mm_load_ps((const float*)&g_vectorfConstants_32_m128_f32_0));
  if (f.m_finishing) m_flagByte = 0x4c;
}
}   // namespace ns_hkbFootIkControlsModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ed7cd0
namespace ns_hkArrayUtil_destruct_hkbFootIkControlsModifier_Leg {
// src: PC_PDB_2019 0x141ed7cd0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x141ed7cd0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

class RefHolder
{
public:
	hkReferencedObject* m_p;

	~RefHolder()
	{
		if (m_p != 0)
			m_p->removeReference();
		m_p = 0;
	}
};

struct Elem
{
	char m_pad[0x18];
	RefHolder m_ref;
	char m_tail[0x10];
};

template void hkArrayUtil::destruct<Elem>(Elem* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkbFootIkControlsModifier_Leg

// @f4 0x141ed7e40
namespace ns_hkArray_hkbFootIkControlsModifier_Leg_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141ed7e40
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct Elem
{
	char m_head[24];
	hkReferencedObject* m_ref;
	char m_tail[16];

	~Elem()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141ed7e40
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkbFootIkControlsModifier_Leg_hkContainerHeapAllocator_dtor
