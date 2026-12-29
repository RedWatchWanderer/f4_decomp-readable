// Functions of bsshader/BSPSysLODModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <d3d11.h>
#include <type_traits>

// @f4 0x1428c7c10
namespace ns_BSPSysLODModifier_CopyMembers {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
};

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
};

void NiPSysModifier_CopyMembers();

void BSPSysLODModifier_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiPSysModifier_CopyMembers();
	apArg1->u30 = apThis->u30;
	apArg1->u34 = apThis->u34;
	apArg1->u38 = apThis->u38;
	unsigned int u3c2 = apThis->u3c;
	apArg1->u3c = u3c2;
}
}   // namespace ns_BSPSysLODModifier_CopyMembers

// @f4 0x1428c7c50
namespace ns_BSPSysLODModifier_LoadBinary {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSPSysLODModifier@@); the fields this function streams
struct BSPSysLODModifierLoadView {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t value18;  // 18
    uint32_t unk1C;
    void* unk20;
    void* unk28;
    uint32_t value30;  // 30
    uint32_t value34;  // 34
    uint32_t value38;  // 38
    uint32_t value3C;  // 3C
};

void NiPSysModifier_LoadBinary(BSPSysLODModifierLoadView* object, PairStream& stream);  // the base class's LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by BSPSysLODModifier) and RTTI. Streams the base part, then
// 4 fields in the order the format keeps them, and sets the word at +0x18 to 1.
void LoadBinary(BSPSysLODModifierLoadView* object, PairStream& stream)
{
    NiPSysModifier_LoadBinary(object, stream);
    PairLoadBinary(stream, object->value30);
    PairLoadBinary(stream, object->value34);
    PairLoadBinary(stream, object->value38);
    PairLoadBinary(stream, object->value3C);
    object->value18 = 1;
}
}   // namespace ns_BSPSysLODModifier_LoadBinary

// @f4 0x1428c7d00
namespace ns_BSPSysLODModifier_LinkObject {
void NiPSysModifier_LinkObject();

void BSPSysLODModifier_LinkObject(void)
{
    NiPSysModifier_LinkObject();
    return;
}
}   // namespace ns_BSPSysLODModifier_LinkObject

// @f4 0x1428c7d10
namespace ns_BSPSysLODModifier_RegisterStreamables {
void NiPSysModifier_RegisterStreamables();

void BSPSysLODModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}
}   // namespace ns_BSPSysLODModifier_RegisterStreamables

// @f4 0x1428c7d20
namespace ns_BSPSysLODModifier_SaveBinary {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSPSysLODModifier@@); the fields this function streams
struct BSPSysLODModifierStreamView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t value30;  // 30
    uint32_t value34;  // 34
    uint32_t value38;  // 38
    uint32_t value3C;  // 3C
};

void NiPSysModifier_SaveBinary(BSPSysLODModifierStreamView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by BSPSysLODModifier) and RTTI. Streams the base part, then
// 4 fields in the order the format keeps them.
void SaveBinary(BSPSysLODModifierStreamView* object, PairStream& stream)
{
    NiPSysModifier_SaveBinary(object, stream);
    PairSaveBinary(stream, object->value30);
    PairSaveBinary(stream, object->value34);
    PairSaveBinary(stream, object->value38);
    PairSaveBinary(stream, object->value3C);
}
}   // namespace ns_BSPSysLODModifier_SaveBinary

// @f4 0x1428c7f90
namespace ns_BSPSysLODModifier_Update {
// Target: BSPSysLODModifier_Update (170 bytes)
struct R { char pad[0x108]; unsigned __int64 flags; char pad2[0x1b8 - 0x110]; float value; };
struct Q { char pad[0x48]; R* r; };
struct P { char pad[0x138]; Q* q; char pad2[0x188 - 0x140]; float cur; float prev; float other; };
struct Obj { char pad[0x20]; P* p; char pad2[0x30 - 0x28]; float lo; float hi; float b; float a; };

bool BSPSysLODModifier_Update(Obj* self)
{
    P* p = self->p;
    Q* q = p->q;
    if (q) {
        R* r = q->r;
        float a = 1.0f;
        float b = 1.0f;
        if (!(bool)((r->flags >> 15) & 1) && r->value > self->lo) {
            float v = r->value;
            if (v > self->hi) {
                b = self->b;
                a = self->a;
            } else {
                float t = (v - self->lo) / (self->hi - self->lo);
                b = (self->b - 1.0f) * t + 1.0f;
                a = (self->a - 1.0f) * t + 1.0f;
            }
        }
        p->prev = p->cur;
        p->cur = b;
        self->p->other = a;
    }
    return true;
}
}   // namespace ns_BSPSysLODModifier_Update

// @f4 0x1428c8040
namespace ns_BSPSysLODModifier_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
};
extern void* BSPSysLODModifier_vftable[];
void NiPSysModifier_ctor(Object* apThis);

Object* BSPSysLODModifier_ctor(Object* apThis)
{
	NiPSysModifier_ctor(apThis);
	apThis->pVtable = BSPSysLODModifier_vftable;
	apThis->u30 = 0x3f800000;
	apThis->u34 = 0x3f800000;
	apThis->u38 = 0x3f800000;
	apThis->u3c = 0x3f800000;
	return apThis;
}
}   // namespace ns_BSPSysLODModifier_ctor

// @f4 0x1428c8090
namespace ns_CreateNS_BSPSysLODModifier_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSPSysLODModifier_CreateObject();

void CreateNS_BSPSysLODModifier_Create(void)
{
    BSPSysLODModifier_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSPSysLODModifier_Create

// @f4 0x1428c80b0
namespace ns_BSPSysLODModifier_scalar_deleting_dtor {
struct MemoryManager;
class NiPSysModifier;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void NiPSysModifier_dtor(NiPSysModifier* modifier);

NiPSysModifier* BSPSysLODModifier_scalar_deleting_dtor(NiPSysModifier* modifier, uint32_t flags)
{
    NiPSysModifier_dtor(modifier);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, modifier, false);
    }
    return modifier;
}
}   // namespace ns_BSPSysLODModifier_scalar_deleting_dtor

// @f4 0x1428c8110
namespace ns_BSPSysLODModifier_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSPSysLODModifier_ms_RTTI;

class BSPSysLODModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPSysLODModifier::GetRTTI() const
{
    return &BSPSysLODModifier_ms_RTTI;
}
}   // namespace ns_BSPSysLODModifier_GetRTTI

// @f4 0x1428c8120
namespace ns_NiParticleSystem_SetLODEmitScale {
// A float kept in a one-member struct.
struct NiParticleSystem_SetLODEmitScale_Value
{
    float value;
};

// Reasoned: sets the value at 0x188, keeping the old one at 0x18c.
struct NiParticleSystem_SetLODEmitScale_Object
{
    void NiParticleSystem_SetLODEmitScale(float value);

    uint8_t unk000[0x188];
    NiParticleSystem_SetLODEmitScale_Value current;  // 0x188
    NiParticleSystem_SetLODEmitScale_Value previous; // 0x18c
};

void NiParticleSystem_SetLODEmitScale_Object::NiParticleSystem_SetLODEmitScale(float value)
{
    NiParticleSystem_SetLODEmitScale_Value old = current;
    current.value = value;
    previous = old;
}
}   // namespace ns_NiParticleSystem_SetLODEmitScale

// @f4 0x1428c8140
namespace ns_NiParticleSystem_SetLODSizeScale {
void NiParticleSystem_SetLODSizeScale(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x190) = value;
}
}   // namespace ns_NiParticleSystem_SetLODSizeScale

// @f4 0x142b4fc60
namespace ns_init_BSPSysLODModifier_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPSysLODModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysLODModifier type by name.  src: STRING "BSPSysLODModifier"
void init_BSPSysLODModifier_ms_RTTI()
{
    NiRTTI_ctor(&BSPSysLODModifier_ms_RTTI, "BSPSysLODModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace ns_init_BSPSysLODModifier_ms_RTTI
