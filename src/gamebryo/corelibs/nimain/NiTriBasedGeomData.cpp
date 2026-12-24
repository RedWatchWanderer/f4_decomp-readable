// Functions of gamebryo/corelibs/nimain/NiTriBasedGeomData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiObject.h"

// @f4 0x141bdafe0
namespace ns_NiTriBasedGeomData_LoadBinary {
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

// A record with a 2-byte field at +0x70.  src: reasoned name
struct Record {
    char unknown000[0x70];
    uint16_t value;

    void NiTriBasedGeomData_LoadBinary(File* file);
};

void NiGeometryData_LoadBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiTriBasedGeomData_LoadBinary(File* file)
{
    NiGeometryData_LoadBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 2);
}
}   // namespace ns_NiTriBasedGeomData_LoadBinary

// @f4 0x141bdb030
namespace ns_NiTriBasedGeomData_LinkObject {
void NiGeometryData_LinkObject();

void NiTriBasedGeomData_LinkObject(void)
{
    NiGeometryData_LinkObject();
    return;
}
}   // namespace ns_NiTriBasedGeomData_LinkObject

// @f4 0x141bdb040
namespace ns_NiTriBasedGeomData_RegisterStreamables {
void NiGeometryData_RegisterStreamables();

void NiTriBasedGeomData_RegisterStreamables(void)
{
    NiGeometryData_RegisterStreamables();
    return;
}
}   // namespace ns_NiTriBasedGeomData_RegisterStreamables

// @f4 0x141bdb050
namespace ns_NiTriBasedGeomData_SaveBinary {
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

// A record with a 2-byte field at +0x70.  src: reasoned name
struct Record {
    char unknown000[0x70];
    uint16_t value;

    void NiTriBasedGeomData_SaveBinary(File* file);
};

void NiGeometryData_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiTriBasedGeomData_SaveBinary(File* file)
{
    NiGeometryData_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 2);
}
}   // namespace ns_NiTriBasedGeomData_SaveBinary

// @f4 0x141bdb0a0
namespace ns_NiTriBasedGeomData_IsEqual {
extern uint64_t NiGeometryData_IsEqual(void);

uint8_t NiTriBasedGeomData_IsEqual(int64_t argument1,int64_t argument2)
{
  uint64_t value1;

  value1 = NiGeometryData_IsEqual();
  if ((char)value1 == '\0') {
    return (uint8_t)(value1);
  }
  return (*(short *)(argument1 + 0x70) == *(short *)(argument2 + 0x70));
}
}   // namespace ns_NiTriBasedGeomData_IsEqual

// @f4 0x141bdb0e0
namespace ns_NiTriBasedGeomData_dtor {
struct DispatchObject { const void* dispatch; };
extern const char NiTriBasedGeomData_vftable[];
void NiGeometryData_dtor(DispatchObject* self);

void NiTriBasedGeomData_dtor(DispatchObject* self)
{
    self->dispatch = NiTriBasedGeomData_vftable;
    NiGeometryData_dtor(self);
}
}   // namespace ns_NiTriBasedGeomData_dtor

// @f4 0x141bdb100
namespace ns_NiTriBasedGeomData_GetTriangleIndices {
class NiTriBasedGeomData;

void NiTriBasedGeomData_GetTriangleIndices(NiTriBasedGeomData*)
{
}
}   // namespace ns_NiTriBasedGeomData_GetTriangleIndices

// @f4 0x141bdb110
namespace ns_NiTriBasedGeomData_GetStripData {
class NiTriBasedGeomData;

void NiTriBasedGeomData_GetStripData(NiTriBasedGeomData*)
{
}
}   // namespace ns_NiTriBasedGeomData_GetStripData

// @f4 0x141bdb120
namespace ns_NiTriBasedGeomData_ctor_NiTriBasedGeomData {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x68];
	unsigned short u70;
};

extern void* NiTriBasedGeomData_vftable[];
void NiGeometryData_ctor_NiGeometryData(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned short, unsigned int);

Object* NiTriBasedGeomData_ctor_NiTriBasedGeomData(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned short auiArg6, unsigned int auiArg7, unsigned short auiArg8)
{
	NiGeometryData_ctor_NiGeometryData(apThis, auiArg1, auiArg2, auiArg3, auiArg4, auiArg5, (unsigned short)((unsigned short)auiArg6), (unsigned int)auiArg7);
	apThis->pVtable = NiTriBasedGeomData_vftable;
	apThis->u70 = (unsigned short)((unsigned short)auiArg8);
	return apThis;
}
}   // namespace ns_NiTriBasedGeomData_ctor_NiTriBasedGeomData

// @f4 0x141bdb180
namespace ns_NiTriBasedGeomData_ctor_void {
struct Object
{
	void** pVtable;
	char pad08[0x68];
	unsigned short u70;
};
extern void* NiTriBasedGeomData_vftable[];
void NiGeometryData_ctor_void(Object* apThis);

Object* NiTriBasedGeomData_ctor_void(Object* apThis)
{
	NiGeometryData_ctor_void(apThis);
	apThis->pVtable = NiTriBasedGeomData_vftable;
	apThis->u70 = 0;
	return apThis;
}
}   // namespace ns_NiTriBasedGeomData_ctor_void

// @f4 0x141bdb1b0
namespace ns_NiTriBasedGeomData_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiGeometryData_dtor(void* object);

// src: RTTI (NiTriBasedGeomData, vtable slot 0 is its scalar deleting destructor)
class NiTriBasedGeomData
{
public:
	virtual ~NiTriBasedGeomData() { NiGeometryData_dtor(this); }

	void* NiTriBasedGeomData_scalar_deleting_dtor(unsigned int flags);
};

void* NiTriBasedGeomData::NiTriBasedGeomData_scalar_deleting_dtor(unsigned int flags)
{
	this->NiTriBasedGeomData::~NiTriBasedGeomData();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_NiTriBasedGeomData_scalar_deleting_dtor

// @f4 0x141bdb210
namespace ns_NiTriBasedGeomData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiTriBasedGeomData_ms_RTTI;

class NiTriBasedGeomData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTriBasedGeomData::GetRTTI() const
{
    return &NiTriBasedGeomData_ms_RTTI;
}
}   // namespace ns_NiTriBasedGeomData_GetRTTI

// @f4 0x142af0440
namespace ns_init_NiTriBasedGeomData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTriBasedGeomData_ms_RTTI;
extern TypeInfo NiGeometryData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTriBasedGeomData type by name.  src: STRING "NiTriBasedGeomData"
void init_NiTriBasedGeomData_ms_RTTI()
{
    NiRTTI_ctor(&NiTriBasedGeomData_ms_RTTI, "NiTriBasedGeomData", &NiGeometryData_ms_RTTI);
}
}   // namespace ns_init_NiTriBasedGeomData_ms_RTTI
