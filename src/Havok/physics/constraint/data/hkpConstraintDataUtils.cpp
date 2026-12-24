// Functions of Havok/physics/constraint/data/hkpConstraintDataUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1417c10f0
namespace ns_hkpConstraintDataUtils_deepClone {
class hkpConstraintData : public hkReferencedObject {
public:
    virtual int getType() const;
    virtual void UnmodeledVirtual05();
    virtual void UnmodeledVirtual06();
    virtual void UnmodeledVirtual07();
    virtual void UnmodeledVirtual08();
    virtual void UnmodeledVirtual09();
    virtual void UnmodeledVirtual10();
    virtual void UnmodeledVirtual11();
    virtual void UnmodeledVirtual12();
    virtual void UnmodeledVirtual13();
    virtual void UnmodeledVirtual14();
    virtual void UnmodeledVirtual15();
    virtual void UnmodeledVirtual16();
    virtual void UnmodeledVirtual17();
    virtual void UnmodeledVirtual18();
    virtual void UnmodeledVirtual19();
    virtual void UnmodeledVirtual20();
    virtual void UnmodeledVirtual21();
    virtual void UnmodeledVirtual22();
    virtual void UnmodeledVirtual23();
    virtual void UnmodeledVirtual24();
    virtual void UnmodeledVirtual25();
    virtual hkpConstraintData* clone() const;
    hkUlong m_userData;
};
class hkpBallAndSocketConstraintData : public hkpConstraintData {};
class hkpFixedConstraintData : public hkpConstraintData {};
class hkpDeformableFixedConstraintData : public hkpConstraintData {};
class hkpHingeConstraintData : public hkpConstraintData {};
class hkpStiffSpringConstraintData : public hkpConstraintData {};
class hkpWheelConstraintData : public hkpConstraintData {};
class hkpPointToPlaneConstraintData : public hkpConstraintData {};
class hkpPulleyConstraintData : public hkpConstraintData {};
class hkpHingeLimitsData : public hkpConstraintData {};
class hkpRagdollLimitsData : public hkpConstraintData {};
class hkpConstraintMotor : public hkReferencedObject {};
class hkpLimitedHingeConstraintData : public hkpConstraintData {
public:
    hkpConstraintMotor* getMotor() const {
        return *reinterpret_cast<hkpConstraintMotor* const*>(reinterpret_cast<const char*>(this)+0xd0);
    }
};
class hkpPrismaticConstraintData : public hkpConstraintData {
public:
    hkpConstraintMotor* getMotor() const {
        return *reinterpret_cast<hkpConstraintMotor* const*>(reinterpret_cast<const char*>(this)+0xc0);
    }
};
class hkpRagdollConstraintData : public hkpConstraintData {
public:
    hkpConstraintMotor* getPlaneMotor() const;
};
class hkpParametricCurve : public hkReferencedObject {
public:
    virtual void UnmodeledVirtual04();
    virtual void UnmodeledVirtual05();
    virtual void UnmodeledVirtual06();
    virtual void UnmodeledVirtual07();
    virtual void UnmodeledVirtual08();
    virtual void UnmodeledVirtual09();
    virtual void UnmodeledVirtual10();
    virtual void UnmodeledVirtual11();
    virtual void UnmodeledVirtual12();
    virtual void UnmodeledVirtual13();
    virtual hkpParametricCurve* clone() const;
};
class hkpPointToPathConstraintData : public hkpConstraintData {
public:
    hkpParametricCurve* getPath() const {
        return *reinterpret_cast<hkpParametricCurve* const*>(reinterpret_cast<const char*>(this)+0x40);
    }
    void setPath(hkpParametricCurve* curve);
};
extern hkpBallAndSocketConstraintData* hkpConstraintDataUtils_copyAtoms_hkpBallAndSocketConstraintData(const hkpBallAndSocketConstraintData* data);
extern hkpFixedConstraintData* hkpConstraintDataUtils_copyAtoms_hkpFixedConstraintData(const hkpFixedConstraintData* data);
extern hkpDeformableFixedConstraintData* hkpConstraintDataUtils_copyAtoms_hkpDeformableFixedConstraintData(const hkpDeformableFixedConstraintData* data);
extern hkpHingeConstraintData* hkpConstraintDataUtils_copyAtoms_hkpHingeConstraintData(const hkpHingeConstraintData* data);
extern hkpStiffSpringConstraintData* hkpConstraintDataUtils_copyAtoms_hkpStiffSpringConstraintData(const hkpStiffSpringConstraintData* data);
extern hkpWheelConstraintData* hkpConstraintDataUtils_copyAtoms_hkpWheelConstraintData(const hkpWheelConstraintData* data);
extern hkpPointToPlaneConstraintData* hkpConstraintDataUtils_copyAtoms_hkpPointToPlaneConstraintData(const hkpPointToPlaneConstraintData* data);
extern hkpPulleyConstraintData* hkpConstraintDataUtils_copyAtoms_hkpPulleyConstraintData(const hkpPulleyConstraintData* data);
template<class T> T* hkpConstraintDataUtils_copyAtoms(const T* data);
extern hkpRagdollLimitsData* hkpConstraintDataUtils_copyAtoms_hkpRagdollLimitsData(const hkpRagdollLimitsData* data);
extern hkpLimitedHingeConstraintData* hkpConstraintDataUtils_copyAtoms_hkpLimitedHingeConstraintData(const hkpLimitedHingeConstraintData*);
extern hkpPointToPathConstraintData* hkpConstraintDataUtils_copyAtoms_hkpPointToPathConstraintData(const hkpPointToPathConstraintData*);
extern hkpPrismaticConstraintData* hkpConstraintDataUtils_copyAtoms_hkpPrismaticConstraintData(const hkpPrismaticConstraintData*);
extern hkpRagdollConstraintData* hkpConstraintDataUtils_copyAtoms_hkpRagdollConstraintData(const hkpRagdollConstraintData*);
extern hkpConstraintMotor* hkpRagdollConstraintData_getConeMotor(const hkpRagdollConstraintData*);
extern hkpConstraintMotor* hkpRagdollConstraintData_getPlaneMotor(const hkpRagdollConstraintData*);
namespace hkpConstraintDataUtils {
    hkpConstraintData* deepClone(const hkpConstraintData* data);
}
// src: PC_PDB_2019 0x1417c10f0
hkpConstraintData* hkpConstraintDataUtils::deepClone(const hkpConstraintData* data) {
    switch (data->getType()) {
    case 0: return hkpConstraintDataUtils_copyAtoms_hkpBallAndSocketConstraintData(static_cast<const hkpBallAndSocketConstraintData*>(data));
    case 23: return hkpConstraintDataUtils_copyAtoms_hkpFixedConstraintData(static_cast<const hkpFixedConstraintData*>(data));
    case 24: return hkpConstraintDataUtils_copyAtoms_hkpDeformableFixedConstraintData(static_cast<const hkpDeformableFixedConstraintData*>(data));
    case 1: return hkpConstraintDataUtils_copyAtoms_hkpHingeConstraintData(static_cast<const hkpHingeConstraintData*>(data));
    case 8: return hkpConstraintDataUtils_copyAtoms_hkpStiffSpringConstraintData(static_cast<const hkpStiffSpringConstraintData*>(data));
    case 9: return hkpConstraintDataUtils_copyAtoms_hkpWheelConstraintData(static_cast<const hkpWheelConstraintData*>(data));
    case 14: return hkpConstraintDataUtils_copyAtoms_hkpPointToPlaneConstraintData(static_cast<const hkpPointToPlaneConstraintData*>(data));
    case 15: return hkpConstraintDataUtils_copyAtoms_hkpPulleyConstraintData(static_cast<const hkpPulleyConstraintData*>(data));
    case 18: return hkpConstraintDataUtils_copyAtoms(static_cast<const hkpHingeLimitsData*>(data));
    case 19: return hkpConstraintDataUtils_copyAtoms_hkpRagdollLimitsData(static_cast<const hkpRagdollLimitsData*>(data));
    case 2: {
        hkpLimitedHingeConstraintData* result=hkpConstraintDataUtils_copyAtoms_hkpLimitedHingeConstraintData(static_cast<const hkpLimitedHingeConstraintData*>(data));
        if (result->getMotor()) result->getMotor()->addReference();
        return result;
    }
    case 3: {
        const hkpPointToPathConstraintData* original=static_cast<const hkpPointToPathConstraintData*>(data);
        hkpPointToPathConstraintData* result=hkpConstraintDataUtils_copyAtoms_hkpPointToPathConstraintData(original);
        hkpParametricCurve* path=original->getPath();
        hkpParametricCurve* temporary=path->clone();
        result->setPath(path);
        temporary->removeReference();
        return result;
    }
    case 6: {
        hkpPrismaticConstraintData* result=hkpConstraintDataUtils_copyAtoms_hkpPrismaticConstraintData(static_cast<const hkpPrismaticConstraintData*>(data));
        if (result->getMotor()) result->getMotor()->addReference();
        return result;
    }
    case 7: {
        hkpRagdollConstraintData* result=hkpConstraintDataUtils_copyAtoms_hkpRagdollConstraintData(static_cast<const hkpRagdollConstraintData*>(data));
        if (result->getPlaneMotor()) result->getPlaneMotor()->addReference();
        if (hkpRagdollConstraintData_getConeMotor(result)) hkpRagdollConstraintData_getConeMotor(result)->addReference();
        if (hkpRagdollConstraintData_getPlaneMotor(result)) hkpRagdollConstraintData_getPlaneMotor(result)->addReference();
        return result;
    }
    case 12:
    case 13:
        return data->clone();
    default:
        return 0;
    }
}

}   // namespace ns_hkpConstraintDataUtils_deepClone

// @f4 0x1417c1320
namespace ns_hkpConstraintDataUtils_copyAtoms_hkpBallAndSocketConstraintData {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void* hkpBallAndSocketConstraintData_ctor_void(void* memory);
void hkString_memCpy(void* dest, const void* src, size_t size);

struct TlsBlock {
    char unk00[0x58];
    void** allocatorVtable;
};

struct Allocator {
    virtual void* unk00();
    virtual void* unk08(size_t size);
};

struct SourceObject {
    char unk00[0x20];
    char data[0x50];
};

struct ResultObject {
    char unk00[0x20];
    char data[0x50];
};

ResultObject* hkpConstraintDataUtils_copyAtoms_hkpBallAndSocketConstraintData(SourceObject* source)
{
    TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Allocator* allocator = (Allocator*)tls->allocatorVtable;
    void* memory = allocator->unk08(0x70);

    ResultObject* result;
    if (memory != 0)
        result = (ResultObject*)hkpBallAndSocketConstraintData_ctor_void(memory);
    else
        result = 0;

    hkString_memCpy(result->data, source->data, 0x50);
    return result;
}
}   // namespace ns_hkpConstraintDataUtils_copyAtoms_hkpBallAndSocketConstraintData

// @f4 0x1417c1390
namespace ns_hkpConstraintDataUtils_copyAtoms_hkpFixedConstraintData {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void* hkpFixedConstraintData_ctor_void(void* object);
void hkString_memCpy(void* dest, const void* src, size_t size);

struct TlsAllocator {
    virtual void* unk00();
    virtual void* unk08(size_t size);
};

struct TlsContext {
    char unk00[0x58];
    TlsAllocator* allocator;
};

struct Source {
    char unk00[0x20];
    char data[0xc0];
};

struct Result {
    char unk00[0x20];
    char data[0xc0];
};

Result* hkpConstraintDataUtils_copyAtoms_hkpFixedConstraintData(Source* source)
{
    TlsContext* context = (TlsContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* raw = context->allocator->unk08(0xe0);

    Result* result;
    if (raw != 0)
        result = (Result*)hkpFixedConstraintData_ctor_void(raw);
    else
        result = 0;

    hkString_memCpy(result->data, source->data, 0xc0);
    return result;
}
}   // namespace ns_hkpConstraintDataUtils_copyAtoms_hkpFixedConstraintData

// @f4 0x1417c1400
namespace ns_hkpConstraintDataUtils_copyAtoms_hkpDeformableFixedConstraintData {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void* hkpDeformableFixedConstraintData_ctor_void(void* object);
void hkString_memCpy(void* dest, const void* src, size_t size);

struct Allocator {
    virtual void* unk00();
    virtual void* unk08(size_t size);
};

struct TlsBlock {
    char unk00[0x58];
    Allocator* allocator;
};

struct Source {
    char unk00[0x20];
    char data[0x150];
};

struct Result {
    char unk00[0x20];
    char data[0x150];
};

Result* hkpConstraintDataUtils_copyAtoms_hkpDeformableFixedConstraintData(Source* source)
{
    TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* allocated = tls->allocator->unk08(0x170);

    Result* result;
    if (allocated != 0)
        result = (Result*)hkpDeformableFixedConstraintData_ctor_void(allocated);
    else
        result = 0;

    hkString_memCpy(result->data, source->data, 0x150);
    return result;
}
}   // namespace ns_hkpConstraintDataUtils_copyAtoms_hkpDeformableFixedConstraintData

// @f4 0x1417c1470
namespace ns_hkpConstraintDataUtils_copyAtoms_hkpHingeConstraintData {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void* hkpHingeConstraintData_ctor_void(void* object);
void hkString_memCpy(void* dest, const void* src, size_t size);

struct TlsAllocator {
    virtual void* unk00();
    virtual void* Allocate(size_t size);
};

struct TlsContext {
    char unk00[0x58];
    TlsAllocator* allocator;
};

struct Source {
    char unk00[0x20];
    char data[0xc0];
};

struct Result {
    char unk00[0x20];
    char data[0xc0];
};

Result* hkpConstraintDataUtils_copyAtoms_hkpHingeConstraintData(Source* source)
{
    TlsContext* context = (TlsContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* raw = context->allocator->Allocate(0xe0);

    Result* result;
    if (raw != 0)
        result = (Result*)hkpHingeConstraintData_ctor_void(raw);
    else
        result = 0;

    hkString_memCpy(result->data, source->data, 0xc0);
    return result;
}
}   // namespace ns_hkpConstraintDataUtils_copyAtoms_hkpHingeConstraintData

// @f4 0x1417c14e0
namespace ns_hkpConstraintDataUtils_copyAtoms_hkpStiffSpringConstraintData {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void* hkpStiffSpringConstraintData_ctor_void(void* object);
void hkString_memCpy(void* dest, const void* src, size_t size);

struct Allocator {
    virtual void* unk00();
    virtual void* unk08(size_t size);
};

struct TlsBlock {
    char unk00[0x58];
    Allocator* allocator;
};

struct Source {
    char unk00[0x20];
    char data[0x4c];
};

struct Result {
    char unk00[0x20];
    char data[0x4c];
};

Result* hkpConstraintDataUtils_copyAtoms_hkpStiffSpringConstraintData(Source* source)
{
    TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = tls->allocator->unk08(0x70);

    Result* result;
    if (mem != 0)
        result = (Result*)hkpStiffSpringConstraintData_ctor_void(mem);
    else
        result = 0;

    hkString_memCpy(result->data, source->data, 0x4c);
    return result;
}
}   // namespace ns_hkpConstraintDataUtils_copyAtoms_hkpStiffSpringConstraintData

// @f4 0x1417c1550
namespace ns_hkpConstraintDataUtils_copyAtoms_hkpWheelConstraintData {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void* hkpWheelConstraintData_ctor_void(void* object);
void hkString_memCpy(void* dest, const void* src, size_t size);

struct Allocator {
    virtual void* unk00();
    virtual void* unk08(uint32_t size);
};

struct TlsData {
    char unk00[0x58];
    Allocator* allocator;
};

struct Source {
    char unk00[0x20];
    char data[0x150];
};

struct Result {
    char unk00[0x20];
    char data[0x150];
};

Result* hkpConstraintDataUtils_copyAtoms_hkpWheelConstraintData(Source* source)
{
    TlsData* tls = (TlsData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* allocated = tls->allocator->unk08(0x190);

    Result* result;
    if (allocated != 0)
        result = (Result*)hkpWheelConstraintData_ctor_void(allocated);
    else
        result = 0;

    hkString_memCpy(result->data, source->data, 0x150);
    return result;
}
}   // namespace ns_hkpConstraintDataUtils_copyAtoms_hkpWheelConstraintData

// @f4 0x1417c15c0
namespace ns_hkpConstraintDataUtils_copyAtoms_hkpPointToPlaneConstraintData {
extern uint32_t hkMemoryRouter_s_memoryRouter;
void* hkpPointToPlaneConstraintData_ctor_void(void* ptr);
void hkString_memCpy(void*,const void*,size_t);

struct TlsSlotContainer {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* slot58;
};

struct Allocator {
    virtual void unk00();
    virtual void* unk08(uint32_t size);
};

void* hkpConstraintDataUtils_copyAtoms_hkpPointToPlaneConstraintData(void* source)
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    TlsSlotContainer* container = (TlsSlotContainer*)tls;
    Allocator* allocator = (Allocator*)container->slot58;
    void* block = allocator->unk08(0xc0);
    void* result = block ? hkpPointToPlaneConstraintData_ctor_void(block) : 0;
    hkString_memCpy((char*)result + 0x20, (const void*)((char*)source + 0x20), 0xa0);
    return result;
}
}   // namespace ns_hkpConstraintDataUtils_copyAtoms_hkpPointToPlaneConstraintData

// @f4 0x1417c1630
namespace ns_hkpConstraintDataUtils_copyAtoms_hkpPulleyConstraintData {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void* hkpPulleyConstraintData_ctor_void(void* object);
void hkString_memCpy(void* dest, const void* src, size_t size);

struct TlsSlot {
    char unk00[0x58];
    void* allocator;
};

struct Allocator {
    void** vtbl;
};

struct Node {
    char unk00[0x20];
    char payload[0x70];
};

Node* hkpConstraintDataUtils_copyAtoms_hkpPulleyConstraintData(char* source)
{
    TlsSlot* tls = static_cast<TlsSlot*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    Allocator* allocator = static_cast<Allocator*>(tls->allocator);

    void* memory = reinterpret_cast<void* (*)(void*, size_t)>(allocator->vtbl[1])(allocator, 0x90);

    Node* node;
    if (memory != 0)
        node = static_cast<Node*>(hkpPulleyConstraintData_ctor_void(memory));
    else
        node = 0;

    hkString_memCpy(node->payload, source + 0x20, 0x70);
    return node;
}
}   // namespace ns_hkpConstraintDataUtils_copyAtoms_hkpPulleyConstraintData

// @f4 0x1417c1710
namespace ns_hkpConstraintDataUtils_copyAtoms_hkpRagdollLimitsData {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void* hkpRagdollLimitsData_ctor(void* object);
void hkString_memCpy(void*,const void*,size_t);

struct AllocatorVtbl {
    virtual void* unk00();
    virtual void* unk08(uint32_t size);
};

struct TlsSlot {
    char unk00[0x58];
    AllocatorVtbl* vtbl;
};

struct SourceObject {
    char unk00[0x20];
    char payload[0xd0];
};

struct ResultObject {
    char unk00[0x20];
    char payload[0xd0];
};

ResultObject* hkpConstraintDataUtils_copyAtoms_hkpRagdollLimitsData(SourceObject* source)
{
    TlsSlot* tls = (TlsSlot*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    AllocatorVtbl* vtbl = tls->vtbl;
    void* mem = ((AllocatorVtbl*)vtbl)->unk08(0xf0);

    ResultObject* result;
    while (mem != 0) {
        result = (ResultObject*)hkpRagdollLimitsData_ctor(mem);
        break;
    }
    if (mem == 0)
        result = 0;

    hkString_memCpy(result->payload, (const void*)source->payload, 0xd0);
    return result;
}
}   // namespace ns_hkpConstraintDataUtils_copyAtoms_hkpRagdollLimitsData

// @f4 0x1417c1780
namespace ns_hkpConstraintDataUtils_copyAtoms_hkpLimitedHingeConstraintData {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void* hkpLimitedHingeConstraintData_ctor_void(void* object);
void hkString_memCpy(void* dest, const void* src, size_t size);

struct TlsBlock {
    char unk00[0x58];
    void** unk58;
};

struct Allocator {
    virtual void* unk00();
    virtual void* unk08(uint32_t size);
};

struct Result {
    char unk00[0x20];
    char data[0x108];
};

Result* hkpConstraintDataUtils_copyAtoms_hkpLimitedHingeConstraintData(void* source)
{
    TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Allocator* allocator = (Allocator*)tls->unk58;
    void* raw = allocator->unk08(0x130);

    Result* result;
    if (raw != 0)
        result = (Result*)hkpLimitedHingeConstraintData_ctor_void(raw);
    else
        result = 0;

    hkString_memCpy(result->data, (char*)source + 0x20, 0x108);
    return result;
}
}   // namespace ns_hkpConstraintDataUtils_copyAtoms_hkpLimitedHingeConstraintData

// @f4 0x1417c17f0
namespace ns_hkpConstraintDataUtils_copyAtoms_hkpPointToPathConstraintData {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

extern int hkMemoryRouter_s_memoryRouter;
void* hkString_memCpy(void*, void*, int);
Object4* hkpPointToPathConstraintData_ctor(void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

Object4* hkpConstraintDataUtils_copyAtoms_hkpPointToPathConstraintData(Object3* apArg1)
{
    Object* result = (Object*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* result2 = result->m58->vf1(0xd0);
    Object4* value5;
    if (result2 != 0)
    {
        Object4* result3 = (Object4*)hkpPointToPathConstraintData_ctor(result2);
        value5 = result3;
    }
    else
    {
        value5 = 0;
    }
    hkString_memCpy(&value5->m20, &apArg1->m20, 0x20);
    return value5;
}
}   // namespace ns_hkpConstraintDataUtils_copyAtoms_hkpPointToPathConstraintData

// @f4 0x1417c1860
namespace ns_hkpConstraintDataUtils_copyAtoms_hkpPrismaticConstraintData {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Object {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    uint8_t data[0xf8];
};

struct AllocProvider {
    virtual void unk00();
    virtual void* unk08(uint32_t size);
};

struct ThreadData {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    AllocProvider* provider;
};

Object* hkpPrismaticConstraintData_ctor_void(void* allocation);
void hkString_memCpy(void*,const void*,size_t);

Object* hkpConstraintDataUtils_copyAtoms_hkpPrismaticConstraintData(Object* arg)
{
    ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* allocation = threadData->provider->unk08(0x120);

    Object* result;
    if (allocation != 0)
        result = (Object*)hkpPrismaticConstraintData_ctor_void(allocation);
    else
        result = 0;

    hkString_memCpy(&result->data, (const void*)&arg->data, 0xf8);
    return result;
}
}   // namespace ns_hkpConstraintDataUtils_copyAtoms_hkpPrismaticConstraintData

// @f4 0x1417c18d0
namespace ns_hkpConstraintDataUtils_copyAtoms_hkpRagdollConstraintData {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void* hkpRagdollConstraintData_ctor(void* object);
void hkString_memCpy(void*,const void*,size_t);

struct Allocator {
    virtual void unk00();
    virtual void* unk08(size_t size);
};

struct TlsBlock {
    char unk00[0x58];
    Allocator* allocator;
};

void* hkpConstraintDataUtils_copyAtoms_hkpRagdollConstraintData(void* source)
{
    TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* raw = tls->allocator->unk08(0x1a0);

    void* result;
    if (raw != 0)
        result = hkpRagdollConstraintData_ctor(raw);
    else
        result = 0;

    hkString_memCpy((char*)result + 0x20, (const void*)((char*)source + 0x20), 0x180);
    return result;
}
}   // namespace ns_hkpConstraintDataUtils_copyAtoms_hkpRagdollConstraintData

// @f4 0x1417c1930
namespace ns_hkpBallAndSocketConstraintData_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkpBallAndSocketConstraintData_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkpBallAndSocketConstraintData_operator_new

// @f4 0x1417c1960
namespace ns_hkpDeformableFixedConstraintData_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkpDeformableFixedConstraintData_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkpDeformableFixedConstraintData_operator_new

// @f4 0x1417c1990
namespace ns_hkpFixedConstraintData_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkpFixedConstraintData_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkpFixedConstraintData_operator_new

// @f4 0x1417c19c0
namespace ns_hkpHingeConstraintData_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkpHingeConstraintData_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkpHingeConstraintData_operator_new

// @f4 0x1417c19f0
namespace ns_hkpHingeLimitsData_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkpHingeLimitsData_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkpHingeLimitsData_operator_new

// @f4 0x1417c1a20
namespace ns_hkpLimitedHingeConstraintData_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkpLimitedHingeConstraintData_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkpLimitedHingeConstraintData_operator_new

// @f4 0x1417c1a50
namespace ns_hkpPointToPathConstraintData_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkpPointToPathConstraintData_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkpPointToPathConstraintData_operator_new

// @f4 0x1417c1a80
namespace ns_hkpPointToPlaneConstraintData_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkpPointToPlaneConstraintData_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkpPointToPlaneConstraintData_operator_new

// @f4 0x1417c1ab0
namespace ns_hkpPrismaticConstraintData_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkpPrismaticConstraintData_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkpPrismaticConstraintData_operator_new

// @f4 0x1417c1ae0
namespace ns_hkpPulleyConstraintData_operator_new {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
};

struct hkMemoryRouter {
    uint8_t pad[0x58];
    hkMemoryAllocator* m_heap;
};

class hkpPulleyConstraintData {
public:
    static void* operator new(size_t nbytes);
};

// src: PC_PDB_2019 0x1417c1ae0
void* hkpPulleyConstraintData::operator new(size_t nbytes) {
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return router->m_heap->blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkpPulleyConstraintData_operator_new

// @f4 0x1417c1b10
namespace ns_hkpRagdollConstraintData_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkpRagdollConstraintData_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkpRagdollConstraintData_operator_new

// @f4 0x1417c1b40
namespace ns_hkpRagdollLimitsData_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkpRagdollLimitsData_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkpRagdollLimitsData_operator_new

// @f4 0x1417c1b70
namespace ns_hkpStiffSpringConstraintData_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkpStiffSpringConstraintData_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkpStiffSpringConstraintData_operator_new

// @f4 0x1417c1ba0
namespace ns_hkpWheelConstraintData_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkpWheelConstraintData_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkpWheelConstraintData_operator_new

// @f4 0x1417c1bd0
namespace ns_hkpLimitedHingeConstraintData_Atoms_operator_assign {
struct Object;
struct Object2;

struct Object
{
    unsigned short m0; // +0x0
    uint8_t pad2[0xe];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    int m90; // +0x90
    int m94; // +0x94
    int m98; // +0x98
    int m9c; // +0x9c
    void* ma0; // +0xa0
    void* ma8; // +0xa8
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    int mc8; // +0xc8
    int mcc; // +0xcc
    int md0; // +0xd0
    int md4; // +0xd4
    int md8; // +0xd8
    int mdc; // +0xdc
    int me0; // +0xe0
    int me4; // +0xe4
    void* me8; // +0xe8
    void* mf0; // +0xf0
    int mf8; // +0xf8
    int mfc; // +0xfc
    int m100; // +0x100
    int m104; // +0x104
};

struct Object2
{
    unsigned short m0; // +0x0
    uint8_t pad2[0xe];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    int m90; // +0x90
    int m94; // +0x94
    int m98; // +0x98
    int m9c; // +0x9c
    void* ma0; // +0xa0
    void* ma8; // +0xa8
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    int mc8; // +0xc8
    int mcc; // +0xcc
    int md0; // +0xd0
    int md4; // +0xd4
    int md8; // +0xd8
    int mdc; // +0xdc
    int me0; // +0xe0
    int me4; // +0xe4
    void* me8; // +0xe8
    void* mf0; // +0xf0
    int mf8; // +0xf8
    int mfc; // +0xfc
    int m100; // +0x100
    int m104; // +0x104
};

Object2* hkpLimitedHingeConstraintData_Atoms_operator_assign(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m10 = apArg2->m10;
    apArg1->m20 = apArg2->m20;
    apArg1->m30 = apArg2->m30;
    apArg1->m40 = apArg2->m40;
    apArg1->m50 = apArg2->m50;
    apArg1->m60 = apArg2->m60;
    apArg1->m70 = apArg2->m70;
    apArg1->m80 = apArg2->m80;
    apArg1->m90 = apArg2->m90;
    apArg1->m94 = apArg2->m94;
    apArg1->m98 = apArg2->m98;
    apArg1->m9c = apArg2->m9c;
    apArg1->ma0 = apArg2->ma0;
    apArg1->ma8 = apArg2->ma8;
    apArg1->mb0 = apArg2->mb0;
    apArg1->mb8 = apArg2->mb8;
    apArg1->mc0 = apArg2->mc0;
    apArg1->mc8 = apArg2->mc8;
    apArg1->mcc = apArg2->mcc;
    apArg1->md0 = apArg2->md0;
    apArg1->md4 = apArg2->md4;
    apArg1->md8 = apArg2->md8;
    apArg1->mdc = apArg2->mdc;
    apArg1->me0 = apArg2->me0;
    apArg1->me4 = apArg2->me4;
    apArg1->me8 = apArg2->me8;
    apArg1->mf0 = apArg2->mf0;
    apArg1->mf8 = apArg2->mf8;
    apArg1->mfc = apArg2->mfc;
    apArg1->m100 = apArg2->m100;
    apArg1->m104 = apArg2->m104;
    return apArg1;
}
}   // namespace ns_hkpLimitedHingeConstraintData_Atoms_operator_assign

// @f4 0x1417c1d50
namespace ns_hkpPrismaticConstraintData_Atoms_operator_assign {
struct Object;
struct Object2;

struct Object
{
    unsigned short m0; // +0x0
    uint8_t pad2[0xe];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    void* m90; // +0x90
    void* m98; // +0x98
    void* ma0; // +0xa0
    int ma8; // +0xa8
    int mac; // +0xac
    int mb0; // +0xb0
    int mb4; // +0xb4
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    void* md0; // +0xd0
    void* md8; // +0xd8
    void* me0; // +0xe0
    int me8; // +0xe8
    int mec; // +0xec
    int mf0; // +0xf0
    int mf4; // +0xf4
};

struct Object2
{
    unsigned short m0; // +0x0
    uint8_t pad2[0xe];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    void* m90; // +0x90
    void* m98; // +0x98
    void* ma0; // +0xa0
    int ma8; // +0xa8
    int mac; // +0xac
    int mb0; // +0xb0
    int mb4; // +0xb4
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    void* md0; // +0xd0
    void* md8; // +0xd8
    void* me0; // +0xe0
    int me8; // +0xe8
    int mec; // +0xec
    int mf0; // +0xf0
    int mf4; // +0xf4
};

Object2* hkpPrismaticConstraintData_Atoms_operator_assign(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m10 = apArg2->m10;
    apArg1->m20 = apArg2->m20;
    apArg1->m30 = apArg2->m30;
    apArg1->m40 = apArg2->m40;
    apArg1->m50 = apArg2->m50;
    apArg1->m60 = apArg2->m60;
    apArg1->m70 = apArg2->m70;
    apArg1->m80 = apArg2->m80;
    apArg1->m90 = apArg2->m90;
    apArg1->m98 = apArg2->m98;
    apArg1->ma0 = apArg2->ma0;
    apArg1->ma8 = apArg2->ma8;
    apArg1->mac = apArg2->mac;
    apArg1->mb0 = apArg2->mb0;
    apArg1->mb4 = apArg2->mb4;
    apArg1->mb8 = apArg2->mb8;
    apArg1->mc0 = apArg2->mc0;
    apArg1->mc8 = apArg2->mc8;
    apArg1->md0 = apArg2->md0;
    apArg1->md8 = apArg2->md8;
    apArg1->me0 = apArg2->me0;
    apArg1->me8 = apArg2->me8;
    apArg1->mec = apArg2->mec;
    apArg1->mf0 = apArg2->mf0;
    apArg1->mf4 = apArg2->mf4;
    return apArg1;
}
}   // namespace ns_hkpPrismaticConstraintData_Atoms_operator_assign

// @f4 0x1417c1e80
namespace ns_hkpRagdollConstraintData_Atoms_operator_assign {
// The game's name for this row is hkpRagdollConstraintData::Atoms::operator= (src: PDB 1.10.155).
uint16_t * hkpRagdollConstraintData_Atoms_operator_assign(uint16_t *argument1,uint16_t *argument2)
{
  *argument1 = *argument2;
  *(__m128 *)(argument1 + 8) = *(__m128 *)(argument2 + 8);
  *(__m128 *)(argument1 + 0x10) = *(__m128 *)(argument2 + 0x10);
  *(__m128 *)(argument1 + 0x18) = *(__m128 *)(argument2 + 0x18);
  *(__m128 *)(argument1 + 0x20) = *(__m128 *)(argument2 + 0x20);
  *(__m128 *)(argument1 + 0x28) = *(__m128 *)(argument2 + 0x28);
  *(__m128 *)(argument1 + 0x30) = *(__m128 *)(argument2 + 0x30);
  *(__m128 *)(argument1 + 0x38) = *(__m128 *)(argument2 + 0x38);
  *(__m128 *)(argument1 + 0x40) = *(__m128 *)(argument2 + 0x40);
  *(uint32_t *)(argument1 + 0x48) = *(uint32_t *)(argument2 + 0x48);
  *(uint32_t *)(argument1 + 0x4a) = *(uint32_t *)(argument2 + 0x4a);
  *(uint32_t *)(argument1 + 0x4c) = *(uint32_t *)(argument2 + 0x4c);
  *(uint32_t *)(argument1 + 0x4e) = *(uint32_t *)(argument2 + 0x4e);
  argument1[0x50] = argument2[0x50];
  *(uint8_t *)(argument1 + 0x51) = *(uint8_t *)(argument2 + 0x51);
  argument1[0x52] = argument2[0x52];
  argument1[0x53] = argument2[0x53];
  *(__m128 *)(argument1 + 0x58) = *(__m128 *)(argument2 + 0x58);
  *(__m128 *)(argument1 + 0x60) = *(__m128 *)(argument2 + 0x60);
  *(__m128 *)(argument1 + 0x68) = *(__m128 *)(argument2 + 0x68);
  *(uint64_t *)(argument1 + 0x70) = *(uint64_t *)(argument2 + 0x70);
  *(uint64_t *)(argument1 + 0x74) = *(uint64_t *)(argument2 + 0x74);
  *(uint64_t *)(argument1 + 0x78) = *(uint64_t *)(argument2 + 0x78);
  *(uint32_t *)(argument1 + 0x80) = *(uint32_t *)(argument2 + 0x80);
  *(uint32_t *)(argument1 + 0x82) = *(uint32_t *)(argument2 + 0x82);
  *(uint32_t *)(argument1 + 0x84) = *(uint32_t *)(argument2 + 0x84);
  *(uint32_t *)(argument1 + 0x86) = *(uint32_t *)(argument2 + 0x86);
  *(uint32_t *)(argument1 + 0x88) = *(uint32_t *)(argument2 + 0x88);
  *(uint32_t *)(argument1 + 0x8a) = *(uint32_t *)(argument2 + 0x8a);
  *(uint32_t *)(argument1 + 0x8c) = *(uint32_t *)(argument2 + 0x8c);
  *(uint32_t *)(argument1 + 0x8e) = *(uint32_t *)(argument2 + 0x8e);
  *(uint32_t *)(argument1 + 0x90) = *(uint32_t *)(argument2 + 0x90);
  *(uint32_t *)(argument1 + 0x92) = *(uint32_t *)(argument2 + 0x92);
  *(uint32_t *)(argument1 + 0x94) = *(uint32_t *)(argument2 + 0x94);
  *(uint32_t *)(argument1 + 0x96) = *(uint32_t *)(argument2 + 0x96);
  *(uint32_t *)(argument1 + 0x98) = *(uint32_t *)(argument2 + 0x98);
  *(uint32_t *)(argument1 + 0x9a) = *(uint32_t *)(argument2 + 0x9a);
  *(uint32_t *)(argument1 + 0x9c) = *(uint32_t *)(argument2 + 0x9c);
  *(uint32_t *)(argument1 + 0x9e) = *(uint32_t *)(argument2 + 0x9e);
  *(uint32_t *)(argument1 + 0xa0) = *(uint32_t *)(argument2 + 0xa0);
  *(uint32_t *)(argument1 + 0xa2) = *(uint32_t *)(argument2 + 0xa2);
  *(uint32_t *)(argument1 + 0xa4) = *(uint32_t *)(argument2 + 0xa4);
  *(uint32_t *)(argument1 + 0xa6) = *(uint32_t *)(argument2 + 0xa6);
  *(uint32_t *)(argument1 + 0xa8) = *(uint32_t *)(argument2 + 0xa8);
  *(uint32_t *)(argument1 + 0xaa) = *(uint32_t *)(argument2 + 0xaa);
  *(uint32_t *)(argument1 + 0xac) = *(uint32_t *)(argument2 + 0xac);
  *(uint32_t *)(argument1 + 0xae) = *(uint32_t *)(argument2 + 0xae);
  *(uint32_t *)(argument1 + 0xb0) = *(uint32_t *)(argument2 + 0xb0);
  *(uint32_t *)(argument1 + 0xb2) = *(uint32_t *)(argument2 + 0xb2);
  *(uint32_t *)(argument1 + 0xb4) = *(uint32_t *)(argument2 + 0xb4);
  *(uint32_t *)(argument1 + 0xb6) = *(uint32_t *)(argument2 + 0xb6);
  *(uint32_t *)(argument1 + 0xb8) = *(uint32_t *)(argument2 + 0xb8);
  *(uint32_t *)(argument1 + 0xba) = *(uint32_t *)(argument2 + 0xba);
  *(uint32_t *)(argument1 + 0xbc) = *(uint32_t *)(argument2 + 0xbc);
  *(uint32_t *)(argument1 + 0xbe) = *(uint32_t *)(argument2 + 0xbe);
  return argument1;
}
}   // namespace ns_hkpRagdollConstraintData_Atoms_operator_assign
