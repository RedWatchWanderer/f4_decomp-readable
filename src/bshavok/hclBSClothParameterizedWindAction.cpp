// Functions of bshavok/hclBSClothParameterizedWindAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <math.h>
#include <emmintrin.h>

// @f4 0x141dd6e70
namespace ns_hclBSClothParameterizedWindAction_ctor {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x48];
	void (*pfn50)();
	unsigned char u58;
};

extern void* hclBSClothParameterizedWindAction_vftable[];
void goodNoiseFunction_float();
void hclSimpleWindAction_ctor_hkVector4f();

Object* hclBSClothParameterizedWindAction_ctor(Object* apThis)
{
	hclSimpleWindAction_ctor_hkVector4f();
	apThis->pVtable = hclBSClothParameterizedWindAction_vftable;
	apThis->u58 = 0;
	apThis->pfn50 = goodNoiseFunction_float;
	return apThis;
}
}   // namespace ns_hclBSClothParameterizedWindAction_ctor

// @f4 0x141dd6eb0
namespace ns_hclBSClothParameterizedWindAction_step {
struct LocalHclBSClothParameterizedWindAction;

void hclBSClothParameterizedWindAction_updateAirVelocity(LocalHclBSClothParameterizedWindAction* action, float time);

// src: RTTI (slot 7 of hclBSClothParameterizedWindAction's vtable); the function's name is not known. Advances the
// action's time (+0x40) by the step; while it is active (+0x58) continues in hclBSClothParameterizedWindAction_updateAirVelocity with the new time.
void hclBSClothParameterizedWindAction_step(LocalHclBSClothParameterizedWindAction* action, float step)
{
    char* bytes = reinterpret_cast<char*>(action);
    bool active = bytes[0x58] != 0;
    float time = *reinterpret_cast<float*>(bytes + 0x40) + step;
    *reinterpret_cast<float*>(bytes + 0x40) = time;
    if (active) {
        hclBSClothParameterizedWindAction_updateAirVelocity(action, time);
    }
}
}   // namespace ns_hclBSClothParameterizedWindAction_step

// @f4 0x141dd6ed0
namespace ns_hclBSClothParameterizedWindAction_updateAirVelocity {
extern "C" float real_3f800000;
extern "C" float real_3f000000;

struct hclBSClothParameterizedWindAction {
    char pad0[0x10];
    float vec[4];
    float f20, f24;
    float f28;
    char pad2[4];
    float out[4];
    float f40;
    char pad1[0xc];
    float (*cb)(float);

protected:
    void _updateAirVelocity();
};

// src: PC_PDB_2019 0x141dd6ed0
void hclBSClothParameterizedWindAction::_updateAirVelocity() {
    float b = f20;
    float r = (real_3f800000 + cb(f40 * f28)) * real_3f000000 * (f24 - b) + b;
    _mm_store_ps(out, _mm_mul_ps(_mm_load_ps(vec), _mm_set1_ps(r)));
}
}   // namespace ns_hclBSClothParameterizedWindAction_updateAirVelocity

// @f4 0x141dd6f60
namespace ns_goodNoiseFunction {
extern float real_40490fdb;
extern float real_40400000;
extern float real_40000000;

float goodNoiseFunction(float angle)
{
    float input = angle;
    float thirdHarmonic = sinf(sinf(input) * real_40490fdb) * real_40400000;
    float fundamental = cosf(cosf(input) * real_40490fdb) * real_40000000;
    return thirdHarmonic - fundamental;
}
}   // namespace ns_goodNoiseFunction

// @f4 0x141dd6fd0
namespace ns_fastNoiseFunction {
extern "C" float sinf(float value);
extern "C" float cosf(float value);

float fastNoiseFunction(float x)
{
    return sinf(x * 3.14159274f) * 3.0f
         - cosf(cosf(x) * 3.14159274f) * 2.0f
         + 1.0f;
}
}   // namespace ns_fastNoiseFunction

// @f4 0x141dd7070
namespace ns_hclSimpleWindAction_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclSimpleWindAction_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclSimpleWindAction_operator_delete

// @f4 0x141dd70c0
namespace ns_hclBSClothParameterizedWindAction_scalar_deleting_dtor {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBSClothParameterizedWindAction; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBSClothParameterizedWindAction(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 96 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclBSClothParameterizedWindAction_scalar_deleting_dtor

// @f4 0x141dd7120
namespace ns_hclBSClothParameterizedWindAction_isActive {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x58];
	unsigned char u58;
};

struct Arg1
{
	unsigned char u0;
};

Arg1* hclBSClothParameterizedWindAction_isActive(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = (unsigned char)apThis->u58;
	return apArg1;
}
}   // namespace ns_hclBSClothParameterizedWindAction_isActive
