// Functions of bshavok/bhkCharRigidBodyController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <stddef.h>
#include "havok_base.h"
#include "shared/ConstructedObject.h"
#include "shared/LookupKey.h"

// @f4 0x141dc98f0
namespace ns_bhkCharRigidBodyControllerCinfo_ctor {
// Constructors initialising the rigid-body controller's cinfo object.  src: RTTI
extern "C" void bhkCharacterControllerCinfo_ctor(void* self, bool a, bool b);
extern "C" void hknpCharacterRigidBodyCinfo_ctor(void* self);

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
    hknpCharacterRigidBodyCinfo_ctor(&member);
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

extern const void* bhkCharRigidBodyController_vftable_bhkCharacterController[];
extern const void* bhkCharRigidBodyController_vftable_hknpCharacterRigidBodyListener[];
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
    CharacterControllerBase::vtable = bhkCharRigidBodyController_vftable_bhkCharacterController;
    ListenerBase::vtable = bhkCharRigidBodyController_vftable_hknpCharacterRigidBodyListener;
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
extern unsigned char str_TtbhkCharRigidBodyController_BetweenPhys[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern unsigned char str_Et[];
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
        result->m8->m0 = (const char*)str_TtbhkCharRigidBodyController_BetweenPhys;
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
        result->m8->m0 = (const char*)str_Et;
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

#if defined(__clang__) && defined(_WIN32)
    // Account for Clang's 16-byte vfptr area in this SIMD-aligned base.
    unsigned char pad0[0x158 - 0x10];
#else
    unsigned char pad0[0x158 - 8];
#endif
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
#ifdef __clang__
    static_assert(__builtin_offsetof(bhkCharRigidBodyController, m_v1d0) == 0x1d0, "controller vector");
    static_assert(__builtin_offsetof(bhkCharRigidBodyController, body) == 0x460, "rigid body");
#endif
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

// @f4 0x141dcb000
namespace ns_bhkCharRigidBodyController_SetPositionImpl {
template <class T, class A> class BSTArray;
template <class T> class NiPointer;
class bhkNPCollisionObject;

class bhkWorld;
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
struct hknpMotionId
    : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const void *m_shape;
  hkUint16 m_aabb[8];
  hknpBodyId m_id, m_nextAttachedBodyId;
  hknpMotionId m_motionId;
  unsigned m_broadPhaseId;
  hkUint16 m_materialId;
  unsigned char m_qualityAndMotionProperties[22];
  hkUlong m_userData;
  hkVector4f getCenterOfMassLocal() const {
    hkVector4f center;
    const hkRotationf &rot = m_transform.getRotation();
    hkSimdFloat32 x = rot.getColumn<0>().getComponent<3>();
    hkSimdFloat32 y = rot.getColumn<1>().getComponent<3>();
    hkSimdFloat32 z = rot.getColumn<2>().getComponent<3>();
    center.set(x, y, z, z);
    return center;
  }
};
struct hknpMotion {
  hkVector4f m_centerOfMassAndMassFactor;
  hkQuaternionf m_orientation;
  hkUint16 m_inverseInertia[4];
  hknpBodyId m_firstAttachedBodyId;
  unsigned m_solverId;
  hkUint16 m_linearVelocityCage[3], m_integrationFactor, m_motionPropertiesId;
  hkUint16 m_maxLinearAccelerationDistancePerStep,
      m_maxRotationToPreventTunneling;
  unsigned char m_cellIndex, m_spaceSplitterWeight;
  hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
      m_previousStepAngularVelocity;
};
class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireReadAccess();
  void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) {
    m_owner.acquireReadAccess();
  }
  ~Accessor() { m_owner.releaseReadAccess(); }
};
struct hknpBodyManager {
  void *m_world;
  void *m_motionManager;
  hkArray<hknpBody> m_bodies;
  char m_state[168];
};
struct hknpMotionManager {
  hknpBodyManager *m_bodyManager;
  hkArray<hknpMotion> m_motions;
  const hknpMotion &getMotion(hknpMotionId id) const {
    return m_motions[int(id.value())];
  }
};
struct hknpWorld {
  char m_referenceObject[16];
  hknpBodyManager m_bodyManager;
  hknpMotionManager m_motionManager;
  char m_simulationState[1240];
  class hknpMaterialLibrary *m_materialLibrary;
  char m_worldSettings[192];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;

  __forceinline const hknpMotion &getMotion(hknpMotionId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    return m_motionManager.getMotion(id);
  }
};
class hknpBSWorld : public hknpWorld {};
class bhkPhysicsSystem {
public:
  const hknpBSWorld *getWorld() const;
};
class hknpCharacterRigidBody {
public:
  char characterData[0x20];
  hknpBSWorld *m_world;
};
class bhkCharacterRigidBody {
public:
  char rigidBodyState[16];
  hknpCharacterRigidBody *spCharRigidObject;
  void SetPosition(const hkVector4f &);
  void SetLinearVelocity(const hkVector4f &, float);
};
struct GameStepInfo {
  float m_startTime, m_endTime, m_deltaTime, m_invDeltaTime;
};
class bhkCharacterController : public NiRefObject {
public:
  virtual class NiRTTI const *GetRTTI() const;
  virtual class NiNode const *IsNode() const;
  virtual class NiNode *IsNode();
  virtual class NiSwitchNode *IsSwitchNode();
  virtual class BSFadeNode *IsFadeNode();
  virtual class BSMultiBoundNode *IsMultiBoundNode();
  virtual class BSGeometry *IsGeometry();
  virtual class NiTriStrips *IsTriStrips();
  virtual class BSTriShape *IsTriShape();
  virtual class BSDynamicTriShape *IsDynamicTriShape();
  virtual class BSSegmentedTriShape *IsSegmentedTriShape();
  virtual class BSSubIndexTriShape *IsSubIndexTriShape();
  virtual class NiGeometry *IsNiGeometry();
  virtual class NiTriBasedGeom *IsNiTriBasedGeom();
  virtual class NiTriShape *IsNiTriShape();
  virtual class NiParticles *IsParticlesGeom();
  virtual class NiParticleSystem *IsParticleSystem();
  virtual class BSLines *IsLinesGeom();
  virtual class NiLight *IsLight();
  virtual class bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual class bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual class bhkRigidBody *IsBhkRigidBody() const;
  virtual class bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual class bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual class NiObject *CreateClone(class NiCloningProcess &);
  virtual void LoadBinary(class NiStream &);
  virtual void LinkObject(class NiStream &);
  virtual bool RegisterStreamables(class NiStream &);
  virtual void SaveBinary(class NiStream &);
  virtual bool IsEqual(class NiObject *);
  virtual void ProcessClone(class NiCloningProcess &);
  virtual unsigned int GetBlockAllocationSize() const;
  virtual void PostLinkObject(class NiStream &);
  virtual class NiRTTI const *GetStreamableRTTI() const;
  virtual void SetGroup(class NiObjectGroup *);
  virtual class NiObjectGroup *GetGroup() const;
  virtual class NiControllerManager *IsNiControllerManager();
  virtual void unresolvedSlot39();
  virtual void SetSceneGraphObject(class NiAVObject *);
  virtual void UpdateWorldData(class NiUpdateData &);
  virtual void unresolvedSlot42();
  virtual void Convert(unsigned int, void *);
  virtual void LockMotionImpl();
  virtual void CreateInstance(class bhkWorld &);
  virtual void AddToWorld(class bhkWorld &);
  virtual void RemoveFromWorld();
  virtual bool SetCollisionFilterInfo(class CFilter);
  virtual float GetKeepDistanceImpl() const;
  virtual void InitPhysicsSystemImpl(class bhkCharacterControllerCinfo const &);
  virtual void GetPositionImpl(class hkVector4f &, bool) const;
  virtual void SetPositionImpl(class hkVector4f const &, bool, bool);
  virtual void GetPredictedPositionImpl(class hkVector4f &, bool) const;
  virtual void ClearPreviousStepCachedDataImpl();
  virtual void GetTransformImpl(class hkTransformf &) const;
  virtual void SetTransformImpl(class hkTransformf const &);
  virtual void GetLinearVelocityImpl(class hkVector4f &) const;
  virtual void SetLinearVelocityImpl(class hkVector4f const &);
  virtual bool CheckPenetrationImpl();
  virtual bool IntegrateStepImpl(
      BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> *);
  virtual void FinishMoveImpl(struct MoveData const &);
  virtual void CheckSupportImpl();
  virtual void SetWorldImpl(class bhkWorld *);
  virtual class bhkWorld *GetWorldImpl() const;
  virtual struct hknpBodyId GetBodyIdImpl() const;
  virtual struct hknpBody const *GetBodyImpl() const;
  char collisionState[0x20 - sizeof(NiRefObject)];
  bhkPhysicsSystem *pPhysicsSystem;
  char eventState[0x150 - 0x28];
  GameStepInfo StepInfo;
  char velocities[0x1a0 - 0x160];
  hkVector4f RotCenter;
  char controllerState[0x300 - 0x1b0];
  unsigned iFlags;
  bool IsWarping() const { return (iFlags >> 17) & 1; }
  char characterState[0x450 - 0x304];
  const hknpBody *GetBody() const { return GetBodyImpl(); }
};
class bhkCharRigidBodyController : public bhkCharacterController {
  char listenerData[16];
  bhkCharacterRigidBody CharRigidBody;
  virtual void SetPositionImpl(const hkVector4f &, bool, bool);
};
extern float bhkWorld_fPhysicsUpdateTimeS;
extern const hkSimdFloat32 xmm_358637bd358637bd358637bd358637bd;
extern float bhkWorld_fInitialStepTimeSC;
// src: PC_PDB_2019 0x141dcb000
void bhkCharRigidBodyController::SetPositionImpl(const hkVector4f &arPos,
                                                 bool abApplyCenterOffset,
                                                 bool abForceWarp) {
  hkVector4f cntr = hkVector4f::getZero();
  if (abApplyCenterOffset)
    cntr.setRotatedDir(GetBody()->m_transform.getRotation(), RotCenter);
  hkVector4f hkp;
  hkp.setAdd(arPos, cntr);
  hkVector4f newLinVel = hkVector4f::getZero();
  if (!hkp.allEqual<3>(GetBody()->m_transform.getTranslation(),
                       xmm_358637bd358637bd358637bd358637bd)) {
    float delta = bhkWorld_fPhysicsUpdateTimeS;
    bhkWorld *world = GetWorldImpl();
    if (!abForceWarp && delta > 0.0f && world && !IsWarping()) {
      hkVector4f newCenterOfMassPosition = GetBody()->getCenterOfMassLocal();
      newCenterOfMassPosition.setRotatedDir(
          GetBody()->m_transform.getRotation(), newCenterOfMassPosition);
      newCenterOfMassPosition.add(hkp);
      hknpMotionId id = GetBody()->m_motionId;
      const hknpMotion &motion = pPhysicsSystem->getWorld()->getMotion(id);
      newLinVel.setSub(newCenterOfMassPosition,
                       motion.m_centerOfMassAndMassFactor);
      newLinVel.mul(hkSimdFloat32(1.0f / delta));
    } else {
      CharRigidBody.SetPosition(hkp);
    }
  }
  if (CharRigidBody.spCharRigidObject &&
      CharRigidBody.spCharRigidObject->m_world)
    CharRigidBody.SetLinearVelocity(newLinVel, StepInfo.m_deltaTime > 0.0f
                                                   ? StepInfo.m_deltaTime
                                                   : bhkWorld_fInitialStepTimeSC);
}
}   // namespace ns_bhkCharRigidBodyController_SetPositionImpl

// @f4 0x141dcb3a0
namespace ns_bhkCharRigidBodyController_GetPredictedPositionImpl {
extern float bhkWorld_fPhysicsUpdateRemainderS;
extern "C" float* hknpWorld_getBodyLinearVelocity(void*, int);

struct ResultVec {
    __m128 v;
};

// Stand-in for the motion object returned by the controller; field at +0x60 is used.
struct Motion {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
};

// bhkCharRigidBodyController, virtual slot 53. Vtable slots 0..65 are declared
// so the indirect calls land at their original offsets.
class bhkCharRigidBodyController {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void v47() = 0;
    virtual void v48() = 0;
    virtual void v49() = 0;
    virtual void v50() = 0;
    virtual void v51() = 0;
    virtual void v52() = 0;
    virtual void v53() = 0;
    virtual void v54() = 0;
    virtual void v55() = 0;
    virtual void v56() = 0;
    virtual void v57() = 0;
    virtual void v58() = 0;
    virtual void v59() = 0;
    virtual void v60() = 0;
    virtual void v61() = 0;
    virtual void v62() = 0;
    virtual void v63() = 0;
    virtual Motion* v64() = 0;
    virtual void v65(int* out) = 0;

    void GetPredictedPositionImpl(ResultVec* out);
};

void bhkCharRigidBodyController::GetPredictedPositionImpl(ResultVec* out) {
    v51();
    if (v64()) {
        v64();
        int state;
        float scale = bhkWorld_fPhysicsUpdateRemainderS;
        v65(&state);
        Motion* motion = v64();
        float* src = hknpWorld_getBodyLinearVelocity(motion->f60, state);
        out->v = _mm_add_ps(_mm_mul_ps(_mm_set1_ps(scale), *(__m128*)src), out->v);
    }
}
}   // namespace ns_bhkCharRigidBodyController_GetPredictedPositionImpl

// @f4 0x141dcb440
namespace ns_bhkCharRigidBodyController_GetTransformImpl {
struct Transform {
    __m128 rows[4];
};

struct LocalBhkCharRigidBodyController {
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
    virtual const Transform* GetTransform();
};

// src: RTTI (slot 55 of bhkCharRigidBodyController's vtable); the function's name is not known. Copies the transform
// its virtual function 66 returns into the output.
void bhkCharRigidBodyController_GetTransformImpl(LocalBhkCharRigidBodyController* object, Transform* out)
{
    *out = *object->GetTransform();
}
}   // namespace ns_bhkCharRigidBodyController_GetTransformImpl

// @f4 0x141dcb480
namespace ns_bhkCharRigidBodyController_SetTransformImpl {
struct Guarded;
extern __declspec(thread) char bhkAutoWorldMark_UseEmptyMarks;

Guarded* bhkNPCollisionObject_GetWorld(void* self);
void hknpBSWorld_markForWrite(Guarded* g);
void hknpBSWorld_unmarkForWrite(Guarded* g);
void hknpBSWorld_unmarkForRead(Guarded* g);
void bhkNPCollisionObject_SetTransform(void* self, void* arg);

struct bhkCharRigidBodyController {
    void SetTransformImpl(void* arg);
};

void bhkCharRigidBodyController::SetTransformImpl(void* arg)
{
    Guarded* guard = bhkNPCollisionObject_GetWorld(this);
    int mode = 1;
    if (bhkAutoWorldMark_UseEmptyMarks == 0) {
        if (guard) {
            hknpBSWorld_markForWrite(guard);
        }
    } else {
        guard = 0;
        mode = 2;
    }
    bhkNPCollisionObject_SetTransform(this, arg);
    if (guard) {
        if (mode == 0) {
            hknpBSWorld_unmarkForRead(guard);
        } else {
            hknpBSWorld_unmarkForWrite(guard);
        }
    }
}
}   // namespace ns_bhkCharRigidBodyController_SetTransformImpl

// @f4 0x141dcb520
namespace ns_bhkCharRigidBodyController_GetLinearVelocityImpl {
struct Vec4
{
    __m128 v;
};

extern Vec4 g_vectorfConstants_2_m128_f32_0;

Vec4* bhkCharacterRigidBody_GethkLinearVelocity(void* container);

class bhkCharRigidBodyController
{
public:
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
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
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
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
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
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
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
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual void v40();
    virtual void bhkCharRigidBodyController_GetLinearVelocityImpl_slot41(int* result);       // 0x208
    void GetLinearVelocityImpl(Vec4* out);

    char pad08[0x460 - 8];
    char container[0x10];               // 0x460
};

void bhkCharRigidBodyController::GetLinearVelocityImpl(Vec4* out)
{
    int value;
    bhkCharRigidBodyController_GetLinearVelocityImpl_slot41(&value);
    if (value != 0x7fffffff)
        out->v = bhkCharacterRigidBody_GethkLinearVelocity(container)->v;
    else
        out->v = g_vectorfConstants_2_m128_f32_0.v;
}
}   // namespace ns_bhkCharRigidBodyController_GetLinearVelocityImpl

// @f4 0x141dcb580
namespace ns_bhkCharRigidBodyController_SetLinearVelocityImpl {
extern float bhkWorld_fInitialStepTimeSC;

struct SubObject;

void bhkCharacterRigidBody_SetLinearVelocity(SubObject* subObject, void* source, float value);

class ObjectBase
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void* unknown200();
};

struct SubObject
{
    uint8_t unknown000;
};

struct GameObject : ObjectBase
{
    uint8_t unknown008[0x150];
    float unknown158;
    uint8_t unknown15c[0x304];
    SubObject unknown460;
};

void bhkCharRigidBodyController_SetLinearVelocityImpl(GameObject* object, void* source)
{
    if (object->unknown200())
    {
        float value = object->unknown158 > 0.0f ? object->unknown158 : bhkWorld_fInitialStepTimeSC;
        bhkCharacterRigidBody_SetLinearVelocity(&object->unknown460, source, value);
    }
}
}   // namespace ns_bhkCharRigidBodyController_SetLinearVelocityImpl

// @f4 0x141dcb5e0
namespace ns_bhkCharRigidBodyController_IntegrateStepImpl {
struct LocalBhkCharRigidBodyController {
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
    virtual void Apply(void* member);
};

// src: RTTI (slot 60 of bhkCharRigidBodyController's vtable); the function's name is not known. Applies the member at
// +0x160 through the controller's virtual function 58 and answers false.
bool bhkCharRigidBodyController_IntegrateStepImpl(LocalBhkCharRigidBodyController* object)
{
    object->Apply(reinterpret_cast<char*>(object) + 0x160);
    return false;
}
}   // namespace ns_bhkCharRigidBodyController_IntegrateStepImpl

// @f4 0x141dcb610
namespace ns_bhkCharRigidBodyController_FinishMoveImpl {
struct LocalBhkCharRigidBodyController {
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
    virtual void* GetWorld();
};

void bhkWorld_RegisterCharacterForNextUpdate(void* world, void* controller);

// src: RTTI (slot 61 of bhkCharRigidBodyController's vtable); the function's name is not known. Hands the controller
// to bhkWorld_RegisterCharacterForNextUpdate for the world its virtual function 64 returns, when there is one.
void bhkCharRigidBodyController_FinishMoveImpl(LocalBhkCharRigidBodyController* object)
{
    void* world = object->GetWorld();
    if (world) {
        bhkWorld_RegisterCharacterForNextUpdate(world, object);
    }
}
}   // namespace ns_bhkCharRigidBodyController_FinishMoveImpl

// @f4 0x141dcb650
namespace ns_bhkCharRigidBodyController_CheckSupportImpl {
struct Body {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void GetState(void* position, void* velocity);
};

class bhkCharRigidBodyController;

// src: RTTI (slot 62 of bhkCharRigidBodyController's vtable); the function's name is not known. Clears flag 0x400
// (+0x300), refreshes the position (+0x150) and velocity (+0x270) from the rigid body (+0x470), and keeps +0x280 at
// +0x1E0.
void bhkCharRigidBodyController_CheckSupportImpl(bhkCharRigidBodyController* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x300) &= ~0x400u;
    (*reinterpret_cast<Body**>(bytes + 0x470))->GetState(bytes + 0x150, bytes + 0x270);
    *reinterpret_cast<__m128*>(bytes + 0x1E0) = *reinterpret_cast<__m128*>(bytes + 0x280);
}
}   // namespace ns_bhkCharRigidBodyController_CheckSupportImpl

// @f4 0x141dcba60
namespace ns_bhkCharRigidBodyController_CheckPenetrationImpl {
struct Controller
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;
    virtual void unk1d8() = 0;
    virtual void unk1e0() = 0;
    virtual void unk1e8() = 0;
    virtual void unk1f0() = 0;
    virtual void unk1f8() = 0;
    virtual void unk200() = 0;
    virtual void unk208() = 0;
    virtual void unk210() = 0;
    virtual void unk218() = 0;
    virtual void unk220() = 0;
    virtual void unk228(void* array) = 0;
};

struct CollectedObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint32_t layer;
};

struct ScrapAllocator
{
    void* unk00;
    CollectedObject** data;
    uint32_t capacity;
};

struct LocalArray
{
    ScrapAllocator allocator;
    BSTArrayBase base;
};

struct Functor
{
    void* vtable;
    ScrapAllocator* allocator;
};

extern uint8_t BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

void BSTArrayBase_ctor(BSTArrayBase* array);
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSScrapArrayAllocator_Deallocate(ScrapAllocator* allocator);
bool bhkCharacterController_CheckLayerPenetration(uint32_t layer);

// src: PC_PDB_2019 0x141dcba60
bool bhkCharRigidBodyController_CheckPenetrationImpl(Controller* controller)
{
    bool found = false;
    LocalArray array;
    array.allocator.unk00 = 0;
    array.allocator.data = 0;
    array.allocator.capacity = 0;
    BSTArrayBase_ctor(&array.base);
    Functor functor;
    functor.vtable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = &array.allocator;
    BSTArrayBase_InitialReserve(&array.base, *(const BSTArrayBase::IAllocatorFunctor*)&functor, 20, 8);
    controller->unk228(&array);
    for (uint32_t index = 0; index < array.base.size; ++index)
    {
        if (found)
            break;
        CollectedObject* object = array.allocator.data[index];
        found = bhkCharacterController_CheckLayerPenetration(object->layer & 0x7f);
    }
    if (array.allocator.data)
    {
        BSScrapArrayAllocator_Deallocate(&array.allocator);
        array.base.size = 0;
    }
    BSTArrayBase_dtor(&array.base);
    return found;
}
}   // namespace ns_bhkCharRigidBodyController_CheckPenetrationImpl

// @f4 0x141dcbe20
namespace ns_bhkCharRigidBodyController_SendEventOnNonSupportContactsImpl {
struct hknpBodyId {
    hknpBodyId();
    unsigned int m_serialAndIndex;
};

struct hknpCollisionFlags {
    hknpCollisionFlags(int aFlags) : m_storage(aFlags) {}
    int m_storage;
};

struct hknpEventType {
    enum Enum { CONTACT_IMPULSE = 3 };
};

struct hknpEventHandlerInput;
struct hknpEvent;

template <class P0, class P1> class hkSignal2 {
public:
    struct Slot;
    template <class OBJECT, class METHOD> Slot* subscribe(OBJECT* object, METHOD method, const char* name);
    template <class OBJECT, class METHOD> hkBool unsubscribe(OBJECT* object, METHOD method);
};

struct hknpEventSignal : public hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> {};

class hknpWorld {
public:
    enum RebuildCachesMode { REBUILD_COLLISION_CACHES = 0 };
    hknpEventSignal& getEventSignal(hknpEventType::Enum eventType, hknpBodyId id);
    void enableBodyFlags(hknpBodyId bodyId, hknpCollisionFlags enabledFlags, RebuildCachesMode cacheBehavior);
    void disableBodyFlags(hknpBodyId bodyId, hknpCollisionFlags disabledFlags, RebuildCachesMode cacheBehavior);
};

class bhkNonSupportContactEvent;
template <class Event> class BSTEventSink;

template <class Event> class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* pSink);
    void UnregisterSink(BSTEventSink<Event>* pSink);

    BSSpinLock kLock;
    BSTArrayHeapAllocator SinksAllocator;
    BSTArrayBase Sinks;
    char pendingData[0x50 - 0x20];
};

struct hknpBody {
    char transform[0x40];
    unsigned int m_flags;
};

class bhkWorld {
public:
    char data[0x60];
    hknpWorld* pWorld;
};

class bhkCharacterController {
public:
    virtual ~bhkCharacterController();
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
    virtual bhkWorld* GetbhkWorld() const;
    virtual hknpBodyId GetBodyId() const;
    hknpBodyId BodyId() const { return GetBodyId(); }
    virtual hknpBody* GetBody() const;

    char controllerData[0x88 - 8];
    BSTEventSource<bhkNonSupportContactEvent> NonSupportContactEventSource;
    char controllerTail[0x450 - 0xd8];
};

class hknpCharacterRigidBodyListener {
public:
    virtual ~hknpCharacterRigidBodyListener();
    char listenerData[8];
};

class bhkCharRigidBodyController : public bhkCharacterController, public hknpCharacterRigidBodyListener {
public:
    void OnContactImpulseEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEvent);
private:
    virtual void SendEventOnNonSupportContactsImpl(BSTEventSink<bhkNonSupportContactEvent>& arSink, bool abReceiveEvent);
};

// src: PC_PDB_2019 0x141dcbe20
void bhkCharRigidBodyController::SendEventOnNonSupportContactsImpl(BSTEventSink<bhkNonSupportContactEvent>& arSink, bool abReceiveEvent)
{
    hknpBody* pBody = GetBody();
    bhkWorld* pWorld = GetbhkWorld();
    if (pBody && pWorld) {
        if (abReceiveEvent) {
            NonSupportContactEventSource.RegisterSink(&arSink);
            if ((~(pBody->m_flags >> 7)) & 1) {
                hknpWorld* pHavokWorld = pWorld->pWorld;
                pHavokWorld->getEventSignal(hknpEventType::CONTACT_IMPULSE, BodyId()).subscribe(this, &bhkCharRigidBodyController::OnContactImpulseEvent, "NonSupportContact");
                pHavokWorld->enableBodyFlags(BodyId(), 0x80, hknpWorld::REBUILD_COLLISION_CACHES);
            }
        } else {
            NonSupportContactEventSource.UnregisterSink(&arSink);
            if (NonSupportContactEventSource.Sinks.size == 0 && (pBody->m_flags & 0x80)) {
                hknpWorld* pHavokWorld = pWorld->pWorld;
                pHavokWorld->getEventSignal(hknpEventType::CONTACT_IMPULSE, BodyId()).unsubscribe(this, &bhkCharRigidBodyController::OnContactImpulseEvent);
                pHavokWorld->disableBodyFlags(BodyId(), 0x80, hknpWorld::REBUILD_COLLISION_CACHES);
            }
        }
    }
}
}   // namespace ns_bhkCharRigidBodyController_SendEventOnNonSupportContactsImpl

// @f4 0x141dcbfe0
namespace ns_bhkCharRigidBodyController_ClearPreviousStepCachedDataImpl {
class bhkCharRigidBodyController;

// src: RTTI (slot 54 of bhkCharRigidBodyController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkCharRigidBodyController_ClearPreviousStepCachedDataImpl(bhkCharRigidBodyController* object)
{
}
}   // namespace ns_bhkCharRigidBodyController_ClearPreviousStepCachedDataImpl

// @f4 0x141dcbff0
namespace ns_bhkCharRigidBodyController_HasPhysicsStepSubscriptionsImpl {
class bhkCharRigidBodyController;

// src: RTTI (slot 70 of bhkCharRigidBodyController's vtable); the function's name is not known. Returns the flag byte at
// +0xA8 of the controller's rigid body (+0x470), or 0 without one.
uint8_t bhkCharRigidBodyController_HasPhysicsStepSubscriptionsImpl(bhkCharRigidBodyController* object)
{
    const char* body = *reinterpret_cast<const char* const*>(reinterpret_cast<const char*>(object) + 0x470);
    if (body) {
        return body[0xA8];
    }
    return 0;
}
}   // namespace ns_bhkCharRigidBodyController_HasPhysicsStepSubscriptionsImpl

// @f4 0x141dcc010
namespace ns_bhkCharRigidBodyController_AddPhysicsStepSubscriptionsImpl {
struct Inner { char pad[0xa8]; bool flag; };
void hknpBSCharacterRigidBody_addWorldSubscriptions(Inner* p);

class bhkCharRigidBodyController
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
    virtual void V65();
    virtual void V66();
    virtual void V67();
    virtual void V68();
    virtual void V69();
    virtual void V70();
    virtual bool AddPhysicsStepSubscriptionsImpl();
    char pad[0x470 - 8];
    Inner* inner;
};

bool bhkCharRigidBodyController::AddPhysicsStepSubscriptionsImpl()
{
    if (!inner->flag) {
        hknpBSCharacterRigidBody_addWorldSubscriptions(inner);
        return true;
    }
    return false;
}
}   // namespace ns_bhkCharRigidBodyController_AddPhysicsStepSubscriptionsImpl

// @f4 0x141dcc040
namespace ns_bhkCharRigidBodyController_RemovePhysicsStepSubscriptionsImpl {
class bhkCharRigidBodyController;

void hknpBSCharacterRigidBody_removeWorldSubscriptions(void* body);

// src: RTTI (slot 72 of bhkCharRigidBodyController's vtable); the function's name is not known. When the controller's
// rigid body (+0x470) is active (+0xA8), runs hknpBSCharacterRigidBody_removeWorldSubscriptions on it and answers true; otherwise false.
bool bhkCharRigidBodyController_RemovePhysicsStepSubscriptionsImpl(bhkCharRigidBodyController* object)
{
    char* body = *reinterpret_cast<char**>(reinterpret_cast<char*>(object) + 0x470);
    if (body[0xA8]) {
        hknpBSCharacterRigidBody_removeWorldSubscriptions(body);
        return true;
    }
    return false;
}
}   // namespace ns_bhkCharRigidBodyController_RemovePhysicsStepSubscriptionsImpl

// @f4 0x141dcc070
namespace ns_bhkCharRigidBodyController_ApplyMoveImmediately {
class bhkCharRigidBodyController;

// src: RTTI (slot 75 of bhkCharRigidBodyController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkCharRigidBodyController_ApplyMoveImmediately(bhkCharRigidBodyController* object)
{
}
}   // namespace ns_bhkCharRigidBodyController_ApplyMoveImmediately

// @f4 0x141dcc080
namespace ns_bhkCharRigidBodyController_ClearCollectorDataImpl {
struct Object;

struct Object
{
    uint8_t pad0[0x480];
    unsigned char m480; // +0x480
};

void bhkCharacterPointCollector_ClearCollisionData(void*);

void bhkCharRigidBodyController_ClearCollectorDataImpl(Object* apArg1)
{
    bhkCharacterPointCollector_ClearCollisionData(&apArg1->m480);
}
}   // namespace ns_bhkCharRigidBodyController_ClearCollectorDataImpl

// @f4 0x141dcc0a0
namespace ns_bhkCharRigidBodyController_CheckStickyCollisions {
void BSTArrayBase_ctor(BSTArrayBase* apBase);
bool BSTArrayBase_InitialReserve(BSTArrayBase* apBase, BSTArrayBase::IAllocatorFunctor& arFunctor, uint32_t auiCount, uint32_t auiItemSize);
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* apAllocator);

struct CollisionFilterInfo
{
    uint32_t layer : 7;
    uint32_t pad : 9;
    uint32_t group : 16;
};

struct CharacterCollision
{
    uint8_t bodyData[0x44];
    CollisionFilterInfo filterInfo;
};

struct CollisionArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    CollisionArray(uint32_t auiReserve)
    {
        allocator.heap = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, auiReserve, sizeof(CharacterCollision*));
    }

    void Destroy()
    {
        if (allocator.data)
        {
            BSScrapArrayAllocator_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    uint32_t GetSize() const { return base.size; }
    CharacterCollision* operator[](uint32_t auiIndex) const { return static_cast<CharacterCollision**>(allocator.data)[auiIndex]; }
};

extern float fBS2HkScaleSC_bhkCharRigidBodyController;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

class bhkCharRigidBodyController
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot08();
    virtual void VirtualSlot10();
    virtual void VirtualSlot18();
    virtual void VirtualSlot20();
    virtual void VirtualSlot28();
    virtual void VirtualSlot30();
    virtual void VirtualSlot38();
    virtual void VirtualSlot40();
    virtual void VirtualSlot48();
    virtual void VirtualSlot50();
    virtual void VirtualSlot58();
    virtual void VirtualSlot60();
    virtual void VirtualSlot68();
    virtual void VirtualSlot70();
    virtual void VirtualSlot78();
    virtual void VirtualSlot80();
    virtual void VirtualSlot88();
    virtual void VirtualSlot90();
    virtual void VirtualSlot98();
    virtual void VirtualSlotA0();
    virtual void VirtualSlotA8();
    virtual void VirtualSlotB0();
    virtual void VirtualSlotB8();
    virtual void VirtualSlotC0();
    virtual void VirtualSlotC8();
    virtual void VirtualSlotD0();
    virtual void VirtualSlotD8();
    virtual void VirtualSlotE0();
    virtual void VirtualSlotE8();
    virtual void VirtualSlotF0();
    virtual void VirtualSlotF8();
    virtual void VirtualSlot100();
    virtual void VirtualSlot108();
    virtual void VirtualSlot110();
    virtual void VirtualSlot118();
    virtual void VirtualSlot120();
    virtual void VirtualSlot128();
    virtual void VirtualSlot130();
    virtual void VirtualSlot138();
    virtual void VirtualSlot140();
    virtual void VirtualSlot148();
    virtual void VirtualSlot150();
    virtual void VirtualSlot158();
    virtual void VirtualSlot160();
    virtual void VirtualSlot168();
    virtual void VirtualSlot170();
    virtual void VirtualSlot178();
    virtual void VirtualSlot180();
    virtual void VirtualSlot188();
    virtual void VirtualSlot190();
    virtual void VirtualSlot198();
    virtual void VirtualSlot1A0();
    virtual void VirtualSlot1A8();
    virtual void VirtualSlot1B0();
    virtual void VirtualSlot1B8();
    virtual void VirtualSlot1C0();
    virtual void VirtualSlot1C8();
    virtual void ApplyStickyImpulse(const hkVector4f& arImpulse);
    virtual void VirtualSlot1D8();
    virtual void VirtualSlot1E0();
    virtual void VirtualSlot1E8();
    virtual void VirtualSlot1F0();
    virtual void VirtualSlot1F8();
    virtual void VirtualSlot200();
    virtual void VirtualSlot208();
    virtual void VirtualSlot210();
    virtual void VirtualSlot218();
    virtual void VirtualSlot220();
    virtual void GetCollisions(CollisionArray& arCollisions);

    void CheckStickyCollisions();

    uint8_t controllerData[0x42c];
    uint32_t uiStickyCollisionCount;
    uint32_t uiStickyGroup;
    bool bStickyFlag;
    bool bStickyEnabled;
};

// src: PC_PDB_2019 0x141dcc0a0
void bhkCharRigidBodyController::CheckStickyCollisions()
{
    uiStickyCollisionCount = 0;
    CollisionArray colA(20);
    GetCollisions(colA);
    uint32_t count = colA.GetSize();
    CharacterCollision** entries = static_cast<CharacterCollision**>(colA.allocator.data);
    for (uint32_t i = 0; i < count; ++i)
    {
        CharacterCollision** entry = entries + i;
        CharacterCollision* point = *entry;
        CollisionFilterInfo info = point->filterInfo;
        if (info.layer == 30)
        {
            uint32_t group = uiStickyGroup;
            if (group == 0 || info.group == group)
                ++uiStickyCollisionCount;
        }
    }

    if (bStickyEnabled && uiStickyCollisionCount > 0)
    {
        hkVector4f impulse;
        float scale = fBS2HkScaleSC_bhkCharRigidBodyController;
        impulse(0) = NiPoint3_ZERO * scale;
        impulse(2) = NiPoint3_ZERO_z * scale;
        impulse(1) = NiPoint3_ZERO_y * scale;
        impulse(3) = 0.0f;
        ApplyStickyImpulse(impulse);
    }
    colA.Destroy();
}
}   // namespace ns_bhkCharRigidBodyController_CheckStickyCollisions

// @f4 0x141dccd30
namespace ns_Find_hknpBody {
int32_t Find_hknpBody(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace ns_Find_hknpBody

// @f4 0x141dccd80
namespace ns_Find_hknpBody_BSScrapArrayAllocator_hknpBody {
struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_hknpBody_BSScrapArrayAllocator_hknpBody(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_hknpBody_BSScrapArrayAllocator_hknpBody

// @f4 0x141dccdd0
namespace ns_hkAllocateStack_hknpCharacterRigidBody_ContactPointInfo {
// hkAllocateStack_hknpCharacterRigidBody_ContactPointInfo: allocates space for a_count 64-byte blocks (rounded up to 128 bytes) from the
// current thread's bump allocator, falling back to the slow path when it does not fit.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ThreadBumpAllocator
{
    unsigned char pad00[0x10];
    int limit;
    unsigned char pad14[0x4];
    char* cursor;
    char* end;
};

void* hkLifoAllocator_allocateFromNewSlab(ThreadBumpAllocator* a_allocator, int a_size);

void* hkAllocateStack_hknpCharacterRigidBody_ContactPointInfo(int a_count)
{
    ThreadBumpAllocator* allocator = static_cast<ThreadBumpAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int size = (a_count * 64 + 0x7f) & ~0x7f;
    char* block = allocator->cursor;
    char* next = block + size;
    if (size <= allocator->limit && next <= allocator->end) {
        allocator->cursor = next;
        return block;
    }
    return hkLifoAllocator_allocateFromNewSlab(allocator, size);
}
}   // namespace ns_hkAllocateStack_hknpCharacterRigidBody_ContactPointInfo

// @f4 0x141dcce20
namespace ns_hkDeallocateStack_hknpCharacterRigidBody_ContactPointInfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct ThreadScrapBlock
{
    uint64_t unk00;
    uint64_t unk08;
    int32_t maxSize;
    uint32_t unk14;
    char* top;
    uint64_t unk20;
    char* base;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkLifoAllocator_slowBlockFree(ThreadScrapBlock* block, void* mem, int size);

void hkDeallocateStack_hknpCharacterRigidBody_ContactPointInfo(void* mem, int count)
{
    int size = (count * 64 + 127) & ~127;
    ThreadScrapBlock* block = (ThreadScrapBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (size + 15) & ~15;
    if (size <= block->maxSize && (char*)mem + aligned == block->top && block->base != mem)
    {
        block->top = (char*)mem;
        return;
    }
    hkLifoAllocator_slowBlockFree(block, mem, aligned);
}
}   // namespace ns_hkDeallocateStack_hknpCharacterRigidBody_ContactPointInfo

// @f4 0x141dcce90
namespace ns_hkSignal2_subscribe_bhkCharRigidBodyController {
// hkSignal2_subscribe_bhkCharRigidBodyController: subscribes a member function of an bhkCharRigidBodyController to a Havok two-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok 2014.1.0 SDK, Common/Base/Thread/Thread/hkThreadLocalData.h (Win32)
template <typename T>
class hkThreadLocalData
{
public:
    __forceinline T getData() const { return (T)TlsGetValue(m_slotID); }

    unsigned long m_slotID;
};

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal2_subscribe_bhkCharRigidBodyController(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

struct hknpEventHandlerInput;
struct hknpEvent;

// src: RTTI (class name)
class __multiple_inheritance bhkCharRigidBodyController;

typedef hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> hknpEventSignal;
typedef void (bhkCharRigidBodyController::*CollisionHandler)(const hknpEventHandlerInput&, const hknpEvent&);

template hknpEventSignal::Slot* hknpEventSignal::hkSignal2_subscribe_bhkCharRigidBodyController<bhkCharRigidBodyController, CollisionHandler>(bhkCharRigidBodyController* object, CollisionHandler method, const char* name);
}   // namespace ns_hkSignal2_subscribe_bhkCharRigidBodyController

// @f4 0x141dccf20
namespace ns_hkSignal2_unsubscribe_bhkCharRigidBodyController {
extern void hkSignal_unsubscribeInternal(void* a, void* b, void* c, void* d, int e);

void* hkSignal2_unsubscribe_bhkCharRigidBodyController(void* a, void* b, void* c, void* d) {
    hkSignal_unsubscribeInternal(a, b, c, d, 0x10);
    return b;
}
}   // namespace ns_hkSignal2_unsubscribe_bhkCharRigidBodyController

// @f4 0x141dccf40
namespace ns_BSScrapArray_NiPointer_bhkCharProxyController_ctor_uint {
class BSScrapArrayAllocator {
public:
    const void* vtable;
    void* owner;
    uint32_t scratch;
};

struct BSScrapArray {
    BSScrapArrayAllocator allocator;
    uint32_t size;
    uint32_t capacity;
};

void BSTArrayBase_ctor(void* arrayBase);

void BSTArrayBase_InitialReserve(void* arrayBase, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

void* BSScrapArray_NiPointer_bhkCharProxyController_ctor_uint(BSScrapArray* array, uint32_t capacity)
{
    array->allocator.vtable = 0;
    array->allocator.owner = 0;
    array->allocator.scratch = 0;

    BSTArrayBase_ctor(&array->size);

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase::IAllocatorFunctor* baseFunctor = &functor;
    BSTArrayBase_InitialReserve(&array->size, baseFunctor, capacity, 8);
    return array;
}
}   // namespace ns_BSScrapArray_NiPointer_bhkCharProxyController_ctor_uint

// @f4 0x141dccfb0
namespace ns_BSTArray_NiPointer_bhkCharProxyController_BSScrapArrayAllocator_ctor_uint {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<NiPointer<bhkCharProxyController>, BSScrapArrayAllocator>
class NiPointerBhkCharProxyControllerScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    NiPointerBhkCharProxyControllerScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
NiPointerBhkCharProxyControllerScrapBSTArray* NiPointerBhkCharProxyControllerScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 8  /* sizeof(NiPointer<bhkCharProxyController>) */);
    return this;
}
}   // namespace ns_BSTArray_NiPointer_bhkCharProxyController_BSScrapArrayAllocator_ctor_uint

// @f4 0x141dcd070
namespace ns_hkLocalArray_hknpCharacterRigidBody_ContactPointInfo_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// src: RTTI (class key)
class hknpCharacterRigidBody {
public:
    // class key unknown (no RTTI)
    struct ContactPointInfo {
        uint8_t data[0x40];  // src: reasoned (the size the code uses)
    };
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpCharacterRigidBody::ContactPointInfo>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpCharacterRigidBody::ContactPointInfo>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hknpCharacterRigidBody_ContactPointInfo_ctor

// @f4 0x141dcd130
namespace ns_bhkCharacterRigidBody_ctor {
class NiObject;
void NiObject_ctor(NiObject* object);

// The base of the scene objects.  src: modding community (base class name)
// Its own constructor is out of line in the game; here it is the one call.
class __declspec(novtable) NiObject {
public:
    NiObject() { NiObject_ctor(this); }

    virtual void Unknown0();

    uint64_t unk08;
};

// How many character rigid bodies have been created.
extern uint32_t bhkCharacterRigidBody_uiCountS;

// The rigid body of a character controller.  src: RTTI
class bhkCharacterRigidBody : public NiObject {
public:
    bhkCharacterRigidBody();

    virtual void Unknown0();

    void* unk10;
};

// src: RTTI (the vtable this constructor installs)
bhkCharacterRigidBody::bhkCharacterRigidBody() : unk10(0)
{
    ++bhkCharacterRigidBody_uiCountS;
}
}   // namespace ns_bhkCharacterRigidBody_ctor

// @f4 0x141dcd160
namespace ns_bhkCharacterRigidBodyCinfo_ctor {
// Base constructor of the object.
void hknpCharacterRigidBodyCinfo_ctor(ConstructedObject* object);

extern const char bhkCharacterRigidBodyCinfo_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* bhkCharacterRigidBodyCinfo_ctor(ConstructedObject* object)
{
    hknpCharacterRigidBodyCinfo_ctor(object);
    object->vtable = &bhkCharacterRigidBodyCinfo_vftable;
    return object;
}
}   // namespace ns_bhkCharacterRigidBodyCinfo_ctor

// @f4 0x141dcd1c0
namespace ns_hkLocalArray_hknpCharacterRigidBody_ContactPointInfo_dtor {
struct SolverBlock
{
    float coefficients[16];
};

struct ScratchSlab;

struct ThreadScratchAllocator
{
    void** dispatch;
    ScratchSlab* activeSlab;
    int32_t smallAllocationLimit;
    char* cursor;
    char* slabLimit;
    char* slabStart;
};

struct HeapAllocator
{
    virtual ~HeapAllocator();
    virtual void* BlockAllocate(int32_t bytes);
    virtual void BlockFree(void* memory, int32_t bytes);
    virtual void* BufferAllocate(int32_t& bytes);
    virtual void BufferFree(void* memory, int32_t bytes);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern HeapAllocator hkContainerHeapAllocator_s_alloc;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
void hkLifoAllocator_slowBlockFree(ThreadScratchAllocator* allocator, char* memory, int32_t bytes);

struct SolverBuffer
{
    SolverBlock* blocks;
    int32_t count;
    int32_t capacityAndFlags;
    SolverBlock* scratchBlocks;
    int32_t scratchCount;

    void hkLocalArray_hknpCharacterRigidBody_ContactPointInfo_dtor();
};

void SolverBuffer::hkLocalArray_hknpCharacterRigidBody_ContactPointInfo_dtor()
{
    SolverBlock* scratch = scratchBlocks;
    if (scratch == blocks)
        count = 0;

    const int32_t bytes = (scratchCount * static_cast<int32_t>(sizeof(SolverBlock)) + 127) & ~127;
    ThreadScratchAllocator* allocator = static_cast<ThreadScratchAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int32_t alignedBytes = (bytes + 15) & ~15;
    char* memory = reinterpret_cast<char*>(scratch);
    if (bytes <= allocator->smallAllocationLimit && memory + alignedBytes == allocator->cursor && allocator->slabStart != memory)
        allocator->cursor = memory;
    else
        hkLifoAllocator_slowBlockFree(allocator, memory, alignedBytes);

    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        HeapAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->BufferFree(blocks, (capacity & 0x3fffffff) * sizeof(SolverBlock));
    }
    blocks = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkLocalArray_hknpCharacterRigidBody_ContactPointInfo_dtor

// @f4 0x141dcd2a0
namespace ns_hkSignal2_MemberSlot_operator_new_bhkCharRigidBodyController {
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

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_bhkCharRigidBodyController()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x28);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_bhkCharRigidBodyController

// @f4 0x141dcd2d0
namespace ns_hkSignal2_MemberSlot_operator_delete_bhkCharRigidBodyController {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_operator_delete_bhkCharRigidBodyController(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x28);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_bhkCharRigidBodyController

// @f4 0x141dcd310
namespace ns_bhkCharRigidBodyController_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void bhkCharRigidBodyController_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}
}   // namespace ns_bhkCharRigidBodyController_operator_delete

// @f4 0x141dcd350
namespace ns_hknpCharacterRigidBodyListener_operator_delete {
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
void hknpCharacterRigidBodyListener_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpCharacterRigidBodyListener_operator_delete

// @f4 0x141dcd3d0
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_bhkCharRigidBodyController {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfbhkCharRigidBodyController; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfbhkCharRigidBodyController(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 40;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_bhkCharRigidBodyController

// @f4 0x141dcd410
namespace ns_bhkCharRigidBodyController_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharRigidBodyController_dtor(void*, int);

void* bhkCharRigidBodyController_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkCharRigidBodyController_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_bhkCharRigidBodyController_scalar_deleting_dtor

// @f4 0x141dcd470
namespace ns_bhkCharRigidBodyControllerCinfo_scalar_deleting_dtor {
// A rigid body controller setup with two vtables.  src: RTTI
struct RigidBodyControllerCinfo {
    void* vtbl;             // 0x000
    unsigned char pad008[0x98];  // 0x008
    void* vtblA0;           // 0x0a0
};

extern "C" void* bhkCharRigidBodyControllerCinfo_vftable;  // ??_7bhkCharRigidBodyControllerCinfo@@6B@
extern "C" void* hkBaseObject_vftable;  // ??_7hkBaseObject@@6B@
extern "C" void bhkCharacterControllerCinfo_dtor(RigidBodyControllerCinfo* self);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* once, void* state);
extern "C" void MemoryManager_Deallocate(void* manager, void* memory, bool zero);

// Scalar deleting destructor of the controller setup.  src: RTTI
void* bhkCharRigidBodyControllerCinfo_scalar_deleting_dtor(RigidBodyControllerCinfo* self, unsigned int flags)
{
    self->vtbl = &bhkCharRigidBodyControllerCinfo_vftable;
    self->vtblA0 = &hkBaseObject_vftable;
    bhkCharacterControllerCinfo_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, true);
    }
    return self;
}
}   // namespace ns_bhkCharRigidBodyControllerCinfo_scalar_deleting_dtor

// @f4 0x141dcd4e0
namespace ns_bhkCharacterRigidBody_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharacterRigidBody_dtor(void*, int);

void* bhkCharacterRigidBody_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkCharacterRigidBody_dtor(apArg1, apArg2);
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
}   // namespace ns_bhkCharacterRigidBody_scalar_deleting_dtor

// @f4 0x141dcd540
namespace ns_bhkCharacterRigidBodyCinfo_scalar_deleting_dtor {
extern "C" unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator() {}
    virtual void deallocate(void* object) = 0;
    virtual void allocate(void* object, unsigned int size) = 0;
};

struct hkThreadMemory {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* allocator;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
    uint16_t unk08;
    uint16_t count;

    hkBaseObject(unsigned char initialize);
};

// src: RTTI (hkBaseObject vftable stored in the constructor)
hkBaseObject::hkBaseObject(unsigned char initialize)
{
    if (initialize & 1) {
        unsigned int size = 0xa0;
        if (count != 0xffff) {
            size = count;
        }
        hkThreadMemory* memory = static_cast<hkThreadMemory*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        hkMemoryAllocator* allocator = memory->allocator;
        allocator->allocate(this, size);
    }
}
}   // namespace ns_bhkCharacterRigidBodyCinfo_scalar_deleting_dtor

// @f4 0x141dcd5a0
namespace ns_hknpCharacterRigidBodyListener_scalar_deleting_dtor {
extern "C" void* (__stdcall* imp_TlsGetValue)(unsigned long dwTlsIndex);   // TlsGetValue import
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(imp_TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};
template <typename T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class hkReferencedObject : public hkBaseObject {
public:
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSize == 0xffff ? static_cast<int>(nbytes) : b->m_memSize);
    }
    uint16_t m_referenceCount;   // 08
    uint16_t m_memSize;          // 0a
    uint32_t m_pad0c;
};
class __declspec(novtable) hknpCharacterRigidBodyListener : public hkReferencedObject {
public:
    virtual ~hknpCharacterRigidBodyListener() {}
    void* hknpCharacterRigidBodyListener_scalar_deleting_dtor(unsigned flags);   // scalar deleting destructor
};

// unnamed: hknpCharacterRigidBodyListener scalar deleting destructor
void* hknpCharacterRigidBodyListener::hknpCharacterRigidBodyListener_scalar_deleting_dtor(unsigned flags) {
    this->hknpCharacterRigidBodyListener::~hknpCharacterRigidBodyListener();
    if (flags & 1)
        hknpCharacterRigidBodyListener::operator delete(this, sizeof(hknpCharacterRigidBodyListener));
    return this;
}
}   // namespace ns_hknpCharacterRigidBodyListener_scalar_deleting_dtor

// @f4 0x141dcd610
namespace ns_BSTArray_Add_bhkCharRigidBodyManager_HandleBumpedCharacterCmd {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    uint32_t m8;
    uint8_t padc[0x4];
    uint8_t m10;
};

struct Object2
{
    __m128 m0;
    __m128 m10;
    void* m20;
    void* m28;
};

struct Object3
{
    __m128 m0;
    __m128 m10;
    void* m20;
    void* m28;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];
uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);

uint32_t BSTArray_Add_bhkCharRigidBodyManager_HandleBumpedCharacterCmd(Object* aValue, Object2* apArg1)
{
    StackObj20 tmp;
    uint32_t value = aValue->m8;
    tmp.m8 = aValue;
    tmp.m0 = BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable;
    uint32_t result = BSTArrayBase_AddUninitialized((uint8_t*)aValue + 0x10, &tmp, value, 0x30);
    if (result != 0xFFFFFFFF)
    {
        uint64_t offset = ((uint64_t)result + (uint64_t)result * 2) * 16;
        void* dst = (uint8_t*)aValue->m0 + offset;
        if (dst != 0)
        {
            Object3* sub = (Object3*)dst;
            sub->m0 = apArg1->m0;
            sub->m10 = apArg1->m10;
            sub->m20 = apArg1->m20;
            sub->m28 = apArg1->m28;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_Add_bhkCharRigidBodyManager_HandleBumpedCharacterCmd

// @f4 0x141dcd690
namespace ns_BSTArray_AddUninitialized_bhkCharRigidBodyManager_HandleBumpedCharacterCmd {
uint32_t BSTArrayBase_AddUninitialized(char*, void*, uint32_t, uint32_t);
extern char BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_AddUninitialized_bhkCharRigidBodyManager(char* arg0)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable;
    uint32_t result2 = BSTArrayBase_AddUninitialized((arg0 + 0x10), &out1, value1, 0x30);
    return result2;
}
}   // namespace ns_BSTArray_AddUninitialized_bhkCharRigidBodyManager_HandleBumpedCharacterCmd

// @f4 0x141dcd720
namespace ns_bhkCharacterRigidBody_GetRTTI {
struct NiRTTI;
extern const NiRTTI bhkCharacterRigidBody_ms_RTTI;

class bhkCharacterRigidBody {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* bhkCharacterRigidBody::GetRTTI() const
{
    return &bhkCharacterRigidBody_ms_RTTI;
}
}   // namespace ns_bhkCharacterRigidBody_GetRTTI

// @f4 0x141dcd730
namespace ns_bhkCharacterRigidBody_GetSimulatedBody {
class hknpThreadSafetyCheck
{
	public:
		void acquireReadAccess();
		void releaseReadAccess();
};

struct hknpBodyId
{
	int m_serialAndIndex;   // 00
	int value() const { return m_serialAndIndex; }
};

struct hknpMotionId
{
	int m_value;   // 00
	int value() const { return m_value; }
};

class hknpReadAccessScope
{
	public:
		hknpReadAccessScope( hknpThreadSafetyCheck& arCheck ) : m_check( arCheck ) { m_check.acquireReadAccess(); }
		~hknpReadAccessScope() { m_check.releaseReadAccess(); }

		hknpThreadSafetyCheck& m_check;
};

class hknpBody
{
	public:
		uint8_t unk00[0x68];         // 00
		hknpMotionId m_motionId;     // 68
		uint8_t unk6c[0x24];         // 6c
};

class hknpMotion
{
	public:
		uint8_t unk00[0x40];         // 00
		hkVector4f m_linearVelocity; // 40
		uint8_t unk50[0x30];         // 50
};

class hknpWorld
{
	public:
		const hknpBody& getBody( hknpBodyId aId ) const
		{
			hknpReadAccessScope scope( m_threadSafetyCheck );
			return m_bodies[aId.value()];
		}
		const hknpMotion& getMotion( hknpMotionId aId ) const
		{
			hknpReadAccessScope scope( m_threadSafetyCheck );
			return m_motions[aId.value()];
		}

		uint8_t unk000[0x20];                            // 000
		hknpBody* m_bodies;                              // 020
		uint8_t unk028[0xb8];                            // 028
		hknpMotion* m_motions;                           // 0e0
		uint8_t unk0e8[0x5a8];                           // 0e8
		mutable hknpThreadSafetyCheck m_threadSafetyCheck; // 690
};

class hknpCharacterRigidBody
{
	public:
		void* vtable;               // 00
		uint8_t unk08[0x8];         // 08
		hknpBodyId m_bodyId;        // 10
		uint8_t unk14[0x4];         // 14
		const void* m_shape;        // 18
		hknpWorld* m_world;         // 20
};

class bhkCharacterRigidBody
{
	public:
		const hknpBody* GetSimulatedBody() const;

		void* vtable;                                   // 00
		uint8_t unk08[0x8];                             // 08
		hknpCharacterRigidBody* spCharRigidObject;      // 10 (hkRefPtr<hkReferencedObject>)
};

// src: PC_PDB_2019 0x141dcd730
// Q14: hknpReadAccessScope is a guard shaped to reproduce the read-access acquire/release pair around the body lookup.
const hknpBody* bhkCharacterRigidBody::GetSimulatedBody() const
{
	if ( spCharRigidObject )
	{
		return &spCharRigidObject->m_world->getBody( spCharRigidObject->m_bodyId );
	}
	return 0;
}
}   // namespace ns_bhkCharacterRigidBody_GetSimulatedBody

// @f4 0x141dcd7b0
namespace ns_bhkCharacterRigidBody_GethkLinearVelocity {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    Object2* __restrict m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    uint8_t pad14[0xc];
    Object3* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0xb8];
    void* me0; // +0xe0
    uint8_t pade8[0x5a8];
    bool m690; // +0x690
};

struct Object4
{
    uint8_t pad0[0x68u];
    int m68; // +0x68
};

struct Object5
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

extern uint8_t g_vectorfConstants_2_m128_f32_0[];
void hknpThreadSafetyCheck_acquireReadAccess(void*);
void hknpThreadSafetyCheck_releaseReadAccess(void*);

void* bhkCharacterRigidBody_GethkLinearVelocity(Object* apArg1)
{
    if ((&apArg1->m10)[0])
    {
        Object2* value = (&apArg1->m10)[0];
        Object3* value3 = (&apArg1->m10->m20)[0];
        auto t3 = (&apArg1->m10->m10)[0];
        hknpThreadSafetyCheck_acquireReadAccess(&apArg1->m10->m20->m690);
        Object4* value4 = (Object4*)((uint8_t*)value3->m20 + (((__int64)(t3)) * 144));
        hknpThreadSafetyCheck_releaseReadAccess(&value3->m690);
        Object5* value7;
        Object3* value6 = (&value->m20)[0];
        auto t2 = (&value4->m68)[0];
        hknpThreadSafetyCheck_acquireReadAccess(&value->m20->m690);
        auto t1 = (char*)value6->me0;
        value7 = (Object5*)((t1) + (((__int64)t2) << 7));
        hknpThreadSafetyCheck_releaseReadAccess(&value6->m690);
        return &value7->m40;
    }
    return g_vectorfConstants_2_m128_f32_0;
}
}   // namespace ns_bhkCharacterRigidBody_GethkLinearVelocity

// @f4 0x141dcd850
namespace ns_BSTArray_InitialReserve_bhkCharProxyController {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_bhkCharProxyController(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_InitialReserve_bhkCharProxyController(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_InitialReserve_bhkCharProxyController

// @f4 0x141dcd8e0
namespace ns_bhkCharacterRigidBody_SetPosition {
// src: RTTI (bhkWorld); its BSReadWriteLock sits at +0x6D8.
class bhkWorld;
class hkTransform;

void hknpBSWorld_markForWrite(bhkWorld* world) throw();  // bhkWorld: lock for writing
void hknpBSWorld_unmarkForWrite(bhkWorld* world) throw();  // bhkWorld: unlock after writing
void hknpBSWorld_unmarkForRead(bhkWorld* world) throw();  // bhkWorld: unlock after reading
void hknpWorld_rebuildBodyCollisionCaches(bhkWorld* world, uint32_t bodyIndex) throw();

// Set while this thread already holds the Havok world, so the world is not locked again.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// Locks a bhkWorld for the lifetime of the object, unless this thread already holds it.
struct bhkWorldLockScope {
    enum Mode {
        MODE_READ = 0,
        MODE_WRITE = 1,
        MODE_NONE = 2
    };

    bhkWorldLockScope(bhkWorld* world) : world(world), mode(MODE_WRITE)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (world)
                hknpBSWorld_markForWrite(world);
        } else {
            this->world = 0;
            mode = MODE_NONE;
        }
    }

    ~bhkWorldLockScope()
    {
        if (world) {
            if (mode == MODE_READ)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }

    bhkWorld* world;
    int mode;
};

// A body registered in a bhkWorld's body table (only the fields used here).
struct bhkWorldBody {
    void* vtable;        // 00
    void* owner;         // 08
    uint32_t index;      // 10
    void* shape;         // 18
    bhkWorld* world;     // 20
    char unknown28[0x48];
    uint32_t stateWords[2];  // 70
};

void hknpCharacterRigidBody_setPosition(bhkWorldBody* body, const hkTransform& transform) throw();  // writes the transform into the table

struct bhkWorldBodyHolder {
    void bhkCharacterRigidBody_SetPosition(const hkTransform& transform);

    void* vtable;        // 00
    void* owner;         // 08
    bhkWorldBody* body;  // 10
};

// src: reasoned; no name is known, so the placeholder stays.
// Moves the held body to a new transform under the world's write lock and tells the world it moved.
void bhkWorldBodyHolder::bhkCharacterRigidBody_SetPosition(const hkTransform& transform)
{
    bhkWorldBody* body = this->body;
    if (body) {
        bhkWorldLockScope lock(body->world);
        hknpCharacterRigidBody_setPosition(body, transform);
        body->stateWords[0] = 0;
        if (body->world)
            hknpWorld_rebuildBodyCollisionCaches(body->world, body->index);
    }
}
}   // namespace ns_bhkCharacterRigidBody_SetPosition

// @f4 0x141dcd9a0
namespace ns_hkSignal2_MemberSlot_call_bhkCharRigidBodyController {
struct Obj {
    char m_pad_0[0x10];
    unsigned __int64 m_q;
    void (*m_fn)(unsigned __int64);
    int m_off;
};

void hkSignal2_MemberSlot_call_bhkCharRigidBodyController(Obj* self) { self->m_fn(self->m_off + self->m_q); }
}   // namespace ns_hkSignal2_MemberSlot_call_bhkCharRigidBodyController

// @f4 0x141dcd9b0
namespace ns_hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_end {
struct Item {
    char bytes[0x40];
};

struct Array {
    Item* data;
    int size;
};

// Returns the end of the array of 0x40-byte items (the address just past its last item).
Item* hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_end(const Array* array)
{
    return array->data + array->size;
}
}   // namespace ns_hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_end

// @f4 0x141dcd9c0
namespace ns_hknpCharacterRigidBodyListener_filterContactPoint {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int hknpCharacterRigidBodyListener_filterContactPoint()
{
    return 1;
}
}   // namespace ns_hknpCharacterRigidBodyListener_filterContactPoint

// @f4 0x141dcd9d0
namespace ns_hknpBSCharacterRigidBody_getDeferredCommandsBuffer {
struct Obj {
    char m_pad_0x0[0xb0];
    void* m_value;
};

void* hknpBSCharacterRigidBody_getDeferredCommandsBuffer(Obj* self) { return self->m_value; }
}   // namespace ns_hknpBSCharacterRigidBody_getDeferredCommandsBuffer

// @f4 0x141dcd9e0
namespace ns_hknpCharacterRigidBody_getSimulatedBody {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    char data[8];
};

class hknpBody
{
public:
    char pad[0x90];
};

struct hknpBodyId
{
    int m_serialAndIndex;
    int value() const { return m_serialAndIndex; }
};

class hknpBodyManager
{
public:
    const hknpBody& getBody(hknpBodyId id) const { return m_bodies[id.value()]; }
    hknpBody* m_bodies;     // 0x00 (world+0x20)
};

class hknpWorld
{
public:
    char pad00[0x20];
    hknpBodyManager m_bodyManager;                  // 0x20
    char pad28[0x690 - 0x28];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690

    const hknpBody& getSimulatedBody(hknpBodyId id) const;
};

class hknpCharacterRigidBody
{
public:
    const hknpBody& getSimulatedBody() const;

    char pad00[0x10];
    hknpBodyId m_bodyId;    // 0x10
    char pad14[0x20 - 0x14];
    hknpWorld* m_world;     // 0x20
};

struct ReadAccess
{
    ReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~ReadAccess() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

inline const hknpBody& hknpWorld::getSimulatedBody(hknpBodyId id) const
{
    ReadAccess access(m_threadSafetyCheck);
    return m_bodyManager.getBody(id);
}

// src: PC_PDB_2019 0x141dcd9e0
const hknpBody& hknpCharacterRigidBody::getSimulatedBody() const
{
    return m_world->getSimulatedBody(m_bodyId);
}
}   // namespace ns_hknpCharacterRigidBody_getSimulatedBody

// @f4 0x141dcda40
namespace ns_hkSignal2_MemberSlot_matchMethod_bhkCharRigidBodyController {
// addr: 0x141dcda40
// src: RTTI (Havok MemberSlot< bhkCharRigidBodyController, EventMethod >::matchMethod, slot 1)

struct hknpEventHandlerInput;
struct hknpEvent;

// Two bases so the member function pointer is 16 bytes, as in the game.
class BaseA {};
class BaseB {};
class bhkCharRigidBodyController : public BaseA, public BaseB
{
};

typedef int hkBool32;

// Havok signal slot bound to a member function.
template <class T, class Method>
class LocalMemberSlot
{
public:
    virtual void Unk00();
    virtual hkBool32 matchMethod(const void* method, int sizeOfMethod);
    void* m_next;
    void* m_userData;
    Method m_method;
    T* m_object;
};

typedef void (bhkCharRigidBodyController::*LocalEventMethod)(const hknpEventHandlerInput&, const hknpEvent&);

// MSVC represents a member function pointer as { function, adjustment }; equality
// compares the function word, then (unless it is null) the low 32 bits of the adjustment.
struct Rep { void* p; int d; };

template <>
hkBool32 LocalMemberSlot<bhkCharRigidBodyController, LocalEventMethod>::matchMethod(const void* method, int sizeOfMethod)
{
    const Rep* a = (const Rep*)method;
    const Rep* b = (const Rep*)&m_method;
    bool sz = sizeOfMethod == sizeof(LocalEventMethod);
    bool mm = a->p == b->p && (a->p == 0 || a->d == b->d);
    return sz && mm;
}
}   // namespace ns_hkSignal2_MemberSlot_matchMethod_bhkCharRigidBodyController

// @f4 0x141dcda80
namespace ns_hknpCharacterRigidBodyListener_onPostCollide {
// Empty stub: returns immediately without touching any state.
void hknpCharacterRigidBodyListener_onPostCollide() {
}
}   // namespace ns_hknpCharacterRigidBodyListener_onPostCollide

// @f4 0x141dcda90
namespace ns_hknpCharacterRigidBodyListener_onPostSolve {
// Empty stub: returns immediately without touching any state.
void hknpCharacterRigidBodyListener_onPostSolve() {
}
}   // namespace ns_hknpCharacterRigidBodyListener_onPostSolve

// @f4 0x141dcdaa0
namespace ns_hknpBSCharacterRigidBody_setBodyId {
// src: PC_PDB_2019 0x141dcdaa0  void hknpBSCharacterRigidBody::setBodyId(hknpBodyId aBodyId)
struct hknpBSCharacterRigidBody_setBodyId
{
    uint8_t pad0[0x10];   // 0x00
    int value;                // 0x10
    void set(int v);
};

void hknpBSCharacterRigidBody_setBodyId::set(int v)
{
    value = v;
}
}   // namespace ns_hknpBSCharacterRigidBody_setBodyId

// @f4 0x141dcdab0
namespace ns_bhkCharacterPointCollector_setCharBody {
struct Record
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
    int unka0;
    int unka4;
    int unka8;
    int unkac;
    int unkb0;
    int unkb4;
    int unkb8;
    int unkbc;
    int unkc0;
    int unkc4;
    int unkc8;
    int unkcc;
    int unkd0;
    int unkd4;
    int unkd8;
    int unkdc;
    int unke0;
    int unke4;
    int unke8;
    int unkec;
    int unkf0;
    int unkf4;
    int unkf8;
    int unkfc;
    int unk100;
    int unk104;
    int unk108;
    int unk10c;
    int unk110;
    int unk114;
    int unk118;
    int unk11c;
    int unk120;
    int unk124;
    int unk128;
    int unk12c;
    int unk130;
    int unk134;
    int unk138;
    int unk13c;
    int unk140;
    int unk144;
    int unk148;
    int unk14c;
    int unk150;
    int unk154;
    int unk158;
    int unk15c;
    int unk160;
    int unk164;
    int unk168;
    int unk16c;
    int unk170;
    int unk174;
    int unk178;
    int unk17c;
    int unk180;
    int unk184;
    int unk188;
    int unk18c;
    int unk190;
    int unk194;
    int unk198;
    int unk19c;
    int unk1a0;
    int unk1a4;
    int unk1a8;
    int unk1ac;
    int unk1b0;
    int unk1b4;
    int unk1b8;
    int unk1bc;
    int unk1c0;
    int unk1c4;
    int unk1c8;
    int unk1cc;
    int unk1d0;
    int unk1d4;
    int unk1d8;
    int unk1dc;
    int unk1e0;
    int unk1e4;
    int unk1e8;
    int unk1ec;
    int unk1f0;
    int unk1f4;
    int unk1f8;
    int unk1fc;
    int unk200;
    int unk204;
    int unk208;
    int unk20c;
    int unk210;
    int unk214;
    int unk218;
    int unk21c;
    int unk220;
    int unk224;
    int unk228;
    int unk22c;
    int unk230;
    int unk234;
    int unk238;
    int unk23c;
    int unk240;
    int unk244;
    int unk248;
    int unk24c;
    int unk250;
    int unk254;
    int unk258;
    int unk25c;
    int unk260;
    int unk264;
    int unk268;
    int unk26c;
    int unk270;
    int unk274;
    int unk278;
    int unk27c;
    int unk280;
    int unk284;
    int unk288;
    int unk28c;
    int unk290;
    int unk294;
    int unk298;
    int unk29c;
    int unk2a0;
    int unk2a4;
    int unk2a8;
    int unk2ac;
    int unk2b0;
    int unk2b4;
    int unk2b8;
    int unk2bc;
    int unk2c0;
    int unk2c4;
    int unk2c8;
    int unk2cc;
    int unk2d0;
    int unk2d4;
    int unk2d8;
    int unk2dc;
    int unk2e0;
    int unk2e4;
    int unk2e8;
    int unk2ec;
    int unk2f0;
    int unk2f4;
    int unk2f8;
    int unk2fc;
    int unk300;
    int unk304;
    int unk308;
    int unk30c;
    int unk310;
    int unk314;
    int unk318;
    int unk31c;
    int unk320;
    int unk324;
    int unk328;
    int unk32c;
    int unk330;
    int unk334;
    int unk338;
    int unk33c;
    int unk340;
    int unk344;
    int unk348;
    int unk34c;
    int unk350;
    int unk354;
    int unk358;
    int unk35c;
    int unk360;
    int unk364;
    int unk368;
    int unk36c;
    int unk370;
    int unk374;
    int unk378;
    int unk37c;
    int unk380;
    int unk384;
    int unk388;
    int unk38c;
    int unk390;
    int unk394;
    int unk398;
    int unk39c;
    int unk3a0;
    int unk3a4;
    int unk3a8;
    int unk3ac;
    int unk3b0;
    int unk3b4;
    int unk3b8;
    int unk3bc;
    int unk3c0;
    int unk3c4;
    int unk3c8;
    int unk3cc;
    int unk3d0;
    int unk3d4;
    int unk3d8;
    int unk3dc;
    int unk3e0;
    int unk3e4;
    int unk3e8;
    int unk3ec;
    int unk3f0;
};
void bhkCharacterPointCollector_setCharBody(Record* record, int value)
{
    record->unk3f0 = value;
}
}   // namespace ns_bhkCharacterPointCollector_setCharBody

// @f4 0x141dcdac0
namespace ns_hkContactPoint_setNormalOnly {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkVector4f;

class hkContactPoint
{
public:
    void setNormalOnly(const hkVector4f& normal);
    uint8_t unknown000[0x10];
    __m128 normal;
};

void hkContactPoint::setNormalOnly(const hkVector4f& normal)
{
    __m128 value = _mm_load_ps((const float*)&normal);
    __m128 mixed = _mm_unpackhi_ps(value, *(__m128*)((const float*)this + 4));
    value = _mm_shuffle_ps(value, mixed, 0xc4);
    _mm_store_ps((float*)this + 4, value);
}
}   // namespace ns_hkContactPoint_setNormalOnly

// @f4 0x141dcdae0
namespace ns_hkLocalArray_hknpCharacterRigidBody_ContactPointInfo_wasReallocated {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkLocalArray_hknpCharacterRigidBody_ContactPointInfo_wasReallocated(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = (apArg1->m10 != apArg1->m0);
    return apArg2;
}
}   // namespace ns_hkLocalArray_hknpCharacterRigidBody_ContactPointInfo_wasReallocated

// @f4 0x142af8e60
namespace ns_init_NonVertSC {
extern __m128 xmm_00000000000000003f8000003f800000;
extern __m128 NonVertSC;

// src: REASONED; Copies the static scalar value.
void init_NonVertSC() {
    NonVertSC = xmm_00000000000000003f8000003f800000;
}
}   // namespace ns_init_NonVertSC

// @f4 0x142af8e70
namespace ns_init_bUseCharRBExtrapolation {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bUseCharRBExtrapolation;   // INISetting "bUseCharRBExtrapolation:HAVOK"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bUseCharRBExtrapolation();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseCharRBExtrapolation:HAVOK": registers it with the INISettingCollection.
// src: STRING "bUseCharRBExtrapolation:HAVOK" (the key of the setting at bUseCharRBExtrapolation)
void InitINISetting_bUseCharRBExtrapolation_HAVOK()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bUseCharRBExtrapolation);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bUseCharRBExtrapolation);
}
}   // namespace ns_init_bUseCharRBExtrapolation

// @f4 0x142af8ed0
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharRigidBodyController {
extern float fHk2BSScaleSC_bhkCharRigidBodyController;
extern float fBS2HkScaleSC_bhkCharRigidBodyController;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkCharRigidBodyController()
{
    fBS2HkScaleSC_bhkCharRigidBodyController = 1.0f / fHk2BSScaleSC_bhkCharRigidBodyController;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharRigidBodyController

// @f4 0x142af8ef0
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharRigidBodyController {
extern float fBS2HkScaleSC_bhkCharRigidBodyController;
extern float vBS2HkScaleSC_bhkCharRigidBodyController;
extern float vBS2HkScaleSC_m128_f32_1_bhkCharRigidBodyController;
extern float vBS2HkScaleSC_m128_f32_2_bhkCharRigidBodyController;

void init_bhkConvert_vBS2HkScaleSC_bhkCharRigidBodyController()
{
	vBS2HkScaleSC_bhkCharRigidBodyController = fBS2HkScaleSC_bhkCharRigidBodyController;
	vBS2HkScaleSC_m128_f32_1_bhkCharRigidBodyController = fBS2HkScaleSC_bhkCharRigidBodyController;
	vBS2HkScaleSC_m128_f32_2_bhkCharRigidBodyController = fBS2HkScaleSC_bhkCharRigidBodyController;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharRigidBodyController

// @f4 0x142c00880
namespace ns_atexit_bUseCharRBExtrapolation {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bUseCharRBExtrapolation;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseCharRBExtrapolation:HAVOK" (the key of the setting at bUseCharRBExtrapolation)
void DestroyINISetting_bUseCharRBExtrapolation_HAVOK()
{
	bUseCharRBExtrapolation = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bUseCharRBExtrapolation));
	Setting_dtor(&bUseCharRBExtrapolation);
}
}   // namespace ns_atexit_bUseCharRBExtrapolation
