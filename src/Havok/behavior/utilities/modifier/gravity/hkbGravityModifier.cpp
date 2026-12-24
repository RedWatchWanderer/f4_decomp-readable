// Functions of Havok/behavior/utilities/modifier/gravity/hkbGravityModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x141f50b40
namespace ns_hkbGravityModifier_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    __m128 m60; // +0x60
    int m70; // +0x70
    uint8_t pad74[0xc];
    __m128 m80; // +0x80
    int m90; // +0x90
};


extern __m128 g_vectorfConstants_2_m128_f32_0;
extern unsigned char hkbGravityModifier_vftable[];
void hkbNode_ctor_hkbNodeType(void*, int);

void* hkbGravityModifier_ctor_void(Object* apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1, 0x67);
    apArg1->m50 = 1;
    apArg1->m0 = hkbGravityModifier_vftable;
    apArg1->m60 = g_vectorfConstants_2_m128_f32_0;
    (&apArg1->m70)[0] = 0x411ccccd;
    apArg1->m80 = g_vectorfConstants_2_m128_f32_0;
    (&apArg1->m90)[0] = 0;
    return apArg1;
}
}   // namespace ns_hkbGravityModifier_ctor_void

// @f4 0x141f50ba0
namespace ns_hkbGravityModifier_activate {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkbContext;

class hkbGravityModifier
{
public:
    virtual void activate(const hkbContext& context);

    uint8_t unknown008[0x58];
    __m128 unknown060;
    uint8_t unknown070[0x10];
    __m128 unknown080;
    uint32_t unknown090;
};

void hkbGravityModifier_activate(hkbGravityModifier* object, const hkbContext& context)
{
    __m128 value = object->unknown060;
    object->unknown090 = 0;
    object->unknown080 = value;
}
}   // namespace ns_hkbGravityModifier_activate

// @f4 0x141f50bc0
namespace ns_hkbGravityModifier_update {
struct Object
{
    uint8_t unk00[0x90];
    float value;
};

void hkbGravityModifier_update(Object* object, float unused, float delta)
{
    object->value += delta;
}
}   // namespace ns_hkbGravityModifier_update

// @f4 0x141f50be0
namespace ns_hkbGravityModifier_modify {
// src: PC_PDB_2019 0x141f50be0
// hkbGravityModifier::modify

class hkbContext
{
public:
	const hkVector4f& getWorldUpWS() const;
};

class hkbGeneratorOutput
{
public:
	struct TrackHeader
	{
		int16_t m_capacity;
		int16_t m_numData;
		int16_t m_dataOffset;
		int16_t m_elementSizeBytes;
		float m_onFraction;
		int8_t m_flags;
		int8_t m_type;
	};

	struct TrackMasterHeader
	{
		int32_t m_numBytes;
		int32_t m_numTracks;
		int8_t m_unused[8];
	};

	struct Tracks
	{
		TrackMasterHeader m_masterHeader;
		TrackHeader m_trackHeaders[1];
	};

	struct WorldFromModel
	{
		hkVector4f m_translation;
		hkQuaternionf m_rotation;
	};

	WorldFromModel& accessWorldFromModel()
	{
		return *reinterpret_cast<WorldFromModel*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[0].m_dataOffset);
	}

	Tracks* m_tracks;
	bool m_deleteTracks;
};

class hkbModifier
{
public:
	virtual ~hkbModifier();

	void* m_memSizeAndFlags;
	void* m_variableBindingSet;
	void* m_cachedBindables[3];
	void* m_name;
	void* m_userData;
	void* m_id;
	void* m_enable;
	void* m_padModifier;
	void* m_reserved;
};

class hkbGravityModifier : public hkbModifier
{
public:
	virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);

	hkVector4f m_initialVelocityInMS;
	float m_gravityConstant;
	hkVector4f m_currentVelocityInMS;
	float m_secondsElapsed;
};

void hkbGravityModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
	if (!(m_secondsElapsed <= 0.0f))
	{
		const hkVector4f& up = context.getWorldUpWS();

		const hkSimdFloat32 scale = -(m_gravityConstant * m_secondsElapsed);
		hkVector4f velocityDueToGravityInWS;
		velocityDueToGravityInWS.setMul(scale, up);

		hkVector4f velocityDueToGravity;
		velocityDueToGravity.setRotatedInverseDir(inOut.accessWorldFromModel().m_rotation, velocityDueToGravityInWS);
		m_currentVelocityInMS.add(velocityDueToGravity);

		hkVector4f currentVelocityInWS;
		currentVelocityInWS.setRotatedDir(inOut.accessWorldFromModel().m_rotation, m_currentVelocityInMS);

		hkSimdFloat32 elapsed;
		elapsed.setFromFloat(m_secondsElapsed);
		inOut.accessWorldFromModel().m_translation.addMul(elapsed, currentVelocityInWS);

		m_secondsElapsed = 0.0f;
	}
}
}   // namespace ns_hkbGravityModifier_modify

// @f4 0x141f50cc0
namespace ns_hkbGravityModifier_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 141f50cc0 hkbGravityModifier::hkbGravityModifier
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
class hkbGravityModifier : public hkbModifier {
public:
  virtual ~hkbGravityModifier();
  hkbGravityModifier(hkFinishLoadedObjectFlag f);
};
hkbGravityModifier::hkbGravityModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  if (f.m_finishing) m_flagByte = 0x67;
}
}   // namespace ns_hkbGravityModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f50d00
namespace ns_hkbGravityModifier_operator_delete {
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

void hkbGravityModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbGravityModifier_operator_delete

// @f4 0x141f50d50
namespace ns_hkbGravityModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbNode_dtor(void* self);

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
    hkbNode_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbGravityModifier_scalar_deleting_dtor
