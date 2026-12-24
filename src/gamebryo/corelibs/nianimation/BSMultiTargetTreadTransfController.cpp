// Functions of gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <stddef.h>
#include <intrin.h>

// @f4 0x141c1a730
namespace ns_BSMultiTargetTreadTransfController_LoadBinary {
void NiInterpController_LoadBinary();

void BSMultiTargetTreadTransfController_LoadBinary(void)
{
    NiInterpController_LoadBinary();
    return;
}
}   // namespace ns_BSMultiTargetTreadTransfController_LoadBinary

// @f4 0x141c1a740
namespace ns_BSMultiTargetTreadTransfController_LinkObject {
void NiInterpController_LinkObject();

void BSMultiTargetTreadTransfController_LinkObject(void)
{
    NiInterpController_LinkObject();
    return;
}
}   // namespace ns_BSMultiTargetTreadTransfController_LinkObject

// @f4 0x141c1a750
namespace ns_BSMultiTargetTreadTransfController_RegisterStreamables {
void NiInterpController_RegisterStreamables();

void BSMultiTargetTreadTransfController_RegisterStreamables(void)
{
    NiInterpController_RegisterStreamables();
    return;
}
}   // namespace ns_BSMultiTargetTreadTransfController_RegisterStreamables

// @f4 0x141c1a760
namespace ns_BSMultiTargetTreadTransfController_SaveBinary {
void NiInterpController_SaveBinary();

void BSMultiTargetTreadTransfController_SaveBinary(void)
{
    NiInterpController_SaveBinary();
    return;
}
}   // namespace ns_BSMultiTargetTreadTransfController_SaveBinary

// @f4 0x141c1a770
namespace ns_BSMultiTargetTreadTransfController_IsEqual {
void NiInterpController_IsEqual();

void BSMultiTargetTreadTransfController_IsEqual(void)
{
    NiInterpController_IsEqual();
    return;
}
}   // namespace ns_BSMultiTargetTreadTransfController_IsEqual

// @f4 0x141c1a840
namespace ns_BSMultiTargetTreadTransfController_CreateClone {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t etMemContextS_2;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = old; }
    uint32_t old;
};

class NiObjectCopyInfo;

class NiTimeController_NiInterpController_ctor {
public:
    NiTimeController_NiInterpController_ctor() throw();
    virtual void Unk00();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};

class BSMultiTargetTreadTransfController : public NiTimeController_NiInterpController_ctor {
public:
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
    BSMultiTargetTreadTransfController() : targets(0), targetCount(0), transforms(0), transformCount(0) {}
    virtual ~BSMultiTargetTreadTransfController() {}
    void* targets;
    uint16_t targetCount;
    void* transforms;
    uint16_t transformCount;
};

void NiInterpController_CopyMembers(BSMultiTargetTreadTransfController* source, BSMultiTargetTreadTransfController* clone, NiObjectCopyInfo* info);

BSMultiTargetTreadTransfController* BSMultiTargetTreadTransfController_CreateClone(BSMultiTargetTreadTransfController* source, NiObjectCopyInfo* info)
{
    ContextSave context(0x74);
    BSMultiTargetTreadTransfController* clone = new BSMultiTargetTreadTransfController();
    NiInterpController_CopyMembers(source, clone, info);
    context.Restore();
    return clone;
}
}   // namespace ns_BSMultiTargetTreadTransfController_CreateClone

// @f4 0x141c1a930
namespace ns_BSMultiTargetTreadTransfController_ctor_void {
struct Object
{
	void** pVtable;
	char pad08[0x40];
	unsigned __int64 u48;
	unsigned short u50;
	char pad52[0x6];
	unsigned __int64 u58;
	unsigned short u60;
};
extern void* BSMultiTargetTreadTransfController_vftable[];
void NiInterpController_ctor(Object* apThis);

Object* BSMultiTargetTreadTransfController_ctor_void(Object* apThis)
{
	NiInterpController_ctor(apThis);
	apThis->pVtable = BSMultiTargetTreadTransfController_vftable;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u58 = 0;
	apThis->u60 = 0;
	return apThis;
}
}   // namespace ns_BSMultiTargetTreadTransfController_ctor_void

// @f4 0x141c1a970
namespace ns_BSMultiTargetTreadTransfController_ctor_u_short_u_short {
struct Object2;

struct Object {
    void* vtable;
    uint8_t unk08[0x48 - 0x08];
    void* unk48;
    uint16_t unk50;
    uint8_t unk52[0x58 - 0x52];
    void* unk58;
    uint16_t unk60;
};
void NiInterpController_ctor(Object2*);
void BSMultiTargetTreadTransfController_AllocateStorage(Object* self, uint16_t a, uint16_t b);

extern char BSMultiTargetTreadTransfController_vftable;

Object* BSMultiTargetTreadTransfController_ctor_u_short_u_short(Object* self, uint16_t first, uint16_t second, uint16_t third)
{
    NiInterpController_ctor((Object2*)self);
    self->vtable = &BSMultiTargetTreadTransfController_vftable;
    self->unk48 = 0;
    self->unk50 = 0;
    self->unk58 = 0;
    self->unk60 = 0;
    BSMultiTargetTreadTransfController_AllocateStorage(self, first, second);
    return self;
}
}   // namespace ns_BSMultiTargetTreadTransfController_ctor_u_short_u_short

// @f4 0x141c1a9e0
namespace ns_BSMultiTargetTreadTransfController_dtor {
extern "C" {
extern const unsigned char BSMultiTargetTreadTransfController_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_Deallocate(void* buffer, void* block, bool zero);
void MemoryManager_UpdateInitState(void* buffer, unsigned* state);
void NiFree_void(void* block);
void NiTimeController_dtor(void* controller);
}

struct AllocHeader
{
    unsigned refCount;
    unsigned reserved;
};

struct BSBlendTreadTransfInterpolator
{
    virtual void Release(int mode) = 0;  // src: PDB 1.10.155
};

struct Controller
{
    unsigned char pad0[0x48];
    BSBlendTreadTransfInterpolator* BlendInterpsA;  // src: PDB 1.10.155
    unsigned short usNumInterps;                    // src: PDB 1.10.155
    unsigned char pad1[6];
    void** pLinksA;                                 // src: PDB 1.10.155
    unsigned short usNumLinks;                      // src: PDB 1.10.155
};

// BSMultiTargetTreadTransfController::~BSMultiTargetTreadTransfController  // src: PC_PDB_2019 0x141c1a9e0
void BSMultiTargetTreadTransfController_dtor(Controller* controller)
{
    *(void**)controller = (void*)BSMultiTargetTreadTransfController_vftable;

    BSBlendTreadTransfInterpolator* blend = controller->BlendInterpsA;
    if (blend)
    {
        if (((AllocHeader*)blend)[-1].refCount != 0)
        {
            blend->Release(3);
        }
        else
        {
            AllocHeader* header = &((AllocHeader*)blend)[-1];
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, header, false);
        }
    }

    for (unsigned short i = 0; i < controller->usNumLinks; ++i)
    {
        void* link = controller->pLinksA[i];
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, link, false);
    }
    NiFree_void(controller->pLinksA);

    NiTimeController_dtor(controller);
}
}   // namespace ns_BSMultiTargetTreadTransfController_dtor

// @f4 0x141c1aac0
namespace ns_BSMultiTargetTreadTransfController_GetBlendInterpolator {
struct EntryTable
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
    void* entries;
};

struct Entry
{
    uint64_t unk00;
    uint64_t unk08;
};

Entry* BSMultiTargetTreadTransfController_GetBlendInterpolator(const EntryTable* table, uint16_t index)
{
    uint64_t scaled = (uint64_t)index * 5;
    return (Entry*)((uint8_t*)table->entries + scaled * 16);
}
}   // namespace ns_BSMultiTargetTreadTransfController_GetBlendInterpolator

// @f4 0x141c1aae0
namespace ns_BSMultiTargetTreadTransfController_GetInterpolatorTarget {
uint64_t BSMultiTargetTreadTransfController_GetInterpolatorTarget(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + (static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg2))) * 8));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    return value3;
}
}   // namespace ns_BSMultiTargetTreadTransfController_GetInterpolatorTarget

// @f4 0x141c1ab00
namespace ns_BSMultiTargetTreadTransfController_SetInterpolatorTarget_BSMultiTargetTreadTransfController {
struct Entry
{
    uint16_t unknown000;
    uint8_t unknown002[6];
    void* unknown008;
    void* unknown010;
};

struct Source
{
    uint8_t unknown000[0x108];
    uint64_t unknown108;
};

struct Object
{
    uint8_t unknown000[0x58];
    Entry** unknown058;
};

void BSMultiTargetTreadTransfController_SetInterpolatorTarget_BSMultiTargetTreadTransfController(Object* object, uint16_t index, Source* source, uint16_t value, void* context)
{
    object->unknown058[index]->unknown008 = source;
    object->unknown058[index]->unknown010 = context;
    object->unknown058[index]->unknown000 = value;
    if (source != nullptr)
    {
        source->unknown108 |= 0x80;
    }
}
}   // namespace ns_BSMultiTargetTreadTransfController_SetInterpolatorTarget_BSMultiTargetTreadTransfController

// @f4 0x141c1ab50
namespace ns_BSMultiTargetTreadTransfController_SetInterpolatorTarget_u_short_NiAVObject {
void BSMultiTargetTreadTransfController_SetInterpolatorTarget_u_short_NiAVObject(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + (static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg2))) * 8));
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = arg3;
    if (arg3 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(arg3 + 0x108) = (*reinterpret_cast<const uint64_t*>(arg3 + 0x108) | 0x80);
    return;
}
}   // namespace ns_BSMultiTargetTreadTransfController_SetInterpolatorTarget_u_short_NiAVObject

// @f4 0x141c1ab80
namespace ns_BSMultiTargetTreadTransfController_GetInterpolatorTargetIndex {
struct Entry
{
    uint8_t m_auGap00[8];
    void*   m_pField8;
};

struct Self
{
    uint8_t m_auGap00[0x58];
    Entry** m_pArray58;
    uint16_t m_uCount60;
};

extern "C" uint16_t NiInterpController_INVALID_INDEX;

uint16_t BSMultiTargetTreadTransfController_GetInterpolatorTargetIndex(Self* self, void* key)
{
    for (uint16_t i = 0; i < self->m_uCount60; ++i)
    {
        Entry** arr = self->m_pArray58;
        Entry* e = arr[i];
        if (e->m_pField8 == key)
            return i;
    }
    return NiInterpController_INVALID_INDEX;
}
}   // namespace ns_BSMultiTargetTreadTransfController_GetInterpolatorTargetIndex

// @f4 0x141c1abc0
namespace ns_BSMultiTargetTreadTransfController_AddInterpolatorTarget {
extern uint16_t NiInterpController_INVALID_INDEX;

struct Target
{
    uint8_t pad[0x108];
    uint64_t flags;
};

struct Slot
{
    uint16_t id;
    uint16_t pad02[3];
    Target* target;
    uint64_t value;
};

struct Pool
{
    uint8_t pad[0x58];
    Slot** slots;
    uint16_t count;

    uint16_t BSMultiTargetTreadTransfController_AddInterpolatorTarget(Target* target, uint16_t id, uint64_t value);
};

uint16_t Pool::BSMultiTargetTreadTransfController_AddInterpolatorTarget(Target* target, uint16_t id, uint64_t value)
{
    uint16_t i = 0;
    while ((int)i < (int)count)
    {
        if (!slots[i]->target)
        {
            slots[i]->value = value;
            slots[i]->id = id;
            slots[i]->target = target;
            target->flags |= 0x80;
            return i;
        }
        ++i;
    }
    return NiInterpController_INVALID_INDEX;
}
}   // namespace ns_BSMultiTargetTreadTransfController_AddInterpolatorTarget

// @f4 0x141c1ac70
namespace ns_BSMultiTargetTreadTransfController_Update {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float v) const { return NiPoint3(x * v, y * v, z * v); }
  NiPoint3 &operator*=(float s) {
    x *= s;
    y *= s;
    z *= s;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  void operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
};
struct NiMatrix3;
struct NiQuaternion {
  void ToRotation(NiMatrix3 &result) const;
  float w, x, y, z;
  void Slerp(float weight, const NiQuaternion &from,
                     const NiQuaternion &to);
};
struct NiMatrix3 {
  __declspec(align(16)) float rows[3][4];
};
extern const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;
extern const NiQuaternion NiQuatTransform_INVALID_ROTATE;
extern const float NiQuatTransform_INVALID_SCALE;
struct NiAVObject {
  char sceneGraphData[0x30];
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
  char worldState[0x98];
  unsigned __int64 flags;
  bool selective() const { return (flags & 2) != 0; }
};
struct NiQuatTransform {
  NiPoint3 translate;
  NiQuaternion rotate;
  float scale;
  NiQuatTransform()
      : translate(NiQuatTransform_INVALID_TRANSLATE), rotate(NiQuatTransform_INVALID_ROTATE), scale(NiQuatTransform_INVALID_SCALE) {}
};
struct BSBlendTreadTransfInterpolator;
struct BlendMethods {
  void *interpolationMethods[40];
  bool (*update)(BSBlendTreadTransfInterpolator *, float, NiAVObject *,
                 NiQuatTransform *);
};
struct BSBlendTreadTransfInterpolator {
  BlendMethods *methods;
  char blendState[0x40];
  float weight, blendTime;
};

struct TreadBinding {
  unsigned short interpolatorIndex;
  NiAVObject *target;
  NiQuatTransform *endpoints;
};
struct BSMultiTargetTreadTransfController {
  char objectState[0x10];
  unsigned short flags;
  char controllerState[0x36];
  BSBlendTreadTransfInterpolator *interpolators;
  unsigned short interpolatorCount;
  TreadBinding **bindings;
  unsigned short bindingCount;
  bool active() const { return ((flags >> 3) & 1) != 0; }
  void Update(const float &time);
};
void BSMultiTargetTreadTransfController::Update(const float &time) {
  if (!active())
    return;
  NiQuatTransform value;
  for (int i = 0; i < interpolatorCount; ++i) {
    if (!interpolators[i].methods->update(&interpolators[i], time, 0, &value))
      continue;
    float t = interpolators[i].weight;
    for (unsigned short j = 0; j < bindingCount; ++j) {
      TreadBinding &binding = *bindings[j];
      if (i != binding.interpolatorIndex || !binding.target ||
          !binding.target->selective())
        continue;
      const NiQuatTransform *ends = binding.endpoints;
      const NiPoint3 &start = ends[0].translate;
      const NiPoint3 &finish = ends[1].translate;
      const NiQuaternion first = binding.endpoints[0].rotate;
      const NiQuaternion second = binding.endpoints[1].rotate;
      float u = 1.0f - t;
      NiPoint3 position = start;
      position *= u;
      position += finish * t;
      NiQuaternion rotation;
      rotation.Slerp(u, second, first);
      bindings[j]->target->translate = position;
      rotation.ToRotation(bindings[j]->target->rotate);
    }
  }
}
}   // namespace ns_BSMultiTargetTreadTransfController_Update

// @f4 0x141c1af30
namespace ns_BSMultiTargetTreadTransfController_GetInterpolatorCount {
// BSMultiTargetTreadTransfController::GetInterpolatorCount  // src: PDB 1.10.155
// Only the fields needed by this accessor are declared; the NiInterpController
// base occupies the first 0x48 bytes.
struct BSMultiTargetTreadTransfController
{
    char base[0x48];              // NiInterpController base subobject
    void* BlendInterpsA;          // 0x48
    unsigned short usNumInterps;  // 0x50
};

unsigned int BSMultiTargetTreadTransfController_GetInterpolatorCount(BSMultiTargetTreadTransfController* self)
{
    return self->usNumInterps;
}
}   // namespace ns_BSMultiTargetTreadTransfController_GetInterpolatorCount

// @f4 0x141c1af40
namespace ns_BSMultiTargetTreadTransfController_GetInterpolatorID {
uint64_t BSFixedString_QString(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t BSMultiTargetTreadTransfController_GetInterpolatorID(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + (static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg2))) * 8));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    return BSFixedString_QString((value3 + 16), arg2, arg3, arg4);
}
}   // namespace ns_BSMultiTargetTreadTransfController_GetInterpolatorID

// @f4 0x141c1af60
namespace ns_BSMultiTargetTreadTransfController_GetInterpolatorIndex {
struct StringEntry;
struct FixedString
{
    StringEntry* entry;
};

struct NamedObject
{
    void* vtable;
    uint32_t references;
    FixedString name;
};

struct ObjectSlot
{
    void* slotOwner;
    NamedObject* object;
};

extern uint16_t NiInterpController_INVALID_INDEX;
const char* BSFixedString_QString(const FixedString* name);

struct NamedObjectTable
{
    struct SlotArray
    {
        ObjectSlot** entries;
        uint16_t count;
    };

    const SlotArray& Slots() const
    {
        return *reinterpret_cast<const SlotArray*>(reinterpret_cast<const char*>(this) + 0x58);
    }

    uint16_t BSMultiTargetTreadTransfController_GetInterpolatorIndex(const char* name) const;
};

uint16_t NamedObjectTable::BSMultiTargetTreadTransfController_GetInterpolatorIndex(const char* name) const
{
    if (!name)
    {
        return NiInterpController_INVALID_INDEX;
    }

    for (uint16_t index = 0; index < Slots().count; ++index)
    {
        const NamedObject* object = Slots().entries[index]->object;
        if (object && strcmp(BSFixedString_QString(&object->name), name) == 0)
        {
            return index;
        }
    }
    return NiInterpController_INVALID_INDEX;
}
}   // namespace ns_BSMultiTargetTreadTransfController_GetInterpolatorIndex

// @f4 0x141c1b020
namespace ns_BSMultiTargetTreadTransfController_GetInterpolatorIndexFx {
struct Target
{
	char pad00[0x10];
	uint64_t key;              // 0x10
};

struct Entry
{
	char pad00[8];
	Target* target;  // 0x08
};

struct Controller
{
	char pad00[0x50];
	uint16_t count;            // 0x50
	char pad52[6];
	Entry** entries; // 0x58

	uint16_t BSMultiTargetTreadTransfController_GetInterpolatorIndexFx(const uint64_t* key);
};

extern uint16_t NiInterpController_INVALID_INDEX;   // invalid index

uint16_t Controller::BSMultiTargetTreadTransfController_GetInterpolatorIndexFx(const uint64_t* key)
{
	for (uint16_t i = 0; (int)i < (int)count; ++i)
	{
		Target* t = entries[i]->target;
		if (t && t->key == *key)
			return i;
	}
	return NiInterpController_INVALID_INDEX;
}
}   // namespace ns_BSMultiTargetTreadTransfController_GetInterpolatorIndexFx

// @f4 0x141c1b080
namespace ns_BSMultiTargetTreadTransfController_GetInterpolator {
struct EntryTable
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
    void* entries;
};

struct Entry
{
    uint64_t unk00;
    uint64_t unk08;
};

Entry* BSMultiTargetTreadTransfController_GetInterpolator(const EntryTable* table, uint16_t index)
{
    uint64_t scaled = (uint64_t)index * 5;
    return (Entry*)((uint8_t*)table->entries + scaled * 16);
}
}   // namespace ns_BSMultiTargetTreadTransfController_GetInterpolator

// @f4 0x141c1b0a0
namespace ns_BSMultiTargetTreadTransfController_SetInterpolator {
// Does nothing (an empty override or callback).
void BSMultiTargetTreadTransfController_SetInterpolator()
{
}
}   // namespace ns_BSMultiTargetTreadTransfController_SetInterpolator

// @f4 0x141c1b0b0
namespace ns_BSMultiTargetTreadTransfController_GuaranteeTimeRange {
// src: reasoned. One interpolator held inline by the controller (80 bytes); vtable slot 53 updates it with the time
// and weight the controller was given.
class TreadInterpolator {
public:
    virtual ~TreadInterpolator();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Update(float time, float weight);

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
};

// src: RTTI (.?AVBSMultiTargetTreadTransfController@@); fields from this function
class BSMultiTargetTreadTransfController {
public:
    virtual ~BSMultiTargetTreadTransfController();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    TreadInterpolator* interpolators;  // 48
    uint16_t interpolatorCount;  // 50
};

// src: RTTI (slot 61 of BSMultiTargetTreadTransfController's vtable) and a reasoned name. Passes the update on to every interpolator it holds.
void UpdateInterpolators(BSMultiTargetTreadTransfController* controller, float time, float weight)
{
    for (uint16_t i = 0; i < controller->interpolatorCount; ++i) {
        controller->interpolators[i].Update(time, weight);
    }
}
}   // namespace ns_BSMultiTargetTreadTransfController_GuaranteeTimeRange

// @f4 0x141c1b130
namespace ns_BSMultiTargetTreadTransfController_CreateBlendInterpolator {
struct EntryTable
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
    void* entries;
};

struct Entry
{
    uint64_t unk00;
    uint64_t unk08;
};

Entry* BSMultiTargetTreadTransfController_CreateBlendInterpolator(const EntryTable* table, uint16_t index)
{
    uint64_t scaled = (uint64_t)index * 5;
    return (Entry*)((uint8_t*)table->entries + scaled * 16);
}
}   // namespace ns_BSMultiTargetTreadTransfController_CreateBlendInterpolator

// @f4 0x141c1b150
namespace ns_BSMultiTargetTreadTransfController_SynchronizePoseInterpolator {
// Does nothing (an empty override or callback).
void BSMultiTargetTreadTransfController_SynchronizePoseInterpolator()
{
}
}   // namespace ns_BSMultiTargetTreadTransfController_SynchronizePoseInterpolator

// @f4 0x141c1b160
namespace ns_BSMultiTargetTreadTransfController_CreatePoseInterpolator {
// Virtual slot 58 of BSMultiTargetTreadTransfController: a stub that always
// reports zero. It reads no state and takes no effective argument.
int BSMultiTargetTreadTransfController_CreatePoseInterpolator()
{
    return 0;
}
}   // namespace ns_BSMultiTargetTreadTransfController_CreatePoseInterpolator

// @f4 0x141c1b170
namespace ns_BSMultiTargetTreadTransfController_ReAllocateStorage {
// src: PC_PDB_2019 (Gamebryo memory)
void NiFree(void* apMemory);

// src: PC_PDB_2019 (BSBlendTreadTransfInterpolator)
class BSBlendTreadTransfInterpolator
{
public:
    virtual ~BSBlendTreadTransfInterpolator();

    static void operator delete[](void* apMemory) { ::operator delete[](apMemory); }
};

// src: PC_PDB_2019 (BSMultiTargetTreadTransfController : NiInterpController)
class BSMultiTargetTreadTransfController
{
public:
    class LinkAVObj;

    void ReAllocateStorage(unsigned short ausCount, unsigned short ausLinkCount);

protected:
    void AllocateStorage(unsigned short ausCount, unsigned short ausLinkCount);

public:
    char unk00[0x48];
    BSBlendTreadTransfInterpolator* BlendInterpsA;      // 48
    unsigned short usNumInterps;                        // 50
    LinkAVObj** pLinksA;                                // 58
    unsigned short usNumLinks;                          // 60
};

// src: PC_PDB_2019 0x141c1b170
void BSMultiTargetTreadTransfController::ReAllocateStorage(unsigned short ausCount, unsigned short ausLinkCount)
{
    unsigned short usOldCount = usNumInterps;
    if (usOldCount < ausCount) {
        LinkAVObj** pOldLinks = pLinksA;
        delete[] BlendInterpsA;
        BlendInterpsA = 0;
        pLinksA = 0;
        AllocateStorage(ausCount, ausLinkCount);
        for (unsigned short i = 0; i < usOldCount; ++i)
            pLinksA[i] = pOldLinks[i];
        NiFree(pOldLinks);
    }
}
}   // namespace ns_BSMultiTargetTreadTransfController_ReAllocateStorage

// @f4 0x141c1b3e0
namespace ns_BSMultiTargetTreadTransfController_TargetIsRequiredType {
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* unknown038;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node NiAVObject_ms_RTTI;

bool BSMultiTargetTreadTransfController_TargetIsRequiredType(Object* object)
{
    Child* child = object->unknown038;
    if (child == nullptr)
        return false;
    Node* node = child->unknown010();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &NiAVObject_ms_RTTI)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace ns_BSMultiTargetTreadTransfController_TargetIsRequiredType

// @f4 0x141c1b430
namespace ns_BSMultiTargetTreadTransfController_InterpolatorIsCorrectType {
// BSMultiTargetTreadTransfController_InterpolatorIsCorrectType: calls virtual function 51 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();  // 198
};

struct Object {
    uint64_t unk00;  // 00

    void BSMultiTargetTreadTransfController_InterpolatorIsCorrectType(Inner* a_object);
};

void Object::BSMultiTargetTreadTransfController_InterpolatorIsCorrectType(Inner* a_object)
{
    a_object->Unk33();
}
}   // namespace ns_BSMultiTargetTreadTransfController_InterpolatorIsCorrectType

// @f4 0x141c1b450
namespace ns_CreateNS_BSMultiTargetTreadTransfController_Create {
void BSMultiTargetTreadTransfController_CreateObject();

void CreateNS_BSMultiTargetTreadTransfController_Create(void)
{
    BSMultiTargetTreadTransfController_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSMultiTargetTreadTransfController_Create

// @f4 0x141c1b460
namespace ns_BSMultiTargetTreadTransfController_LinkAVObj_ctor {
struct Object
{
	unsigned short u0;
	char pad02[0x6];
	unsigned __int64 u8;
	unsigned __int64 u10;
};


Object* BSMultiTargetTreadTransfController_LinkAVObj_ctor(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace ns_BSMultiTargetTreadTransfController_LinkAVObj_ctor

// @f4 0x141c1b480
namespace ns_BSBlendTreadTransfInterpolator_vector_deleting_dtor {
typedef uint64_t code_t(...);


extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSBlendTreadTransfInterpolator_dtor(uint64_t *a1);
void BSBlendTreadTransfInterpolator_dtor(void);

void * BSBlendTreadTransfInterpolator_vector_deleting_dtor(void *a1,uint32_t a2)
{
  int i1;
  void *pv2;

  if ((a2 & 2) != 0) {
    i1 = *(int *)((int64_t)a1 + -8);
    pv2 = (void *)((int64_t)i1 * 0x50 + (int64_t)a1);
    while (i1 = i1 + -1, i1 >= 0) {
      pv2 = (void *)((int64_t)pv2 + -0x50);
      BSBlendTreadTransfInterpolator_dtor((uint64_t *)(pv2));
    }
    if ((a2 & 1) != 0) {
      if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);
      }
      MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer,(void *)((int64_t)a1 + -8),0);
    }
    return (void *)((int64_t)a1 + -8);
  }
  BSBlendTreadTransfInterpolator_dtor();
  if ((a2 & 1) != 0) {
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer,a1,0);
  }
  return a1;
}
}   // namespace ns_BSBlendTreadTransfInterpolator_vector_deleting_dtor

// @f4 0x141c1b570
namespace ns_BSMultiTargetTreadTransfController_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSMultiTargetTreadTransfController_dtor(void*, int);

void* BSMultiTargetTreadTransfController_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSMultiTargetTreadTransfController_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSMultiTargetTreadTransfController_scalar_deleting_dtor

// @f4 0x141c1b5d0
namespace ns_BSMultiTargetTreadTransfController_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSMultiTargetTreadTransfController_ms_RTTI;

class BSMultiTargetTreadTransfController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSMultiTargetTreadTransfController::GetRTTI() const
{
    return &BSMultiTargetTreadTransfController_ms_RTTI;
}
}   // namespace ns_BSMultiTargetTreadTransfController_GetRTTI

// @f4 0x141c1b5e0
namespace ns_BSBlendTreadTransfInterpolator_QCurrLerp {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040;
    float value;
};

// src: reasoned - float accessor at offset 0x48
float BSBlendTreadTransfInterpolator_QCurrLerp(Self* self)
{
    return self->value;
}
}   // namespace ns_BSBlendTreadTransfInterpolator_QCurrLerp

// @f4 0x142af0850
namespace ns_init_BSMultiTargetTreadTransfController_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMultiTargetTreadTransfController_ms_RTTI;
extern TypeInfo NiInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiTargetTreadTransfController type by name.  src: STRING "BSMultiTargetTreadTransfController"
void init_BSMultiTargetTreadTransfController_ms_RTTI()
{
    NiRTTI_ctor(&BSMultiTargetTreadTransfController_ms_RTTI, "BSMultiTargetTreadTransfController", &NiInterpController_ms_RTTI);
}
}   // namespace ns_init_BSMultiTargetTreadTransfController_ms_RTTI
