// Functions of shared/tempeffects/BSTempEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include <string.h>

// @f4 0x14072e410
namespace ns_ITempEffectFactory_GetFactory {
extern "C" void* memset_2(void* dest, int value, size_t count);
extern "C" uint8_t bTempEffectFactoriesInitialized_BSTempEffect;
extern "C" uint64_t pTempEffectFactoriesA_BSTempEffect[12];

extern "C" void* ITempEffectFactory_GetFactory(uint8_t index)
{
    if (bTempEffectFactoriesInitialized_BSTempEffect == 0) {
        memset_2(pTempEffectFactoriesA_BSTempEffect, 0, 0x60);
        bTempEffectFactoriesInitialized_BSTempEffect = 1;
    }
    if (index < 0xC) {
        return reinterpret_cast<void*>(pTempEffectFactoriesA_BSTempEffect[index]);
    }
    return nullptr;
}
}   // namespace ns_ITempEffectFactory_GetFactory

// @f4 0x14072e470
namespace ns_ITempEffectFactory_RegisterFactory {
extern "C" void* memset_2(void* dest, int value, size_t count);
extern "C" uint8_t bTempEffectFactoriesInitialized_BSTempEffect;
extern "C" void* pTempEffectFactoriesA_BSTempEffect;

extern "C" void ITempEffectFactory_RegisterFactory(uint8_t index, void* value)
{
    if (bTempEffectFactoriesInitialized_BSTempEffect == 0) {
        memset_2(&pTempEffectFactoriesA_BSTempEffect, 0, 0x60);
        bTempEffectFactoriesInitialized_BSTempEffect = 1;
    }
    if (index < 0xC) {
        reinterpret_cast<void**>(&pTempEffectFactoriesA_BSTempEffect)[index] = value;
    }
}
}   // namespace ns_ITempEffectFactory_RegisterFactory

// @f4 0x14072e4d0
namespace ns_ITempEffectFactory_UnregisterFactory {
extern "C" void* memset_2(void* dest, int value, size_t count);
extern "C" uint8_t bTempEffectFactoriesInitialized_BSTempEffect;
extern "C" uint8_t pTempEffectFactoriesA_BSTempEffect;

extern "C" void ITempEffectFactory_UnregisterFactory(uint8_t index)
{
    if (bTempEffectFactoriesInitialized_BSTempEffect == 0) {
        memset_2(&pTempEffectFactoriesA_BSTempEffect, 0, 0x60);
        bTempEffectFactoriesInitialized_BSTempEffect = 1;
    }
    if (index < 0xC) {
        *reinterpret_cast<uint64_t*>(&pTempEffectFactoriesA_BSTempEffect + index * 8) = 0;
    }
}
}   // namespace ns_ITempEffectFactory_UnregisterFactory

// @f4 0x14072e530
namespace ns_BSTempEffect_ctor_void {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned char u24;
	char pad25[0x3];
	unsigned int u28;
};
extern void* BSTempEffect_vftable[];
void NiObject_ctor(Object* apThis);

Object* BSTempEffect_ctor_void(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = BSTempEffect_vftable;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u24 = 0;
	apThis->u28 = 0;
	return apThis;
}
}   // namespace ns_BSTempEffect_ctor_void

// @f4 0x14072e570
namespace ns_BSTempEffect_ctor_TESObjectCELL_float {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	float f10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned char u24;
	char pad25[0x3];
	unsigned int u28;
};

extern unsigned int BSTempEffect_uiNextID;
extern void* BSTempEffect_vftable[];
void NiObject_ctor();

Object* BSTempEffect_ctor_TESObjectCELL_float(Object* apThis, unsigned __int64 auiArg1, float afArg2)
{
	NiObject_ctor();
	apThis->u18 = auiArg1;
	apThis->f10 = afArg2;
	apThis->u20 = 0;
	apThis->u24 = 0;
	apThis->pVtable = BSTempEffect_vftable;
	apThis->u28 = BSTempEffect_uiNextID;
	BSTempEffect_uiNextID = (BSTempEffect_uiNextID + 1) == 0xffffffff ? 1 : (BSTempEffect_uiNextID + 1);
	return apThis;
}
}   // namespace ns_BSTempEffect_ctor_TESObjectCELL_float

// @f4 0x14072e5f0
namespace ns_BSTempEffect_dtor {
// src: RTTI
struct NiRefObject {
    void* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

extern uint32_t NiRefObject_ms_uiObjects;
extern void* NiRefObject_vftable;

void BSTempEffect_dtor(NiRefObject* object)
{
    object->unk18 = 0;
    object->unk10 = 0;
    object->unk20 = 0;
    object->unk24 = 0;
    object->vtable = &NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
}
}   // namespace ns_BSTempEffect_dtor

// @f4 0x14072e620
namespace ns_BSTempEffect_Update {
// Ages the effect by the elapsed time; whether it is still within its lifetime.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (NiObject)
// src: RTTI (BSTempEffect); the fields are named in our own words
class BSTempEffect : public NiObject
{
public:
    bool Update(float elapsed);

    float lifetime;   // 010
    unsigned char unknown014[0xC];
    float age;        // 020
};

bool BSTempEffect::Update(float elapsed)
{
    age += elapsed;
    return !(age > lifetime);
}
}   // namespace ns_BSTempEffect_Update

// @f4 0x14072e640
namespace ns_BSTempEffect_Get3D {
class BSTempEffect;

int BSTempEffect_Get3D(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_Get3D

// @f4 0x14072e650
namespace ns_BSTempEffect_SaveGame {
struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    float    unk10;
    uint64_t unk14;
    float    unk20;
    uint8_t  unk24;
    uint32_t unk28;
};

struct Writer
{
    uint32_t unk00;
    uint32_t unk04;
    uint8_t* data;
    uint32_t capacity;
    uint32_t used;
};

void BGSSaveGameBuffer_ExpandBuffer(void* writer, uint32_t size);

static inline void WriterFloat(Writer* writer, float value)
{
    uint32_t end = writer->used + 4;
    if (end > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, end);

    *(float*)&writer->data[writer->used] = value;
    writer->used = end;
}

static inline void WriterByte(Writer* writer, uint8_t value)
{
    uint32_t end = writer->used + 1;
    if (end > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, end);

    writer->data[writer->used] = value;
    writer->used = end;
}

static inline void WriterUInt32(Writer* writer, uint32_t value)
{
    uint32_t end = writer->used + 4;
    if (end > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, end);

    *(uint32_t*)&writer->data[writer->used] = value;
    writer->used = end;
}

void BSTempEffect_SaveGame(Object* location, Writer* writer)
{
    WriterFloat(writer, location->unk10);
    WriterFloat(writer, location->unk20);
    WriterByte(writer, location->unk24);
    WriterUInt32(writer, location->unk28);
}
}   // namespace ns_BSTempEffect_SaveGame

// @f4 0x14072e730
namespace ns_BSTempEffect_LoadGame {
struct Object;

struct Member10_Object
{
	char data[0x10];
};

struct Member20_Object
{
	char data[0x4];
};

struct Member24_Object
{
	char data[0x4];
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member20_Object k20;
	Member24_Object k24;
	Member28_Object k28;
};

void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void BSTempEffect_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k10, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k20, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k24, 1, 1);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k28, 4, 4);
}
}   // namespace ns_BSTempEffect_LoadGame

// @f4 0x14072e7b0
namespace ns_BSTempEffect_FinishLoadGame {
// Does nothing (an empty override or callback).
void BSTempEffect_FinishLoadGame()
{
}
}   // namespace ns_BSTempEffect_FinishLoadGame

// @f4 0x14072e7c0
namespace ns_BSTempEffect_CreateEffectForLoadGame {
class DispatchInterface_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t memset_2(uint64_t, uint32_t, uint32_t);

extern uint8_t bTempEffectFactoriesInitialized_BSTempEffect;
extern unsigned char pTempEffectFactoriesA_BSTempEffect[];

uint64_t BSTempEffect_CreateEffectForLoadGame(uint32_t arg1)
{
    const uint8_t value101 = bTempEffectFactoriesInitialized_BSTempEffect;
    if (!(value101 != 0)) {
        memset_2(reinterpret_cast<uintptr_t>(pTempEffectFactoriesA_BSTempEffect), 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x60));
        bTempEffectFactoriesInitialized_BSTempEffect = 1;
    }
    if (!(static_cast<uint8_t>(arg1) >= 12)) {
        const uint64_t value571 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uintptr_t>(pTempEffectFactoriesA_BSTempEffect) + (static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg1))) * 8));
        if (!(value571 == 0)) {
            const uint64_t value661 = *reinterpret_cast<const uint64_t*>(value571);
            return reinterpret_cast<DispatchInterface_4f*>(value571)->Invoke();
        } else {
            return static_cast<uint64_t>(0);
        }
    } else {
        return static_cast<uint64_t>(0);
    }
}
}   // namespace ns_BSTempEffect_CreateEffectForLoadGame

// @f4 0x14072e830
namespace ns_BSTempEffect_IsInterfaceEffect {
namespace {
class BSTempEffectScreenSpaceDecal;
}

bool BSTempEffect_IsInterfaceEffect(const BSTempEffectScreenSpaceDecal*)
{
    return false;
}
}   // namespace ns_BSTempEffect_IsInterfaceEffect

// @f4 0x14072e840
namespace ns_BSTempEffect_GetStackable {
namespace {
class BSTempEffectScreenSpaceDecal;
}

bool BSTempEffect_GetStackable(const BSTempEffectScreenSpaceDecal*)
{
    return false;
}
}   // namespace ns_BSTempEffect_GetStackable

// @f4 0x14072e850
namespace ns_BSTempEffect_GetStackableMatch {
namespace {
class BSTempEffectScreenSpaceDecal;
}

bool BSTempEffect_GetStackableMatch(const BSTempEffectScreenSpaceDecal*)
{
    return false;
}
}   // namespace ns_BSTempEffect_GetStackableMatch

// @f4 0x14072e860
namespace ns_BSTempEffect_Push {
// Does nothing (an empty override or callback).
void BSTempEffect_Push()
{
}
}   // namespace ns_BSTempEffect_Push

// @f4 0x14072e870
namespace ns_BSTempEffect_Pop {
// Does nothing (an empty override or callback).
void BSTempEffect_Pop()
{
}
}   // namespace ns_BSTempEffect_Pop

// @f4 0x14072e880
namespace ns_BSTempEffect_HandleDeferredDelete {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	char pad08[0x10];
	unsigned __int64 u18;
};

void BSTempEffect_HandleDeferredDelete(Object* apThis)
{
	apThis->u18 = 0;
	apThis->V57();
}
}   // namespace ns_BSTempEffect_HandleDeferredDelete

// @f4 0x14072e8a0
namespace ns_lambda_36026d71_ctor {
void* lambda_36026d71_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_lambda_36026d71_ctor

// @f4 0x14072e8b0
namespace ns_lambda_36026d71_operator_call {
void BSResource_EntryDBBase_ReleaseEntry_BGSAIWorldLocation(void*);

void lambda_36026d71_operator_call(void* apArg1)
{
    BSResource_EntryDBBase_ReleaseEntry_BGSAIWorldLocation(*(void**)apArg1);
}
}   // namespace ns_lambda_36026d71_operator_call

// @f4 0x14072e8c0
namespace ns_lambda_d22cca8f_ctor {
void* lambda_d22cca8f_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_lambda_d22cca8f_ctor

// @f4 0x14072e8d0
namespace ns_lambda_d22cca8f_operator_call {
void BSResource_EntryDBBase_ReleaseEntry_BGSAIWorldLocation_3(void*);

void lambda_d22cca8f_operator_call(void* apArg1)
{
    BSResource_EntryDBBase_ReleaseEntry_BGSAIWorldLocation_3(*(void**)apArg1);
}
}   // namespace ns_lambda_d22cca8f_operator_call

// @f4 0x14072e8e0
namespace ns_ConcreteTempEffectFactory_BSTempEffect_1_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char ConcreteTempEffectFactory_BSTempEffect_1_vftable[];
extern unsigned char bTempEffectFactoriesInitialized_BSTempEffect;
extern unsigned char pTempEffectFactoriesA_BSTempEffect[];
extern void* pTempEffectFactoriesA_1;
void memset_2(void*, int, int);

void* ConcreteTempEffectFactory_BSTempEffect_1_ctor(Object* __restrict apArg1)
{
    apArg1->m0 = ConcreteTempEffectFactory_BSTempEffect_1_vftable;
    if (!bTempEffectFactoriesInitialized_BSTempEffect)
    {
        memset_2(pTempEffectFactoriesA_BSTempEffect, 0, 0x60 + 0);
        bTempEffectFactoriesInitialized_BSTempEffect = 1;
        pTempEffectFactoriesA_1 = apArg1;
        return apArg1;
    }
    pTempEffectFactoriesA_1 = apArg1;
    return apArg1;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_1_ctor

// @f4 0x14072e940
namespace ns_ConcreteTempEffectFactory_BSTempEffect_4_ctor {
extern "C" void* ConcreteTempEffectFactory_BSTempEffect_4_vftable;
extern "C" void memset_2(void* dst, int value, size_t size);
extern "C" char bTempEffectFactoriesInitialized_BSTempEffect;
extern "C" char pTempEffectFactoriesA_BSTempEffect;
extern "C" void* pTempEffectFactoriesA_4;

struct ConcreteTempEffectFactory {
    void* vtable;
};

extern "C" ConcreteTempEffectFactory* ConcreteTempEffectFactory_BSTempEffect_4_ctor(ConcreteTempEffectFactory* self)
{
    if (bTempEffectFactoriesInitialized_BSTempEffect == 0) {
        self->vtable = &ConcreteTempEffectFactory_BSTempEffect_4_vftable;
        memset_2(&pTempEffectFactoriesA_BSTempEffect, 0, 0x60);
        bTempEffectFactoriesInitialized_BSTempEffect = 1;
        pTempEffectFactoriesA_4 = self;
    } else {
        self->vtable = &ConcreteTempEffectFactory_BSTempEffect_4_vftable;
        pTempEffectFactoriesA_4 = self;
    }
    return self;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_4_ctor

// @f4 0x14072e9a0
namespace ns_ConcreteTempEffectFactory_BSTempEffect_5_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char ConcreteTempEffectFactory_BSTempEffect_5_vftable[];
extern unsigned char bTempEffectFactoriesInitialized_BSTempEffect;
extern unsigned char pTempEffectFactoriesA_BSTempEffect[];
extern void* pTempEffectFactoriesA_5;
void memset_2(void*, int, int);

void* ConcreteTempEffectFactory_BSTempEffect_5_ctor(Object* __restrict apArg1)
{
    apArg1->m0 = ConcreteTempEffectFactory_BSTempEffect_5_vftable;
    if (!bTempEffectFactoriesInitialized_BSTempEffect)
    {
        memset_2(pTempEffectFactoriesA_BSTempEffect, 0, 0x60 + 0);
        bTempEffectFactoriesInitialized_BSTempEffect = 1;
        pTempEffectFactoriesA_5 = apArg1;
        return apArg1;
    }
    pTempEffectFactoriesA_5 = apArg1;
    return apArg1;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_5_ctor

// @f4 0x14072ea00
namespace ns_ConcreteTempEffectFactory_BSTempEffect_7_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char ConcreteTempEffectFactory_BSTempEffect_7_vftable[];
extern unsigned char bTempEffectFactoriesInitialized_BSTempEffect;
extern unsigned char pTempEffectFactoriesA_BSTempEffect[];
extern void* pTempEffectFactoriesA_7;
void memset_2(void*, int, int);

void* ConcreteTempEffectFactory_BSTempEffect_7_ctor(Object* __restrict apArg1)
{
    apArg1->m0 = ConcreteTempEffectFactory_BSTempEffect_7_vftable;
    if (!bTempEffectFactoriesInitialized_BSTempEffect)
    {
        memset_2(pTempEffectFactoriesA_BSTempEffect, 0, 0x60 + 0);
        bTempEffectFactoriesInitialized_BSTempEffect = 1;
        pTempEffectFactoriesA_7 = apArg1;
        return apArg1;
    }
    pTempEffectFactoriesA_7 = apArg1;
    return apArg1;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_7_ctor

// @f4 0x14072ea60
namespace ns_ConcreteTempEffectFactory_BSTempEffect_1_dtor {
extern unsigned char bTempEffectFactoriesInitialized_BSTempEffect;
extern unsigned char pTempEffectFactoriesA_BSTempEffect[];
extern unsigned char pTempEffectFactoriesA_1[];
extern unsigned char ConcreteTempEffectFactory_BSTempEffect_1_vftable[];
extern unsigned char ITempEffectFactory_vftable[];
void* memset(void*, int, size_t);

void ConcreteTempEffectFactory_BSTempEffect_1_dtor(void* __restrict apArg1)
{
    void* __restrict lValue = ConcreteTempEffectFactory_BSTempEffect_1_vftable;
    *(void**)apArg1 = lValue;
    if (bTempEffectFactoriesInitialized_BSTempEffect == 0)
    {
        memset(pTempEffectFactoriesA_BSTempEffect, 0, 0x60);
        bTempEffectFactoriesInitialized_BSTempEffect = 1;
    }
    lValue = ITempEffectFactory_vftable;
    *(void**)pTempEffectFactoriesA_1 = 0;
    *(void**)apArg1 = lValue;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_1_dtor

// @f4 0x14072eab0
namespace ns_ConcreteTempEffectFactory_BSTempEffect_4_dtor {
// The vtable installed first, from the inlined construction of the concrete
// factory.  src: RTTI (??_7?$ConcreteTempEffectFactory@VBSTempEffect@@$03@@6B@)
extern char ConcreteTempEffectFactory_BSTempEffect_4_vftable[];
// The interface vtable installed last.  src: RTTI (??_7ITempEffectFactory@@6B@)
extern char ITempEffectFactory_vftable[];

// The one-time initialisation guard, the zeroed static block it protects and
// the singleton slot cleared on every construction.  src: data references
extern char bTempEffectFactoriesInitialized_BSTempEffect;
extern char pTempEffectFactoriesA_BSTempEffect[0x60];
extern void* pTempEffectFactoriesA_4;

// Construct a temporary-effect factory.  The concrete vtable is written before
// the guarded static setup so the clear cannot be discarded, and the interface
// vtable is written after the singleton slot is cleared.
void ConcreteTempEffectFactory_BSTempEffect_4_dtor(void** self)
{
    if (bTempEffectFactoriesInitialized_BSTempEffect == 0 ? (*self = ConcreteTempEffectFactory_BSTempEffect_4_vftable, true) : (*self = ConcreteTempEffectFactory_BSTempEffect_4_vftable, false)) {
        memset(pTempEffectFactoriesA_BSTempEffect, 0, 0x60);
        bTempEffectFactoriesInitialized_BSTempEffect = 1;
    }
    pTempEffectFactoriesA_4 = 0;
    *self = ITempEffectFactory_vftable;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_4_dtor

// @f4 0x14072eb00
namespace ns_ConcreteTempEffectFactory_BSTempEffect_5_dtor {
extern unsigned char bTempEffectFactoriesInitialized_BSTempEffect;
extern unsigned char pTempEffectFactoriesA_BSTempEffect[];
extern unsigned char pTempEffectFactoriesA_5[];
extern unsigned char ConcreteTempEffectFactory_BSTempEffect_5_vftable[];
extern unsigned char ITempEffectFactory_vftable[];
void* memset(void*, int, size_t);

void ConcreteTempEffectFactory_BSTempEffect_5_dtor(void* __restrict apArg1)
{
    void* __restrict lValue = ConcreteTempEffectFactory_BSTempEffect_5_vftable;
    *(void**)apArg1 = lValue;
    if (bTempEffectFactoriesInitialized_BSTempEffect == 0)
    {
        memset(pTempEffectFactoriesA_BSTempEffect, 0, 0x60);
        bTempEffectFactoriesInitialized_BSTempEffect = 1;
    }
    lValue = ITempEffectFactory_vftable;
    *(void**)pTempEffectFactoriesA_5 = 0;
    *(void**)apArg1 = lValue;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_5_dtor

// @f4 0x14072eb50
namespace ns_ConcreteTempEffectFactory_BSTempEffect_7_dtor {
extern unsigned char bTempEffectFactoriesInitialized_BSTempEffect;
extern unsigned char pTempEffectFactoriesA_BSTempEffect[];
extern unsigned char pTempEffectFactoriesA_7[];
extern unsigned char ConcreteTempEffectFactory_BSTempEffect_7_vftable[];
extern unsigned char ITempEffectFactory_vftable[];
void* memset(void*, int, size_t);

void ConcreteTempEffectFactory_BSTempEffect_7_dtor(void* __restrict apArg1)
{
    void* __restrict lValue = ConcreteTempEffectFactory_BSTempEffect_7_vftable;
    *(void**)apArg1 = lValue;
    if (bTempEffectFactoriesInitialized_BSTempEffect == 0)
    {
        memset(pTempEffectFactoriesA_BSTempEffect, 0, 0x60);
        bTempEffectFactoriesInitialized_BSTempEffect = 1;
    }
    lValue = ITempEffectFactory_vftable;
    *(void**)pTempEffectFactoriesA_7 = 0;
    *(void**)apArg1 = lValue;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_7_dtor

// @f4 0x14072eba0
namespace ns_ConcreteTempEffectFactory_BSTempEffect_1_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char ITempEffectFactory_vftable[];
extern uint8_t ConcreteTempEffectFactory_BSTempEffect_1_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char bTempEffectFactoriesInitialized_BSTempEffect;
extern unsigned char pTempEffectFactoriesA_BSTempEffect[];
extern void* pTempEffectFactoriesA_1;
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* memset_2(void*, int, int);

Object* ConcreteTempEffectFactory_BSTempEffect_1_scalar_deleting_dtor(Object* __restrict apArg1, int apArg2)
{
    apArg1->m0 = ConcreteTempEffectFactory_BSTempEffect_1_vftable;
    if (!bTempEffectFactoriesInitialized_BSTempEffect)
    {
        memset_2(pTempEffectFactoriesA_BSTempEffect, 0, 0 + 0x60);
        bTempEffectFactoriesInitialized_BSTempEffect = 1;
    }
    pTempEffectFactoriesA_1 = 0;
    apArg1->m0 = ITempEffectFactory_vftable;
    if ((apArg2 & 0x1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_1_scalar_deleting_dtor

// @f4 0x14072ec40
namespace ns_ConcreteTempEffectFactory_BSTempEffect_4_scalar_deleting_dtor {
// The vtable installed before the guarded static setup, from the inlined
// construction of the concrete temporary-effect factory.  src: RTTI
extern char ConcreteTempEffectFactory_BSTempEffect_4_vftable[];
// The interface vtable installed last.  src: RTTI
extern char ITempEffectFactory_vftable[];

// The one-time initialisation guard and the zeroed static block it protects.  src: data references
extern char bTempEffectFactoriesInitialized_BSTempEffect;
extern char pTempEffectFactoriesA_BSTempEffect[0x60];
// The singleton slot cleared on every construction.  src: data references
extern void* pTempEffectFactoriesA_4;

// Registration state and the manager it registers with.  src: data references
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

// Manager helpers.  src: call sites
void MemoryManager_UpdateInitState(void* manager, void* state);
void MemoryManager_Deallocate(void* manager, void* factory, void* reserved);

// Construct a temporary-effect factory.  The concrete vtable is written before
// the guarded static setup so the clear cannot be discarded, and the interface
// vtable is written after the singleton slot is cleared.
void* ConcreteTempEffectFactory_BSTempEffect_5_scalar_deleting_dtor(void** self, uint32_t registerFactory)
{
    if (bTempEffectFactoriesInitialized_BSTempEffect == 0 ? (*self = ConcreteTempEffectFactory_BSTempEffect_4_vftable, true) : (*self = ConcreteTempEffectFactory_BSTempEffect_4_vftable, false)) {
        memset(pTempEffectFactoriesA_BSTempEffect, 0, 0x60);
        bTempEffectFactoriesInitialized_BSTempEffect = 1;
    }
    pTempEffectFactoriesA_4 = 0;
    *self = ITempEffectFactory_vftable;
    if (registerFactory & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_4_scalar_deleting_dtor

// @f4 0x14072ece0
namespace ns_ConcreteTempEffectFactory_BSTempEffect_5_scalar_deleting_dtor {
// The vtable installed before the guarded static setup, from the inlined
// construction of the concrete temporary-effect factory.  src: RTTI
extern char ConcreteTempEffectFactory_BSTempEffect_5_vftable[];
// The interface vtable installed last.  src: RTTI
extern char ITempEffectFactory_vftable[];

// The one-time initialisation guard and the zeroed static block it protects.  src: data references
extern char bTempEffectFactoriesInitialized_BSTempEffect;
extern char pTempEffectFactoriesA_BSTempEffect[0x60];
// The singleton slot cleared on every construction.  src: data references
extern void* pTempEffectFactoriesA_5;

// Registration state and the manager it registers with.  src: data references
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

// Manager helpers.  src: call sites
void MemoryManager_UpdateInitState(void* manager, void* state);
void MemoryManager_Deallocate(void* manager, void* factory, void* reserved);

// Construct a temporary-effect factory.  The concrete vtable is written before
// the guarded static setup so the clear cannot be discarded, and the interface
// vtable is written after the singleton slot is cleared.
void* ConcreteTempEffectFactory_BSTempEffect_5_scalar_deleting_dtor(void** self, uint32_t registerFactory)
{
    if (bTempEffectFactoriesInitialized_BSTempEffect == 0 ? (*self = ConcreteTempEffectFactory_BSTempEffect_5_vftable, true) : (*self = ConcreteTempEffectFactory_BSTempEffect_5_vftable, false)) {
        memset(pTempEffectFactoriesA_BSTempEffect, 0, 0x60);
        bTempEffectFactoriesInitialized_BSTempEffect = 1;
    }
    pTempEffectFactoriesA_5 = 0;
    *self = ITempEffectFactory_vftable;
    if (registerFactory & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_5_scalar_deleting_dtor

// @f4 0x14072ed80
namespace ns_ConcreteTempEffectFactory_BSTempEffect_7_scalar_deleting_dtor {
extern uint8_t bTempEffectFactoriesInitialized_BSTempEffect;
extern uint8_t pTempEffectFactoriesA_BSTempEffect[0x60];
extern void* pTempEffectFactoriesA_7;
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern const void* const ConcreteTempEffectFactory_BSTempEffect_7_vftable[];
extern const void* const ITempEffectFactory_vftable[];

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void memset_2(void* dest, uint32_t value, size_t count);

struct EffectFactory {
    const void* const* vtable;
};

EffectFactory* ConcreteTempEffectFactory_BSTempEffect_7_scalar_deleting_dtor(EffectFactory* __restrict object, uint32_t flags)
{
    object->vtable = ConcreteTempEffectFactory_BSTempEffect_7_vftable;

    if (bTempEffectFactoriesInitialized_BSTempEffect == 0) {
        memset_2(pTempEffectFactoriesA_BSTempEffect, 0, 0x60);
        bTempEffectFactoriesInitialized_BSTempEffect = 1;
    }

    pTempEffectFactoriesA_7 = 0;
    object->vtable = ITempEffectFactory_vftable;

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(object, false);
    }

    return object;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_7_scalar_deleting_dtor

// @f4 0x14072ee20
namespace ns_BSTempEffect_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
};


extern int MemoryManager_Instance_uiinitFence;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSTempEffect_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m18 = 0;
    apArg1->m10 = 0;
    apArg1->m20 = 0;
    apArg1->m24 = 0;
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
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
}   // namespace ns_BSTempEffect_scalar_deleting_dtor

// @f4 0x14072ee90
namespace ns_ConcreteTempEffectFactory_BSTempEffect_1_Create {
// The temporary effect's virtual table.
extern const void* const BSTempEffect_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct BSTempEffect
{
    const void* const* vtable; // 0x00
    uint64_t unk08;
    int unk10;                 // 0x10
    uint32_t unk14;
    void* unk18;               // 0x18
    int unk20;                 // 0x20
    bool unk24;                // 0x24
    uint8_t unk25;             // 0x25
    uint16_t unk26;            // 0x26
    int unk28;                 // 0x28
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);
void NiObject_ctor(BSTempEffect* effect);

BSTempEffect* ConcreteTempEffectFactory_BSTempEffect_1_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    BSTempEffect* effect = (BSTempEffect*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, 0);
    if (effect)
    {
        NiObject_ctor(effect);
        effect->vtable = BSTempEffect_vftable;
        effect->unk10 = 0;
        effect->unk18 = 0;
        effect->unk20 = 0;
        effect->unk24 = false;
        effect->unk28 = 0;

        return effect;
    }

    return 0;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_1_Create

// @f4 0x14072ef10
namespace ns_ConcreteTempEffectFactory_BSTempEffect_4_Create {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned char u24;
	char pad25[0x3];
	unsigned int u28;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSTempEffect_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void NiObject_ctor(Result1*);

Result1* ConcreteTempEffectFactory_BSTempEffect_4_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x30, 0, false));
	if (r1)
	{
	NiObject_ctor(r1);
	r1->pVtable = BSTempEffect_vftable;
	r1->u10 = 0;
	r1->u18 = 0;
	r1->u20 = 0;
	r1->u24 = 0;
	r1->u28 = 0;
	return r1;
	}
	return r1;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_4_Create

// @f4 0x14072ef90
namespace ns_ConcreteTempEffectFactory_BSTempEffect_5_Create {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned char u24;
	char pad25[0x3];
	unsigned int u28;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSTempEffect_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void NiObject_ctor(Result1*);

Result1* ConcreteTempEffectFactory_BSTempEffect_5_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x30, 0, false));
	if (r1)
	{
	NiObject_ctor(r1);
	r1->pVtable = BSTempEffect_vftable;
	r1->u10 = 0;
	r1->u18 = 0;
	r1->u20 = 0;
	r1->u24 = 0;
	r1->u28 = 0;
	return r1;
	}
	return r1;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_5_Create

// @f4 0x14072f010
namespace ns_ConcreteTempEffectFactory_BSTempEffect_7_Create {
struct HeapManager;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const void* BSTempEffect_vftable[];

void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void* MemoryManager_Allocate(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);
void NiObject_ctor(void* object);

// A temporary effect: an NiObject followed by its own state.
struct BSTempEffect
{
    const void* const* vtable;
    uint32_t refCount;
    uint32_t unk0C;
    uint32_t unk10;
    void* unk18;
    uint32_t unk20;
    bool unk24;
    uint32_t unk28;
};

BSTempEffect* ConcreteTempEffectFactory_BSTempEffect_7_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTempEffect* effect = static_cast<BSTempEffect*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BSTempEffect), 0, false));
    if (effect)
    {
        NiObject_ctor(effect);
        effect->vtable = BSTempEffect_vftable;
        effect->unk10 = 0;
        effect->unk18 = 0;
        effect->unk20 = 0;
        effect->unk24 = false;
        effect->unk28 = 0;
        return effect;
    }
    return 0;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_7_Create

// @f4 0x14072f090
namespace ns_BSTempEffect_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSTempEffect_ms_RTTI;

class BSTempEffect {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTempEffect::GetRTTI() const
{
    return &BSTempEffect_ms_RTTI;
}
}   // namespace ns_BSTempEffect_GetRTTI

// @f4 0x14072f0a0
namespace ns_BSTempEffect_GetType {
// src: RTTI .?AVBSTempEffect@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BSTempEffect {
public:
    virtual uint32_t GetType();  // vtable slot 47
};

// Returns the constant 7 for this class.
uint32_t BSTempEffect::GetType()
{
    return 7;
}
}   // namespace ns_BSTempEffect_GetType

// @f4 0x14072f0b0
namespace ns_InitializeFactories_BSTempEffect {
uint64_t memset_2(uint64_t, uint32_t, uint32_t);

extern uint8_t bTempEffectFactoriesInitialized_BSTempEffect;
extern unsigned char pTempEffectFactoriesA_BSTempEffect[];

void InitializeFactories_BSTempEffect()
{
    const uint8_t value1 = bTempEffectFactoriesInitialized_BSTempEffect;
    if (value1 != 0) {
        return;
    }
    memset_2(reinterpret_cast<uintptr_t>(pTempEffectFactoriesA_BSTempEffect), 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x60));
    bTempEffectFactoriesInitialized_BSTempEffect = 1;
    return;
}
}   // namespace ns_InitializeFactories_BSTempEffect

// @f4 0x142a63bc0
namespace ns_init_BSTempEffect_ms_RTTI {
extern unsigned char BSTempEffect_ms_RTTI[];
void NiRTTI_ctor(void*, const char*, int);

void init_BSTempEffect_ms_RTTI()
{
    NiRTTI_ctor(BSTempEffect_ms_RTTI, "BSTempEffect", 0);
}
}   // namespace ns_init_BSTempEffect_ms_RTTI

// @f4 0x142a63be0
namespace ns_init_sDebrisTempEffectFactory {
struct TempEffectRegistry
{
    char state[96];
};
struct TempEffectFactory;

extern bool bTempEffectFactoriesInitialized_BSTempEffect;
extern TempEffectRegistry pTempEffectFactoriesA_BSTempEffect;
extern TempEffectFactory* pTempEffectFactoriesA_5;
extern TempEffectFactory sDebrisTempEffectFactory;

void* memset_2(void* destination, int value, size_t size);
void atexit_sDebrisTempEffectFactory();
int atexit_atonexit(void (*cleanup)());

void init_sDebrisTempEffectFactory()
{
    if (!bTempEffectFactoriesInitialized_BSTempEffect)
    {
        memset_2(&pTempEffectFactoriesA_BSTempEffect, 0, sizeof(pTempEffectFactoriesA_BSTempEffect));
        bTempEffectFactoriesInitialized_BSTempEffect = true;
    }
    pTempEffectFactoriesA_5 = &sDebrisTempEffectFactory;
    atexit_atonexit(atexit_sDebrisTempEffectFactory);
}
}   // namespace ns_init_sDebrisTempEffectFactory

// @f4 0x142a63c30
namespace ns_init_sDefaultTempEffectFactory {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern uint8_t bTempEffectFactoriesInitialized_BSTempEffect;
extern unsigned char pTempEffectFactoriesA_BSTempEffect[];
extern unsigned char sDefaultTempEffectFactory[];
extern unsigned char* pTempEffectFactoriesA_7;

void atexit_sDefaultTempEffectFactory();
void atexit_atonexit(void (*destructor)());

void init_sDefaultTempEffectFactory()
{
    if (bTempEffectFactoriesInitialized_BSTempEffect == 0)
    {
        memset(pTempEffectFactoriesA_BSTempEffect, 0, 0x60);
        bTempEffectFactoriesInitialized_BSTempEffect = 1;
    }
    pTempEffectFactoriesA_7 = sDefaultTempEffectFactory;
    atexit_atonexit(atexit_sDefaultTempEffectFactory);
}
}   // namespace ns_init_sDefaultTempEffectFactory

// @f4 0x142a63c80
namespace ns_init_sParticleTempEffectFactory {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern uint8_t bTempEffectFactoriesInitialized_BSTempEffect;
extern unsigned char pTempEffectFactoriesA_BSTempEffect[];
extern unsigned char sParticleTempEffectFactory_BSTempEffect[];
extern unsigned char* pTempEffectFactoriesA_4;

void atexit_sParticleTempEffectFactory();
void atexit_atonexit(void (*destructor)());

void init_sParticleTempEffectFactory()
{
    if (bTempEffectFactoriesInitialized_BSTempEffect == 0)
    {
        memset(pTempEffectFactoriesA_BSTempEffect, 0, 0x60);
        bTempEffectFactoriesInitialized_BSTempEffect = 1;
    }
    pTempEffectFactoriesA_4 = sParticleTempEffectFactory_BSTempEffect;
    atexit_atonexit(atexit_sParticleTempEffectFactory);
}
}   // namespace ns_init_sParticleTempEffectFactory

// @f4 0x142a63cd0
namespace ns_init_sWeaponBloodTempEffectFactory {
// Dynamic initializer for sWeaponBloodTempEffectFactory // src: PDB 1.10.155

extern unsigned char bTempEffectFactoriesInitialized_BSTempEffect;  // bTempEffectFactoriesInitialized
extern unsigned char pTempEffectFactoriesA_BSTempEffect[];  // pTempEffectFactoriesA
extern __int64 sWeaponBloodTempEffectFactory_BSTempEffect[];  // factory pointer array
extern __int64 pTempEffectFactoriesA_1;  // sWeaponBloodTempEffectFactory

void memset_2(__int64 dst, int src, int len);  // memset_0
__int64 atexit_atonexit(__int64 func);  // atexit
void atexit_sWeaponBloodTempEffectFactory(void);  // dynamic atexit destructor for sWeaponBloodTempEffectFactory // src: PDB 1.10.155

__int64 init_sWeaponBloodTempEffectFactory(void)
{
    if (!bTempEffectFactoriesInitialized_BSTempEffect)
    {
        memset_2((__int64)pTempEffectFactoriesA_BSTempEffect, 0, 0x60);
        bTempEffectFactoriesInitialized_BSTempEffect = 1;
    }
    pTempEffectFactoriesA_1 = (__int64)sWeaponBloodTempEffectFactory_BSTempEffect;
    return atexit_atonexit((__int64)atexit_sWeaponBloodTempEffectFactory);
}
}   // namespace ns_init_sWeaponBloodTempEffectFactory

// @f4 0x142bbd180
namespace ns_atexit_sDebrisTempEffectFactory {
extern "C" void* memset_2(void* dest, int value, size_t count);

extern "C" uint8_t bTempEffectFactoriesInitialized_BSTempEffect;
extern "C" uint8_t pTempEffectFactoriesA_BSTempEffect[0x60];
extern "C" uint64_t pTempEffectFactoriesA_5;
extern "C" uint64_t sDebrisTempEffectFactory;
extern "C" uint8_t ITempEffectFactory_vftable[];

extern "C" void atexit_sDebrisTempEffectFactory()
{
    if (bTempEffectFactoriesInitialized_BSTempEffect == 0) {
        memset_2(pTempEffectFactoriesA_BSTempEffect, 0, 0x60);
        bTempEffectFactoriesInitialized_BSTempEffect = 1;
    }
    pTempEffectFactoriesA_5 = 0;
    sDebrisTempEffectFactory = reinterpret_cast<uint64_t>(ITempEffectFactory_vftable);
}
}   // namespace ns_atexit_sDebrisTempEffectFactory

// @f4 0x142bbd1d0
namespace ns_atexit_sDefaultTempEffectFactory {
extern "C" void* memset_2(void* dest, int value, size_t count);

extern "C" uint8_t bTempEffectFactoriesInitialized_BSTempEffect;
extern "C" uint8_t pTempEffectFactoriesA_BSTempEffect[0x60];
extern "C" uint64_t pTempEffectFactoriesA_7;
extern "C" uint64_t sDefaultTempEffectFactory;
extern "C" uint8_t ITempEffectFactory_vftable[];

extern "C" void atexit_sDefaultTempEffectFactory()
{
    if (bTempEffectFactoriesInitialized_BSTempEffect == 0) {
        memset_2(pTempEffectFactoriesA_BSTempEffect, 0, 0x60);
        bTempEffectFactoriesInitialized_BSTempEffect = 1;
    }
    pTempEffectFactoriesA_7 = 0;
    sDefaultTempEffectFactory = reinterpret_cast<uint64_t>(ITempEffectFactory_vftable);
}
}   // namespace ns_atexit_sDefaultTempEffectFactory

// @f4 0x142bbd220
namespace ns_atexit_sParticleTempEffectFactory {
extern const unsigned char ITempEffectFactory_vftable[];
extern unsigned __int64 sParticleTempEffectFactory_BSTempEffect;
extern unsigned char bTempEffectFactoriesInitialized_BSTempEffect;
extern unsigned char pTempEffectFactoriesA_BSTempEffect[];
extern unsigned __int64 pTempEffectFactoriesA_4;
void memset_2(__int64, int, int);

// dynamic atexit destructor for sParticleTempEffectFactory // src: PDB 1.10.155
const void* atexit_sParticleTempEffectFactory()
{
    if (!bTempEffectFactoriesInitialized_BSTempEffect)
    {
        memset_2((__int64)pTempEffectFactoriesA_BSTempEffect, 0, 0x60);
        bTempEffectFactoriesInitialized_BSTempEffect = 1;
    }
    pTempEffectFactoriesA_4 = 0;
    sParticleTempEffectFactory_BSTempEffect = (unsigned __int64)ITempEffectFactory_vftable;
    return ITempEffectFactory_vftable;
}
}   // namespace ns_atexit_sParticleTempEffectFactory

// @f4 0x142bbd270
namespace ns_atexit_sWeaponBloodTempEffectFactory {
extern "C" void* memset_2(void* dest, int value, size_t count);

extern "C" uint8_t bTempEffectFactoriesInitialized_BSTempEffect;
extern "C" uint8_t pTempEffectFactoriesA_BSTempEffect[0x60];
extern "C" uint64_t pTempEffectFactoriesA_1;
extern "C" uint64_t sWeaponBloodTempEffectFactory_BSTempEffect;
extern "C" uint8_t ITempEffectFactory_vftable[];

extern "C" void atexit_sWeaponBloodTempEffectFactory()
{
    if (bTempEffectFactoriesInitialized_BSTempEffect == 0) {
        memset_2(pTempEffectFactoriesA_BSTempEffect, 0, 0x60);
        bTempEffectFactoriesInitialized_BSTempEffect = 1;
    }
    pTempEffectFactoriesA_1 = 0;
    sWeaponBloodTempEffectFactory_BSTempEffect = reinterpret_cast<uint64_t>(ITempEffectFactory_vftable);
}
}   // namespace ns_atexit_sWeaponBloodTempEffectFactory
