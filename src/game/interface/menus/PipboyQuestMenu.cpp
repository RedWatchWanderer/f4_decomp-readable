// Functions of game/interface/menus/PipboyQuestMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140b994a0
namespace ns_lambda_3917b636_operator_call_PipboyQuestMenu {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_PipboyQuestMenu(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_PipboyQuestMenu

// @f4 0x140b994f0
namespace ns_lambda_4b841932_operator_call_PipboyQuestMenu {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_PipboyQuestMenu(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_PipboyQuestMenu

// @f4 0x140b99540
namespace ns_PipboyQuestMenu_ctor {
extern char PipboyQuestMenu_vftable;

struct VtableObject {
    void* vtable;
};

void PipboySubMenu_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* PipboyQuestMenu_ctor(VtableObject* object)
{
    PipboySubMenu_ctor(object);
    object->vtable = &PipboyQuestMenu_vftable;
    return object;
}
}   // namespace ns_PipboyQuestMenu_ctor

// @f4 0x140b99570
namespace ns_PipboyQuestMenu_UpdateData {
struct PipboyQuestMenu;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct PipboyQuestMenu
{
    uint8_t pad0[0x8];
    Object2* m8;
};

struct Object2
{
    void* m0;
    volatile uint32_t m8;
    int8_t padc[0x4];
    void* m10;
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object4
{
    char pad0[0x5a0];
    Object5* m5a0;
};

struct Object5
{
    uint8_t pad0[0x18];
    void* m18;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

struct StackObj40
{
    Object3* m0;
    volatile uint32_t m8;
    uint8_t padc[0x4];
    void* m10;
};

extern char string_716;
extern void* BSTSingletonSDMBase_pinstanceS_40;
void* lambda_28924bb7_operator_call(void*, void*);
unsigned int PipboyArray_GetSize(void*);
void* Scaleform_GFx_Value_ObjectInterface_GetMember(void*, void*, const char*, void*, unsigned char);
void* Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*) throw();
void* Scaleform_GFx_Value_ObjectInterface_RemoveElements(void*, void*, int, int);

void PipboyQuestMenu_UpdateData(PipboyQuestMenu* apThis)
{
    StackObj40 tmp;
    void* tmp2;
    StackObj30 tmp3;
    Object2* value = apThis->m8;
    tmp.m0 = 0;
    tmp.m8 = 0;
    Scaleform_GFx_Value_ObjectInterface_GetMember(value->m0, value->m10, &string_716, &tmp, (unsigned char)((value->m8 & 0x8f) == 0xau));
    uint32_t value11 = 0;
    if ((0x8f & tmp.m8) == 9)
    {
        tmp2 = tmp.m0->m8;
        Scaleform_GFx_Value_ObjectInterface_RemoveElements(tmp.m0, tmp.m10, 0, -1);
        Object4* value5 = (Object4*)BSTSingletonSDMBase_pinstanceS_40;
        Object5* obj = value5->m5a0;
        tmp3.m0 = &tmp2;
        tmp3.m8 = &tmp;
        uint32_t value10 = 0;
        if ((PipboyArray_GetSize(obj)) != 0)
        {
            int cur = 0;
            int result5;
            do
            {
                auto t1 = (void**)value5->m5a0->m18;
                lambda_28924bb7_operator_call(&tmp3, (t1)[(unsigned int)cur]);
                result5 = PipboyArray_GetSize(value5->m5a0);
                cur = 1 + cur;
            } while (((unsigned int)(cur)) < (unsigned int)result5);
            value10 = (uint32_t)cur;
            value11 = value10;
        }
    }
    uint32_t flags = tmp.m8;
    if (0 != (((uint8_t)(flags >> 6) & 1)))
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(tmp.m0, &tmp, tmp.m10);
    }
}
}   // namespace ns_PipboyQuestMenu_UpdateData

// @f4 0x140b99680
namespace ns_PipboyQuestMenu_PopulateObjectivesData {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    uint32_t m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x4f0];
    unsigned char m4f0; // +0x4f0
};

struct Object5
{
    void* m0; // +0x0
    uint32_t m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Locals
{
    uint32_t formID; // +0x0
    uint8_t pad0[0x4];
    uint32_t instance; // +0x8
    uint8_t pad1[0x4];
    void* oredText; // +0x10
    uint32_t textCount; // +0x18
    uint8_t pad2[0x4];
    void* tempValue; // +0x20
    uint32_t tempFlags; // +0x28
    uint8_t pad3[0x4];
    uint64_t tempData; // +0x30
    uint8_t pad4[0x8];
    void* objectiveData; // +0x40
    void* args[7]; // +0x48
};

extern Object4* BSTSingletonSDMBase_pinstanceS_40;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PipboyQuestData_ForEachQuest_lambda_5156f750(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void* Scaleform_GFx_Value_ObjectInterface_GetMember(void*, void*, const char*, void*, unsigned char);
void Scaleform_GFx_Value_ObjectInterface_Invoke(void*, void*, void*, const char*, void*, int64_t, uint8_t);
void* Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);
void* Scaleform_GFx_Value_ObjectInterface_RemoveElements(void*, void*, int, int);

void PipboyQuestMenu_PopulateObjectivesData(void* apThis, Object2* arObjectiveArray, Object* arSelectedQuest, Object5* arQuestMenu)
{
    uint32_t questFlags = arSelectedQuest->m8 & 0x8f;
    if ((uint32_t)(questFlags - 8) <= 3)
    {
        uint32_t questType;
        uint32_t value5;
        uint32_t value6;
        Locals loc;

        loc.tempValue = 0;
        loc.tempFlags = 0;
        questType = 0;
        Scaleform_GFx_Value_ObjectInterface_GetMember(arSelectedQuest->m0, arSelectedQuest->m10, "formID", &loc.tempValue, (unsigned char)(questFlags == 0xau));
        value5 = (uint32_t)loc.tempData;
        Scaleform_GFx_Value_ObjectInterface_GetMember(arSelectedQuest->m0, arSelectedQuest->m10, "instance", &loc.tempValue, (unsigned char)((arSelectedQuest->m8 & 0x8f) == 0xau));
        value6 = (uint32_t)loc.tempData;
        Scaleform_GFx_Value_ObjectInterface_GetMember(arSelectedQuest->m0, arSelectedQuest->m10, "type", &loc.tempValue, (unsigned char)((arSelectedQuest->m8 & 0x8f) == 0xau));
        questType = (uint32_t)loc.tempData;
        loc.objectiveData = arObjectiveArray->m0->m8;
        Scaleform_GFx_Value_ObjectInterface_RemoveElements(arObjectiveArray->m0, arObjectiveArray->m10, 0, -1);
        loc.args[3] = &loc.oredText;
        loc.args[4] = &loc.objectiveData;
        loc.oredText = 0;
        loc.args[5] = &questType;
        loc.textCount = 0;
        loc.args[6] = arObjectiveArray;
        loc.args[0] = &loc.formID;
        loc.instance = value6;
        loc.args[1] = &loc.instance;
        loc.args[2] = &loc.args[3];
        loc.formID = value5;
        PipboyQuestData_ForEachQuest_lambda_5156f750(&BSTSingletonSDMBase_pinstanceS_40->m4f0, loc.args);
        Scaleform_GFx_Value_ObjectInterface_Invoke(arQuestMenu->m0, arQuestMenu->m10, 0, "onObjectivesReady", 0, 0, (unsigned char)((arQuestMenu->m8 & 0x8f) == 0xau));
        void* textValue = loc.oredText;
        if (loc.oredText != 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, textValue, 0);
            loc.oredText = 0;
        }
        if (((uint8_t)(loc.tempFlags >> 6) & 1) != 0)
        {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(loc.tempValue, &loc.tempValue, (void*)loc.tempData);
        }
    }
}
}   // namespace ns_PipboyQuestMenu_PopulateObjectivesData

// @f4 0x140b99880
namespace ns_PipboyQuestMenu_ToggleQuestActiveStatus {
// src: PC_PDB_2019 0x140b99880
namespace Scaleform { namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        bool GetMember(void* pData, const char* name, Value* pval, bool isdobj) const throw();
        void ObjectRelease(Value* val, void* pData) throw();
    };
    union ValueUnion {
        unsigned int UInt;
        void* pData;
    };
    Value() throw() : pObjectInterface(0), Type(0) {}
    static bool TestFlag(unsigned f, int n) { return ((f >> n) & 1) != 0; }
    ~Value() throw() { if (TestFlag(Type, 6)) pObjectInterface->ObjectRelease(this, mValue.pData); }
    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    bool GetMember(const char* name, Value* pval) const {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }
    unsigned int GetUInt() const { return mValue.UInt; }
    ObjectInterface* pObjectInterface;
    unsigned int Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
} }

enum QUEST_TYPE { QT0 };
class QuestMenuUtils {
public:
    static void ToggleQuestActiveStatus(unsigned int uiFormID, unsigned int uiInstance, QUEST_TYPE eType) throw();
};

class PipboyQuestMenu {
public:
    void ToggleQuestActiveStatus(Scaleform::GFx::Value& arSelectedQuest);
};

void PipboyQuestMenu::ToggleQuestActiveStatus(Scaleform::GFx::Value& arSelectedQuest)
{
    Scaleform::GFx::Value kValue;
    if ((arSelectedQuest.Type & 0x8f) != 0) {
        unsigned int uiFormID = 0;
        if (arSelectedQuest.GetMember("formID", &kValue)) uiFormID = kValue.GetUInt();
        unsigned int uiInstance = 0;
        if (arSelectedQuest.GetMember("instance", &kValue)) uiInstance = kValue.GetUInt();
        unsigned int uiType = 0;
        if (arSelectedQuest.GetMember("type", &kValue)) uiType = kValue.GetUInt();
        QuestMenuUtils::ToggleQuestActiveStatus(uiFormID, uiInstance, (QUEST_TYPE)uiType);
    }
}
}   // namespace ns_PipboyQuestMenu_ToggleQuestActiveStatus

// @f4 0x140b99990
namespace ns_lambda_cbe13d4c_operator_call {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_cbe13d4c_operator_call: notify the optional object, then report success.
int lambda_cbe13d4c_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace ns_lambda_cbe13d4c_operator_call

// @f4 0x140b999c0
namespace ns_lambda_cbe13d4c_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_cbe13d4c_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_lambda_cbe13d4c_helper_func_cdecl

// @f4 0x140b9a8a0
namespace ns_lambda_1e738269_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_1e738269_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_1e738269_operator_call

// @f4 0x140b9a920
namespace ns_lambda_ba192902_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ba192902_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_ba192902_operator_call

// @f4 0x140b9a9b0
namespace ns_lambda_af191df9_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_af191df9_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_af191df9_operator_call

// @f4 0x140b9a9d0
namespace ns_lambda_af191df9_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_af191df9_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, sink);
    return true;
}
}   // namespace ns_lambda_af191df9_helper_func_cdecl

// @f4 0x140b9aa20
namespace ns_lambda_4d2251e1_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4d2251e1_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4d2251e1_operator_call

// @f4 0x140b9aa70
namespace ns_lambda_4d2251e1_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4d2251e1_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4d2251e1_helper_func_cdecl

// @f4 0x140b9ac10
namespace ns_PipboyQuestData_ForEachObjective_lambda_bc6a57aa {
struct Args {
    int* first;
    int* second;
    void* third;
};

void PipboyQuestData_ForEachQuest_lambda_5156f750(void* self, Args* args);

void PipboyQuestData_ForEachObjective_lambda_bc6a57aa(void* self, int first, int second, void* third)
{
    Args args;
    args.first = &first;
    args.second = &second;
    args.third = third;
    PipboyQuestData_ForEachQuest_lambda_5156f750(self, &args);
}
}   // namespace ns_PipboyQuestData_ForEachObjective_lambda_bc6a57aa

// @f4 0x140b9ac50
namespace ns_PipboyQuestData_ForEachQuest_lambda_28924bb7 {
struct ObjectWithValue28
{
    char pad00[0x18];
    void** items;           // 0x18
};

uint32_t ReadValue28(const ObjectWithValue28* object) throw();

void lambda_28924bb7_operator_call(void* target, void* item) throw();

class Menu
{
public:
    void PipboyQuestData_ForEachQuest_lambda_28924bb7(void* target);

    char pad00[0xb0];
    ObjectWithValue28* list;    // 0xb0
};

void Menu::PipboyQuestData_ForEachQuest_lambda_28924bb7(void* target)
{
    for (uint32_t i = 0; i < ReadValue28(list); ++i)
        lambda_28924bb7_operator_call(target, list->items[i]);
}
}   // namespace ns_PipboyQuestData_ForEachQuest_lambda_28924bb7

// @f4 0x140b9aea0
namespace ns_PipboyObject_GetPrimitiveMember_int_PipboyQuestMenu {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x20];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_PipboyObject_GetPrimitiveMember_int_PipboyQuestMenu

// @f4 0x140b9af30
namespace ns_PipboyObject_GetPrimitiveMember_BSFixedString {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x20];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_PipboyObject_GetPrimitiveMember_BSFixedString

// @f4 0x140b9afc0
namespace ns_PipboyPrimitiveValue_BSFixedString_operator_cast_BSFixedString {
void BSFixedString_ctor_BSFixedString(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_BSFixedString_operator_cast_BSFixedString(char* arg0, char* arg1)
{
    BSFixedString_ctor_BSFixedString(arg1, (arg0 + 0x18));
    return arg1;
}
}   // namespace ns_PipboyPrimitiveValue_BSFixedString_operator_cast_BSFixedString

// @f4 0x140b9afe0
namespace ns_PipboyQuestMenu_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct PipboyValueChangedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPipboyValueChangedEvent@@@@)
template <>
class BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVPipboySubMenu@@)
class PipboySubMenu : public BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~PipboySubMenu() {}
};

// src: RTTI (.?AVPipboyQuestMenu@@)
class PipboyQuestMenu : public PipboySubMenu {
public:
    virtual ~PipboyQuestMenu() {}
};

// src: RTTI (slot 0 of PipboyQuestMenu's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyQuestMenu* object, unsigned int flags)
{
    object->PipboyQuestMenu::~PipboyQuestMenu();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PipboyQuestMenu_scalar_deleting_dtor

// @f4 0x142a88990
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyQuestMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyQuestMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyQuestMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyQuestMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyQuestMenu

// @f4 0x142a889c0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyQuestMenu {
// src: reasoned - static-init thunk: hands the object at BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock to BSReadWriteLock_ctor.
extern "C" char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyQuestMenu()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyQuestMenu

// @f4 0x142a889d0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_PipboyQuestMenu {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_PipboyQuestMenu

// @f4 0x142a88a20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PipboyQuestMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyQuestMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_PipboyQuestMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyQuestMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PipboyQuestMenu

// @f4 0x142a88a30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PipboyQuestMenu_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyQuestMenu_2();

void init_BSResource_StreamerTraits_MaxKeyValue_PipboyQuestMenu_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyQuestMenu_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PipboyQuestMenu_2

// @f4 0x142a88a40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PipboyQuestMenu_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyQuestMenu_3();

void init_BSResource_StreamerTraits_MaxKeyValue_PipboyQuestMenu_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyQuestMenu_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PipboyQuestMenu_3

// @f4 0x142a88a50
namespace ns_init_DEG_15_PipboyQuestMenu {
extern float DEG_1_PipboyQuestMenu;
extern float DEG_15_PipboyQuestMenu;

// Derives one global setting from another at startup.
void init_DEG_15_PipboyQuestMenu()
{
    DEG_15_PipboyQuestMenu = DEG_1_PipboyQuestMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_PipboyQuestMenu

// @f4 0x142a88a70
namespace ns_init_DEG_1_PipboyQuestMenu {
extern float DEG_TO_RAD_PipboyQuestMenu;
extern float DEG_1_PipboyQuestMenu;

void init_DEG_1_PipboyQuestMenu()
{
    DEG_1_PipboyQuestMenu = DEG_TO_RAD_PipboyQuestMenu;
}
}   // namespace ns_init_DEG_1_PipboyQuestMenu

// @f4 0x142a88a90
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PipboyQuestMenu {
extern unsigned char EmptyIdentifierSC_PipboyQuestMenu[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyQuestMenu()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_PipboyQuestMenu, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PipboyQuestMenu

// @f4 0x142a88aa0
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyQuestMenu {
extern float fHk2BSScaleSC_PipboyQuestMenu;
extern float fBS2HkScaleSC_PipboyQuestMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PipboyQuestMenu()
{
    fBS2HkScaleSC_PipboyQuestMenu = 1.0f / fHk2BSScaleSC_PipboyQuestMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyQuestMenu

// @f4 0x142a88ac0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyQuestMenu {
extern float DEG_15_PipboyQuestMenu;
extern float fMaxAngleToConsiderForwardC_PipboyQuestMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyQuestMenu()
{
    fMaxAngleToConsiderForwardC_PipboyQuestMenu = DEG_15_PipboyQuestMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyQuestMenu

// @f4 0x142a88ae0
namespace ns_init_Movement_Constants_fSmallAngleS_PipboyQuestMenu {
extern float DEG_1_PipboyQuestMenu;
extern float fSmallAngleS_PipboyQuestMenu;

void init_Movement_Constants_fSmallAngleS_PipboyQuestMenu()
{
    fSmallAngleS_PipboyQuestMenu = DEG_1_PipboyQuestMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboyQuestMenu

// @f4 0x142a88b00
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyQuestMenu {
extern float DEG_1_PipboyQuestMenu;
extern float fSmallAngleSpeedS_PipboyQuestMenu;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyQuestMenu()
{
    fSmallAngleSpeedS_PipboyQuestMenu = DEG_1_PipboyQuestMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyQuestMenu

// @f4 0x142a88b20
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyQuestMenu {
struct Scale3
{
    float x;
    float y;
    float z;
};

extern float fBS2HkScaleSC_PipboyQuestMenu;
extern Scale3 vBS2HkScaleSC_PipboyQuestMenu;

void init_bhkConvert_vBS2HkScaleSC_PipboyQuestMenu()
{
    const float scale = fBS2HkScaleSC_PipboyQuestMenu;
    vBS2HkScaleSC_PipboyQuestMenu.x = scale;
    vBS2HkScaleSC_PipboyQuestMenu.y = scale;
    vBS2HkScaleSC_PipboyQuestMenu.z = scale;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyQuestMenu

// @f4 0x142a88b50
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyQuestMenu {
extern float fHk2BSScaleSC_PipboyQuestMenu;
extern float vHk2BSScaleSC_PipboyQuestMenu;
extern float vHk2BSScaleSC_m128_f32_1_PipboyQuestMenu;
extern float vHk2BSScaleSC_m128_f32_2_PipboyQuestMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_PipboyQuestMenu()
{
    vHk2BSScaleSC_PipboyQuestMenu = fHk2BSScaleSC_PipboyQuestMenu;
    vHk2BSScaleSC_m128_f32_1_PipboyQuestMenu = fHk2BSScaleSC_PipboyQuestMenu;
    vHk2BSScaleSC_m128_f32_2_PipboyQuestMenu = fHk2BSScaleSC_PipboyQuestMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyQuestMenu

// @f4 0x142bcf450
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyQuestMenu {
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
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyQuestMenu()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyQuestMenu

// @f4 0x142bcf4b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyQuestMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyQuestMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyQuestMenu

// @f4 0x142bcf4c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyQuestMenu_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyQuestMenu_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyQuestMenu_2

// @f4 0x142bcf4d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyQuestMenu_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyQuestMenu_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyQuestMenu_3
