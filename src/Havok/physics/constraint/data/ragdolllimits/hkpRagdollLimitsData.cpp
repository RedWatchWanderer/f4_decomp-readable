// Functions of Havok/physics/constraint/data/ragdolllimits/hkpRagdollLimitsData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x14192c880
namespace ns_hkpRagdollLimitsData_setConeLimitStabilization {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkpRagdollLimitsData
{
public:
    uint8_t unknown000[0xb6];
    uint8_t unknown0b6;
};

void hkpRagdollLimitsData_setConeLimitStabilization(hkpRagdollLimitsData* object, uint8_t enabled)
{
    uint8_t value = (enabled != 0);
    value <<= 4;
    object->unknown0b6 = value;
}
}   // namespace ns_hkpRagdollLimitsData_setConeLimitStabilization

// @f4 0x14192c8a0
namespace ns_hkpRagdollLimitsData_getType {
class hkpRagdollLimitsData { public: virtual int getType() const; };
// src: PC_PDB_2019 0x14192c8a0
int hkpRagdollLimitsData::getType() const { return 19; }
}   // namespace ns_hkpRagdollLimitsData_getType

// @f4 0x14192c9b0
namespace ns_hkpRagdollLimitsData_getConstraintInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkpConstraintData_getConstraintInfoUtil(void*, int, void*);

void hkpRagdollLimitsData_getConstraintInfo(Object* apArg1, void* apArg2)
{
    hkpConstraintData_getConstraintInfoUtil(&apArg1->m20, 0xd0, apArg2);
}
}   // namespace ns_hkpRagdollLimitsData_getConstraintInfo

// @f4 0x14192c9d0
namespace ns_hkpRagdollLimitsData_getRuntimeInfo {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
};


void hkpRagdollLimitsData_getRuntimeInfo(void* apArg1, void* apArg2, Object* apArg3)
{
    apArg3->m4 = 3;
    apArg3->m0 = 0x1c;
}
}   // namespace ns_hkpRagdollLimitsData_getRuntimeInfo

// @f4 0x14192c9e0
namespace ns_hkEnum_hkpConeLimitConstraintAtom_MeasurementMode_unsigned_char_ctor {
// src: PC_PDB_2019 0x14192c9e0
struct hkEnum_hkpConeLimitConstraintAtom_MeasurementMode_unsigned_char_ctor
{
    hkEnum_hkpConeLimitConstraintAtom_MeasurementMode_unsigned_char_ctor();
};

hkEnum_hkpConeLimitConstraintAtom_MeasurementMode_unsigned_char_ctor::hkEnum_hkpConeLimitConstraintAtom_MeasurementMode_unsigned_char_ctor()
{
}
}   // namespace ns_hkEnum_hkpConeLimitConstraintAtom_MeasurementMode_unsigned_char_ctor

// @f4 0x14192c9f0
namespace ns_hkpRagdollLimitsData_Atoms_ctor {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
    uint8_t pad2[0x6e];
    unsigned short m70; // +0x70
    unsigned char m72; // +0x72
    uint8_t pad73[0x1d];
    unsigned short m90; // +0x90
    unsigned char m92; // +0x92
    uint8_t pad93[0x3];
    unsigned char m96; // +0x96
    uint8_t pad97[0x19];
    unsigned short mb0; // +0xb0
    unsigned char mb2; // +0xb2
    uint8_t padb3[0x3];
    unsigned char mb6; // +0xb6
};


Object* hkpRagdollLimitsData_Atoms_ctor(Object* apArg1)
{
    apArg1->m0 = 4;
    apArg1->m70 = 0xf;
    (&apArg1->m72)[0] = 1;
    apArg1->m90 = 0x10;
    apArg1->m92 = 1;
    apArg1->m96 = 0;
    (&apArg1->mb0)[0] = 0x10;
    apArg1->mb2 = 1;
    apArg1->mb6 = 0;
    return apArg1;
}
}   // namespace ns_hkpRagdollLimitsData_Atoms_ctor

// @f4 0x14192ca40
namespace ns_hkpConeLimitConstraintAtom_ctor {
// addr: 0x14192ca40
// src: reasoned (Havok cone limit constraint atom initialisation)
//
// Tags the atom with the cone limit type, enables it, and starts with no
// offset between the atom and the angle offset.

enum AtomType
{
	TYPE_CONE_LIMIT = 0x10
};

struct hkAtomTypeEnum
{
	unsigned short m_storage;

	hkAtomTypeEnum(AtomType e) : m_storage((unsigned short)e) {}
};

struct hkBool
{
	char m_bool;

	hkBool& operator=(bool b) { m_bool = (char)b; return *this; }
};

struct hkpConstraintAtom
{
	hkAtomTypeEnum m_type;          // +0x00

	hkpConstraintAtom(AtomType type) : m_type(type) {}
};

struct hkpConeLimitConstraintAtom : public hkpConstraintAtom
{
	hkBool m_isEnabled;             // +0x02
	unsigned char m_twistAxisInA;             // +0x03
	unsigned char m_refAxisInB;               // +0x04
	unsigned char m_angleMeasurementMode;     // +0x05
	unsigned char m_memOffsetToAngleOffset;   // +0x06
	float         m_minAngle;                 // +0x08
	float         m_maxAngle;                 // +0x0c
	float         m_angularLimitsTauFactor;   // +0x10
	unsigned char m_padding[12];              // +0x14

	hkpConeLimitConstraintAtom();
};

hkpConeLimitConstraintAtom::hkpConeLimitConstraintAtom()
	: hkpConstraintAtom(TYPE_CONE_LIMIT)
{
	m_isEnabled = true;
	m_memOffsetToAngleOffset = 0;
}
}   // namespace ns_hkpConeLimitConstraintAtom_ctor

// @f4 0x14192ca60
namespace ns_hkpSetLocalRotationsConstraintAtom_ctor {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
};


Object* hkpSetLocalRotationsConstraintAtom_ctor(Object* apArg1)
{
    apArg1->m0 = 4;
    return apArg1;
}
}   // namespace ns_hkpSetLocalRotationsConstraintAtom_ctor

// @f4 0x14192ca70
namespace ns_hkpTwistLimitConstraintAtom_ctor {
// addr: 0x14192ca70
// src: REASONED: small value/type descriptor constructor

struct Value
{
    unsigned short m_bits;
    Value(int v) { m_bits = (unsigned short)v; }
};

class Descriptor
{
public:
    Descriptor();

    Value m_value;  // +0x00
    unsigned char   m_type;   // +0x02
};

Descriptor::Descriptor()
    : m_value(0x0f), m_type(1)
{
}
}   // namespace ns_hkpTwistLimitConstraintAtom_ctor

// @f4 0x14192ca80
namespace ns_hkpRagdollLimitsData_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkpRagdollLimitsData_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkpRagdollLimitsData_dtor

// @f4 0x14192ca90
namespace ns_hkpRagdollLimitsData_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkpRagdollLimitsData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkpRagdollLimitsData_operator_delete

// @f4 0x14192caf0
namespace ns_hkpRagdollLimitsData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xf0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkpRagdollLimitsData_scalar_deleting_dtor
