// Functions of shared/ai/BGSProcedureKeepAnEyeOn in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x1406e6e70
namespace ns_BGSProcedureKeepAnEyeOn_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedureKeepAnEyeOn_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BGSProcedureKeepAnEyeOn_lambda_3763db3e_ctor

// @f4 0x1406e6e90
namespace ns_BGSProcedureKeepAnEyeOn_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedureKeepAnEyeOn_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSProcedureKeepAnEyeOn_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_BGSProcedureKeepAnEyeOn_lambda_3763db3e_operator_call

// @f4 0x1406e6ed0
namespace ns_BGSProcedureKeepAnEyeOn_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedureKeepAnEyeOn_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BGSProcedureKeepAnEyeOn_lambda_3917b636_ctor

// @f4 0x1406e6ee0
namespace ns_BGSProcedureKeepAnEyeOn_lambda_3917b636_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureKeepAnEyeOn_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureKeepAnEyeOn_lambda_3917b636_operator_call

// @f4 0x1406e6f30
namespace ns_BGSProcedureKeepAnEyeOn_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSProcedureKeepAnEyeOn_lambda_4b841932_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedureKeepAnEyeOn_lambda_4b841932_operator_call

// @f4 0x1406e6f80
namespace ns_BGSProcedureKeepAnEyeOn_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureKeepAnEyeOn@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureKeepAnEyeOn {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureKeepAnEyeOn_GetMentalOnly();  // vtable slot 32
};

// Returns the constant 3 for this class.
uint32_t BGSProcedureKeepAnEyeOn::GetNumParamsExpected()
{
    return 3;
}
}   // namespace ns_BGSProcedureKeepAnEyeOn_GetNumParamsExpected

// @f4 0x1406e6f90
namespace ns_BGSProcedureKeepAnEyeOn_Process {
extern "C" void BGSProcedureBase_AllocateLocation(void* self, void* b, uint32_t idx, void* slot);
extern "C" void BGSProcedureKeepAnEyeOn_ProcessHigh(void* self, void* b);
extern "C" void BGSProcessContext_SetNodeFailed(void* b);

struct Cls {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

struct Vtbl {
    uint8_t unk00[0x98];
    bool (*fn98)(void*);
};

struct Inner {
    uint8_t unk00[0x2c];
    uint32_t unk2c;
};

struct Obj {
    uint8_t unk00[8];
    Cls* unk08;
};

extern "C" void BGSProcedureKeepAnEyeOn_Process(void* self, Obj* b)
{
    Cls* rbp = b->unk08;
    void* p = rbp->unk08;
    if (p != nullptr) {
        if (reinterpret_cast<Vtbl*>(*reinterpret_cast<void**>(p))->fn98(p)) {
            goto label_74;
        }
    }
    BGSProcedureBase_AllocateLocation(self, b, 1, &rbp->unk08);
    BGSProcedureBase_AllocateLocation(self, b, 2, &rbp->unk10);
    p = rbp->unk08;
    if (p != nullptr) {
        if (reinterpret_cast<Vtbl*>(*reinterpret_cast<void**>(p))->fn98(p)) {
            goto label_74;
        }
    }
    BGSProcessContext_SetNodeFailed(b);
    return;

label_74:
    if (reinterpret_cast<Inner*>(*reinterpret_cast<void**>(b))->unk2c > 1) {
        return;
    }
    BGSProcedureKeepAnEyeOn_ProcessHigh(self, b);
}
}   // namespace ns_BGSProcedureKeepAnEyeOn_Process

// @f4 0x1406e7040
namespace ns_BGSProcedureKeepAnEyeOn_InitSDM {
class BGSProcedureKeepAnEyeOn; // src: RTTI
class IProcedure;              // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor_char( BSFixedString* outStr, const char* text );
extern "C" void           BSFixedString_operator_assign_2( BSFixedString* dst, const BSFixedString* src );
extern "C" void           BSFixedString_dtor( BSFixedString* str );
extern "C" void           BSCRC32_GenerateCRC_uint64( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void BSTScatterTableBase_Rehash_IProcedure( ProcedureFactoryTable* table );
extern "C" int  atexit_atonexit( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    BSFixedString_operator_assign_2( this, BSFixedString_ctor_char( &temp, text ) );
    BSFixedString_dtor( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureKeepAnEyeOn, IProcedure>  ProcedureKeepAnEyeOnCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes;
extern "C" uint64_t      autoRegBGSProcedureKeepAnEyeOn;
extern "C" uint32_t      S14_BGSProcedureKeepAnEyeOn;
extern "C" void          atexit_BGSProcedureKeepAnEyeOn_InitSDM_autoRegBGSProcedureKeepAnEyeOn();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureKeepAnEyeOnFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes.Assign( "KeepAnEyeOn" );

    if ( ( S14_BGSProcedureKeepAnEyeOn & 1 ) == 0 )
    {
        S14_BGSProcedureKeepAnEyeOn |= 1;
        void* self = new ( &autoRegBGSProcedureKeepAnEyeOn )
            AutoRegisterFactory<ProcedureKeepAnEyeOnCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureKeepAnEyeOn )
            AutoRegisterCreator<BGSProcedureKeepAnEyeOn, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureKeepAnEyeOn_InitSDM_autoRegBGSProcedureKeepAnEyeOn );
    }
}
}   // namespace ns_BGSProcedureKeepAnEyeOn_InitSDM

// @f4 0x1406e7170
namespace ns_BGSProcedureKeepAnEyeOn_ProcessHigh {
struct PadTo8 { char pad[8]; };
struct BaseAt8 { char b; };
struct DerivedWithBaseAt8 : PadTo8, BaseAt8 { };
inline __int64 nullcast_down8(__int64 p) { return (__int64)static_cast<DerivedWithBaseAt8*>((BaseAt8*)p); }
inline __int64 nullcast_up8(__int64 p) { return (__int64)static_cast<BaseAt8*>((DerivedWithBaseAt8*)p); }
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
};
typedef __int64 (*Callback)(__int64);
typedef __int64 (*Callback2)(__int64, __int64, __int64);

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(__int64, __int64);
__int64 ObjectListIterInterface_Begin(__int64, __int64);
__int64 ObjectListIterInterface_End(__int64, __int64);
__int64 BGSProcedureBase_ParameterArray_GetParam_2(__int64, int, __int64);
unsigned char BGSProcedureKeepAnEyeOn_ConsiderPursuingActor(__int64, __int64, __int64);

void BGSProcedureKeepAnEyeOn_ProcessHigh(__int64 value, __int64 obj)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
    } locals;
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    __int64 ptr4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 cursor;
    __int64 ptr5;
    int value8;
    __int64 value9;
    __int64 value10;
    __int64 ptr6;
    __int64 value11;
    __int64 ptr7;
    int value12;
    __int64 value13;
    __int64 value14;
    __int64 ptr8;
    __int64 value15;
    __int64 ptr9;
    ptr = *(__int64*)obj;
    ptr2 = *(__int64*)ptr;
    if (((unsigned char)((unsigned int)*(int*)((char*)ptr2 + 0x10) >> 11) & 1) == 0) {
        if (*(int*)((char*)ptr + 0x2c) == 0) {
            ptr3 = nullcast_down8(BGSProcedureBase_ParameterArray_GetParam_2(value + 8, 0, *(__int64*)((char*)ptr + 0x10)));
            value2 = *(__int64*)((char*)*(__int64*)obj + 8);
            locals.fourth = ptr2;
            locals.fifth = value2;
            if (ptr3 != 0) {
                value3 = ((Callback)*(__int64*)((char*)*(__int64*)ptr3 + 0x58))(ptr3);
                value4 = value3;
                if (value3 != 0) {
                    ptr4 = ObjectListIterInterface_Begin(value3, (__int64)&locals.third);
                    value5 = (__int64)&value6;
                    value7 = value4;
                    cursor = *(__int64*)ptr4;
                    ObjectListIterInterface_End(value7, value5);
                    if (cursor == value6) goto done;
                    do {
                        ptr5 = *(__int64*)((char*)cursor + 0x30);
                        cursor += 48;
                        value9 = ((Callback2)*(__int64*)((char*)ptr5 + 0x20))(cursor, (__int64)&value8, (__int64)&locals.fourth);
                        value10 = (__int64)&locals;
                        locals.first = 0;
                        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(value9, value10);
                        ptr6 = locals.first;
                        if (ptr6 != 0) {
                            value11 = *(unsigned char*)((char*)ptr6 + 0x1a) == 65 ? ptr6 : 0;
                            if (value11 != 0) {
                                cursor = BGSProcedureKeepAnEyeOn_ConsiderPursuingActor(value, value11, obj) != 0 ? value6 : cursor;
                            }
                            ptr7 = ptr6 + 32;
                            if (((unsigned int)(int)_InterlockedDecrement((long*)((char*)ptr7 + 8)) & 1023) == 0) {
                                *(__int64*)ptr7;
                                ((VObject*)ptr7)->Unk_01();
                            }
                        }
                    } while (cursor != value6);
                    goto done;
                }
                value13 = ((Callback2)*(__int64*)((char*)*(__int64*)ptr3 + 0x20))(ptr3, (__int64)&value12, (__int64)&locals.fourth);
                value14 = (__int64)&locals.second;
                locals.second = 0;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(value13, value14);
                ptr8 = locals.second;
                if (ptr8 != 0) {
                    value15 = *(unsigned char*)((char*)ptr8 + 0x1a) == 65 ? ptr8 : 0;
                    if (value15 != 0) {
                        BGSProcedureKeepAnEyeOn_ConsiderPursuingActor(value, value15, obj);
                    }
                    ptr9 = ptr8 + 32;
                    if (((unsigned int)(int)_InterlockedDecrement((long*)((char*)ptr9 + 8)) & 1023) == 0) {
                        *(__int64*)ptr9;
                        ((VObject2*)ptr9)->Unk_01();
                    }
                }
                done:;
            }
        }
    }
}
}   // namespace ns_BGSProcedureKeepAnEyeOn_ProcessHigh

// @f4 0x1406e7360
namespace ns_BGSProcedureKeepAnEyeOn_ConsiderPursuingActor {
// src: PC_PDB_2019 0x1406e7360

// Private stand-in layouts for the game types; the real name is
// BGSProcedureKeepAnEyeOn::ConsiderPursuingActor, so the placeholder name is kept.

class IPackageDataAIWorldLocationHandle;

class Actor;
enum DETECTION_PRIORITY { DETECTION_PRIORITY_NORMAL = 3 };

struct Targeter {
    virtual void vfn0(); virtual void vfn1(); virtual void vfn2(); virtual void vfn3(); virtual void vfn4();
    virtual bool Accepts(Actor* target);
};

class DetectionState {
public:
    char pad[0x44];
    unsigned int uiLevelBits;
    char pad2[8];
    unsigned int uiFlags;
};

class Actor {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual void vfn44();
    virtual void vfn45();
    virtual void vfn46();
    virtual void vfn47();
    virtual void vfn48();
    virtual void vfn49();
    virtual void vfn50();
    virtual void vfn51();
    virtual void vfn52();
    virtual void vfn53();
    virtual void vfn54();
    virtual void vfn55();
    virtual void vfn56();
    virtual void vfn57();
    virtual void vfn58();
    virtual void vfn59();
    virtual void vfn60();
    virtual void vfn61();
    virtual void vfn62();
    virtual void vfn63();
    virtual void vfn64();
    virtual void vfn65();
    virtual void vfn66();
    virtual void vfn67();
    virtual void vfn68();
    virtual void vfn69();
    virtual void vfn70();
    virtual void vfn71();
    virtual void vfn72();
    virtual void vfn73();
    virtual void vfn74();
    virtual void vfn75();
    virtual void vfn76();
    virtual void vfn77();
    virtual void vfn78();
    virtual void vfn79();
    virtual void vfn80();
    virtual void vfn81();
    virtual void vfn82();
    virtual void vfn83();
    virtual void vfn84();
    virtual void vfn85();
    virtual void vfn86();
    virtual void vfn87();
    virtual void vfn88();
    virtual void vfn89();
    virtual void vfn90();
    virtual void vfn91();
    virtual void vfn92();
    virtual void vfn93();
    virtual void vfn94();
    virtual void vfn95();
    virtual void vfn96();
    virtual void vfn97();
    virtual void vfn98();
    virtual void vfn99();
    virtual void vfn100();
    virtual void vfn101();
    virtual void vfn102();
    virtual void vfn103();
    virtual void vfn104();
    virtual void vfn105();
    virtual void vfn106();
    virtual void vfn107();
    virtual void vfn108();
    virtual void vfn109();
    virtual void vfn110();
    virtual void vfn111();
    virtual void vfn112();
    virtual void vfn113();
    virtual void vfn114();
    virtual void vfn115();
    virtual void vfn116();
    virtual void vfn117();
    virtual void vfn118();
    virtual void vfn119();
    virtual void vfn120();
    virtual void vfn121();
    virtual void vfn122();
    virtual void vfn123();
    virtual void vfn124();
    virtual void vfn125();
    virtual void vfn126();
    virtual void vfn127();
    virtual void vfn128();
    virtual void vfn129();
    virtual void vfn130();
    virtual void vfn131();
    virtual void vfn132();
    virtual void vfn133();
    virtual void vfn134();
    virtual void vfn135();
    virtual void vfn136();
    virtual void vfn137();
    virtual void vfn138();
    virtual void vfn139();
    virtual void vfn140();
    virtual void vfn141();
    virtual void vfn142();
    virtual void vfn143();
    virtual void vfn144();
    virtual void vfn145();
    virtual void vfn146();
    virtual void vfn147();
    virtual void vfn148();
    virtual void vfn149();
    virtual void vfn150();
    virtual void vfn151();
    virtual void vfn152();
    virtual void vfn153();
    virtual void vfn154();
    virtual void vfn155();
    virtual void vfn156();
    virtual void vfn157();
    virtual void vfn158();
    virtual void vfn159();
    virtual void vfn160();
    virtual void vfn161();
    virtual void vfn162();
    virtual void vfn163();
    virtual void vfn164();
    virtual void vfn165();
    virtual void vfn166();
    virtual void vfn167();
    virtual void vfn168();
    virtual void vfn169();
    virtual void vfn170();
    virtual void vfn171();
    virtual void vfn172();
    virtual void vfn173();
    virtual void vfn174();
    virtual void vfn175();
    virtual void vfn176();
    virtual void vfn177();
    virtual void vfn178();
    virtual void vfn179();
    virtual void vfn180();
    virtual void vfn181();
    virtual void vfn182();
    virtual void vfn183();
    virtual void vfn184();
    virtual void vfn185();
    virtual void vfn186();
    virtual void vfn187();
    virtual void vfn188();
    virtual void vfn189();
    virtual void vfn190();
    virtual void vfn191();
    virtual bool IsDisabledVirtual(int flag);
    char pad[0x130 - 8];
    unsigned int uiFormFlags;
    char pad1[0x2d0 - 0x134];
    unsigned int uiActorFlags;
    bool IsKnockedOut() const;
    DetectionState* RequestDetectionState(Actor* target, DETECTION_PRIORITY priority);
    void InitiateKeepAnEyeOnPackage(Actor* target, const IPackageDataAIWorldLocationHandle* a, const IPackageDataAIWorldLocationHandle* b);
};

struct ProcParams {
    Actor* pActor;
    char pad[8];
    void* pData;
};

struct ExecState {
    char pad[8];
    Targeter* pFirst;
    Targeter* pSecond;
};

struct ProcessContext {
    ProcParams* rParams;
    ExecState* rExecState;
};

void* BGSProcedureBase_ParameterArray_GetParam_2(void* params, unsigned int index, void* data);
__forceinline static void* AllocFrom(void* pParams, unsigned int index, void* pData)
{
    return BGSProcedureBase_ParameterArray_GetParam_2(pParams, index, pData);
}

struct KeepAnEyeOn {
    char pad[8];
    char Params[8];
    bool ConsiderPursuingActor(Actor* apTarget, ProcessContext& arContext) const;
};

bool KeepAnEyeOn::ConsiderPursuingActor(Actor* apTarget, ProcessContext& arContext) const
{
    ProcParams* params = arContext.rParams;
    ExecState* state = arContext.rExecState;
    Actor* actor = params->pActor;
    bool result = false;
    if (apTarget && actor != apTarget && !apTarget->IsDisabledVirtual(0)
        && (apTarget->uiFormFlags & 0x1e0000) != 0x20000
        && !apTarget->IsKnockedOut()
        && !((unsigned char)(apTarget->uiActorFlags >> 31) & 1)
        && (apTarget->uiFormFlags & 0x1e0000) != 0x60000
        && state->pFirst->Accepts(apTarget)
        && !(state->pSecond && state->pSecond->Accepts(apTarget))) {
        DetectionState* ds = actor->RequestDetectionState(apTarget, DETECTION_PRIORITY_NORMAL);
        unsigned int levelBits = 0;
        if (ds) levelBits = ds->uiLevelBits;
        float level = *(float*)&levelBits;
        if (ds && level > 0.0f && !((unsigned char)(ds->uiFlags >> 3) & 1)) {
            void* p1 = AllocFrom((void*)&Params, 1, arContext.rParams->pData);
            IPackageDataAIWorldLocationHandle* loc1 = p1 ? (IPackageDataAIWorldLocationHandle*)((char*)p1 - 8) : 0;
            void* p2 = AllocFrom((void*)&Params, 2, arContext.rParams->pData);
            IPackageDataAIWorldLocationHandle* loc2 = p2 ? (IPackageDataAIWorldLocationHandle*)((char*)p2 - 8) : 0;
            actor->InitiateKeepAnEyeOnPackage(apTarget, loc1, loc2);
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BGSProcedureKeepAnEyeOn_ConsiderPursuingActor

// @f4 0x1406e74e0
namespace ns_BGSProcedureKeepAnEyeOnExecState_dtor {
extern void* BGSProcedureKeepAnEyeOnExecState_vftable[];
extern void* IProcedureTreeExecState_vftable[];
void BGSProcedureKeepAnEyeOnExecState_RecycleChildren(void* apThis);

void BGSProcedureKeepAnEyeOnExecState_dtor(void** apThis)
{
	*apThis = BGSProcedureKeepAnEyeOnExecState_vftable;
	BGSProcedureKeepAnEyeOnExecState_RecycleChildren(apThis);
	*apThis = IProcedureTreeExecState_vftable;
}
}   // namespace ns_BGSProcedureKeepAnEyeOnExecState_dtor

// @f4 0x1406e7510
namespace ns_BGSProcedureKeepAnEyeOnExecState_RecycleChildren {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t);
typedef void (*StoredCallback4)(uint64_t, uint64_t);
uint64_t BSTSingletonImplicit_QInstance_IAIWorldLocation();
uint64_t BSTFactoryManager_GetFactory_IAIWorldLocation(uint64_t, uint64_t);

void BGSProcedureKeepAnEyeOnExecState_RecycleChildren(int64_t argument1)

{

  int64_t *value1;

  uint64_t value2;

  uint64_t value3;

  int64_t *value4;

  value1 = *(int64_t **)(argument1 + 8);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0xb8)))((uint64_t)(value1));

    value3 = BSTSingletonImplicit_QInstance_IAIWorldLocation();

    value4 = (int64_t *)BSTFactoryManager_GetFactory_IAIWorldLocation((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback2*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  value1 = *(int64_t **)(argument1 + 0x10);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0xb8)))((uint64_t)(value1));

    value3 = BSTSingletonImplicit_QInstance_IAIWorldLocation();

    value4 = (int64_t *)BSTFactoryManager_GetFactory_IAIWorldLocation((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback4*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  *(uint64_t *)(argument1 + 8) = 0;

  *(uint64_t *)(argument1 + 0x10) = 0;

  return;

}
}   // namespace ns_BGSProcedureKeepAnEyeOnExecState_RecycleChildren

// @f4 0x1406e75c0
namespace ns_BGSProcedureKeepAnEyeOnExecState_SaveGame {
// src: PC_PDB_2019 0x1406e75c0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here and
// SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other size to
// SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do (SaveData for
// bool 0x140006c00; SaveSimpleData<bool> 0x140002410)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }
    void SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg);

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

class BGSLoadFormBuffer;
class CustomActorPackageData;

// src: PDB 1.10.155 (QString)
class BSFixedString
{
public:
    const char* QString() const;

private:
    void* pData;
};

// src: PDB 1.10.155 (the virtual destructor, slots 1 to 22, QType and SaveGame in slots 23 and 24)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void unknownVirtual008();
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
    virtual const BSFixedString& QType() const = 0;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const = 0;
};

// src: PDB 1.10.155 (the virtual destructor, slots 1 to 5, SaveGame and LoadGame in slots 6 and 7)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apPackageData);
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apPackageData);
};

// src: PDB 1.10.155 (base: BGSTypedItem<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState>, members, SaveGame;
// the size, 0x18)
class BGSProcedureKeepAnEyeOnExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*);

private:
    const IAIWorldLocation* pObservationLoc;
    const IAIWorldLocation* pEndPursuitLoc;
};

// Saves, for the observation location and then the end-of-pursuit location, whether it is set and, when it is, its
// type's name and the location itself. The package data parameter is unnamed in the PDB and unused. The metadata
// argument is unused by these writes and the game's code shows no value for it: written 0.
void BGSProcedureKeepAnEyeOnExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    bool bobservationLoc = pObservationLoc != 0;
    apSaveGameBuffer->SaveData(&bobservationLoc, sizeof(bobservationLoc), 0);
    if (bobservationLoc)
    {
        apSaveGameBuffer->SaveString(pObservationLoc->QType().QString(), 0);
        pObservationLoc->SaveGame(apSaveGameBuffer);
    }
    bool bendPursuitLoc = pEndPursuitLoc != 0;
    apSaveGameBuffer->SaveData(&bendPursuitLoc, sizeof(bendPursuitLoc), 0);
    if (bendPursuitLoc)
    {
        apSaveGameBuffer->SaveString(pEndPursuitLoc->QType().QString(), 0);
        pEndPursuitLoc->SaveGame(apSaveGameBuffer);
    }
}
}   // namespace ns_BGSProcedureKeepAnEyeOnExecState_SaveGame

// @f4 0x1406e76c0
namespace ns_BGSProcedureKeepAnEyeOnExecState_LoadGame {
// src: symbol map (BSFixedString); constructor and destructor are out of line
class BSFixedString
{
public:
    void BSFixedString_ctor();       // constructor (empty string)
    void BSFixedString_dtor();       // destructor

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    void LoadStringA(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

class CustomActorPackageData;

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    // src: reasoned name (slot 25, reads the location back)
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};

// src: symbol map (IBSTCreator<IAIWorldLocation>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, 16, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a type name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 1a0
};

// src: symbol map (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> AIWorldLocationFactory;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    void reset()
    {
        T* pointer = m_pointer;
        if (pointer) {
            m_pointer = 0;
            if (_InterlockedDecrement(&pointer->m_refCount) == 0)
                delete pointer;
        }
    }

    T* m_pointer;
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);   // slot 7
};

// src: PC_PDB_2019 (BGSProcedureKeepAnEyeOnExecState)
class BGSProcedureKeepAnEyeOnExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pObservationLoc;    // 08
    const IAIWorldLocation* pEndPursuitLoc;     // 10
};

// src: PC_PDB_2019 0x1406e76c0
void BGSProcedureKeepAnEyeOnExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    bool bobservationLoc;
    apLoadGameBuffer->LoadDataEndian(&bobservationLoc, sizeof(bobservationLoc), sizeof(bobservationLoc));
    if (bobservationLoc) {
        BSFixedString string;
        string.BSFixedString_ctor();
        apLoadGameBuffer->LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pObservationLoc = location;
        string.BSFixedString_dtor();
    }
    bool bendPursuitLoc;
    apLoadGameBuffer->LoadDataEndian(&bendPursuitLoc, sizeof(bendPursuitLoc), sizeof(bendPursuitLoc));
    if (bendPursuitLoc) {
        BSFixedString string;
        string.BSFixedString_ctor();
        apLoadGameBuffer->LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pEndPursuitLoc = location;
        string.BSFixedString_dtor();
    }
}
}   // namespace ns_BGSProcedureKeepAnEyeOnExecState_LoadGame

// @f4 0x1406e78a0
namespace ns_BGSProcedureKeepAnEyeOnExecState_InitLoadGame {
struct BGSProcedureDialogueActivateExecState_InitLoadGame_Sub {
    void* vtable;
};

struct BGSProcedureDialogueActivateExecState_InitLoadGame_Obj {
    uint64_t unk00;
    BGSProcedureDialogueActivateExecState_InitLoadGame_Sub* unk08;
    BGSProcedureDialogueActivateExecState_InitLoadGame_Sub* unk10;
};

extern "C" void BGSProcedureKeepAnEyeOnExecState_InitLoadGame(BGSProcedureDialogueActivateExecState_InitLoadGame_Obj* self, void* arg)
{
    BGSProcedureDialogueActivateExecState_InitLoadGame_Sub* a = self->unk08;
    if (a != nullptr) {
        void** vt = *reinterpret_cast<void***>(a);
        reinterpret_cast<void(*)(BGSProcedureDialogueActivateExecState_InitLoadGame_Sub*)>(vt[0x1A])(a);
    }
    BGSProcedureDialogueActivateExecState_InitLoadGame_Sub* b = self->unk10;
    if (b != nullptr) {
        void** vt = *reinterpret_cast<void***>(b);
        reinterpret_cast<void(*)(BGSProcedureDialogueActivateExecState_InitLoadGame_Sub*, void*)>(vt[0x1A])(b, arg);
    }
}
}   // namespace ns_BGSProcedureKeepAnEyeOnExecState_InitLoadGame

// @f4 0x1406e7900
namespace ns_BGSProcedureKeepAnEyeOn_lambda_9f3e95f3_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureKeepAnEyeOn_lambda_9f3e95f3_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSProcedureKeepAnEyeOn_lambda_9f3e95f3_operator_call

// @f4 0x1406e7930
namespace ns_BGSProcedureKeepAnEyeOn_lambda_417dc93f_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureKeepAnEyeOn_lambda_417dc93f_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSProcedureKeepAnEyeOn_lambda_417dc93f_operator_call

// @f4 0x1406e7950
namespace ns_UnitTestBGSProcedureKeepAnEyeOn {
struct BSFixedString {
    const char* data;
};

struct Obj {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct Val {
    void** vtbl;
    Obj* GetObj() {
        typedef Obj* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct Entry {
    const char* key;
    Val* val;
    Entry* next;
};

extern "C" {
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes;
    void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const char* key, uint32_t seed);
}

struct Table {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    Entry* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    Entry* entries;

    Entry* Find(uint32_t h, const BSFixedString& key) {
        Entry* res = 0;
        if (entries) {
            Entry* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" Table* BSTSingletonImplicit_QInstance_IProcedure();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry() {
    Table* tbl = BSTSingletonImplicit_QInstance_IProcedure();
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes;
    uint32_t h;
    BSCRC32_GenerateCRC_uint64(&h, k.data, 0);
    Entry* found = tbl->Find(h, k);
    if (found && found->val) {
        Obj* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace ns_UnitTestBGSProcedureKeepAnEyeOn

// @f4 0x1406e7a10
namespace ns_BGSProcedureKeepAnEyeOn_lambda_79b31705_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureKeepAnEyeOn_lambda_79b31705_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureKeepAnEyeOn_lambda_79b31705_operator_call

// @f4 0x1406e7a90
namespace ns_BGSProcedureKeepAnEyeOn_lambda_2228a893_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureKeepAnEyeOn_lambda_2228a893_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureKeepAnEyeOn_lambda_2228a893_operator_call

// @f4 0x1406e7b40
namespace ns_BGSProcedureKeepAnEyeOn_lambda_94622862_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureKeepAnEyeOn_lambda_94622862_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSProcedureKeepAnEyeOn_lambda_94622862_operator_call

// @f4 0x1406e7b60
namespace ns_BGSProcedureKeepAnEyeOn_lambda_94622862_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureKeepAnEyeOn_lambda_94622862_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSProcedureKeepAnEyeOn_lambda_94622862_helper_func_cdecl

// @f4 0x1406e7bb0
namespace ns_BGSProcedureKeepAnEyeOn_lambda_d714a6b4_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureKeepAnEyeOn_lambda_d714a6b4_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSProcedureKeepAnEyeOn_lambda_d714a6b4_operator_call

// @f4 0x1406e7c00
namespace ns_BGSProcedureKeepAnEyeOn_lambda_d714a6b4_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureKeepAnEyeOn_lambda_d714a6b4_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSProcedureKeepAnEyeOn_lambda_d714a6b4_helper_func_cdecl

// @f4 0x1406e7c80
namespace ns_BGSProcedureKeepAnEyeOn_lambda_8ae0a2d9_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureKeepAnEyeOn_lambda_8ae0a2d9_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_BGSProcedureKeepAnEyeOn_lambda_8ae0a2d9_operator_call

// @f4 0x1406e7cc0
namespace ns_BGSProcedureKeepAnEyeOn_lambda_66f713db_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureKeepAnEyeOn_lambda_66f713db_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_BGSProcedureKeepAnEyeOn_lambda_66f713db_operator_call

// @f4 0x1406e7d00
namespace ns_BGSProcedureKeepAnEyeOn_lambda_008a91ab_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureKeepAnEyeOn_lambda_008a91ab_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_BGSProcedureKeepAnEyeOn_lambda_008a91ab_operator_call

// @f4 0x1406e7d30
namespace ns_BGSProcedureBase_GetParam_IPackageDataAIWorldLocationHandle {
// Looks the element up in the owner.  src: reasoned name
extern "C" void* BGSProcedureBase_ParameterArray_GetParam_2(void* aOwner, int aIndex, void* aKey);

// Looks the element up and returns its container.
// src: reasoned name
void* BGSProcedureBase_GetParam_IPackageDataAIWorldLocationHandle(void* a1, void** a2, int a3)
{
    void* key = *(void**)((char*)*a2 + 0x10);
    void* result = BGSProcedureBase_ParameterArray_GetParam_2((char*)a1 + 8, a3, key);
    if (result != NULL)
        return (char*)result - 8;
    return NULL;
}
}   // namespace ns_BGSProcedureBase_GetParam_IPackageDataAIWorldLocationHandle

// @f4 0x1406e7d60
namespace ns_AutoRegisterCreator_ctor_BGSProcedureKeepAnEyeOn {
class BSFixedString;
class IProcedure;
class BGSProcedureKeepAnEyeOn;

template <class Product, class Base>
struct BSTDerivedCreator {};

template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

    void* vtable;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const BSFixedString& key)
    {
        void* factory = this;
        Manager::BSTSingletonImplicit_QInstance_IProcedure()->factories.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(key, factory);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, Manager>
{
public:
    AutoRegisterCreator(const BSFixedString& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, Manager>(key)
    {
    }

    AutoRegisterCreator* AutoRegisterCreator_ctor_BGSProcedureKeepAnEyeOn(const BSFixedString& key);
};

typedef AutoRegisterCreator<BGSProcedureKeepAnEyeOn,
    BSTCreateFactoryManager<BSFixedString, IProcedure, 256> > KeepAnEyeOnCreator;

template <>
KeepAnEyeOnCreator* KeepAnEyeOnCreator::AutoRegisterCreator_ctor_BGSProcedureKeepAnEyeOn(const BSFixedString& key)
{
    this->AutoRegisterCreator::AutoRegisterCreator(key);
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureKeepAnEyeOn

// @f4 0x1406e7db0
namespace ns_AutoRegisterFactory_ctor_BGSProcedureKeepAnEyeOn {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_BGSProcedureKeepAnEyeOn;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_IProcedure(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedureKeepAnEyeOn(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_BGSProcedureKeepAnEyeOn;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_IProcedure(object);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureKeepAnEyeOn

// @f4 0x1406e7e00
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureKeepAnEyeOnParamTypes_ctor {
struct ProcedureCondition;
struct ConditionArrayStorage
{
    ProcedureCondition* entries;
    uint32_t capacity;
    uint32_t count;
};

struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureKeepAnEyeOnParamTypes[];

ConditionArrayStorage* BSTArrayHeapAllocator_ctor(ConditionArrayStorage* storage);
uint32_t* BSTArrayBase_ctor(uint32_t* count);

struct ConditionArray
{
    ConditionArrayStorage storage;
    uint32_t count;
};

struct ProcedureConditions
{
    ConditionArray array;
    bool active;

    ProcedureConditions()
    {
        BSTArrayHeapAllocator_ctor(&array.storage);
        BSTArrayBase_ctor(&array.count);
        active = false;
    }
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : procedureFlags(0), parent(0) {}

    virtual void Execute();

    ProcedureConditions conditions;
    uint32_t procedureFlags;
    BGSProcedureBase* parent;
};

template<class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped : public Base
{
public:
    BGSProcedureTyped() {}
    BGSProcedureTyped* BGSProcedureTyped_BGSProcedureBase_kProcedureKeepAnEyeOnParamTypes_ctor();
};

template<>
BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>*
BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>::BGSProcedureTyped_BGSProcedureBase_kProcedureKeepAnEyeOnParamTypes_ctor()
{
    this->BGSProcedureTyped::BGSProcedureTyped();
    return this;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureKeepAnEyeOnParamTypes_ctor

// @f4 0x1406e7e60
namespace ns_BGSProcedureKeepAnEyeOn_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureKeepAnEyeOn)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};


void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct BGSProcedureBaseArray
{
    BGSProcedureBaseArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : unknown20(false)
    {
    }
    virtual ~BGSProcedureBase();

    BGSProcedureBaseArray unknown08;
    bool unknown20;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureKeepAnEyeOn : public BGSProcedureBase
{
public:
    BGSProcedureKeepAnEyeOn();
};

BGSProcedureKeepAnEyeOn::BGSProcedureKeepAnEyeOn()
{
}
}   // namespace ns_BGSProcedureKeepAnEyeOn_ctor

// @f4 0x1406e7f20
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureKeepAnEyeOn {
// MemoryManager::Instance's inline storage for its allocation bookkeeping.
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
// IBSTCreator<IProcedure>::`vftable'.
extern const unsigned char IBSTCreator_IProcedure_vftable[];

void MemoryManager_Deallocate(unsigned char* buffer, void* ptr, bool freeBlock); // MemoryManager::Deallocate
void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* initFence);      // MemoryManager::UpdateInitState

struct AutoRegisterCreator
{
    const unsigned char* vftable;
};

// AutoRegisterCreator<BGSProcedureKeepAnEyeOn,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor' // src: PDB 1.10.155
AutoRegisterCreator* AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureKeepAnEyeOn(AutoRegisterCreator* creator, unsigned char flags)
{
    creator->vftable = IBSTCreator_IProcedure_vftable;
    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureKeepAnEyeOn

// @f4 0x1406e7f70
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureKeepAnEyeOn {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureKeepAnEyeOn(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedure_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureKeepAnEyeOn

// @f4 0x1406e7fc0
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureKeepAnEyeOnParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureKeepAnEyeOnParamTypes(void* apArg1, int apArg2)
{
    BGSProcedureBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureKeepAnEyeOnParamTypes

// @f4 0x1406e8020
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSProcedureKeepAnEyeOn {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureKeepAnEyeOn, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureKeepAnEyeOn_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSProcedureKeepAnEyeOn

// @f4 0x1406e8070
namespace ns_BGSProcedureKeepAnEyeOn_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureKeepAnEyeOn, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureKeepAnEyeOn
{
public:
	virtual ~BGSProcedureKeepAnEyeOn() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureKeepAnEyeOn_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureKeepAnEyeOn::BGSProcedureKeepAnEyeOn_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureKeepAnEyeOn::~BGSProcedureKeepAnEyeOn();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureKeepAnEyeOn_scalar_deleting_dtor

// @f4 0x1406e8170
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_BGSProcedureKeepAnEyeOn_IProcedure_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void BSTDerivedCreator_BGSProcedureKeepAnEyeOn_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureKeepAnEyeOn_IProcedure_Destroy
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e8190
namespace ns_BGSProcedureKeepAnEyeOn_GetMentalOnly {
class BGSProcedureKeepAnEyeOn;

bool BGSProcedureKeepAnEyeOn_GetMentalOnly(const BGSProcedureKeepAnEyeOn*)
{
    return true;
}
}   // namespace ns_BGSProcedureKeepAnEyeOn_GetMentalOnly

// @f4 0x1406e81a0
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureKeepAnEyeOnParamTypes {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureKeepAnEyeOnParamTypes_2[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedureKeepAnEyeOnParamTypes(const void*, uint32_t index)
{
    return kProcedureKeepAnEyeOnParamTypes_2[index].type;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureKeepAnEyeOnParamTypes

// @f4 0x1406e81c0
namespace ns_DetectionState_Q360LOS {
struct Object
{
    uint32_t DetectionState_Q360LOS() const;

    uint8_t unk00[0x50];
    uint32_t unkBits : 3; // 0x50
    uint32_t flag : 1;    // bit 3
};

// Returns flag bit 3.
uint32_t Object::DetectionState_Q360LOS() const
{
    return flag;
}
}   // namespace ns_DetectionState_Q360LOS

// @f4 0x1406e81d0
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureKeepAnEyeOnParamTypes {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureKeepAnEyeOnParamTypes_2[];

const char* BGSProcedureTyped_QExpectedParamName_kProcedureKeepAnEyeOnParamTypes(const void*, uint32_t index)
{
    return kProcedureKeepAnEyeOnParamTypes_2[index].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureKeepAnEyeOnParamTypes

// @f4 0x1406e81f0
namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureKeepAnEyeOnParamTypes {
extern "C" {
    extern void* kProcedureKeepAnEyeOnParamTypes_0_pTypeCheck[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_kProcedureKeepAnEyeOnParamTypes(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureKeepAnEyeOnParamTypes_0_pTypeCheck[index];
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureKeepAnEyeOnParamTypes

// @f4 0x1406e8210
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureKeepAnEyeOnParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureKeepAnEyeOnParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureKeepAnEyeOnParamTypes_0_pTypeCheck.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry {
    Inner* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry kProcedureKeepAnEyeOnParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureKeepAnEyeOnParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureKeepAnEyeOnParamTypes(uint32_t a_index)
{
    kProcedureKeepAnEyeOnParamTypes_0_pTypeCheck[a_index].object->Unk01();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureKeepAnEyeOnParamTypes

// @f4 0x1406e8230
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureKeepAnEyeOnParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureKeepAnEyeOnParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureKeepAnEyeOnParamTypes_QType

// @f4 0x1406e8240
namespace ns_BGSProcedureTyped_QTypeS_kProcedureKeepAnEyeOnParamTypes {
// Returns the address of the static data object bound at this address.
extern "C" const char BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes;

const char* BGSProcedureTyped_QTypeS_kProcedureKeepAnEyeOnParamTypes()
{
    return &BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes;
}
}   // namespace ns_BGSProcedureTyped_QTypeS_kProcedureKeepAnEyeOnParamTypes

// @f4 0x142a5cfa0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureKeepAnEyeOn {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureKeepAnEyeOn();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureKeepAnEyeOn() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureKeepAnEyeOn);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureKeepAnEyeOn

// @f4 0x142a5cfd0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureKeepAnEyeOn {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureKeepAnEyeOn(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureKeepAnEyeOn

// @f4 0x142a5cfe0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureKeepAnEyeOn {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureKeepAnEyeOn;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureKeepAnEyeOn(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureKeepAnEyeOn);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureKeepAnEyeOn

// @f4 0x142a5cff0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureKeepAnEyeOn {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureKeepAnEyeOn();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureKeepAnEyeOn()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureKeepAnEyeOn);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureKeepAnEyeOn

// @f4 0x142a5d000
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureKeepAnEyeOn {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureKeepAnEyeOn;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureKeepAnEyeOn(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureKeepAnEyeOn);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureKeepAnEyeOn

// @f4 0x142a5d010
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureKeepAnEyeOn {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureKeepAnEyeOn;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureKeepAnEyeOn(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureKeepAnEyeOn);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureKeepAnEyeOn

// @f4 0x142a5d020
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureKeepAnEyeOn {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureKeepAnEyeOn();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureKeepAnEyeOn()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureKeepAnEyeOn);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureKeepAnEyeOn

// @f4 0x142a5d040
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes_BGSProcedureKeepAnEyeOn {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes_BGSProcedureKeepAnEyeOn();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes_BGSProcedureKeepAnEyeOn()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes_BGSProcedureKeepAnEyeOn);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes_BGSProcedureKeepAnEyeOn

// @f4 0x142a5d060
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureKeepAnEyeOn {
extern unsigned char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureKeepAnEyeOn();

void init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureKeepAnEyeOn()
{
    BSFixedString_ctor(BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureKeepAnEyeOn);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureKeepAnEyeOn

// @f4 0x142a5d080
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureKeepAnEyeOn {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureKeepAnEyeOn();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureKeepAnEyeOn()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureKeepAnEyeOn);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureKeepAnEyeOn

// @f4 0x142a5d0a0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState_BGSProcedureKeepAnEyeOn {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState_BGSProcedureKeepAnEyeOn();

void init_BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState_BGSProcedureKeepAnEyeOn()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState_BGSProcedureKeepAnEyeOn);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState_BGSProcedureKeepAnEyeOn

// @f4 0x142a5d0c0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureKeepAnEyeOn {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureKeepAnEyeOn();

void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureKeepAnEyeOn()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureKeepAnEyeOn);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureKeepAnEyeOn

// @f4 0x142a5d0e0
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureKeepAnEyeOn {
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureKeepAnEyeOn();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureKeepAnEyeOn()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureKeepAnEyeOn);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureKeepAnEyeOn

// @f4 0x142a5d100
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureKeepAnEyeOn {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureKeepAnEyeOn();

void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureKeepAnEyeOn()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureKeepAnEyeOn);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureKeepAnEyeOn

// @f4 0x142a5d120
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureKeepAnEyeOn {
extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;

void BSFixedString_ctor(void* string);   // default constructor of the global's type
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureKeepAnEyeOn();
int atexit_atonexit(void (*function)());

// Constructs BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName and schedules its destructor atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureKeepAnEyeOn for exit.
void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureKeepAnEyeOn()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureKeepAnEyeOn);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureKeepAnEyeOn

// @f4 0x142a5d140
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureKeepAnEyeOn {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureKeepAnEyeOn();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureKeepAnEyeOn()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureKeepAnEyeOn);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureKeepAnEyeOn

// @f4 0x142a5d160
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureKeepAnEyeOn {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureKeepAnEyeOn();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureKeepAnEyeOn()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureKeepAnEyeOn);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureKeepAnEyeOn

// @f4 0x142a5d180
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureKeepAnEyeOn {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureKeepAnEyeOn();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureKeepAnEyeOn()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureKeepAnEyeOn);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureKeepAnEyeOn

// @f4 0x142a5d1a0
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureKeepAnEyeOn {
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureKeepAnEyeOn();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureKeepAnEyeOn()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureKeepAnEyeOn);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureKeepAnEyeOn

// @f4 0x142a5d1c0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureKeepAnEyeOn {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureKeepAnEyeOn();

void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureKeepAnEyeOn()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureKeepAnEyeOn);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureKeepAnEyeOn

// @f4 0x142a5d1e0
namespace ns_init_DEG_15_BGSProcedureKeepAnEyeOn {
extern float DEG_1_BGSProcedureKeepAnEyeOn;
extern float real_41700000;
extern float DEG_15_BGSProcedureKeepAnEyeOn;

void init_DEG_15_BGSProcedureKeepAnEyeOn()
{
	DEG_15_BGSProcedureKeepAnEyeOn = real_41700000 * DEG_1_BGSProcedureKeepAnEyeOn;
}
}   // namespace ns_init_DEG_15_BGSProcedureKeepAnEyeOn

// @f4 0x142a5d200
namespace ns_init_DEG_1_BGSProcedureKeepAnEyeOn {
extern float DEG_TO_RAD_BGSProcedureKeepAnEyeOn;
extern float DEG_1_BGSProcedureKeepAnEyeOn;

void init_DEG_1_BGSProcedureKeepAnEyeOn()
{
    DEG_1_BGSProcedureKeepAnEyeOn = DEG_TO_RAD_BGSProcedureKeepAnEyeOn;
}
}   // namespace ns_init_DEG_1_BGSProcedureKeepAnEyeOn

// @f4 0x142a5d220
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureKeepAnEyeOn {
extern unsigned char EmptyIdentifierSC_BGSProcedureKeepAnEyeOn[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureKeepAnEyeOn()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureKeepAnEyeOn, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureKeepAnEyeOn

// @f4 0x142a5d230
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureKeepAnEyeOn {
extern float fHk2BSScaleSC_BGSProcedureKeepAnEyeOn;
extern float fBS2HkScaleSC_BGSProcedureKeepAnEyeOn;

float init_bhkConvert_fBS2HkScaleSC_BGSProcedureKeepAnEyeOn()
{
    fBS2HkScaleSC_BGSProcedureKeepAnEyeOn = 1.0f / fHk2BSScaleSC_BGSProcedureKeepAnEyeOn;
    return 1.0f / fHk2BSScaleSC_BGSProcedureKeepAnEyeOn;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureKeepAnEyeOn

// @f4 0x142a5d250
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureKeepAnEyeOn {
extern float DEG_15_BGSProcedureKeepAnEyeOn;
extern float fMaxAngleToConsiderForwardC_BGSProcedureKeepAnEyeOn;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureKeepAnEyeOn()
{
    fMaxAngleToConsiderForwardC_BGSProcedureKeepAnEyeOn = DEG_15_BGSProcedureKeepAnEyeOn;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureKeepAnEyeOn

// @f4 0x142a5d270
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureKeepAnEyeOn {
extern float DEG_15_BGSProcedureKeepAnEyeOn;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureKeepAnEyeOn;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureKeepAnEyeOn()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureKeepAnEyeOn = DEG_15_BGSProcedureKeepAnEyeOn;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureKeepAnEyeOn

// @f4 0x142a5d290
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureKeepAnEyeOn {
extern float DEG_1_BGSProcedureKeepAnEyeOn;
extern float fSmallAngleS_BGSProcedureKeepAnEyeOn;

void init_Movement_Constants_fSmallAngleS_BGSProcedureKeepAnEyeOn()
{
    fSmallAngleS_BGSProcedureKeepAnEyeOn = DEG_1_BGSProcedureKeepAnEyeOn;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureKeepAnEyeOn

// @f4 0x142a5d2b0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureKeepAnEyeOn {
extern float DEG_1_BGSProcedureKeepAnEyeOn;
extern float fSmallAngleSpeedS_BGSProcedureKeepAnEyeOn;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureKeepAnEyeOn()
{
    fSmallAngleSpeedS_BGSProcedureKeepAnEyeOn = DEG_1_BGSProcedureKeepAnEyeOn;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureKeepAnEyeOn

// @f4 0x142a5d2d0
namespace ns_init_kProcedureKeepAnEyeOnParamTypes {
extern const char* kProcedureKeepAnEyeOnParamTypes_1_pParamName;
extern const char* kProcedureKeepAnEyeOnParamTypes_2_pParamName;
extern int BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation;
extern unsigned char BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable[];
extern unsigned char BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation[];
extern unsigned char kProcedureKeepAnEyeOnParamTypes_0_bRequired;
extern unsigned char kProcedureKeepAnEyeOnParamTypes_1_bRequired;
extern unsigned char kProcedureKeepAnEyeOnParamTypes_2_bRequired;
extern void* kProcedureKeepAnEyeOnParamTypes_0_pTypeCheck;
extern void* kProcedureKeepAnEyeOnParamTypes_1_pTypeCheck;
extern void* kProcedureKeepAnEyeOnParamTypes_2_pTypeCheck;
extern void* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef();
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation();

void init_kProcedureKeepAnEyeOnParamTypes()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef = BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef | 1;
        BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance = BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef);
    }
    kProcedureKeepAnEyeOnParamTypes_0_bRequired = 0;
    kProcedureKeepAnEyeOnParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
    kProcedureKeepAnEyeOnParamTypes_1_pParamName = "ObservationArea";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation = BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    kProcedureKeepAnEyeOnParamTypes_1_bRequired = 1;
    kProcedureKeepAnEyeOnParamTypes_1_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
    kProcedureKeepAnEyeOnParamTypes_2_pParamName = "EndPursuitArea";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation = BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    kProcedureKeepAnEyeOnParamTypes_2_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
    kProcedureKeepAnEyeOnParamTypes_2_bRequired = 0;
}
}   // namespace ns_init_kProcedureKeepAnEyeOnParamTypes

// @f4 0x142a5d3c0
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureKeepAnEyeOn {
extern float fBS2HkScaleSC_BGSProcedureKeepAnEyeOn;
extern float vBS2HkScaleSC_BGSProcedureKeepAnEyeOn;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureKeepAnEyeOn;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureKeepAnEyeOn;

void init_bhkConvert_vBS2HkScaleSC_BGSProcedureKeepAnEyeOn()
{
	vBS2HkScaleSC_BGSProcedureKeepAnEyeOn = fBS2HkScaleSC_BGSProcedureKeepAnEyeOn;
	vBS2HkScaleSC_m128_f32_1_BGSProcedureKeepAnEyeOn = fBS2HkScaleSC_BGSProcedureKeepAnEyeOn;
	vBS2HkScaleSC_m128_f32_2_BGSProcedureKeepAnEyeOn = fBS2HkScaleSC_BGSProcedureKeepAnEyeOn;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureKeepAnEyeOn

// @f4 0x142a5d3f0
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureKeepAnEyeOn {
extern float fHk2BSScaleSC_BGSProcedureKeepAnEyeOn;
extern float vHk2BSScaleSC_BGSProcedureKeepAnEyeOn;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureKeepAnEyeOn;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureKeepAnEyeOn;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedureKeepAnEyeOn()
{
	vHk2BSScaleSC_BGSProcedureKeepAnEyeOn = fHk2BSScaleSC_BGSProcedureKeepAnEyeOn;
	vHk2BSScaleSC_m128_f32_1_BGSProcedureKeepAnEyeOn = fHk2BSScaleSC_BGSProcedureKeepAnEyeOn;
	vHk2BSScaleSC_m128_f32_2_BGSProcedureKeepAnEyeOn = fHk2BSScaleSC_BGSProcedureKeepAnEyeOn;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureKeepAnEyeOn

// @f4 0x142bbacb0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureKeepAnEyeOn {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureKeepAnEyeOn()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureKeepAnEyeOn

// @f4 0x142bbad10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureKeepAnEyeOn {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureKeepAnEyeOn()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureKeepAnEyeOn

// @f4 0x142bbad20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureKeepAnEyeOn {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureKeepAnEyeOn()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureKeepAnEyeOn

// @f4 0x142bbad30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureKeepAnEyeOn {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureKeepAnEyeOn()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureKeepAnEyeOn

// @f4 0x142bbad40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureKeepAnEyeOn {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureKeepAnEyeOn()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureKeepAnEyeOn

// @f4 0x142bbad50
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureKeepAnEyeOn {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureKeepAnEyeOn() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureKeepAnEyeOn

// @f4 0x142bbad60
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes_BGSProcedureKeepAnEyeOn {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes_BGSProcedureKeepAnEyeOn() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes_BGSProcedureKeepAnEyeOn

// @f4 0x142bbad70
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureKeepAnEyeOn {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureKeepAnEyeOn() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureKeepAnEyeOn

// @f4 0x142bbad80
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureKeepAnEyeOn {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureKeepAnEyeOn() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureKeepAnEyeOn

// @f4 0x142bbad90
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState_BGSProcedureKeepAnEyeOn {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState_BGSProcedureKeepAnEyeOn() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState_BGSProcedureKeepAnEyeOn

// @f4 0x142bbada0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureKeepAnEyeOn {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureKeepAnEyeOn() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureKeepAnEyeOn

// @f4 0x142bbadb0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureKeepAnEyeOn {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureKeepAnEyeOn() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureKeepAnEyeOn

// @f4 0x142bbadc0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureKeepAnEyeOn {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureKeepAnEyeOn() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureKeepAnEyeOn

// @f4 0x142bbadd0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureKeepAnEyeOn {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureKeepAnEyeOn() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureKeepAnEyeOn

// @f4 0x142bbade0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureKeepAnEyeOn {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureKeepAnEyeOn() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureKeepAnEyeOn

// @f4 0x142bbadf0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureKeepAnEyeOn {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureKeepAnEyeOn() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureKeepAnEyeOn

// @f4 0x142bbae00
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureKeepAnEyeOn {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureKeepAnEyeOn() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureKeepAnEyeOn

// @f4 0x142bbae10
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureKeepAnEyeOn {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureKeepAnEyeOn() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureKeepAnEyeOn

// @f4 0x142bbae20
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureKeepAnEyeOn {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureKeepAnEyeOn() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureKeepAnEyeOn

// @f4 0x142bbae30
namespace ns_atexit_BGSProcedureKeepAnEyeOn_InitSDM_autoRegBGSProcedureKeepAnEyeOn {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureKeepAnEyeOn;

void atexit_BGSProcedureKeepAnEyeOn_InitSDM_autoRegBGSProcedureKeepAnEyeOn()
{
    autoRegBGSProcedureKeepAnEyeOn = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureKeepAnEyeOn_InitSDM_autoRegBGSProcedureKeepAnEyeOn
