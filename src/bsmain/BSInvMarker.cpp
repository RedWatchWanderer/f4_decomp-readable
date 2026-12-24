// Functions of bsmain/BSInvMarker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <string.h>
#include "Setting.h"
#include <stdlib.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141cfc620
namespace ns_InvMarkerData_ClampRotation {
class InvMarkerData {
    float zoom;
    uint16_t rotationX;
    uint16_t rotationY;
    uint16_t rotationZ;

public:
    uint16_t ClampRotation(float radians);
};

// src: PC_PDB_2019 0x141cfc620
uint16_t InvMarkerData::ClampRotation(float radians)
{
    const float fullTurn = 6.2831853071795864769f;
    while (!(radians >= 0.0f))
        radians += fullTurn;
    while (radians >= fullTurn)
        radians -= fullTurn;
    return static_cast<uint16_t>(radians * 1000.0f);
}
}   // namespace ns_InvMarkerData_ClampRotation

// @f4 0x141cfc660
namespace ns_InvMarkerData_SetXRot {
// A game object that caches an angle as a 16-bit milliradian count.
struct AngleStorage {
    uint32_t reserved;
    int16_t angle;  // offset 4
    void InvMarkerData_SetXRot(float radians);
};

void AngleStorage::InvMarkerData_SetXRot(float radians) {
    const float kFullTurn = 6.283185307179586f;  // 2*pi
    const float kUnitsPerRadian = 1000.0f;
    while (!(radians >= 0.0f))
        radians += kFullTurn;
    while (radians >= kFullTurn)
        radians -= kFullTurn;
    angle = static_cast<int16_t>(static_cast<int64_t>(radians * kUnitsPerRadian));
}
}   // namespace ns_InvMarkerData_SetXRot

// @f4 0x141cfc6b0
namespace ns_InvMarkerData_SetYRot {
extern float NI_TWO_PI_BSInvMarker; // two pi

// InvMarkerData  // src: PDB 1.10.155
struct InvMarkerData
{
    void SetYRot(float afRot);

    float    fScale; // 0x00
    uint16_t usXRot; // 0x04
    uint16_t usYRot; // 0x06
    uint16_t usZRot; // 0x08
};

// InvMarkerData::SetYRot  // src: PDB 1.10.155
void InvMarkerData::SetYRot(float afRot)
{
    const float twoPi = NI_TWO_PI_BSInvMarker;
    while (!(afRot >= 0.0f))
        afRot += twoPi;
    while (afRot >= twoPi)
        afRot -= twoPi;
    usYRot = (uint16_t)(afRot * 1000.0f);
}
}   // namespace ns_InvMarkerData_SetYRot

// @f4 0x141cfc700
namespace ns_InvMarkerData_SetZRot {
class InvMarkerData {
    float zoom;
    uint16_t rotationX;
    uint16_t rotationY;
    uint16_t rotationZ;

    uint16_t ClampRotation(float radians)
    {
        const float fullTurn = 6.2831853071795864769f;
        while (!(radians >= 0.0f))
            radians += fullTurn;
        while (radians >= fullTurn)
            radians -= fullTurn;
        return static_cast<uint16_t>(radians * 1000.0f);
    }

public:
    void SetZRot(float radians);
};

// src: PC_PDB_2019 0x141cfc700
void InvMarkerData::SetZRot(float radians)
{
    rotationZ = ClampRotation(radians);
}
}   // namespace ns_InvMarkerData_SetZRot

// @f4 0x141cfc750
namespace ns_InvMarkerData_SetScale {
// Stores a float value through the destination pointer.
void InvMarkerData_SetScale(float* dst, float value)
{
    *dst = value;
}
}   // namespace ns_InvMarkerData_SetScale

// @f4 0x141cfc760
namespace ns_InvMarkerData_LoadBinary {
class Stream
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual uint64_t Write(const void* data, uint32_t size);

    uint64_t position;      // 0x08
};

struct Context
{
    char pad[0x398];
    Stream* stream;   // 0x398
};

struct Record
{
    uint32_t a;     // 0x00
    uint16_t b;     // 0x04
    uint16_t c;     // 0x06
    uint16_t d;     // 0x08
};

void InvMarkerData_LoadBinary(Record* record, Context* context)
{
    Stream* s = context->stream;
    s->position += s->Write(&record->b, 2);
    s = context->stream;
    s->position += s->Write(&record->c, 2);
    s = context->stream;
    s->position += s->Write(&record->d, 2);
    s = context->stream;
    s->position += s->Write(&record->a, 4);
}
}   // namespace ns_InvMarkerData_LoadBinary

// @f4 0x141cfc810
namespace ns_InvMarkerData_SaveBinary {
// Binary input stream; Read returns the number of bytes read.
class InputStream
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual size_t Read(void* buffer, size_t size);   // 0x30

    uint64_t position;                                // 0x08
};

struct LoadStream
{
    char pad000[0x3A0];
    InputStream* input;                     // 0x3A0

    template <class T>
    void LoadBinary(T& value)
    {
        InputStream* stream = input;
        stream->position += stream->Read(&value, sizeof(T));
    }
};

struct Record
{
    uint32_t value;      // 0x00
    uint16_t first;      // 0x04
    uint16_t second;     // 0x06
    uint16_t third;      // 0x08
};

// Loads the record's fields from the stream (the three shorts first, then the value).
void InvMarkerData_SaveBinary(Record* record, LoadStream* stream)
{
    stream->LoadBinary(record->first);
    stream->LoadBinary(record->second);
    stream->LoadBinary(record->third);
    stream->LoadBinary(record->value);
}
}   // namespace ns_InvMarkerData_SaveBinary

// @f4 0x141cfc8c0
namespace ns_BSInvMarker_CreateClone {
class BSInvMarker;

BSInvMarker* BSInvMarker_CreateClone(BSInvMarker* self)
{
    return self;
}
}   // namespace ns_BSInvMarker_CreateClone

// @f4 0x141cfc8d0
namespace ns_BSInvMarker_CopyMembers {
struct InvMarkerData
{
    float yaw; // +0x0
    uint16_t pitch; // +0x4
    uint16_t roll; // +0x6
    uint16_t zoom; // +0x8

    InvMarkerData(const InvMarkerData& other)
        : yaw(other.yaw), pitch(other.pitch), roll(other.roll), zoom(other.zoom)
    {
    }

    InvMarkerData& operator=(const InvMarkerData& other)
    {
        yaw = other.yaw;
        pitch = other.pitch;
        roll = other.roll;
        zoom = other.zoom;
        return *this;
    }
};

void NiExtraData_CopyMembers(void) throw();

void BSInvMarker_CopyMembers(int64_t a1, int64_t a2)
{
    NiExtraData_CopyMembers();
    InvMarkerData data = *(InvMarkerData*)((uint8_t*)a1 + 0x18);
    *(InvMarkerData*)((uint8_t*)a2 + 0x18) = data;
}
}   // namespace ns_BSInvMarker_CopyMembers

// @f4 0x141cfc920
namespace ns_BSInvMarker_LoadBinary {
// Byte source the stream reads from: slot 5 reads a block, position at 0x08.
class StreamReader {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual uint64_t unk28(void* buffer, uint64_t size);

    uint64_t field08;
};

class Stream {
public:
    uint64_t unk000[115];
    StreamReader* reader;     // 0x398
};

static inline void ReadBytes(Stream* stream, void* buffer, uint64_t size)
{
    StreamReader* r = stream->reader;
    r->field08 += r->unk28(buffer, size);
}

struct Object {
    uint8_t unk00[0x18];
    float unk18;
    uint16_t unk1c;
    uint16_t unk1e;
    uint16_t unk20;
};

extern float real_3f800000;

struct Payload {
    float value;
    uint16_t first;
    uint16_t second;
    uint16_t third;

    Payload() : value(real_3f800000), first(0), second(0), third(0) {}
};

void NiExtraData_LoadBinary(Object* self, Stream* stream);

void BSInvMarker_LoadBinary(Object* self, Stream* stream)
{
    NiExtraData_LoadBinary(self, stream);
    Payload payload;
    ReadBytes(stream, &payload.first, 2);
    ReadBytes(stream, &payload.second, 2);
    ReadBytes(stream, &payload.third, 2);
    ReadBytes(stream, &payload.value, 4);
    self->unk18 = payload.value;
    self->unk1c = payload.first;
    self->unk1e = payload.second;
    self->unk20 = payload.third;
}
}   // namespace ns_BSInvMarker_LoadBinary

// @f4 0x141cfca10
namespace ns_BSInvMarker_LinkObject {
void NiExtraData_LinkObject();

void BSInvMarker_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}
}   // namespace ns_BSInvMarker_LinkObject

// @f4 0x141cfca20
namespace ns_BSInvMarker_RegisterStreamables {
void NiExtraData_RegisterStreamables();

void BSInvMarker_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace ns_BSInvMarker_RegisterStreamables

// @f4 0x141cfca30
namespace ns_BSInvMarker_SaveBinary {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x18.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    Member member;

    void BSInvMarker_SaveBinary(Arg* arg);
};

void NiExtraData_SaveBinary(Owner* owner, Arg* arg);
void InvMarkerData_SaveBinary(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::BSInvMarker_SaveBinary(Arg* arg)
{
    NiExtraData_SaveBinary(this, arg);
    InvMarkerData_SaveBinary(&member, arg);
}
}   // namespace ns_BSInvMarker_SaveBinary

// @f4 0x141cfca70
namespace ns_BSInvMarker_IsEqual {
void NiExtraData_IsEqual();

void BSInvMarker_IsEqual(void)
{
    NiExtraData_IsEqual();
    return;
}
}   // namespace ns_BSInvMarker_IsEqual

// @f4 0x141cfca80
namespace ns_BSInvMarker_CreateObject {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern char string_2;
extern uint8_t atexit_BSFixedString_QEmptyString_empty_address;
extern uint8_t BSInvMarker_TagS;

void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

struct Marker
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t unk20;
};

void NiExtraData_ctor_void(Marker* marker);
extern const void* const BSInvMarker_vftable[];
void NiExtraData_SetName(Marker* marker, const void* arg);

struct Object
{
    const char* value;
};

extern Object BSFixedString_QEmptyString_empty;
void BSFixedString_ctor_char(Object* str, const char* value);
void atexit_atonexit(const void* obj);

Marker* BSInvMarker_CreateObject()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    Marker* marker = (Marker*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x28, 0, 0);
    if (marker)
    {
        NiExtraData_ctor_void(marker);
        marker->vtable = BSInvMarker_vftable;
        marker->unk20 = 0;
        marker->unk18 = 0x3f800000;
        NiExtraData_SetName(marker, &BSInvMarker_TagS);
    }
    else
    {
        marker = 0;
    }

    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty_address);
    }

    NiExtraData_SetName(marker, &BSFixedString_QEmptyString_empty);
    return marker;
}
}   // namespace ns_BSInvMarker_CreateObject

// @f4 0x141cfcb50
namespace ns_BSInvMarker_ctor {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned short u20;
};

extern char BSInvMarker_TagS[];
extern void* BSInvMarker_vftable[];
void NiExtraData_ctor_void();
void NiExtraData_SetName(Object*, void*);

Object* BSInvMarker_ctor(Object* apThis)
{
	NiExtraData_ctor_void();
	apThis->pVtable = BSInvMarker_vftable;
	apThis->u18 = 0x3f800000;
	apThis->u20 = 0;
	NiExtraData_SetName(apThis, BSInvMarker_TagS);
	return apThis;
}
}   // namespace ns_BSInvMarker_ctor

// @f4 0x141cfcbe0
namespace ns_CreateNS_BSInvMarker_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSInvMarker_CreateObject();

void CreateNS_BSInvMarker_Create(void)
{
    BSInvMarker_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSInvMarker_Create

// @f4 0x141cfcc60
namespace ns_BSInvMarker_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiExtraData_dtor(void* object);

// src: RTTI (BSInvMarker, vtable slot 0 is its scalar deleting destructor)
class BSInvMarker
{
public:
	virtual ~BSInvMarker() { NiExtraData_dtor(this); }

	void* BSInvMarker_scalar_deleting_dtor(unsigned int flags);
};

void* BSInvMarker::BSInvMarker_scalar_deleting_dtor(unsigned int flags)
{
	this->BSInvMarker::~BSInvMarker();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSInvMarker_scalar_deleting_dtor

// @f4 0x141cfccc0
namespace ns_BSInvMarker_GetRTTI {
class NiRTTI;
class BSInvMarker;
extern const NiRTTI BSInvMarker_ms_RTTI;

// src: RTTI identifies the receiver of BSInvMarker_GetRTTI_void. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSInvMarker_GetRTTI(const BSInvMarker*)
{
    return &BSInvMarker_ms_RTTI;
}
}   // namespace ns_BSInvMarker_GetRTTI

// @f4 0x141cfccd0
namespace ns_BSInvMarker_SetMark {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned short u4;
	unsigned short u6;
	unsigned short u8;
};

struct Object
{
	char pad00[0x18];
	unsigned int u18;
	unsigned short u1c;
	unsigned short u1e;
	unsigned short u20;
};

void BSInvMarker_SetMark(Object* apThis, Arg1* apArg1)
{
	apThis->u1c = (unsigned short)apArg1->u4;
	apThis->u1e = (unsigned short)apArg1->u6;
	apThis->u20 = (unsigned short)apArg1->u8;
	unsigned int v0 = apArg1->u0;
	apThis->u18 = v0;
}
}   // namespace ns_BSInvMarker_SetMark

// @f4 0x141cfccf0
namespace ns_BSInvMarker_Tag {
extern char BSInvMarker_TagS;

class BGSProcedureRangeExecState
{
public:
    const void* BSInvMarker_Tag() const;
};

const void* BGSProcedureRangeExecState::BSInvMarker_Tag() const
{
    return &BSInvMarker_TagS;
}
}   // namespace ns_BSInvMarker_Tag

// @f4 0x142af58c0
namespace ns_init_BSInvMarker_TagS {
class BSFixedString;

extern BSFixedString BSInvMarker_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSInvMarker_TagS();

// src: The initializer's string literal supplies the name.
void InitializeINVFixedString()
{
    BSFixedString_ctor_char(&BSInvMarker_TagS, "INV");
    atexit_atonexit(atexit_BSInvMarker_TagS);
}
}   // namespace ns_init_BSInvMarker_TagS

// @f4 0x142af58f0
namespace ns_init_BSInvMarker_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSInvMarker_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSInvMarker type by name.  src: STRING "BSInvMarker"
void init_BSInvMarker_ms_RTTI()
{
    NiRTTI_ctor(&BSInvMarker_ms_RTTI, "BSInvMarker", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_BSInvMarker_ms_RTTI

// @f4 0x142bfec30
namespace ns_atexit_BSInvMarker_TagS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSInvMarker_TagS;
void BSFixedString_dtor(void *object);

void atexit_BSInvMarker_TagS() { BSFixedString_dtor(&BSInvMarker_TagS); }
}   // namespace ns_atexit_BSInvMarker_TagS
