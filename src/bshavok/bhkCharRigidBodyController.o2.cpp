// Functions of bshavok/bhkCharRigidBodyController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>

// @f4 0x141dc98f0
namespace ns_bhkCharRigidBodyControllerCinfo_ctor {
// Constructors initialising the rigid-body controller's cinfo object.  src: RTTI
extern "C" void bhkCharacterControllerCinfo_ctor(void* self, bool a, bool b);
extern "C" void hknpCharacterRigidBodyCinfo_ctor_void(void* self);

// The vtable-bearing cinfo types.  src: RTTI
struct bhkCharacterRigidBodyCinfo {
    virtual void vf() {}
    bhkCharacterRigidBodyCinfo(int) {}
};

struct bhkCharRigidBodyControllerCinfo {
    virtual void vf() {}
    bhkCharRigidBodyControllerCinfo(int) {}
};

// Initialises a bhkCharRigidBodyControllerCinfo.  src: RTTI
extern "C" void* bhkCharRigidBodyControllerCinfo_ctor(void* self)
{
    __assume(self != nullptr);
    bhkCharRigidBodyControllerCinfo& obj = *static_cast<bhkCharRigidBodyControllerCinfo*>(self);
    bhkCharacterControllerCinfo_ctor(&obj, true, true);
    new (&obj) bhkCharRigidBodyControllerCinfo(0);
    char* memberBytes = reinterpret_cast<char*>(self) + 0xa0;
    __assume(memberBytes != nullptr);
    bhkCharacterRigidBodyCinfo& member = *reinterpret_cast<bhkCharacterRigidBodyCinfo*>(memberBytes);
    hknpCharacterRigidBodyCinfo_ctor_void(&member);
    new (&member) bhkCharacterRigidBodyCinfo(0);
    return self;
}
}   // namespace ns_bhkCharRigidBodyControllerCinfo_ctor

// @f4 0x141dc9950
namespace ns_bhkCharRigidBodyControllerCinfo_dtor {
struct Object
{
	void** pVtable;
	char pad08[0x98];
	void** pVtablea0;
};
extern void* bhkCharRigidBodyControllerCinfo_vftable[];
extern void* hkBaseObject_vftable[];
void bhkCharacterControllerCinfo_dtor(Object* apThis);

void bhkCharRigidBodyControllerCinfo_dtor(Object* apThis)
{
	apThis->pVtable = bhkCharRigidBodyControllerCinfo_vftable;
	apThis->pVtablea0 = hkBaseObject_vftable;
	bhkCharacterControllerCinfo_dtor(apThis);
}
}   // namespace ns_bhkCharRigidBodyControllerCinfo_dtor

// @f4 0x141dc9980
namespace ns_bhkCharRigidBodyControllerCinfo_GetKeepDistanceImpl {
// Always returns zero.
float bhkCharRigidBodyControllerCinfo_GetKeepDistanceImpl()
{
    return 0.0f;
}
}   // namespace ns_bhkCharRigidBodyControllerCinfo_GetKeepDistanceImpl

// @f4 0x141dc9990
namespace ns_bhkCharRigidBodyControllerCinfo_GetContactAngleSensitivityImpl {
// Always returns zero.
float bhkCharRigidBodyControllerCinfo_GetContactAngleSensitivityImpl()
{
    return 0.0f;
}
}   // namespace ns_bhkCharRigidBodyControllerCinfo_GetContactAngleSensitivityImpl

// @f4 0x141dc99a0
namespace ns_bhkCharRigidBodyControllerCinfo_SetContactAngleSensitivityImpl {
class bhkCharRigidBodyControllerCinfo;

// src: RTTI (slot 5 of bhkCharRigidBodyControllerCinfo's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkCharRigidBodyControllerCinfo_SetContactAngleSensitivityImpl(bhkCharRigidBodyControllerCinfo* object)
{
}
}   // namespace ns_bhkCharRigidBodyControllerCinfo_SetContactAngleSensitivityImpl

// @f4 0x141dc99b0
namespace ns_bhkCharRigidBodyControllerCinfo_SetPositionImpl {
class bhkCharRigidBodyControllerCinfo;

// src: RTTI (slot 1 of bhkCharRigidBodyControllerCinfo's vtable); the function's name is not known. Stores the 16-byte
// vector it is given at +0xD0.
void bhkCharRigidBodyControllerCinfo_SetPositionImpl(bhkCharRigidBodyControllerCinfo* object, const __m128* value)
{
    *reinterpret_cast<__m128*>(reinterpret_cast<char*>(object) + 0xD0) = *value;
}
}   // namespace ns_bhkCharRigidBodyControllerCinfo_SetPositionImpl

// @f4 0x141dc99d0
namespace ns_bhkCharRigidBodyControllerCinfo_SetOrientationImpl {
class bhkCharRigidBodyControllerCinfo;

// src: RTTI (slot 2 of bhkCharRigidBodyControllerCinfo's vtable); the function's name is not known. Stores the 16-byte
// vector it is given at +0xE0.
void bhkCharRigidBodyControllerCinfo_SetOrientationImpl(bhkCharRigidBodyControllerCinfo* object, const __m128* value)
{
    *reinterpret_cast<__m128*>(reinterpret_cast<char*>(object) + 0xE0) = *value;
}
}   // namespace ns_bhkCharRigidBodyControllerCinfo_SetOrientationImpl

// @f4 0x141dc99f0
namespace ns_bhkCharRigidBodyControllerCinfo_GetStepHeightMultiplier {
extern float real_3f800000;

float bhkCharRigidBodyControllerCinfo_GetStepHeightMultiplier()
{
    return real_3f800000;
}
}   // namespace ns_bhkCharRigidBodyControllerCinfo_GetStepHeightMultiplier

// @f4 0x141dc9a00
namespace ns_bhkCharRigidBodyController_ctor {
class bhkCharRigidBodyControllerCinfo;

extern const void* bhkCharRigidBodyController_vftable[];
extern const void* bhkCharRigidBodyController_vftable_2[];
extern const void* bhkCharacterRigidBody_vftable[];
extern uint32_t bhkCharacterRigidBody_uiCountS;

// Rigid-body wrapper embedded in the controller; its base part is built out of line.
struct bhkCharacterRigidBody
{
    const void* const* vtable;
    uint32_t refCount;
    uint32_t unk0C;
    void* unk10;
};

// Collector of query hits, built out of line with its capacity.
struct HitCollector
{
    void bhkCharacterPointCollector_ctor(int32_t capacity, void* unk1, void* unk2);
};

void NiObject_ctor(bhkCharacterRigidBody* object);

// Character-controller base part (vtable plus state), built out of line from the construction info.
struct CharacterControllerBase
{
    CharacterControllerBase(const bhkCharRigidBodyControllerCinfo& cinfo) { bhkCharacterController_ctor(cinfo); }

    void bhkCharacterController_ctor(const bhkCharRigidBodyControllerCinfo& cinfo);

    const void* const* vtable;
    uint8_t unk008[0x448];
};

// Rigid-body listener interface part: vtable plus a two-halfword header.
struct ListenerBase
{
    ListenerBase() : unk08(1), unk0A(0xffff) {}

    const void* const* vtable;
    uint16_t unk08;
    uint16_t unk0A;
    uint32_t unk0C;
};

struct bhkCharRigidBodyController : CharacterControllerBase, ListenerBase
{
    bhkCharRigidBodyController(const bhkCharRigidBodyControllerCinfo& cinfo);

    void Init(const bhkCharRigidBodyControllerCinfo& cinfo);

    bhkCharacterRigidBody rigidBody;
    uint64_t unk478;
    HitCollector collector;
};

// src: RTTI
bhkCharRigidBodyController::bhkCharRigidBodyController(const bhkCharRigidBodyControllerCinfo& cinfo) : CharacterControllerBase(cinfo)
{
    CharacterControllerBase::vtable = bhkCharRigidBodyController_vftable;
    ListenerBase::vtable = bhkCharRigidBodyController_vftable_2;
    NiObject_ctor(&rigidBody);
    rigidBody.vtable = bhkCharacterRigidBody_vftable;
    rigidBody.unk10 = 0;
    ++bhkCharacterRigidBody_uiCountS;
    collector.bhkCharacterPointCollector_ctor(0x7fffffff, 0, 0);
    Init(cinfo);
}
}   // namespace ns_bhkCharRigidBodyController_ctor

// @f4 0x141dc9c10
namespace ns_bhkCharRigidBodyController_onPostSolve {
struct Arg1;

struct Arg1
{
	char pad00[0x98];
	unsigned int u98;
};

void bhkCharRigidBodyController_onPostSolve(void*, Arg1* apArg1)
{
	apArg1->u98 = 0;
}
}   // namespace ns_bhkCharRigidBodyController_onPostSolve

// @f4 0x141dc9f10
namespace ns_bhkCharRigidBodyController_OnContactImpulseEvent {
// src: RTTI
class hknpWorld;

// src: PC_PDB_2019 hkcdManifold4
struct hkcdManifold4 {
    int m_numPoints;
    float m_minimumDistance;
    char pad08[8];
    __m128 m_normal;
    __m128 m_weldNormal;
    float m_distances[4];
    __m128 m_positions[4];
};

// src: PC_PDB_2019 hknpEventHandlerInput
struct hknpEventHandlerInput {
    hknpWorld* m_world;
    void* m_solverData;
    void* m_commandWriter;
    void* m_simulationThreadContext;
    unsigned int m_bodiesAreReversed;
};

// src: PC_PDB_2019 hknpEvent
struct hknpEvent {
    uint16_t unk00[3];
};

// src: symbol map
struct hknpBodyId {
    uint32_t m_value;
};

// src: PC_PDB_2019 hknpBinaryBodyEvent
struct hknpBinaryBodyEvent : hknpEvent {
    hknpBodyId m_bodyIds[2];
};

// src: PC_PDB_2019 hknpContactSolverEvent
struct hknpContactSolverEvent : hknpBinaryBodyEvent {
    void calculateContactPointPositions(hknpWorld* apWorld, hkcdManifold4* apManifold) const;  // src: PC_PDB_2019 0x1416dbd90
};

// src: PC_PDB_2019 bhkNonSupportContactEvent
class bhkNonSupportContactEvent {
public:
    __m128 m_contactPoint;
    hknpBodyId m_obstacleId;
    hknpWorld* m_pWorld;
};

// src: symbol map
template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);  // src: PC_PDB_2019 0x141dc8070
};

struct CharacterData {
    char unk00[0x40];
    float maxDot;
};

// src: RTTI
class bhkCharRigidBodyController {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(hknpBodyId& arBodyId);

    void OnContactImpulseEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEvent);

    char unk008[0x80];
    BSTEventSource<bhkNonSupportContactEvent> unk088;
    char unk089[0x147];
    __m128 hkUp;
    char unk1E0[0x290];
    CharacterData* unk470;
};

// src: PC_PDB_2019 0x141dc9f10
void bhkCharRigidBodyController::OnContactImpulseEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEvent)
{
    const hknpContactSolverEvent& contact = static_cast<const hknpContactSolverEvent&>(arEvent);
    hknpBodyId myId;
    V65(myId);
    if (contact.m_bodyIds[arInput.m_bodiesAreReversed].m_value == myId.m_value) {
        const hknpBodyId otherId = contact.m_bodyIds[1 - arInput.m_bodiesAreReversed];
        hkcdManifold4 manifold;
        contact.calculateContactPointPositions(arInput.m_world, &manifold);
        const CharacterData* pData = unk470;
        if (otherId.m_value != 0x7fffffff) {
            const __m128 product = _mm_mul_ps(hkUp, manifold.m_normal);
            const __m128 sum = _mm_add_ps(
                _mm_add_ps(_mm_shuffle_ps(product, product, 0x55), _mm_shuffle_ps(product, product, 0)),
                _mm_shuffle_ps(product, product, 0xaa));
            float dot = _mm_cvtss_f32(sum);
            if (arInput.m_bodiesAreReversed) {
                dot *= -1.0f;
            }
            if (!(dot > pData->maxDot)) {
                bhkNonSupportContactEvent event;
                event.m_obstacleId = otherId;
                event.m_contactPoint = manifold.m_positions[0];
                event.m_pWorld = arInput.m_world;
                unk088.Notify(event);
            }
        }
    }
}
}   // namespace ns_bhkCharRigidBodyController_OnContactImpulseEvent

// @f4 0x141dca010
namespace ns_bhkCharRigidBodyController_BeforeWholePhysicsUpdate {
struct Controller {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual void Unused43();
    virtual void Unused44();
    virtual void Unused45();
    virtual void Unused46();
    virtual void Unused47();
    virtual void Unused48();
    virtual void Unused49();
    virtual void Unused50();
    virtual void Unused51();
    virtual void Unused52();
    virtual void Unused53();
    virtual void Unused54();
    virtual void Unused55();
    virtual void Unused56();
    virtual void Unused57();
    virtual void Unused58();
    virtual void Unused59();
    virtual void Unused60();
    virtual void Unused61();
    virtual void Unused62();
    virtual void Unused63();
    virtual void Unused64();
    virtual void Unused65();
    virtual void Unused66();
    virtual void Unused67();
    virtual void Unused68();
    virtual void Unused69();
    virtual bool IsSupported();
};

// Keeps the previous velocity (+0x160 into +0x170) and clears the proxy's state (+0x70 of +0x470) when the controller
// reports no support (its virtual function 70).
void bhkCharRigidBodyController_BeforeWholePhysicsUpdate(Controller* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<__m128*>(bytes + 0x170) = *reinterpret_cast<__m128*>(bytes + 0x160);
    if (!object->IsSupported()) {
        *reinterpret_cast<uint32_t*>(*reinterpret_cast<char**>(bytes + 0x470) + 0x70) = 0;
    }
}
}   // namespace ns_bhkCharRigidBodyController_BeforeWholePhysicsUpdate

// @f4 0x141dca050
namespace ns_bhkCharRigidBodyController_BetweenPhysicsCollideAndSolve {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8;
    uint8_t pad10[0x8];
    void* m18;
};

struct Object2
{
    const char* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual Object4* vf64();
    uint8_t pad8[0x468];
    void* m470;
};

struct Object4
{
    uint8_t pad0[0x60];
    void* m60;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, unsigned int);
};

struct StackObj30
{
    void* m0;
    int m8;
    unsigned int mc;
};

extern int hkMonitorStream_m_instance;
extern unsigned char string_1986[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern unsigned char string_92[];
extern "C" void* (*imp_TlsGetValue)(int);
void bhkCharRigidBodyController_PostCollide(void*, void*, void*, void*, void*);
void* hknpBSCharacterRigidBody_BetweenPhysicsCollideAndSolve(void*, void*, void*, void*);

void bhkCharRigidBodyController_BetweenPhysicsCollideAndSolve(Object3* apArg1, void* apArg2, void* apArg3)
{
    StackObj30 tmp;
    Object* result = (Object*)imp_TlsGetValue(hkMonitorStream_m_instance);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = (const char*)string_1986;
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    Object4* result2 = (Object4*)apArg1->vf64();
    if (result2 != 0)
    {
        void* value9 = result2->m60;
        if (result2->m60 != 0)
        {
            void* value4 = result2->m60;
            void* value5 = apArg1->m470;
            tmp.m0 = 0;
            tmp.m8 = 0;
            tmp.mc = 0x80000000;
            bhkCharRigidBodyController_PostCollide(apArg1, value5, apArg2, &tmp, apArg3);
            hknpBSCharacterRigidBody_BetweenPhysicsCollideAndSolve(value5, value4, apArg2, &tmp);
            tmp.m8 = 0;
            if ((int)tmp.mc >= 0)
            {
                Object5* obj = (Object5*)hkContainerHeapAllocator_s_alloc;
                obj->vf4(tmp.m0, (tmp.mc & 0x3fffffff) * 0x40);
            }
            value9 = value4;
        }
    }
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value10 = result->m8;
        result->m8->m0 = (const char*)string_92;
        value10->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value10->m10;
    }
}
}   // namespace ns_bhkCharRigidBodyController_BetweenPhysicsCollideAndSolve

// @f4 0x141dca470
namespace ns_bhkCharRigidBodyController_AddDynamicBodyContact {
class Allocator;

struct Record
{
    __m128 unk00;
    __m128 unk10;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint8_t unk30;
    uint8_t unk31;
};

struct Object2
{
    Record* items;
    int32_t count;
    uint32_t capacity;
};

struct Container
{
    uint8_t unk00[0x90];
    Object2 array;
};

struct ObjectData
{
    uint8_t unk08[0x2f8];
    uint32_t flags;
    uint8_t unk304[0x16c];
    Container* container;
};

class Object
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void* unk200();

    ObjectData data;
};

extern Allocator hkContainerHeapAllocator_s_alloc;

bool bhkWorld_IsCharacterRegisteredForNextUpdate(void* context, Object* object);
void hkArrayUtil_reserveMore(void*,void*,int);

void bhkCharRigidBodyController_AddDynamicBodyContact(Object* object, Record* record)
{
    uint8_t flagBit = (uint8_t)(object->data.flags >> 17);
    if (flagBit & 1)
        return;
    if (!object->data.container)
        return;
    if (!object->unk200())
        return;
    void* context = object->unk200();
    if (!bhkWorld_IsCharacterRegisteredForNextUpdate(context, object))
        return;
    if (record->unk20 == 0x7fffffff)
        return;
    Object2* array = &object->data.container->array;
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc), (void*)array, 0x40);
    Record* dest = array->items + array->count;
    if (dest) {
        dest->unk00 = record->unk00;
        dest->unk10 = record->unk10;
        dest->unk20 = record->unk20;
        dest->unk24 = record->unk24;
        dest->unk28 = record->unk28;
        dest->unk2c = record->unk2c;
        dest->unk30 = record->unk30;
        dest->unk31 = record->unk31;
    }
    ++array->count;
}
}   // namespace ns_bhkCharRigidBodyController_AddDynamicBodyContact

// @f4 0x141dca560
namespace ns_bhkCharRigidBodyController_UpdateWorldData {
class bhkCharRigidBodyController;

// src: RTTI (slot 41 of bhkCharRigidBodyController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkCharRigidBodyController_UpdateWorldData(bhkCharRigidBodyController* object)
{
}
}   // namespace ns_bhkCharRigidBodyController_UpdateWorldData

// @f4 0x141dca570
namespace ns_bhkCharRigidBodyController_CreateInstance {
// src: PC_PDB_2019 0x141dca570
// bhkCharRigidBodyController::CreateInstance

class bhkWorld;
class hknpBSWorld;
class hknpBSCharacterRigidBody;
class bhkCharRigidBodyController;

// Thread-local engine flag (unnamed in the shared symbol map).
extern __declspec(thread) char bhkAutoWorldMark_UseEmptyMarks;

// Engine bodies that have no name in the shared symbol map.
void hknpBSWorld_markForWrite(hknpBSWorld* a_world);
void hknpBSWorld_unmarkForWrite(hknpBSWorld* a_world);
void hknpBSWorld_unmarkForRead(hknpBSWorld* a_world);
hknpBSWorld* bhkNPCollisionObject_AccessWorld(bhkCharRigidBodyController* a_object);

class hknpBSWorld
{
};

class hknpBSCharacterRigidBody
{
public:
	void setWorld(hknpBSWorld* a_world);

	char m_prefix[0x10];
	int m_mark;   // 0x10
};

class bhkWorld
{
public:
	char m_prefix[0x60];
	hknpBSWorld* spWorldNP;   // 0x60
};

// The controller's vtable: CreateInstance first, then the inherited slots, and the
// value query it uses after them. Only the position of that query matters here.
class bhkNPCollisionObject
{
public:
	virtual void CreateInstance(bhkWorld& arWorld);
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void v6();
	virtual void v7();
	virtual void v8();
	virtual void v9();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18();
	virtual void v19();
	virtual void v20();
	virtual void v21();
	virtual void v22();
	virtual void v23();
	virtual void v24();
	virtual void v25();
	virtual void v26();
	virtual void v27();
	virtual void v28();
	virtual void v29();
	virtual void v30();
	virtual void v31();
	virtual void v32();
	virtual void v33();
	virtual void v34();
	virtual void v35();
	virtual void v36();
	virtual void v37();
	virtual void v38();
	virtual void v39();
	virtual void v40();
	virtual void v41();
	virtual void v42();
	virtual void v43();
	virtual void v44();
	virtual void v45();
	virtual void v46();
	virtual void v47();
	virtual void v48();
	virtual void v49();
	virtual void v50();
	virtual void v51();
	virtual void v52();
	virtual void v53();
	virtual void v54();
	virtual void v55();
	virtual void v56();
	virtual void v57();
	virtual void v58();
	virtual void v59();
	virtual void v60();
	virtual void v61();
	virtual void v62();
	virtual void v63();
	virtual void v64();    // slot 64
	virtual void GetMark(int* apValue);   // slot 65: 0x208
};

class bhkCharacterRigidBody
{
public:
	char m_prefix[0x10];
	hknpBSCharacterRigidBody* pRigidBody;   // 0x10
};

class bhkCharRigidBodyController : public bhkNPCollisionObject
{
public:
	virtual void CreateInstance(bhkWorld& arWorld);

	char m_prefix[0x458];              // up to 0x460
	bhkCharacterRigidBody CharRigidBody;   // 0x460
};

void bhkCharRigidBodyController::CreateInstance(bhkWorld& arWorld)
{
	bhkNPCollisionObject::CreateInstance(arWorld);

	int mode = 1;
	hknpBSWorld* pWorld;
	if (bhkAutoWorldMark_UseEmptyMarks == 0)
	{
		if (&arWorld != 0)
		{
			pWorld = arWorld.spWorldNP;
			if (pWorld != 0)
			{
				hknpBSWorld_markForWrite(pWorld);
			}
		}
		else
		{
			pWorld = 0;
		}
	}
	else
	{
		mode = 2;
		pWorld = 0;
	}

	hknpBSCharacterRigidBody* pBody = CharRigidBody.pRigidBody;
	pBody->setWorld(bhkNPCollisionObject_AccessWorld(this));
	int mark;
	GetMark(&mark);
	CharRigidBody.pRigidBody->m_mark = mark;
	if (pWorld != 0)
	{
		if (mode == 0)
		{
			hknpBSWorld_unmarkForRead(pWorld);
		}
		else
		{
			hknpBSWorld_unmarkForWrite(pWorld);
		}
	}
}
}   // namespace ns_bhkCharRigidBodyController_CreateInstance

// @f4 0x141dca640
namespace ns_bhkCharRigidBodyController_AddToWorld {
// src: PC_PDB_2019 0x141dca640

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class hknpBSWorld;

void hknpBSWorld_markForWrite(hknpBSWorld* apWorld);
void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld);
void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld);

struct bhkWorld
{
    uint8_t aucHeader[0x60];
    hknpBSWorld* pWorld;
};

class hknpBSCharacterRigidBody
{
public:
    void setWorld(hknpBSWorld* apWorld);
    void addWorldSubscriptions();

    uint8_t aucHeader[0x10];
    uint32_t uiCollisionFilterInfo;
};

class bhkNPCollisionObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void GetCollisionFilterInfo(uint32_t& aruiFilterInfo) const;

    void AddToWorld(bhkWorld* apWorld);
};

class bhkCharRigidBodyController : public bhkNPCollisionObject
{
public:
    virtual void AddToWorld(bhkWorld& arWorld);

    uint8_t aucData[0x468];
    hknpBSCharacterRigidBody* pCharacterRigidBody;
};

hknpBSWorld* bhkNPCollisionObject_AccessWorld(bhkCharRigidBodyController* apController);

// Read access to the physics world for the scope of a call; skipped while the thread already holds it.
struct WorldReadLock
{
    enum Mode
    {
        kWrite = 0,
        kRead = 1,
        kNone = 2
    };

    hknpBSWorld* pWorld;
    int32_t iMode;

    void Enter(bhkWorld* apWorld)
    {
        iMode = kRead;
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            pWorld = apWorld ? apWorld->pWorld : 0;
            if (pWorld)
                hknpBSWorld_markForWrite(pWorld);
        }
        else
        {
            iMode = kNone;
            pWorld = 0;
        }
    }

    void Leave()
    {
        if (pWorld)
        {
            if (iMode == kWrite)
                hknpBSWorld_unmarkForRead(pWorld);
            else
                hknpBSWorld_unmarkForWrite(pWorld);
        }
    }
};

void bhkCharRigidBodyController::AddToWorld(bhkWorld& arWorld)
{
    bhkNPCollisionObject::AddToWorld(&arWorld);
    WorldReadLock lock;
    lock.Enter(&arWorld);
    hknpBSCharacterRigidBody* characterBody = pCharacterRigidBody;
    characterBody->setWorld(bhkNPCollisionObject_AccessWorld(this));
    uint32_t filterInfo;
    GetCollisionFilterInfo(filterInfo);
    pCharacterRigidBody->uiCollisionFilterInfo = filterInfo;
    pCharacterRigidBody->addWorldSubscriptions();
    lock.Leave();
}
}   // namespace ns_bhkCharRigidBodyController_AddToWorld

// @f4 0x141dca720
namespace ns_bhkCharRigidBodyController_RemoveFromWorld {
struct hknpBSWorld;
class hknpBSCharacterRigidBody;

// Thread-local flag: the current thread already holds the physics world lock.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

extern void hknpBSWorld_markForWrite(hknpBSWorld* world);
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld* world);
extern void hknpBSWorld_unmarkForRead(hknpBSWorld* world);
extern void bhkNPCollisionObject_RemoveFromWorld(void* collisionObject);
extern void hknpBSCharacterRigidBody_removeWorldSubscriptions(hknpBSCharacterRigidBody* body);

struct bhkWorld {
    uint8_t unknown00[0x60];
    hknpBSWorld* worldLock;
};

class bhkCharacterController {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual void Slot47();
    virtual void Slot48(); virtual void Slot49(); virtual void Slot50(); virtual void Slot51();
    virtual void Slot52(); virtual void Slot53(); virtual void Slot54(); virtual void Slot55();
    virtual void Slot56(); virtual void Slot57(); virtual void Slot58(); virtual void Slot59();
    virtual void Slot60(); virtual void Slot61(); virtual void Slot62(); virtual void Slot63();
    virtual bhkWorld* GetWorld();
};

class bhkCharRigidBodyController : public bhkCharacterController {
public:
    void RemoveFromWorld();

    uint8_t baseFields[0x470 - 8];
    hknpBSCharacterRigidBody* characterRigidBody;
};

// src: PC_PDB_2019 0x141dca720
void bhkCharRigidBodyController::RemoveFromWorld()
{
    bhkWorld* world = GetWorld();
    int lockMode = 1;
    hknpBSWorld* lockedWorld;
    if (!bhkAutoWorldMark_UseEmptyMarks) {
        if (world) {
            lockedWorld = world->worldLock;
            if (lockedWorld)
                hknpBSWorld_markForWrite(lockedWorld);
        } else {
            lockedWorld = 0;
        }
    } else {
        lockMode = 2;
        lockedWorld = 0;
    }

    bhkNPCollisionObject_RemoveFromWorld(this);
    hknpBSCharacterRigidBody_removeWorldSubscriptions(characterRigidBody);

    if (lockedWorld) {
        if (lockMode == 0)
            hknpBSWorld_unmarkForRead(lockedWorld);
        else
            hknpBSWorld_unmarkForWrite(lockedWorld);
    }
}
}   // namespace ns_bhkCharRigidBodyController_RemoveFromWorld

// @f4 0x141dca7d0
namespace ns_bhkCharRigidBodyController_Init {
class hknpShape {};
class hknpBSWorld {};
struct hknpBodyId { unsigned int m_id; };

class bhkCharacterControllerCinfo
{
public:
    unsigned char pad0[0x10];
    unsigned int m_ui10;
    unsigned char pad1[4];
    void* m_p18;
    unsigned char pad2[0xa0 - 0x20];
};

struct bhkCharacterRigidBodyCinfo
{
    unsigned char pad0[0x10];
    unsigned int m_ui10;
    hknpShape* m_pShape;
    unsigned char pad1[0x30 - 0x20];
    hkVector4f m_v30;
    unsigned char pad1b[0x58 - 0x40];
    float m_f58;
    unsigned char pad2[0x70 - 0x5c];
    hkVector4f m_v70;
    float m_f80;
    unsigned char pad3[0x8c - 0x84];
    float m_f8c;
    float m_f90;
};

class hknpBSCharacterRigidBody
{
public:
    unsigned char pad0[0x10];
    unsigned int m_bodyId;
    void setWorld(hknpBSWorld* pWorld);
};

class bhkCharacterRigidBody
{
public:
    void* m_p0;
    void* m_p8;
    hknpBSCharacterRigidBody* m_spCharRigidObject;
    void Init(bhkCharacterRigidBodyCinfo const& info);
};

class bhkCharacterController
{
protected:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void GetBodyId(hknpBodyId& id);

    void Init(bhkCharacterControllerCinfo const& info);

public:
    hknpShape* GetShape() const;
    void SetPosition(hkVector4f const& pos, bool clear, bool teleport);
    void SetBSReference(unsigned int id, void* ref);

    unsigned char pad0[0x158 - 8];
    float m_f158;
    float m_f15c;
    unsigned char pad1[0x1d0 - 0x160];
    hkVector4f m_v1d0;
    unsigned char pad2[0x450 - 0x1e0];
};

class hknpCharacterRigidBodyListener
{
public:
    unsigned char pad0[0x10];
};

class bhkCharRigidBodyControllerCinfo : public bhkCharacterControllerCinfo
{
public:
    bhkCharacterRigidBodyCinfo RBInfo;
};

class bhkCharRigidBodyController : public bhkCharacterController, public hknpCharacterRigidBodyListener
{
public:
    bhkCharacterRigidBody body;
private:
    void Init(bhkCharRigidBodyControllerCinfo& arInfo);
};

extern "C" float bhkWorld_fStepTimeS;
extern "C" float real_3f800000;
extern "C" hknpBSWorld* bhkNPCollisionObject_AccessWorld(void* obj);

// src: PC_PDB_2019 0x141dca7d0
void bhkCharRigidBodyController::Init(bhkCharRigidBodyControllerCinfo& arInfo)
{
    bhkCharacterRigidBodyCinfo& info = arInfo.RBInfo;
    info.m_v70 = m_v1d0;
    info.m_f58 = 4.0f;
    bhkCharacterController::Init(arInfo);
    hknpShape* pShape = GetShape();
    info.m_ui10 = arInfo.m_ui10;
    info.m_pShape = pShape;
    info.m_f8c = 0.05f;
    info.m_f90 = 1.0e-6f;
    info.m_f80 = 3.14159265358979323846f / 3.0f;
    body.Init(info);

    if (arInfo.m_p18)
    {
        hknpBSCharacterRigidBody* rb = body.m_spCharRigidObject;
        hknpBSWorld* world = bhkNPCollisionObject_AccessWorld(this);
        rb->setWorld(world);
        hknpBodyId id;
        GetBodyId(id);
        body.m_spCharRigidObject->m_bodyId = id.m_id;
    }

    float fScale = 0.0f;
    m_f158 = bhkWorld_fStepTimeS;
    if (bhkWorld_fStepTimeS > 0.0f)
        fScale = real_3f800000 / bhkWorld_fStepTimeS;
    m_f15c = fScale;
    SetPosition(arInfo.RBInfo.m_v30, true, true);
    SetBSReference(0x3e9, this);
}
}   // namespace ns_bhkCharRigidBodyController_Init

// @f4 0x141dca900
namespace ns_bhkCharRigidBodyController_SyncCharRB {
class Object;
struct Local8;
struct Type2_470;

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
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65(void*);
	char pad08[0x468];
	Type2_470* p470;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

struct Type2_470
{
	char pad00[0x10];
	unsigned int u10;
};

unsigned __int64 bhkNPCollisionObject_AccessWorld();
void hknpBSCharacterRigidBody_setWorld(Type2_470*, unsigned __int64);

void bhkCharRigidBodyController_SyncCharRB(Object* apThis)
{
	Local8 kLocal8;
	Type2_470* v0 = apThis->p470;
	unsigned __int64 r0 = bhkNPCollisionObject_AccessWorld();
	hknpBSCharacterRigidBody_setWorld(v0, r0);
	apThis->V65(&kLocal8);
	unsigned int v1 = kLocal8.u0;
	apThis->p470->u10 = v1;
}
}   // namespace ns_bhkCharRigidBodyController_SyncCharRB

// @f4 0x141dcadd0
namespace ns_bhkCharRigidBodyController_GetBodyIdImpl {
void bhkNPCollisionObject_GetBodyId(void*, void*);

void* bhkCharRigidBodyController_GetBodyIdImpl(void* apArg1, void* apArg2)
{
    bhkNPCollisionObject_GetBodyId(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_bhkCharRigidBodyController_GetBodyIdImpl

// @f4 0x141dcadf0
namespace ns_bhkCharRigidBodyController_GetBodyImpl {
void bhkNPCollisionObject_GetBody();

void bhkCharRigidBodyController_GetBodyImpl(void)
{
    bhkNPCollisionObject_GetBody();
    return;
}
}   // namespace ns_bhkCharRigidBodyController_GetBodyImpl

// @f4 0x141dcae00
namespace ns_bhkCharRigidBodyController_SetShapeImpl {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void* unk208(void*);
    virtual Object2* unk210();
    uint8_t pad8[0x468];
    Object3* m470;
};

struct Object2
{
    uint8_t pad0[0x48];
    void* m48;
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20;
    uint8_t pad28[0x570];
    void* m598;
};

struct StackObj20
{
    uint16_t m0;
    uint16_t m2Parts[2];
    uint32_t m8;
    void* m10;
};

void* hkPrimaryCommandDispatcher_exec(void*, void*);

bool bhkCharRigidBodyController_SetShapeImpl(Object* apArg1, void* apArg2)
{
    int tmp;
    StackObj20 tmp2;
    apArg1->unk208(&tmp);
    if (tmp != 0x7fffffff)
    {
        Object2* result2 = (Object2*)apArg1->unk210();
        if ((void*)result2->m48 != (void*)apArg2)
        {
            apArg1->unk208(&tmp);
            Object3* value4 = apArg1->m470;
            tmp2.m0 = 0x20;
            *(uint32_t*)tmp2.m2Parts = 0x140100;
            tmp2.m10 = apArg2;
            tmp2.m8 = tmp;
            Object3* value5 = value4;
            if (value4 != 0)
            {
                value5 = (Object3*)value4->m20;
            }
            hkPrimaryCommandDispatcher_exec(value5->m598, &tmp2);
            return true;
        }
    }
    return false;
}
}   // namespace ns_bhkCharRigidBodyController_SetShapeImpl

// @f4 0x141dcaeb0
namespace ns_bhkCharRigidBodyController_SetWorldImpl {
class bhkWorld;

class hknpCharacterRigidBodyListener
{
public:
    virtual ~hknpCharacterRigidBodyListener();

    char pad08[8];
};

class hknpCharacterRigidBody
{
public:
    void setListener(hknpCharacterRigidBodyListener* apListener);

    char pad00[0x70];
    int m_unused70;             // 0x70
};

class bhkCharacterController
{
public:
    virtual ~bhkCharacterController();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46(bhkWorld* apWorld);
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void SetWorldImpl(bhkWorld* apNewWorld);
    virtual bhkWorld* GetWorldImpl();
    virtual void GetSlot65(int* apOut);

    char pad08[0x450 - 0x8];
};

struct bhkCharacterRigidBody
{
    char pad00[0x10];
    hknpCharacterRigidBody* pRigidBody;     // 0x10
    char pad18[0x20 - 0x18];
};

class bhkCharacterPointCollector
{
public:
    virtual ~bhkCharacterPointCollector();
    virtual void Slot1();
    virtual void Reset();

    char pad08[0x3f0 - 0x8];
    int iWorldValue;                        // 0x3f0
    char pad3f4[0x400 - 0x3f4];
    bhkWorld* pWorld;                       // 0x400
    char pad408[0x420 - 0x408];
};

class bhkCharRigidBodyController : public bhkCharacterController, public hknpCharacterRigidBodyListener
{
public:
    virtual void SetWorldImpl(bhkWorld* apNewWorld);

    bhkCharacterRigidBody CharRigidBody;            // 0x460
    bhkCharacterPointCollector PointCollector;      // 0x480
};

// src: PC_PDB_2019 0x141dcaeb0
void bhkCharRigidBodyController::SetWorldImpl(bhkWorld* apNewWorld)
{
    bhkWorld* pCurrentWorld = GetWorldImpl();
    if (pCurrentWorld == apNewWorld)
        return;
    if (pCurrentWorld)
    {
        if (CharRigidBody.pRigidBody)
            CharRigidBody.pRigidBody->setListener(0);
        Slot47();
    }
    if (apNewWorld)
    {
        Slot46(apNewWorld);
        hknpCharacterRigidBodyListener* pListener = this;
        if (CharRigidBody.pRigidBody)
            CharRigidBody.pRigidBody->setListener(pListener);
    }
    int value;
    GetSlot65(&value);
    PointCollector.iWorldValue = value;
    PointCollector.pWorld = apNewWorld;
    PointCollector.Reset();
    CharRigidBody.pRigidBody->m_unused70 = 0;
}
}   // namespace ns_bhkCharRigidBodyController_SetWorldImpl

// @f4 0x141dcaf70
namespace ns_bhkCharRigidBodyController_GetWorldImpl {
typedef uint64_t (*MemberCallback_11)(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback_27)(uint64_t);
uint64_t bhkNPCollisionObject_IsPendingAddToWorld(uint64_t, uint32_t);

uint64_t bhkCharRigidBodyController_GetWorldImpl(uint64_t arg1)
{
    uint32_t outputValue1;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1);
    (*reinterpret_cast<const MemberCallback_11*>(value61 + 0x208))(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value231 = outputValue1;
    if (!(value231 == 0x7fffffff)) {
        const uint64_t value331 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t callResult391 = (*reinterpret_cast<const MemberCallback_27*>(value331 + 0x210))(arg1);
        const uint32_t value451 = *reinterpret_cast<const uint32_t*>(callResult391 + 0x6c);
        if (!((value451 + 1) != 0)) {
            const uint64_t callResult551 = bhkNPCollisionObject_IsPendingAddToWorld(arg1, (value451 + 1));
            if (!(static_cast<uint8_t>(callResult551) == 0)) {
                const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg1 + 0x470);
                const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value641 + 0x20);
                if (!(value711 == 0)) {
                    const uint64_t value801 = *reinterpret_cast<const uint64_t*>(value711 + 0x6d0);
                    return value801;
                } else {
                    return static_cast<uint64_t>(0);
                }
            } else {
                return static_cast<uint64_t>(0);
            }
        } else {
            const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg1 + 0x470);
            const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value641 + 0x20);
            if (!(value711 == 0)) {
                const uint64_t value801 = *reinterpret_cast<const uint64_t*>(value711 + 0x6d0);
                return value801;
            } else {
                return static_cast<uint64_t>(0);
            }
        }
    } else {
        return static_cast<uint64_t>(0);
    }
}
}   // namespace ns_bhkCharRigidBodyController_GetWorldImpl

// @f4 0x141dcafe0
namespace ns_bhkCharRigidBodyController_GetVDBAlpha {
extern float real_3f400000;

float bhkCharRigidBodyController_GetVDBAlpha()
{
    return real_3f400000;
}
}   // namespace ns_bhkCharRigidBodyController_GetVDBAlpha

// @f4 0x141dcaff0
namespace ns_bhkCharRigidBodyController_GetKeepDistanceImpl {
// Always returns zero.
float bhkCharRigidBodyController_GetKeepDistanceImpl()
{
    return 0.0f;
}
}   // namespace ns_bhkCharRigidBodyController_GetKeepDistanceImpl
