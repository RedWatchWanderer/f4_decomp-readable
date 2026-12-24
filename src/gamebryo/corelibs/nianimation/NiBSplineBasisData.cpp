// Functions of gamebryo/corelibs/nianimation/NiBSplineBasisData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include <stddef.h>
#include <new>
#include <string.h>

// @f4 0x141c34d30
namespace ns_NiBSplineBasisData_LoadBinary {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The file's stream sits at +0x398.  src: reasoned name
struct File {
    char unknown000[0x398];
    Stream* stream;
};

// A record with a 4-byte field at +0x10.  src: reasoned name
struct Record {
    char unknown000[0x10];
    uint32_t value;

    void NiBSplineBasisData_LoadBinary(File* file);
};

void NiObject_LoadBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiBSplineBasisData_LoadBinary(File* file)
{
    NiObject_LoadBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace ns_NiBSplineBasisData_LoadBinary

// @f4 0x141c34d80
namespace ns_NiBSplineBasisData_LinkObject {
void NiObject_LinkObject();

void NiBSplineBasisData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace ns_NiBSplineBasisData_LinkObject

// @f4 0x141c34d90
namespace ns_NiBSplineBasisData_RegisterStreamables {
void NiObject_RegisterStreamables();

void NiBSplineBasisData_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace ns_NiBSplineBasisData_RegisterStreamables

// @f4 0x141c34da0
namespace ns_NiBSplineBasisData_SaveBinary {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x10.  src: reasoned name
struct Record {
    char unknown000[0x10];
    uint32_t value;

    void NiBSplineBasisData_SaveBinary(File* file);
};

void NiObject_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiBSplineBasisData_SaveBinary(File* file)
{
    NiObject_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace ns_NiBSplineBasisData_SaveBinary

// @f4 0x141c34df0
namespace ns_NiBSplineBasisData_IsEqual {
// IsEqual-style compare: equal when the base data matches and both hold the
// same 32-bit value at +0x10.

struct Obj
{
	char pad00[0x10];
	uint32_t value;  // +0x10
};

bool NiObject_IsEqual(Obj* self, Obj* other);

bool NiBSplineBasisData_IsEqual(Obj* self, Obj* other)
{
	if (!NiObject_IsEqual(self, other))
		return false;
	return other->value == self->value;
}
}   // namespace ns_NiBSplineBasisData_IsEqual

// @f4 0x141c34e30
namespace ns_NiBSplineBasisData_CreateObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kBSplineBasisData = 0x74
};

extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~AutoMemContext()
    {
        etMemContextS_2 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

protected:
    __declspec(nothrow) NiObject();
};

template <class T, unsigned int DIM>
class NiBSplineBasis
{
public:
    NiBSplineBasis() : m_uiPoints(0), m_fMin(T(-1)), m_fMax(T(0)), m_uiColumns(DIM) {}

private:
    unsigned int m_uiPoints;
    char padding[16];
    T m_fMin;
    T m_fMax;
    unsigned int m_uiColumns;
};

class NiBSplineBasisData : public NiObject
{
public:
    static NiObject* CreateObject();
    virtual ~NiBSplineBasisData();

private:
    NiBSplineBasisData() : m_kBasisDegree3() {}

    NiBSplineBasis<float, 3> m_kBasisDegree3;
};

// src: PC_PDB_2019 0x141c34e30
NiObject* NiBSplineBasisData::CreateObject()
{
    AutoMemContext context(kBSplineBasisData);
    NiBSplineBasisData* object = new NiBSplineBasisData;
    return object;
}
}   // namespace ns_NiBSplineBasisData_CreateObject

// @f4 0x141c34ef0
namespace ns_NiBSplineBasisData_CreateClone {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* NiBSplineBasisData_vftable[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiObject_ctor(void* mem);
void NiObject_CopyMembers(void* self, void* dst, void* arg);
}

extern "C" extern __declspec(thread) uint32_t etMemContextS_2;

struct TlsGuard {
    uint32_t prev;
    TlsGuard(uint32_t v) : prev(etMemContextS_2) { etMemContextS_2 = v; }
    ~TlsGuard() { etMemContextS_2 = prev; }
};

struct Basis {
    uint32_t uiQuantity;
    float fBasis[4];
    float fLast;
    uint32_t uiMin;
    uint32_t uiMax;
};

struct BaseObj {
    void* vtbl;
    uint64_t pad08;
    BaseObj() { NiObject_ctor(this); }
};

struct Obj : public BaseObj {
    Basis basis;
    Obj() {
        vtbl = NiBSplineBasisData_vftable;
    }
};

// Clones a NiBSplineBasisData instance under TLS category 0x74 and copies its basis state.
// src: PC_PDB_2019 0x141c34ef0
Obj* CreateClone(Obj* self, void* arg) {
    TlsGuard guard(0x74);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x30, 0, false);
    Obj* obj = mem ? new (mem) Obj() : 0;
    if (obj) {
        obj->basis.uiQuantity = 0;
        obj->basis.fLast = -1.0f;
        obj->basis.uiMin = 0;
        obj->basis.uiMax = 3;
    }
    NiObject_CopyMembers(self, obj, arg);
    obj->basis = self->basis;
    return obj;
}
}   // namespace ns_NiBSplineBasisData_CreateClone

// @f4 0x141c35010
namespace ns_NiBSplineBasisData_CopyMembers {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
};

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
};

void NiObject_CopyMembers();

void NiBSplineBasisData_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiObject_CopyMembers();
	apArg1->u10 = apThis->u10;
	apArg1->u14 = apThis->u14;
	apArg1->u18 = apThis->u18;
	apArg1->u1c = apThis->u1c;
	apArg1->u20 = apThis->u20;
	apArg1->u24 = apThis->u24;
	apArg1->u28 = apThis->u28;
	unsigned int v0 = apThis->u2c;
	apArg1->u2c = v0;
}
}   // namespace ns_NiBSplineBasisData_CopyMembers

// @f4 0x141c35070
namespace ns_NiBSplineBasisData_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	char pad14[0x10];
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
};
extern void* NiBSplineBasisData_vftable[];
void NiObject_ctor(Object* apThis);

Object* NiBSplineBasisData_ctor(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = NiBSplineBasisData_vftable;
	apThis->u24 = 0xbf800000;
	apThis->u10 = 0;
	apThis->u28 = 0;
	apThis->u2c = 3;
	return apThis;
}
}   // namespace ns_NiBSplineBasisData_ctor

// @f4 0x141c35110
namespace ns_NiBSplineBasisData_GetDegree3Basis {
// lea rax, [rcx + 0x10]. // src: reasoned name

void* NiBSplineBasisData_GetDegree3Basis(void* self)
{
    return (char*)self + 0x10;
}
}   // namespace ns_NiBSplineBasisData_GetDegree3Basis

// @f4 0x141c35120
namespace ns_CreateNS_NiBSplineBasisData_Create {
void NiBSplineBasisData_CreateObject();

void CreateNS_NiBSplineBasisData_Create(void)
{
    NiBSplineBasisData_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiBSplineBasisData_Create

// @f4 0x141c35130
namespace ns_NiBSplineBasis_float_3_ctor {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields14And1CAnd0And18(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 20) = 0xbf800000;
    *reinterpret_cast<uint32_t*>(fields + 28) = 0x3;
    *reinterpret_cast<uint32_t*>(fields + 0) = 0;
    *reinterpret_cast<uint32_t*>(fields + 24) = 0;
    return fields;
}
}   // namespace ns_NiBSplineBasis_float_3_ctor

// @f4 0x141c35150
namespace ns_NiBSplineBasis_float_3_dtor {
// Does nothing (an empty override or callback).
void NiBSplineBasis_float_3_dtor()
{
}
}   // namespace ns_NiBSplineBasis_float_3_dtor

// @f4 0x141c35160
namespace ns_NiBSplineBasisData_scalar_deleting_dtor {
extern volatile long NiRefObject_ms_uiObjects;
extern const void* const NiRefObject_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiBSplineBasisData; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiBSplineBasisData(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiBSplineBasisData_scalar_deleting_dtor

// @f4 0x141c351c0
namespace ns_NiBSplineBasisData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBSplineBasisData_ms_RTTI;

class NiBSplineBasisData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineBasisData::GetRTTI() const
{
    return &NiBSplineBasisData_ms_RTTI;
}
}   // namespace ns_NiBSplineBasisData_GetRTTI

// @f4 0x141c351d0
namespace ns_NiBSplineBasis_float_3_IsEqual {
// src: REASONED compares the two referenced 32-bit values.
bool MatchReferencedDwords(const uint32_t* left, const uint32_t* right) {
    return *left == *right;
}
}   // namespace ns_NiBSplineBasis_float_3_IsEqual

// @f4 0x141c351e0
namespace ns_NiBSplineBasis_float_3_LoadBinary {
struct InputStream;
typedef size_t (*ReadBytes)(InputStream* stream, void* destination, size_t size);

struct InputStreamDispatch
{
    void (*streamOperations[5])();
    ReadBytes read;
};

struct InputStream
{
    const InputStreamDispatch* dispatch;
    size_t bytesRead;
};

struct LoadContext
{
    uint8_t serializationState[0x398];
    InputStream* stream;
};

void NiBSplineBasis_float_3_LoadBinary(uint32_t* value, LoadContext* context)
{
    InputStream* stream = context->stream;
    stream->bytesRead += stream->dispatch->read(stream, value, sizeof(*value));
}
}   // namespace ns_NiBSplineBasis_float_3_LoadBinary

// @f4 0x141c35210
namespace ns_NiBSplineBasis_float_3_SaveBinary {
class DispatchInterface_1c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiBSplineBasis_float_3_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_1c*>(value1)->Invoke(arg1, 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    return callResult1;
}
}   // namespace ns_NiBSplineBasis_float_3_SaveBinary

// @f4 0x142af15d0
namespace ns_init_NiBSplineBasisData_ms_RTTI {
struct NiRTTI {
    const char* name;
    const NiRTTI* base;
};

extern NiRTTI NiBSplineBasisData_ms_RTTI;
extern const NiRTTI NiObject_ms_RTTI;
extern void NiRTTI_ctor(NiRTTI* type, const char* name, const NiRTTI* base);

void init_NiBSplineBasisData_ms_RTTI() {
    NiRTTI_ctor(&NiBSplineBasisData_ms_RTTI, "NiBSplineBasisData", &NiObject_ms_RTTI);
}
}   // namespace ns_init_NiBSplineBasisData_ms_RTTI
