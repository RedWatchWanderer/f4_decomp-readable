// Functions of gamebryo/corelibs/nianimation/NiBlendAccumTransformInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "NiObject.h"
#include "shared/Container.h"
#include "fields/NiBlendAccumTransformInterpolator.h"

// @f4 0x141c27800
namespace ns_NiBlendAccumTransformInterpolator_CreateClone {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class NiCloningProcess;

// src: RTTI
class NiBlendAccumTransformInterpolator
{
public:
    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }

    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    void CopyMembers(NiBlendAccumTransformInterpolator* pkDest, NiCloningProcess& kCloning) throw();

protected:
    NiBlendAccumTransformInterpolator() throw();

    char data[0x78 - 8];
};

// src: PC_PDB_2019 0x141c27800
NiObject* NiBlendAccumTransformInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    ScopedMemoryContext context(0x74);
    NiBlendAccumTransformInterpolator* pkClone = new NiBlendAccumTransformInterpolator;
    CopyMembers(pkClone, kCloning);
    return (NiObject*)pkClone;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_CreateClone

// @f4 0x141c279d0
namespace ns_NiBlendAccumTransformInterpolator_LoadBinary {
// src: PC_PDB_2019 0x141c279d0

extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
}

class NiStream { public: void* vptr; char pad[0x6f0]; };
typedef struct { char pad[0x30]; void LoadBinary(NiStream&); } NiMatrix3;
typedef struct { char pad[0x20]; void LoadBinary(NiStream&); } NiQuatTransform;

struct NiBlendInterpolator
{
    virtual ~NiBlendInterpolator() throw() {}
    virtual void LoadBinary(NiStream&);
    char pad[0x11];
    unsigned char m_ucArrayCount; // +0x19
    char pad2[0x48 - 0x1a];
};

struct MemoryManager
{
    friend struct MemoryManagerInit;
    friend struct NiBlendAccumTransformInterpolator;
protected:
    static void UpdateInitState(char*, unsigned int*);
public:
    void* Allocate(size_t, unsigned int, bool);
};
struct MemoryManagerInit {
    static void update(char* p, unsigned int* f) { MemoryManager::UpdateInitState(p, f); }
};

struct NiBlendAccumTransformInterpolator : NiBlendInterpolator
{
    struct AccumArrayItem
    {
        float m_fLastTime;
        NiQuatTransform m_kFirst;   // +0x04
        NiQuatTransform m_kSecond;  // +0x24
        char pad[0x50 - 0x44];
        NiMatrix3 m_kRotate;        // +0x50
        // total 0x80
        AccumArrayItem() throw();

        static void* operator new[](size_t n)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManagerInit::update(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            return ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(n, 0, false);
        }
    };

    NiQuatTransform m_kAccumulatedTransformValue; // +0x48
    AccumArrayItem* m_pkAccumArray;               // +0x68
    char pad6c[4];
    bool m_bReset;                                // +0x70

    virtual void LoadBinary(NiStream&);
};

// ?LoadBinary@NiBlendAccumTransformInterpolator@@UEAAXAEAVNiStream@@@Z
void NiBlendAccumTransformInterpolator::LoadBinary(NiStream& kStream)
{
    NiBlendInterpolator::LoadBinary(kStream);

    unsigned int count = m_ucArrayCount;
    AccumArrayItem* array = new AccumArrayItem[count];
    m_pkAccumArray = array;

    for (unsigned char j = 0; j < m_ucArrayCount; ++j)
    {
        AccumArrayItem& item = m_pkAccumArray[j];
        item.m_kFirst.LoadBinary(kStream);
        item.m_kSecond.LoadBinary(kStream);
        item.m_kRotate.LoadBinary(kStream);
    }

    m_kAccumulatedTransformValue.LoadBinary(kStream);
}
}   // namespace ns_NiBlendAccumTransformInterpolator_LoadBinary

// @f4 0x141c27af0
namespace ns_NiBlendAccumTransformInterpolator_LinkObject {
void NiBlendInterpolator_LinkObject();

void NiBlendAccumTransformInterpolator_LinkObject(void)
{
    NiBlendInterpolator_LinkObject();
    return;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_LinkObject

// @f4 0x141c27b00
namespace ns_NiBlendAccumTransformInterpolator_RegisterStreamables {
void NiBlendInterpolator_RegisterStreamables();

void NiBlendAccumTransformInterpolator_RegisterStreamables(void)
{
    NiBlendInterpolator_RegisterStreamables();
    return;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_RegisterStreamables

// @f4 0x141c27b10
namespace ns_NiBlendAccumTransformInterpolator_SaveBinary {
class NiBlendStream;

// src: reasoned layout from this function: the interpolator's 0x80-byte blend items
struct NiBlendAccumItem {
    uint8_t unk00[4];
    uint8_t unk04[0x20];   // 04
    uint8_t unk24[0x2c];   // 24
    uint8_t unk50[0x30];   // 50
};

// src: RTTI (.?AVNiBlendAccumTransformInterpolator@@, an NiBlendInterpolator); the fields this function streams
struct NiBlendAccumTransformInterpolatorView {
    uint8_t unk00[0x19];
    uint8_t itemCount;          // 19
    uint8_t unk1A[0x2e];
    uint8_t unk48[0x20];        // 48
    NiBlendAccumItem* items;    // 68
};

void NiBlendInterpolator_SaveBinary(NiBlendAccumTransformInterpolatorView* interpolator, NiBlendStream& stream);  // the base interpolator's step
void NiQuatTransform_SaveBinary(void* value, NiBlendStream& stream);                                          // streams a transform value
void NiMatrix3_SaveBinary(void* value, NiBlendStream& stream);                                          // streams a matrix

// src: RTTI (slot 30 of NiBlendAccumTransformInterpolator's vtable); the function's name is not known. Runs the base
// step, streams the two transform values and the matrix of each blend item, then the accumulated value at +0x48.
void NiBlendAccumTransformInterpolator_SaveBinary(NiBlendAccumTransformInterpolatorView* interpolator, NiBlendStream& stream)
{
    NiBlendInterpolator_SaveBinary(interpolator, stream);
    for (uint8_t i = 0; i < interpolator->itemCount; ++i) {
        NiBlendAccumItem* item = &interpolator->items[i];
        NiQuatTransform_SaveBinary(item->unk04, stream);
        NiQuatTransform_SaveBinary(item->unk24, stream);
        NiMatrix3_SaveBinary(item->unk50, stream);
    }
    NiQuatTransform_SaveBinary(interpolator->unk48, stream);
}
}   // namespace ns_NiBlendAccumTransformInterpolator_SaveBinary

// @f4 0x141c27ba0
namespace ns_NiBlendAccumTransformInterpolator_IsEqual {
struct AccumulatedTransform
{
    float rotation[4];
    float translation[3];
    float scale;
};

struct BlendInterpolator
{
    void* dispatch;
    uint32_t referenceCount;
    float lastUpdateTime;
    uint64_t interpolationState;
    uint8_t flags;
    uint8_t itemCount;
    uint8_t activeCount;
    uint8_t activeIndex;
    uint32_t priorityState;
    void* blendItems;
    void* activeInterpolator;
    float weightThreshold;
    float totalWeight;
    float alternateWeight;
    float lastBlendTime;
    uint64_t blendState;

    bool NiBlendInterpolator_IsEqual(const BlendInterpolator* other) const;
};

struct BlendAccumTransformInterpolator : BlendInterpolator
{
    AccumulatedTransform accumulatedTransform;

    bool NiBlendAccumTransformInterpolator_IsEqual(const BlendInterpolator* other) const;
};

bool NiQuatTransform_operator_ne(const AccumulatedTransform* left, const AccumulatedTransform* right);

bool BlendAccumTransformInterpolator::NiBlendAccumTransformInterpolator_IsEqual(const BlendInterpolator* other) const
{
    const bool baseMatches = NiBlendInterpolator_IsEqual(other);
    if (!baseMatches)
        return baseMatches;

    const BlendAccumTransformInterpolator* accumulation =
        static_cast<const BlendAccumTransformInterpolator*>(other);
    return !NiQuatTransform_operator_ne(&accumulatedTransform, &accumulation->accumulatedTransform);
}
}   // namespace ns_NiBlendAccumTransformInterpolator_IsEqual

// @f4 0x141c27c80
namespace ns_NiBlendAccumTransformInterpolator_dtor {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x60];
	unsigned __int64 u68;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* NiBlendAccumTransformInterpolator_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void NiBlendInterpolator_dtor(Object*);

void NiBlendAccumTransformInterpolator_dtor(Object* apThis)
{
	unsigned __int64 u682 = apThis->u68;
	apThis->pVtable = NiBlendAccumTransformInterpolator_vftable;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u682, false);
	NiBlendInterpolator_dtor(apThis);
}
}   // namespace ns_NiBlendAccumTransformInterpolator_dtor

// @f4 0x141c27eb0
namespace ns_NiBlendAccumTransformInterpolator_IsTransformValueSupported {
class NiBlendAccumTransformInterpolator;

bool NiBlendAccumTransformInterpolator_IsTransformValueSupported(const NiBlendAccumTransformInterpolator*)
{
    return true;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_IsTransformValueSupported

// @f4 0x141c28100
namespace ns_NiBlendAccumTransformInterpolator_InterpolatorIsCorrectType {
// NiBlendAccumTransformInterpolator_InterpolatorIsCorrectType: calls virtual function 51 of the given object (this object is not used).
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

    void NiBlendAccumTransformInterpolator_InterpolatorIsCorrectType(Inner* a_object);
};

void Object::NiBlendAccumTransformInterpolator_InterpolatorIsCorrectType(Inner* a_object)
{
    a_object->Unk33();
}
}   // namespace ns_NiBlendAccumTransformInterpolator_InterpolatorIsCorrectType

// @f4 0x141c29680
namespace ns_CreateNS_NiBlendAccumTransformInterpolator_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBlendAccumTransformInterpolator_CreateObject();

void CreateNS_NiBlendAccumTransformInterpolator_Create(void)
{
    NiBlendAccumTransformInterpolator_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiBlendAccumTransformInterpolator_Create

// @f4 0x141c29690
namespace ns_NiBlendAccumTransformInterpolator_ctor {
extern float NiQuatTransform_INVALID_SCALE;
extern uint8_t NiBlendAccumTransformInterpolator_vftable[];
extern float NiQuatTransform_INVALID_TRANSLATE;
extern float NiQuatTransform_INVALID_TRANSLATE_y;
extern float NiQuatTransform_INVALID_TRANSLATE_z;
extern uint32_t NiQuatTransform_INVALID_ROTATE;
extern uint32_t NiQuatTransform_INVALID_ROTATE_m_fX;
extern uint32_t NiQuatTransform_INVALID_ROTATE_m_fY;
extern uint32_t NiQuatTransform_INVALID_ROTATE_m_fZ;
extern void NiBlendInterpolator_ctor(void);

uint64_t * NiBlendAccumTransformInterpolator_ctor(uint64_t *self)
{
  NiBlendInterpolator_ctor();
  *self = reinterpret_cast<uint64_t>(NiBlendAccumTransformInterpolator_vftable);
  *(float *)(self + 9) = NiQuatTransform_INVALID_TRANSLATE;
  ((fields::NiBlendAccumTransformInterpolator *)self)->m_kAccumulatedTransformValue_m_kTranslate_y = NiQuatTransform_INVALID_TRANSLATE_y;
  *(float *)(self + 10) = NiQuatTransform_INVALID_TRANSLATE_z;
  *(uint32_t *)&((fields::NiBlendAccumTransformInterpolator *)self)->m_kAccumulatedTransformValue_m_kRotate_m_fW = NiQuatTransform_INVALID_ROTATE;
  *(uint32_t *)(self + 0xb) = NiQuatTransform_INVALID_ROTATE_m_fX;
  *(uint32_t *)&((fields::NiBlendAccumTransformInterpolator *)self)->m_kAccumulatedTransformValue_m_kRotate_m_fY = NiQuatTransform_INVALID_ROTATE_m_fY;
  *(uint32_t *)(self + 0xc) = NiQuatTransform_INVALID_ROTATE_m_fZ;
  ((fields::NiBlendAccumTransformInterpolator *)self)->m_kAccumulatedTransformValue_m_fScale = NiQuatTransform_INVALID_SCALE;
  self[0xd] = 0;
  *(uint8_t *)(self + 0xe) = 0;
  return self;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_ctor

// @f4 0x141c29720
namespace ns_NiBlendAccumTransformInterpolator_AccumArrayItem_operator_assign {
struct Object;
struct Entry;

struct Object
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
    uint32_t unknown010;
    uint32_t unknown014;
    uint32_t unknown018;
    uint32_t unknown01c;
    uint32_t unknown020;
    uint32_t unknown024;
    uint32_t unknown028;
    uint32_t unknown02c;
    uint32_t unknown030;
    uint32_t unknown034;
    uint32_t unknown038;
    uint32_t unknown03c;
    uint32_t unknown040;
    uint8_t unknown044[0xc];
    uint32_t unknown050;
    float unknown054;
    float unknown058;
    float unknown05c;
    uint32_t unknown060;
    float unknown064;
    float unknown068;
    float unknown06c;
    uint32_t unknown070;
    float unknown074;
    float unknown078;
    float unknown07c;
};

struct Entry
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
    uint32_t unknown010;
    uint32_t unknown014;
    uint32_t unknown018;
    uint32_t unknown01c;
    uint32_t unknown020;
    uint32_t unknown024;
    uint32_t unknown028;
    uint32_t unknown02c;
    uint32_t unknown030;
    uint32_t unknown034;
    uint32_t unknown038;
    uint32_t unknown03c;
    uint32_t unknown040;
    uint8_t unknown044[0xc];
    uint32_t unknown050;
    float unknown054;
    float unknown058;
    float unknown05c;
    uint32_t unknown060;
    float unknown064;
    float unknown068;
    float unknown06c;
    uint32_t unknown070;
    float unknown074;
    float unknown078;
    float unknown07c;
};

Object* NiBlendAccumTransformInterpolator_AccumArrayItem_operator_assign(Object* object, Entry* entry)
{
    float amount;
    float scale;
    float factor;

    object->unknown000 = entry->unknown000;
    object->unknown004 = entry->unknown004;
    object->unknown008 = entry->unknown008;
    object->unknown00c = entry->unknown00c;
    object->unknown010 = entry->unknown010;
    object->unknown014 = entry->unknown014;
    object->unknown018 = entry->unknown018;
    object->unknown01c = entry->unknown01c;
    object->unknown020 = entry->unknown020;
    object->unknown024 = entry->unknown024;
    object->unknown028 = entry->unknown028;
    object->unknown02c = entry->unknown02c;
    object->unknown030 = entry->unknown030;
    object->unknown034 = entry->unknown034;
    object->unknown038 = entry->unknown038;
    object->unknown03c = entry->unknown03c;
    object->unknown040 = entry->unknown040;
    amount = entry->unknown05c;
    scale = entry->unknown058;
    factor = entry->unknown054;
    object->unknown050 = entry->unknown050;
    object->unknown054 = factor;
    object->unknown058 = scale;
    object->unknown05c = amount;
    amount = entry->unknown064;
    scale = entry->unknown068;
    factor = entry->unknown06c;
    object->unknown060 = entry->unknown060;
    object->unknown064 = amount;
    object->unknown068 = scale;
    object->unknown06c = factor;
    amount = entry->unknown074;
    scale = entry->unknown078;
    factor = entry->unknown07c;
    object->unknown070 = entry->unknown070;
    object->unknown074 = amount;
    object->unknown078 = scale;
    object->unknown07c = factor;
    return object;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_AccumArrayItem_operator_assign

// @f4 0x141c29800
namespace ns_NiQuaternion_operator_mul_float {
struct Vector4 {
    float x;
    float y;
    float z;
    float w;
};

void NiQuaternion_ctor(Vector4* destination, float x, float y, float z, float w);

Vector4* NiQuaternion_operator_mul_float(const Vector4* source, Vector4* destination, float scale)
{
    NiQuaternion_ctor(destination, source->x * scale, source->y * scale, source->z * scale, source->w * scale);
    return destination;
}
}   // namespace ns_NiQuaternion_operator_mul_float

// @f4 0x141c29840
namespace ns_NiBlendAccumTransformInterpolator_AccumArrayItem_LoadBinary {
// The stream reader the two loaders read from.  src: reasoned name
struct Reader;

// The record whose three parts this function fills from the reader.
// src: reasoned name
struct LoadTarget {
    unsigned char pad00[4];
    unsigned char first[0x20];       // 0x04
    unsigned char second[0x20];      // 0x24
    unsigned char pad44[0x0c];       // 0x44
    unsigned char third[0x30];       // 0x50
};

// Reads the first part from the reader.  src: reasoned name
extern "C" void NiQuatTransform_LoadBinary(void* apDest, Reader* apReader);

// Reads the third part from the reader.  src: reasoned name
extern "C" void NiMatrix3_LoadBinary(void* apDest, Reader* apReader);

// Fills the three parts of the record.  src: reasoned name
void NiBlendAccumTransformInterpolator_AccumArrayItem_LoadBinary(LoadTarget* self, Reader* reader)
{
    NiQuatTransform_LoadBinary(self->first, reader);
    NiQuatTransform_LoadBinary(self->second, reader);
    NiMatrix3_LoadBinary(self->third, reader);
}
}   // namespace ns_NiBlendAccumTransformInterpolator_AccumArrayItem_LoadBinary

// @f4 0x141c29880
namespace ns_NiBlendAccumTransformInterpolator_AccumArrayItem_SaveBinary {
extern "C" void NiQuatTransform_SaveBinary(void* object, void* argument);
extern "C" void NiMatrix3_SaveBinary(void* object, void* argument);


// src: reasoned name — initialises the three sub-objects.
void NiBlendAccumTransformInterpolator_AccumArrayItem_SaveBinary(Container* self, void* argument)
{
    NiQuatTransform_SaveBinary((uint8_t*)self + 4, argument);
    NiQuatTransform_SaveBinary((uint8_t*)self + 0x24, argument);
    NiMatrix3_SaveBinary((uint8_t*)self + 0x50, argument);
}
}   // namespace ns_NiBlendAccumTransformInterpolator_AccumArrayItem_SaveBinary

// @f4 0x142af0f60
namespace ns_init_NiBlendAccumTransformInterpolator_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBlendAccumTransformInterpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendAccumTransformInterpolator type by name.  src: STRING "NiBlendAccumTransformInterpolator"
void init_NiBlendAccumTransformInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBlendAccumTransformInterpolator_ms_RTTI, "NiBlendAccumTransformInterpolator", &NiBlendInterpolator_ms_RTTI);
}
}   // namespace ns_init_NiBlendAccumTransformInterpolator_ms_RTTI
