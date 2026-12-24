// Functions of shared/formcomponents/BGSOpenCloseForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "Setting.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "ENUM_FORM_ID.h"
#include <string.h>
#include <stddef.h>

// @f4 0x140142a40
namespace ns_BGSOpenCloseForm_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSOpenCloseForm_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSOpenCloseForm_lambda_3917b636_operator_call

// @f4 0x140142a90
namespace ns_BGSOpenCloseForm_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSOpenCloseForm_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSOpenCloseForm_lambda_4b841932_operator_call

// @f4 0x140142ae0
namespace ns_BGSOpenCloseForm_GetAsOpenCloseForm {
// Stand-ins for the owning class and for the block it hands out. Only the
// offsets the code reaches are known, so the members are placed by padding.

struct VariantBlock
{
    unsigned char storage[0x28];
};

struct VariantOwner
{
    unsigned char pad00[0x1a];
    unsigned char kind;           // 0x1a: selects which block applies
    unsigned char pad1b[0xc8 - 0x1b];
    VariantBlock first;           // 0xc8
    VariantBlock second;          // 0xf0
    unsigned char pad118[0x120 - 0x118];
    VariantBlock third;           // 0x120
};

bool BGSOpenCloseForm_IsOpenCloseForm(VariantOwner* owner);

VariantBlock* BGSOpenCloseForm_GetAsOpenCloseForm(VariantOwner* owner)
{
    VariantBlock* result = 0;

    if (owner != 0 && BGSOpenCloseForm_IsOpenCloseForm(owner)) {
        switch (owner->kind) {
        case 0x1b:
        case 0x20:
        case 0x2a:
        case 0x37:
            result = &owner->first;
            break;
        case 0x1f:
            result = &owner->second;
            break;
        case 0x22:
            result = &owner->third;
            break;
        default:
            break;
        }
    }

    return result;
}
}   // namespace ns_BGSOpenCloseForm_GetAsOpenCloseForm

// @f4 0x140142ba0
namespace ns_BGSOpenCloseForm_IsOpenCloseForm {
// addr: 0x140142ba0
// src: FUN

struct Object_140142ba0
{
    char pad00[0x1a];
    uint8_t type; // 0x1a
};

bool BGSOpenCloseForm_IsOpenCloseForm(Object_140142ba0* obj)
{
    bool result = false;
    if (obj)
    {
        switch (obj->type)
        {
        case 0x1b:
        case 0x1f:
        case 0x20:
        case 0x22:
        case 0x2a:
        case 0x37:
            result = true;
            break;
        case 0x1c:
        case 0x29:
            goto done;
        }
    }
done:
    return result;
}
}   // namespace ns_BGSOpenCloseForm_IsOpenCloseForm

// @f4 0x140142c10
namespace ns_BGSOpenCloseForm_HandleActivate {
// Plays the draw or sheathe change for an actor: uses the two named nodes of
// the 3D when they exist, otherwise falls back to the graph and handle path.

struct ItemForm
{
    uint64_t unk00[3];
    uint16_t unk18;
    uint8_t  formType;           // +0x1a
};

struct ActorBase
{
    uint64_t unk00[3];
    uint16_t unk18;
    uint8_t  formType;           // +0x1a
    uint8_t  unk1b;
    uint32_t unk1c;
    uint64_t unk20[34];
    uint8_t  flags;              // +0x130
};

struct ActorRace
{
    uint64_t unk00[8];
    uint32_t unk40;
    uint8_t  type;               // +0x44
};

struct ActorProcess
{
    uint64_t unk00[4];
    uint8_t  flags;              // +0x20

    bool IsFlagged() const { return (flags & 1) != 0; }
};

struct NamedNode
{
    uint64_t unk00[13];
    int32_t  state;              // +0x68
};

struct HandleRef
{
    virtual void Unk00();
    virtual void DeleteThis() throw();
    long     refCount;           // +0x08 of this part

    void DecRef() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct RefObject
{
    uint64_t  unk00[4];
    HandleRef handleRef;         // +0x20
};

class DrawHandler
{
public:
    virtual void Unk00();
    virtual void OnDraw(void* actor, ItemForm* item, bool instant);      // +0x08
    virtual void OnSheathe(void* actor, ItemForm* item, bool instant);   // +0x10
    virtual void OnDrawDone(void* actor, ItemForm* item);                // +0x18
    virtual void OnSheatheDone(void* actor, ItemForm* item);             // +0x20
};

class DrawActor
{
public:
    virtual void V000(); virtual void V001(); virtual void V002(); virtual void V003(); virtual void V004();
    virtual void V005(); virtual void V006(); virtual void V007(); virtual void V008(); virtual void V009();
    virtual void V010(); virtual void V011(); virtual void V012(); virtual void SetFlags(uint32_t flags); virtual void V014();
    virtual void V015(); virtual void V016(); virtual void V017(); virtual void V018(); virtual void V019();
    virtual void V020(); virtual void V021(); virtual void V022(); virtual void V023(); virtual void V024();
    virtual void V025(); virtual void V026(); virtual void V027(); virtual void V028(); virtual void V029();
    virtual void V030(); virtual void V031(); virtual void V032(); virtual void V033(); virtual void V034();
    virtual void V035(); virtual void V036(); virtual void V037(); virtual void V038(); virtual void V039();
    virtual void V040(); virtual void V041(); virtual void V042(); virtual void V043(); virtual void V044();
    virtual void V045(); virtual void V046(); virtual void V047(); virtual void V048(); virtual void V049();
    virtual void V050(); virtual void V051(); virtual void V052(); virtual void V053(); virtual void V054();
    virtual void V055(); virtual void V056(); virtual void V057(); virtual void V058(); virtual void V059();
    virtual void V060(); virtual void V061(); virtual void V062(); virtual void V063(); virtual void V064();
    virtual void V065(); virtual void V066(); virtual void V067(); virtual void V068(); virtual void V069();
    virtual void V070(); virtual void V071(); virtual void V072(); virtual void V073(); virtual void V074();
    virtual void V075(); virtual void V076(); virtual void V077(); virtual void V078(); virtual void V079();
    virtual void V080(); virtual void V081(); virtual void V082(); virtual void V083(); virtual void V084();
    virtual void V085(); virtual void V086(); virtual void V087(); virtual void V088(); virtual void V089();
    virtual void V090(); virtual void V091(); virtual void V092(); virtual void V093(); virtual void V094();
    virtual void V095(); virtual void V096(); virtual void V097(); virtual void V098(); virtual void V099();
    virtual void V100(); virtual void V101(); virtual void V102(); virtual void V103(); virtual void V104();
    virtual void V105(); virtual void V106(); virtual void V107(); virtual void V108(); virtual void V109();
    virtual void V110(); virtual void V111(); virtual void V112(); virtual void V113(); virtual void V114();
    virtual void V115(); virtual void V116(); virtual void V117(); virtual void V118(); virtual void V119();
    virtual void V120(); virtual void V121(); virtual void V122(); virtual void V123(); virtual void V124();
    virtual void V125(); virtual void V126(); virtual void V127(); virtual void V128(); virtual void V129();
    virtual void V130(); virtual void V131(); virtual void V132(); virtual void V133(); virtual void V134();
    virtual void V135(); virtual void V136(); virtual void V137(); virtual void V138(); virtual void V139();
    virtual void* Get3D();       // +0x460

    void BGSOpenCloseForm_HandleActivate(ItemForm* item);
    bool HasFlaggedProcess() const
    {
        if (process)
            return process->IsFlagged();
        return false;
    }

    uint64_t      unk08[8];
    uint8_t       graph[0x70];   // +0x48
    ActorRace*    race;          // +0xb8
    uint64_t      unkc0[4];
    ActorBase*    base;          // +0xe0
    uint64_t      unke8;
    ActorProcess* process;       // +0xf0
    uint64_t      unkf8;
    void*         handles;       // +0x100
};

uint32_t     BGSOpenCloseForm_GetOpenState(DrawActor* actor);
DrawHandler* BGSOpenCloseForm_GetAsOpenCloseForm(ActorBase* base);
void*        NiControllerManager_GetNiControllerManager(void* root);
NamedNode*   NiControllerManager_GetSequenceByName(void* root, void* name);
void         TESObjectREFR_SetAction(DrawActor* actor, uint32_t mode);
void         TESObjectREFR_ClearAction(DrawActor* actor, uint32_t mode);
void*        TESObjectREFR_GetTeleport(DrawActor* actor);
void         TaskQueueInterface_QueueHavokRemove(void* manager, void* root);
void         PlayOpenCloseAnimHelper(DrawActor* actor, void* root, NamedNode* first, NamedNode* second, bool instant);
uint32_t*    TESObjectREFR_GetHandle(void* form, uint32_t* handle) throw();
void         ExtraDataList_SetOpenCloseActivateRef(void* handles, uint32_t* handle);
void         ExtraDataList_GetOpenCloseActivateRef(void* handles, uint32_t* handle);
bool         IAnimationGraphManagerHolder_HasAnimationGraphManager(void* graph);
bool         AttemptOpenCloseAnimation(DrawActor* actor, bool draw);
bool         Workshop_IsWorkshopItem(DrawActor* actor);
void         BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(uint32_t* handle, RefObject** out) throw();
void         BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(uint32_t* handle, RefObject** out) throw();
void         TESObjectREFR_Events_SendOpenCloseEvent(RefObject** target, RefObject** source, bool draw) throw();
extern uint8_t  FixedStrings_strOpenString;
extern uint8_t  FixedStrings_strCloseString;
extern bool     bAnimateDoorPhysics_uValue_str;
extern void*    pPlayer_2;
extern void*    TaskQueueInterface_pInstance;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct RefPtr
{
    RefObject* ptr;

    RefPtr() : ptr(0) {}
    ~RefPtr() throw()
    {
        if (ptr)
            ptr->handleRef.DecRef();
    }
};

void DrawActor::BGSOpenCloseForm_HandleActivate(ItemForm* item)
{
    if (!this)
        return;
    bool draw = false;
    uint32_t state = BGSOpenCloseForm_GetOpenState(this);
    if (state == 3 || state == 4)
        draw = true;
    DrawHandler* handler = BGSOpenCloseForm_GetAsOpenCloseForm(base);
    void* root = NiControllerManager_GetNiControllerManager(Get3D());
    if (root) {
        NamedNode* nodeA = NiControllerManager_GetSequenceByName(root, &FixedStrings_strOpenString);
        NamedNode* nodeB = NiControllerManager_GetSequenceByName(root, &FixedStrings_strCloseString);
        if (nodeA && nodeB) {
            if (nodeA->state == 1 || nodeB->state == 1)
                return;
            bool instant = !(race && race->type == 8);
            NamedNode* first;
            NamedNode* second;
            if (draw) {
                first = nodeA;
                second = nodeB;
                TESObjectREFR_SetAction(this, 4);
                if (handler)
                    handler->OnDraw(this, item, instant);
            } else {
                first = nodeB;
                second = nodeA;
                TESObjectREFR_ClearAction(this, 4);
                if (handler)
                    handler->OnSheathe(this, item, instant);
            }
            if (!bAnimateDoorPhysics_uValue_str && item) {
                ItemForm* weapon = item->formType == 0x41 ? item : 0;
                if (weapon && item != pPlayer_2 && Get3D() && !instant && HasFlaggedProcess()) {
                    if (base->formType != 0x20 || (!(base->flags & 0x10) && !TESObjectREFR_GetTeleport(this)))
                        TaskQueueInterface_QueueHavokRemove(TaskQueueInterface_pInstance, Get3D());
                }
            }
            PlayOpenCloseAnimHelper(this, root, first, second, instant);
            if (item && !instant) {
                void* list = handles;
                uint32_t handle;
                ExtraDataList_SetOpenCloseActivateRef(list, TESObjectREFR_GetHandle(item, &handle));
            }
            SetFlags(0x80000000);
            if (!instant)
                return;
            if (handler) {
                if (draw)
                    handler->OnDrawDone(this, item);
                else
                    handler->OnSheatheDone(this, item);
            }
            return;
        }
    }
    if (IAnimationGraphManagerHolder_HasAnimationGraphManager(graph)) {
        if (item) {
            void* list = handles;
            uint32_t handle;
            ExtraDataList_SetOpenCloseActivateRef(list, TESObjectREFR_GetHandle(item, &handle));
        }
        if (AttemptOpenCloseAnimation(this, draw)) {
            if (draw) {
                TESObjectREFR_SetAction(this, 4);
                if (handler)
                    handler->OnDraw(this, item, false);
            } else {
                TESObjectREFR_ClearAction(this, 4);
                if (handler)
                    handler->OnSheathe(this, item, false);
            }
            return;
        }
        uint32_t none = BSUntypedPointerHandle_21_5_hNull;
        ExtraDataList_SetOpenCloseActivateRef(handles, &none);
    }
    if (draw)
        TESObjectREFR_SetAction(this, 4);
    else
        TESObjectREFR_ClearAction(this, 4);
    if (Workshop_IsWorkshopItem(this)) {
        uint32_t targetHandle;
        ExtraDataList_GetOpenCloseActivateRef(handles, &targetHandle);
        RefPtr target;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&targetHandle, &target.ptr);
        uint32_t selfHandle;
        uint32_t* selfPtr = TESObjectREFR_GetHandle(this, &selfHandle);
        RefPtr self;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(selfPtr, &self.ptr);
        TESObjectREFR_Events_SendOpenCloseEvent(&self.ptr, &target.ptr, draw);
    }
    if (handler) {
        if (draw)
            handler->OnDrawDone(this, item);
        else
            handler->OnSheatheDone(this, item);
    }
}
}   // namespace ns_BGSOpenCloseForm_HandleActivate

// @f4 0x140143020
namespace ns_BGSOpenCloseForm_HandleAnimEnd_NiControllerSequence {
// Callees, named by their image address.
const char* BSFixedString_QString(const void* field);
void BGSOpenCloseForm_HandleAnimEndHavok(void* self, void* other);
void BGSOpenCloseForm_HandleAnimEnd_bool(void* self, bool open);

// Compares the text of a field of `other` against "Open" and "Close"; when either matches, notifies `self`
// and passes whether the text was "Open".
void BGSOpenCloseForm_HandleAnimEnd_NiControllerSequence(void* self, void* other) {
    if (self == NULL || other == NULL) {
        return;
    }

    const char* text = BSFixedString_QString(static_cast<char*>(other) + 0x10);
    bool isOpen = strcmp(text, "Open") == 0;
    if (!isOpen && strcmp(BSFixedString_QString(static_cast<char*>(other) + 0x10), "Close") != 0) {
        return;
    }

    BGSOpenCloseForm_HandleAnimEndHavok(self, other);
    BGSOpenCloseForm_HandleAnimEnd_bool(self, isOpen);
}
}   // namespace ns_BGSOpenCloseForm_HandleAnimEnd_NiControllerSequence

// @f4 0x1401433d0
namespace ns_BGSOpenCloseForm_HandleAnimEndHavok {
class NiAVObject;
class bhkWorld;
enum BIPED_PART;

class BSFixedString {
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    void* pData;
};

// Names of the sequences that end an open or a close animation.
extern BSFixedString FixedStrings_strOpenString;
extern BSFixedString FixedStrings_strCloseString;

extern SettingT<INISettingCollection> bAnimateDoorPhysics;

class TaskQueueInterface {
public:
    void QueueHavokAdd(NiAVObject* __restrict apObject, bhkWorld* apWorld, unsigned int auiFlags, BIPED_PART aePart);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;

struct LOADED_REF_DATA {
    bool HasHavok() const { return (ucFlags & 1) != 0; }

    uint64_t unk00[4];
    uint8_t ucFlags;
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual NiAVObject* Get3D() const;

    bool HasLoadedHavok() const { return pLoadedData ? (bool)(pLoadedData->ucFlags & 1) : false; }

    uint64_t unk08[29];
    LOADED_REF_DATA* pLoadedData;
};

class NiControllerSequence {
public:
    uint64_t unk00[2];
    BSFixedString m_kName;
};

class BGSOpenCloseForm {
public:
    static bool HandleAnimEndHavok(TESObjectREFR* apAnimRef, NiControllerSequence* apEndSeq);
};

// src: PC_PDB_2019 0x1401433d0
bool BGSOpenCloseForm::HandleAnimEndHavok(TESObjectREFR* apAnimRef, NiControllerSequence* apEndSeq)
{
  bool bResult = false;
  if (apAnimRef && apEndSeq) {
    bResult = apEndSeq->m_kName == FixedStrings_strOpenString || apEndSeq->m_kName == FixedStrings_strCloseString;
    if (!bAnimateDoorPhysics.uValue.b && bResult) {
      NiAVObject* p3D = apAnimRef->Get3D();
      if (p3D && apAnimRef->HasLoadedHavok()) {
        TaskQueueInterface_pInstance->QueueHavokAdd(p3D, 0, 0, static_cast<BIPED_PART>(0x20));
      }
    }
  }
  return bResult;
}
}   // namespace ns_BGSOpenCloseForm_HandleAnimEndHavok

// @f4 0x140143470
namespace ns_BGSOpenCloseForm_IsOpenCloseEvent {
class BSFixedString
{
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }
private:
    const char* data;
};

extern "C" BSFixedString FixedStrings_strOpenString, FixedStrings_strCloseString, sOpenEvent, sCloseEvent;

class BGSOpenCloseForm
{
public:
    static bool IsOpenCloseEvent(const BSFixedString& event, bool& open);
};

// src: PC_PDB_2019 0x140143470
bool BGSOpenCloseForm::IsOpenCloseEvent(const BSFixedString& event, bool& open)
{
    bool recognized = false;
    if (event == FixedStrings_strOpenString || event == FixedStrings_strCloseString || event == sOpenEvent || event == sCloseEvent) {
        recognized = true;
        open = event == FixedStrings_strOpenString || event == sOpenEvent;
    }
    return recognized;
}
}   // namespace ns_BGSOpenCloseForm_IsOpenCloseEvent

// @f4 0x1401434c0
namespace ns_BGSOpenCloseForm_HasOnlyOpenCloseAnims {
class TESForm;
struct NiObjectNET {};
class NiAVObject : public NiObjectNET {};

class BSFixedString {
public:
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }

private:
    const char* data;
};

// src: reasoned (open, close and idle controller sequence names)
extern "C" BSFixedString FixedStrings_strOpenString, FixedStrings_strCloseString, OpenCloseStringSC;

class NiControllerSequence {
public:
    const BSFixedString& GetName() const { return name; }

private:
    unsigned char objectData[0x10];
    BSFixedString name;
};

template <class T>
class NiPointer {
public:
    T* get() const { return object; }

private:
    T* object;
};

template <class T>
class NiTObjectArray {
public:
    unsigned short GetSize() const { return size; }
    const T& GetAt(unsigned int index) const { return elements[index]; }

private:
    const void* vtable;
    T* elements;
    unsigned short capacity;
    unsigned short size;
    unsigned short effectiveSize;
    unsigned short growBy;
};

class NiControllerManager {
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* object);
    const NiTObjectArray<NiPointer<NiControllerSequence>>& GetSequences() const { return sequences; }

private:
    unsigned char controllerData[0x48];
    NiTObjectArray<NiPointer<NiControllerSequence>> sequences;
};

class TESObjectREFR {
public:
    NiAVObject* Get3D() const { return vtable->get3D(this); }
    static bool HasTimeControllers(NiAVObject* object, bool checkChildren);
    TESForm* GetBaseObject() const { return baseObject; }

private:
    struct VTable {
        void* precedingMethods[0x460 / sizeof(void*)];
        NiAVObject* (*get3D)(const TESObjectREFR*);
    };
    const VTable* vtable;
    unsigned char referenceData[0xd8];
    TESForm* baseObject;
};

class BGSOpenCloseForm {
public:
    static bool IsOpenCloseForm(TESForm* form);
    static bool HasOnlyOpenCloseAnims(TESObjectREFR* reference);
};

// src: PC_PDB_2019 0x1401434c0
bool BGSOpenCloseForm::HasOnlyOpenCloseAnims(TESObjectREFR* reference)
{
    bool valid = false;
    if (reference && IsOpenCloseForm(reference->GetBaseObject())) {
        NiControllerManager* manager = NiControllerManager::GetNiControllerManager(reference->Get3D());
        if (manager) {
            const auto& sequences = manager->GetSequences();
            const unsigned int count = sequences.GetSize();
            if (count < 4) {
                valid = true;
                for (unsigned int i = 0; i < count && valid; ++i) {
                    const BSFixedString idleName = OpenCloseStringSC;
                    const BSFixedString openName = FixedStrings_strOpenString;
                    const BSFixedString closeName = FixedStrings_strCloseString;
                    NiControllerSequence* sequence = sequences.GetAt(i).get();
                    if (sequence) {
                        const BSFixedString& name = sequence->GetName();
                        valid = name == openName || name == closeName || name == idleName;
                    } else {
                        valid = false;
                    }
                }
                if (valid)
                    valid = !TESObjectREFR::HasTimeControllers(reference->Get3D(), true);
            }
        }
    }
    return valid;
}
}   // namespace ns_BGSOpenCloseForm_HasOnlyOpenCloseAnims

// @f4 0x140143720
namespace ns_BGSOpenCloseForm_SetOpenState {
class BSFixedString;
class ExtraDataList;
class NiAVObject;
class NiControllerManager;
class NiControllerSequence;
class NiObjectNET;
class NiTransform;
class NiUpdateData;
class TESForm;
class TESObjectREFR;
extern bool BGSOpenCloseForm_IsOpenCloseForm(class TESForm * apForm);
extern bool ExtraDataList_HasExtra(ExtraDataList const *self, unsigned char acType);
extern bool ExtraDataList_GetAttachNodeInitialTransform(ExtraDataList const *self, class NiTransform & arOutTrans);
extern class NiAVObject * BSUtilities_GetObjectByName(class NiAVObject * apScene, class BSFixedString const & aName, bool bTestScenegraph, bool abDefer);
extern void NiAVObject_Update(NiAVObject *self, class NiUpdateData & arData);
extern void ExtraDataList_SetAttachNodeInitialTransform(ExtraDataList *self, class NiTransform const & arTrans);
extern class NiControllerManager * NiControllerManager_GetNiControllerManager(class NiObjectNET const * apObject);
extern class NiControllerSequence * NiControllerManager_GetSequenceByName(NiControllerManager *self, class BSFixedString const & kName);
extern void BGSOpenCloseForm_DoSetOpenState(class TESObjectREFR * apRef, bool abOpen, bool abSnap);
extern void QueueStateChange(class TESObjectREFR & arRef, bool abOpening, bool abSnap);

class NiPoint4 {
public:
    float x, y, z, w;
    void Set(float a, float b, float c, float d) { x = a; y = b; z = c; w = d; }
    NiPoint4& operator=(const NiPoint4& rhs) {
        Set(rhs.x, rhs.y, rhs.z, rhs.w);
        return *this;
    }
};
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x; y = rhs.y; z = rhs.z;
        return *this;
    }
};
class __declspec(align(16)) NiTransform {
public:
    NiPoint4 m_Rotate[3];
    NiPoint3 m_Translate;
    float m_fScale;
    NiTransform() : m_fScale(1.0f) {}
};
class NiObjectNET {};
class NiAVObject : public NiObjectNET {
public:
    char header[0x70];
    NiTransform m_kLocal;
};
class NiUpdateData {
public:
    float time;
    void* camera;
    unsigned flags, renderObjects, fadeNodeDepth;
    NiUpdateData() : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};
struct RefVTable {
    void* earlier[140];
    NiAVObject* (*Get3D)(TESObjectREFR*);
};
class TESObjectREFR {
public:
    RefVTable* vtable;
    char formHeader[0x10];
    unsigned short inGameFormFlags;
    bool TestInGameFlag(unsigned bit) const { return static_cast<unsigned char>(inGameFormFlags >> bit) & 1; }
    char refData[0xc6];
    TESForm* pObjectReference;
    char refState[0x18];
    ExtraDataList* pExtra;
    NiAVObject* Get3D() { return vtable->Get3D(this); }
};
extern BSFixedString FixedStrings_strRefAttachNode, FixedStrings_strOpenString, FixedStrings_strCloseString;
extern __declspec(thread) TESObjectREFR* TESObjectREFR_pBackgroundLoadingRef;
class BGSOpenCloseForm {
public:
    static bool SetOpenState(TESObjectREFR*, bool, bool);
};
// src: PC_PDB_2019 0x140143720
bool BGSOpenCloseForm::SetOpenState(TESObjectREFR* apRef, bool abOpen, bool abSnap) {
    bool result = false;
    if (apRef && BGSOpenCloseForm_IsOpenCloseForm(apRef->pObjectReference)) {
        if (apRef->Get3D() && apRef->TestInGameFlag(2) && ExtraDataList_HasExtra(apRef->pExtra, 0xad)) {
            NiTransform initialtransform;
            if (!ExtraDataList_GetAttachNodeInitialTransform(apRef->pExtra, initialtransform)) {
                NiAVObject* node = BSUtilities_GetObjectByName(apRef->Get3D(), FixedStrings_strRefAttachNode, true, true);
                if (node) {
                    NiUpdateData ud;
                    NiAVObject_Update(apRef->Get3D(), ud);
                    initialtransform = node->m_kLocal;
                    ExtraDataList_SetAttachNodeInitialTransform(apRef->pExtra, initialtransform);
                }
            }
        }
        NiControllerManager* manager = NiControllerManager_GetNiControllerManager(apRef->Get3D());
        if (manager)
            result = NiControllerManager_GetSequenceByName(manager, FixedStrings_strOpenString) || NiControllerManager_GetSequenceByName(manager, FixedStrings_strCloseString);
        if (result && apRef != TESObjectREFR_pBackgroundLoadingRef)
            QueueStateChange(*apRef, abOpen, abSnap);
        else
            BGSOpenCloseForm_DoSetOpenState(apRef, abOpen, abSnap);
    }
    return result;
}
}   // namespace ns_BGSOpenCloseForm_SetOpenState

// @f4 0x1401439b0
namespace ns_BGSOpenCloseForm_GetOpenState {
extern "C" bool BGSOpenCloseForm_IsOpenCloseForm(void* self);
extern "C" bool GetQueuedState(void* self, uint32_t* out);
extern "C" bool TESObjectREFR_GetAction(void* self, uint32_t a);
extern "C" void* NiControllerManager_GetNiControllerManager(void* self);
extern "C" void* NiControllerManager_GetSequenceByName(void* owner, const uint64_t* key);
extern "C" uint64_t FixedStrings_strOpenString;
extern "C" uint64_t FixedStrings_strCloseString;

struct Cls {
    uint8_t unk00[0xe0];
    void* unk_e0;
};

struct Cls_vtbl {
    uint8_t unk00[0x460];
    void* (*unk460)(void*);
};

struct Result {
    uint8_t unk00[0x68];
    uint32_t unk68;
};

extern "C" uint32_t BGSOpenCloseForm_GetOpenState(Cls* self)
{
    uint32_t local = 0;
    if (self != nullptr) {
        if (BGSOpenCloseForm_IsOpenCloseForm(self->unk_e0)) {
            if (!GetQueuedState(self, &local)) {
                uint32_t ebp = 4;
                bool b = TESObjectREFR_GetAction(self, ebp);
                uint32_t ebx = b ? 1 : 3;

                Cls_vtbl* vtbl = *reinterpret_cast<Cls_vtbl**>(self);
                void* r = vtbl->unk460(self);
                void* rsi = NiControllerManager_GetNiControllerManager(r);
                if (rsi != nullptr) {
                    Result* rdi = static_cast<Result*>(NiControllerManager_GetSequenceByName(rsi, &FixedStrings_strOpenString));
                    Result* rax = static_cast<Result*>(NiControllerManager_GetSequenceByName(rsi, &FixedStrings_strCloseString));
                    if (rdi != nullptr && rax != nullptr) {
                        if (rdi->unk68 == 1U) {
                            return ebp - 2;
                        }
                        if (rax->unk68 == 1U) {
                            ebx = ebp;
                        }
                    }
                }
                return ebx;
            }
            return local;
        }
    }
    return 0;
}
}   // namespace ns_BGSOpenCloseForm_GetOpenState

// @f4 0x140143ab0
namespace ns_BGSOpenCloseForm_SnapHavokTo3D {
struct Target
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct Request
{
    float value;
    void* first;
    void* second;
    uint32_t flags;
};

class Owner
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v00a();
    virtual void v00b();
    virtual void v00c();
    virtual void v00d();
    virtual void v00e();
    virtual void v00f();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v01a();
    virtual void v01b();
    virtual void v01c();
    virtual void v01d();
    virtual void v01e();
    virtual void v01f();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v02a();
    virtual void v02b();
    virtual void v02c();
    virtual void v02d();
    virtual void v02e();
    virtual void v02f();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v03a();
    virtual void v03b();
    virtual void v03c();
    virtual void v03d();
    virtual void v03e();
    virtual void v03f();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v04a();
    virtual void v04b();
    virtual void v04c();
    virtual void v04d();
    virtual void v04e();
    virtual void v04f();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v05a();
    virtual void v05b();
    virtual void v05c();
    virtual void v05d();
    virtual void v05e();
    virtual void v05f();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v06a();
    virtual void v06b();
    virtual void v06c();
    virtual void v06d();
    virtual void v06e();
    virtual void v06f();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v07a();
    virtual void v07b();
    virtual void v07c();
    virtual void v07d();
    virtual void v07e();
    virtual void v07f();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v08a();
    virtual void v08b();
    virtual Target* GetTarget();     // 0x460
    void BGSOpenCloseForm_SnapHavokTo3D();
};

void ProcessForwardableRequest(void*, void*);

void Owner::BGSOpenCloseForm_SnapHavokTo3D()
{
    Target* t = GetTarget();
    if (t)
    {
        _InterlockedIncrement(&t->count);
        {
            Request request = {0.0f, 0, 0, 0};
            ProcessForwardableRequest(t, &request);
        }
        if (_InterlockedDecrement(&t->count) == 0)
            t->DeleteThis();
    }
}
}   // namespace ns_BGSOpenCloseForm_SnapHavokTo3D

// @f4 0x140143b20
namespace ns_BGSOpenCloseForm_IsAnimating {
// src: PC_PDB_2019 0x140143b20

class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

extern "C" {
    extern BSFixedString FixedStrings_strOpenString;
    extern BSFixedString FixedStrings_strCloseString;
}

class NiObjectNET : public NiRefObject {
public:
    BSFixedString m_kName;
    void* m_spControllers;
};

class NiAVObject : public NiObjectNET {};

class NiControllerManager;

class NiControllerSequence : public NiRefObject {
public:
    BSFixedString m_kName;
    uint32_t m_uiArraySize;
    uint32_t m_uiArrayGrowBy;
    void* m_pkInterpArray;
    void* m_pkIDTagArray;
    float m_fSeqWeight;
    void* m_spTextKeys;
    uint32_t m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    int m_eState;
};

class NiControllerManager : public NiRefObject {
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
    NiControllerSequence* GetSequenceByName(const BSFixedString& arName);
};

class TESBoundObject : public TESForm {};

class BSHandleRefObject : public NiRefObject {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
    struct Event;
}

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class T>
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*> pSinksA;
    BSTArray<BSTEventSink<T>*> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*> pPendingUnregistersA;
    uint8_t cNotifying;
};

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR
    : public TESForm
    , public BSHandleRefObject
    , public BSTEventSink<BSActiveGraphIfInactiveEvent>
    , public BSTEventSink<BSAnimationGraphEvent>
    , public BSTEventSink<BGSInventoryListEvent::Event>
    , public IAnimationGraphManagerHolder
    , public IKeywordFormBase
    , public ActorValueOwner
    , public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual NiAVObject* Get3D() const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
    static bool IsAnimating(const TESObjectREFR& aRef);
};

bool BGSOpenCloseForm::IsAnimating(const TESObjectREFR& aRef) {
    bool bAnimating = false;
    TESForm* pForm = aRef.data.pObjectReference;
    bool bSupported = false;
    if (pForm) {
        switch (pForm->cFormType) {
        case 0x1b:
        case 0x1f:
        case 0x20:
        case 0x22:
        case 0x2a:
        case 0x37:
            bSupported = true;
            break;
        case 0x1c:
        case 0x29:
            bSupported = false;
            break;
        }
    }
    if (bSupported) {
        NiControllerManager* pMgr = NiControllerManager::GetNiControllerManager(aRef.Get3D());
        if (pMgr) {
            NiControllerSequence* pOpen = pMgr->GetSequenceByName(FixedStrings_strOpenString);
            NiControllerSequence* pClose = pMgr->GetSequenceByName(FixedStrings_strCloseString);
            if (pOpen && pClose) {
                bAnimating = (pOpen->m_eState == 1 || pClose->m_eState == 1);
            }
        }
    }
    return bAnimating;
}
}   // namespace ns_BGSOpenCloseForm_IsAnimating

// @f4 0x140143f60
#pragma push_macro("real_3f800000")
#pragma push_macro("bAnimateDoorPhysics_uValue_str")
#pragma push_macro("TaskQueueInterface_pInstance")
namespace ns_PlayOpenCloseAnimHelper {
extern __declspec(thread) uint32_t etMemContextS;
extern char float_constants_1_at_10[];
#define real_3f800000 (*(float*)(float_constants_1_at_10 + 0x10))
extern char DefaultRotationSpeedMultS_z_BGSOpenCloseForm[];
#define bAnimateDoorPhysics_uValue_str (*(uint8_t*)(DefaultRotationSpeedMultS_z_BGSOpenCloseForm + 0x10))
extern char pSJobList[];
#define TaskQueueInterface_pInstance (*(void**)(pSJobList + 0x10))

struct FlagHolder;
struct Controller;

void ExtraDataList_SetRagDollData(void* list, void* reference);
bool NiControllerSequence_Activate(Controller* seq, char a, bool b, float c, float d, Controller* e, bool f);
void NiAVObject_Update(void* first, void* second);
const char* BSFixedString_QString(const void* str);
void TESObjectREFR_SetLastFinishedSequence(void* reference, const char* name);
void TaskQueueInterface_QueueHavokAdd(void* queue, void* node, void* world, uint32_t count, uint32_t part);
void bhkNPCollisionObject_ResetSim(void* node, bool reset);
void TESObjectCELL_QueueAnimatedRefOperation(void* reference, bool b);

struct FlagHolder {
    uint8_t unk00[0x20];
    uint8_t flag;
};

struct Flags {
    uint8_t unk00[0x10];
    uint16_t flags;
};

struct AllocationContextScope {
    uint32_t previous;

    void Enter(uint32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

struct ControllerVtable {
    virtual void unk00(); virtual void unk08(); virtual void unk10(); virtual void unk18();
    virtual void unk20(); virtual void unk28(); virtual void unk30(); virtual void unk38();
    virtual void unk40(); virtual void unk48(); virtual void unk50(); virtual void unk58();
    virtual void unk60(); virtual void unk68(); virtual void unk70(); virtual void unk78();
    virtual void unk80(); virtual void unk88(); virtual void unk90(); virtual void unk98();
    virtual void unka0(); virtual void unka8(); virtual void unkb0(); virtual void unkb8();
    virtual void unkc0(); virtual void unkc8(); virtual void unkd0(); virtual void unkd8();
    virtual void unke0(); virtual void unke8(); virtual void unkf0(); virtual void unkf8();
    virtual void unk100(); virtual void unk108(); virtual void unk110(); virtual void unk118();
    virtual void unk120(); virtual void unk128(); virtual void unk130(); virtual void unk138();
    virtual void unk140(float a, bool b);
};

struct Controller : ControllerVtable {
    uint64_t unk08;
    uint64_t name;
    uint8_t unk18[0x30];
    float unk48;
    uint8_t unk4c[0x20];
    float unk6c;
};

struct ReferenceVtable {
    virtual void unk00(); virtual void unk08(); virtual void unk10(); virtual void unk18();
    virtual void unk20(); virtual void unk28(); virtual void unk30(); virtual void unk38();
    virtual void unk40(); virtual void unk48(); virtual void unk50(); virtual void unk58();
    virtual void unk60(); virtual void unk68(); virtual void unk70(); virtual void unk78();
    virtual void unk80(); virtual void unk88(); virtual void unk90(); virtual void unk98();
    virtual void unka0(); virtual void unka8(); virtual void unkb0(); virtual void unkb8();
    virtual void unkc0(); virtual void unkc8(); virtual void unkd0(); virtual void unkd8();
    virtual void unke0(); virtual void unke8(); virtual void unkf0(); virtual void unkf8();
    virtual void unk100(); virtual void unk108(); virtual void unk110(); virtual void unk118();
    virtual void unk120(); virtual void unk128(); virtual void unk130(); virtual void unk138();
    virtual void unk140(); virtual void unk148(); virtual void unk150(); virtual void unk158();
    virtual void unk160(); virtual void unk168(); virtual void unk170(); virtual void unk178();
    virtual void unk180(); virtual void unk188(); virtual void unk190(); virtual void unk198();
    virtual void unk1a0(); virtual void unk1a8(); virtual void unk1b0(); virtual void unk1b8();
    virtual void unk1c0(); virtual void unk1c8(); virtual void unk1d0(); virtual void unk1d8();
    virtual void unk1e0(); virtual void unk1e8(); virtual void unk1f0(); virtual void unk1f8();
    virtual void unk200(); virtual void unk208(); virtual void unk210(); virtual void unk218();
    virtual void unk220(); virtual void unk228(); virtual void unk230(); virtual void unk238();
    virtual void unk240(); virtual void unk248(); virtual void unk250(); virtual void unk258();
    virtual void unk260(); virtual void unk268(); virtual void unk270(); virtual void unk278();
    virtual void unk280(); virtual void unk288(); virtual void unk290(); virtual void unk298();
    virtual void unk2a0(); virtual void unk2a8(); virtual void unk2b0(); virtual void unk2b8();
    virtual void unk2c0(); virtual void unk2c8(); virtual void unk2d0(); virtual void unk2d8();
    virtual void unk2e0(); virtual void unk2e8(); virtual void unk2f0(); virtual void unk2f8();
    virtual void unk300(); virtual void unk308(); virtual void unk310(); virtual void unk318();
    virtual void unk320(); virtual void unk328(); virtual void unk330(); virtual void unk338();
    virtual void unk340(); virtual void unk348(); virtual void unk350(); virtual void unk358();
    virtual void unk360(); virtual void unk368(); virtual void unk370(); virtual void unk378();
    virtual void unk380(); virtual void unk388(); virtual void unk390(); virtual void unk398();
    virtual void unk3a0(); virtual void unk3a8(); virtual void unk3b0(); virtual void unk3b8();
    virtual void unk3c0(); virtual void unk3c8(); virtual void unk3d0(); virtual void unk3d8();
    virtual void unk3e0(); virtual void unk3e8(); virtual void unk3f0(); virtual void unk3f8();
    virtual void unk400(); virtual void unk408(); virtual void unk410(); virtual void unk418();
    virtual void unk420(); virtual void unk428(); virtual void unk430(); virtual void unk438();
    virtual void unk440(); virtual void unk448(); virtual void unk450(); virtual void unk458();
    virtual void* unk460();
};

struct Reference : ReferenceVtable {
    uint8_t unk08[0xe8];
    FlagHolder* unkF0;
    bool HasFlag0() const { return unkF0 ? (bool)(unkF0->flag & 1) : false; }
    uint64_t unkF8;
    void* extraData;
};

struct Request {
    float time;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

void PlayOpenCloseAnimHelper(Reference* reference, Flags* flags,
                   Controller* first, Controller* second,
                   bool activateFirst)
{
    AllocationContextScope scope;
    scope.Enter(0x74);
    flags->flags |= 8;

    if (activateFirst)
    {
        ExtraDataList_SetRagDollData(reference->extraData, 0);
        first->unk140(0.0f, false);
        NiControllerSequence_Activate(second, 0, false, real_3f800000, 0.0f, 0, false);
        second->unk6c = -3.4028234663852886e+38f;

        Request request;
        request.time = second->unk48;
        request.unk08 = 0;
        request.unk10 = 1;
        request.unk18 = 0;

        void* node = reference->unk460();
        NiAVObject_Update(node, &request);

        second->unk140(0.0f, false);
        TESObjectREFR_SetLastFinishedSequence(reference, BSFixedString_QString(&first->name));

        node = reference->unk460();
        if (bAnimateDoorPhysics_uValue_str == 0 && reference->HasFlag0())
            TaskQueueInterface_QueueHavokAdd(TaskQueueInterface_pInstance, node, 0, 0, 0x20);

        bhkNPCollisionObject_ResetSim(node, true);
    }
    else
    {
        second->unk140(0.0f, false);
        NiControllerSequence_Activate(first, 0, false, real_3f800000, 0.0f, 0, false);
        first->unk6c = -3.4028234663852886e+38f;
    }

    TESObjectCELL_QueueAnimatedRefOperation(reference, true);
    scope.Leave();
}
}   // namespace ns_PlayOpenCloseAnimHelper
#pragma pop_macro("real_3f800000")
#pragma pop_macro("bAnimateDoorPhysics_uValue_str")
#pragma pop_macro("TaskQueueInterface_pInstance")

// @f4 0x140144150
namespace ns_AttemptOpenCloseAnimation {
// Embedded interface at +0x48 that answers membership queries.
class MembershipQuery
{
public:
    virtual void Unknown00();
    virtual bool Contains(const void* entry);
};

struct QueryOwner {
    uint8_t unknown00[0x48];
    MembershipQuery query;
};

extern uint8_t FixedStrings_strOpenString[]; // excluded entry (flag set)
extern uint8_t FixedStrings_strCloseString[]; // excluded entry (flag clear)
extern uint8_t sStartOpenEvent[]; // required entry (flag set)
extern uint8_t sStartCloseEvent[]; // required entry (flag clear)

bool Workshop_IsWorkshopItem(QueryOwner* owner);

// True when the owner qualifies, does not contain the excluded entry and does contain the required one; the flag
// picks which pair of entries is tested.
bool AttemptOpenCloseAnimation(QueryOwner* owner, bool flag)
{
    bool result = false;
    if (Workshop_IsWorkshopItem(owner)) {
        const void* excluded = FixedStrings_strCloseString;
        if (flag) {
            excluded = FixedStrings_strOpenString;
        }
        if (owner->query.Contains(excluded)) {
            result = false;
        } else if (owner->query.Contains(flag ? sStartOpenEvent : sStartCloseEvent)) {
            result = true;
        }
    }
    return result;
}
}   // namespace ns_AttemptOpenCloseAnimation

// @f4 0x140144220
namespace ns_BGSOpenCloseForm_lambda_7e3d91a5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSOpenCloseForm_lambda_7e3d91a5_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSOpenCloseForm_lambda_7e3d91a5_operator_call

// @f4 0x1401442a0
namespace ns_BGSOpenCloseForm_lambda_a8d9057d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSOpenCloseForm_lambda_a8d9057d_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSOpenCloseForm_lambda_a8d9057d_operator_call

// @f4 0x140144330
namespace ns_BGSOpenCloseForm_lambda_993cdfa8_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSOpenCloseForm_lambda_993cdfa8_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSOpenCloseForm_lambda_993cdfa8_operator_call

// @f4 0x140144380
namespace ns_BGSOpenCloseForm_lambda_993cdfa8_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSOpenCloseForm_lambda_993cdfa8_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSOpenCloseForm_lambda_993cdfa8_helper_func_cdecl

// @f4 0x140144400
namespace ns_BGSOpenCloseForm_lambda_7ed09ba1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool BGSOpenCloseForm_lambda_7ed09ba1_operator_call(void* context, void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSOpenCloseForm_lambda_7ed09ba1_operator_call

// @f4 0x140144420
namespace ns_BGSOpenCloseForm_lambda_7ed09ba1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSOpenCloseForm_lambda_7ed09ba1_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSOpenCloseForm_lambda_7ed09ba1_helper_func_cdecl

// @f4 0x140144490
namespace ns_BSCRC32_CRC_TESObjectREFR_BGSOpenCloseForm {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESObjectREFR_BGSOpenCloseForm: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESObjectREFR_BGSOpenCloseForm(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_TESObjectREFR_BGSOpenCloseForm

// @f4 0x1401444b0
namespace ns_BSCRC32_CRC_TESObjectREFR_BSIntToType_BGSOpenCloseForm {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_TESObjectREFR_BSIntToType_BGSOpenCloseForm(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *key, flags);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_TESObjectREFR_BSIntToType_BGSOpenCloseForm

// @f4 0x1401444d0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_bool {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_bool

// @f4 0x1401445a0
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectREFR_bool_BGSOpenCloseForm {
struct FlagEntry
{
    const char* key;
    uint8_t value;
    FlagEntry* next;
};

struct FlagTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    FlagEntry* chainEnd;
};

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectREFR_bool_BGSOpenCloseForm(const FlagTable* table, FlagEntry* entries, uint32_t hash,
                   const char* const& key, uint8_t* value)
{
    FlagEntry* result = 0;
    if (entries)
    {
        const size_t mask = table->capacity - 1;
        FlagEntry* entry = entries + (mask & static_cast<size_t>(hash));
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    const bool found = result != 0;
    if (found)
        *value = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectREFR_bool_BGSOpenCloseForm

// @f4 0x140144610
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_TESObjectREFR_BSTScatterTableHeapAllocator {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_TESObjectREFR_BSTScatterTableHeapAllocator(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESObjectREFR_BSTScatterTableHeapAllocator
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1401446d0
namespace ns_BSTScatterTableKernel_SetAt_TESObjectREFR_bool_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint64_t key;
    uint8_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESObjectREFR_bool_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uint8_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_TESObjectREFR_bool_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint8_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESObjectREFR_bool_BSTScatterTableHeapAllocator(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectREFR_bool_NoOpPreviousValueFunctor

// @f4 0x140144840
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR_bool_BSTScatterTableKernel {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_TESObjectREFR_bool_BSTScatterTableHeapAllocator(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESObjectREFR_bool_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESObjectREFR_bool_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESObjectREFR_bool_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_TESObjectREFR_bool_BSTScatterTableHeapAllocator(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR_bool_BSTScatterTableKernel

// @f4 0x1401449f0
namespace ns_BSAutoCloseController_ctor {
extern "C" void NiTimeController_ctor(void* self);
extern "C" void* BSAutoCloseController_vftable;
extern "C" float fAutoCloseDelay_uValue_str;

struct BSAutoCloseController {
    void* vtable;
    uint8_t unk08[0x40];
    int32_t unk48;
    float unk4c;
};

extern "C" BSAutoCloseController* BSAutoCloseController_ctor(BSAutoCloseController* self, int32_t* src)
{
    NiTimeController_ctor(self);
    self->vtable = &BSAutoCloseController_vftable;
    self->unk48 = *src;
    self->unk4c = fAutoCloseDelay_uValue_str;
    return self;
}
}   // namespace ns_BSAutoCloseController_ctor

// @f4 0x140144a70
namespace ns_BSTScatterTableBase_dtor_TESObjectREFR_bool_BSTScatterTableHeapAllocator {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Hash map bucket: key, value, then the chain link (null when the bucket is free).
struct MapEntry
{
    uint64_t key;
    uint64_t value;   // 0x08
    MapEntry* next;   // 0x10
};

// Hash map with its bucket block on the game heap.
struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint32_t freeCount;  // 0x08
    uint32_t lastFree;   // 0x0c
    MapEntry* sentinel;  // 0x10
    uint64_t unk18;
    MapEntry* entries;   // 0x20
};

void BSTScatterTableKernel_NoOpFunctor_TESObjectREFR_bool_BSTScatterTableHeapAllocator(MapEntry* entry, uint64_t* value);

// clear: destroys every used bucket, frees the block and resets the counts.
void BSTScatterTableBase_dtor_TESObjectREFR_bool_BSTScatterTableHeapAllocator(HashMap* map)
{
    if (map->entries)
    {
        MapEntry* entry = map->entries;
        uint32_t remaining = map->capacity;
        while (remaining--)
        {
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_TESObjectREFR_bool_BSTScatterTableHeapAllocator(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        GameHeapFree(map->entries);
        map->capacity = 0;
        map->freeCount = 0;
        map->entries = 0;
        map->lastFree = 0;
    }
    else
    {
        map->capacity = 0;
        map->freeCount = 0;
        map->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_TESObjectREFR_bool_BSTScatterTableHeapAllocator

// @f4 0x140144b70
namespace ns_BSAutoCloseController_dtor {
extern void* BSAutoCloseController_vftable[];

struct TESObjectREFR;
struct BSHandleRefObject;

struct NiPointerTESObjectREFR {
    TESObjectREFR* m_pObject;
};

struct BSPointerHandleTESObjectREFR {
    uint32_t m_handle;
};

struct BSHandleRefObject {
    void** m_vftable;
    long m_refCount;
};

struct TESObjectREFR {
    uint8_t m_padding[0x20];
    BSHandleRefObject m_handleRefObject;
};

struct RefHolder {
    TESObjectREFR* ptr;
};

extern "C" {
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(BSPointerHandleTESObjectREFR* handle, NiPointerTESObjectREFR* spref);
bool BGSOpenCloseForm_SetOpenState(TESObjectREFR* object, bool open, bool force);
void NiTimeController_dtor(void* controller);
}

namespace {
struct BSAutoCloseController {
    virtual ~BSAutoCloseController();
    uint8_t m_padding[0x40];
    BSPointerHandleTESObjectREFR m_handle;
    float m_timer;
};
}

// Releases the tracked form when the controller goes away.
// src: PC_PDB_2019 0x140144b70
BSAutoCloseController::~BSAutoCloseController()
{
    *reinterpret_cast<void**>(this) = BSAutoCloseController_vftable;
    if (!(m_timer <= 0.0f)) {
        NiPointerTESObjectREFR object;
        object.m_pObject = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&m_handle, &object);
        if (object.m_pObject) {
            RefHolder ref;
            ref.ptr = object.m_pObject;
            BGSOpenCloseForm_SetOpenState(ref.ptr, false, true);
            BSHandleRefObject* refObject = &ref.ptr->m_handleRefObject;
            if ((_InterlockedDecrement(&refObject->m_refCount) & 0x3ff) == 0)
                reinterpret_cast<void(__fastcall *)(BSHandleRefObject*)>(refObject->m_vftable[1])(refObject);
        }
    }
    NiTimeController_dtor(this);
}
}   // namespace ns_BSAutoCloseController_dtor

// @f4 0x140144bf0
namespace ns_NiPointer_NiTimeController_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiTimeController_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiTimeController_operator_assign

// @f4 0x140144c70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSOpenCloseForm {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<TESObjectREFR*, bool>: one slot of the hash table.
struct TESObjectREFRBoolEntry {
    void* key;
    bool value;
    TESObjectREFRBoolEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    TESObjectREFRBoolEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSOpenCloseForm(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
TESObjectREFRBoolEntry* TESObjectREFRBoolEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSOpenCloseForm(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSOpenCloseForm

// @f4 0x140144cc0
namespace ns_BSAutoCloseController_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSAutoCloseController_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSAutoCloseController_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSAutoCloseController_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSAutoCloseController_scalar_deleting_dtor

// @f4 0x140144d30
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectREFR_bool {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<TESObjectREFR*, bool>: one slot of the hash table.
struct TESObjectREFRBoolEntry {
    void* key;
    bool value;
    TESObjectREFRBoolEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR*, bool>>
struct TESObjectREFRBoolEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_TESObjectREFR_bool(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESObjectREFRBoolEntryAllocator::BSTScatterTableHeapAllocator_Allocate_TESObjectREFR_bool(uint32_t count)
{
    return GetMemoryManager().Allocate(count * sizeof(TESObjectREFRBoolEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectREFR_bool

// @f4 0x140144dc0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESObjectREFR_bool {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_TESObjectREFR_bool(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESObjectREFR_bool

// @f4 0x140144e00
namespace ns_DequeueStateChange {
struct BSReadWriteLock {
    uint32_t writerThread;
    uint32_t lock;
};

extern BSReadWriteLock QueuedStateLock;
extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
extern "C" void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const void* key, uint32_t seed);
extern "C" __declspec(dllimport) int memcpy_s(void* dst, size_t dstSize, const void* src, size_t maxCount);

static inline uint32_t HashKey(const void* arRef) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, arRef, 0);
    return hash;
}

struct StateHashEntry {
    const void* key;
    uint64_t val;
    StateHashEntry* next;
};

extern StateHashEntry* QueuedStateChanges_pTable;
extern uint32_t QueuedStateChanges_uiSize;
extern StateHashEntry* QueuedStateChanges_pTerminator;
extern uint32_t QueuedStateChanges_uiFree;

// src: PC_PDB_2019 0x140144e00
void LocalFn(const void* arRef) {
    BSReadWriteLock_LockForWrite(&QueuedStateLock);
    uint32_t hash = HashKey(arRef);
    StateHashEntry* table = QueuedStateChanges_pTable;
    if (table) {
        StateHashEntry* cur = &table[hash & (QueuedStateChanges_uiSize - 1)];
        if (cur->next) {
            StateHashEntry* sentinel = QueuedStateChanges_pTerminator;
            StateHashEntry* prev = 0;
            do {
                if (cur->key == arRef) {
                    StateHashEntry* next = cur->next;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->next = 0;
                    } else {
                        cur->next = 0;
                        memcpy_s(cur, sizeof(StateHashEntry), next, sizeof(StateHashEntry));
                        next->next = 0;
                    }
                    ++QueuedStateChanges_uiFree;
                    BSReadWriteLock_UnlockWrite(&QueuedStateLock);
                    return;
                }
                prev = cur;
                cur = cur->next;
            } while (cur != sentinel);
            BSReadWriteLock_UnlockWrite(&QueuedStateLock);
            return;
        }
    }
    BSReadWriteLock_UnlockWrite(&QueuedStateLock);
}
}   // namespace ns_DequeueStateChange

// @f4 0x140144f00
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectREFR_bool_BGSOpenCloseForm_2 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectREFR_bool_BGSOpenCloseForm_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectREFR_bool_BGSOpenCloseForm_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectREFR_bool_BGSOpenCloseForm_2

// @f4 0x140144f70
namespace ns_BSTScatterTableBase_GetAtImpl_TESObjectREFR_bool_BSTScatterTableHeapAllocator {
struct Node {
    uint64_t key;
    uint8_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;
    uint64_t unk18;
    Node* buckets;

    bool BSTScatterTableBase_GetAtImpl_TESObjectREFR_bool_BSTScatterTableHeapAllocator(const uint64_t* key, uint8_t* outVal);
};

extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool Map::BSTScatterTableBase_GetAtImpl_TESObjectREFR_bool_BSTScatterTableHeapAllocator(const uint64_t* key, uint8_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESObjectREFR_bool_BSTScatterTableHeapAllocator

// @f4 0x140145060
namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectREFR_bool_BSTScatterTableHeapAllocator {
// BSTScatterTableEntry<TESObjectREFR*, bool>: one slot of the hash table.
struct TESObjectREFRBoolEntry {
    void* key;
    bool value;
    TESObjectREFRBoolEntry* next;
};

// BSTScatterTableKernel for keys TESObjectREFR* and values bool: the counts of a hash table.
struct TESObjectREFRBoolEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESObjectREFRBoolEntry* BSTScatterTableKernel_GetNewEntry_TESObjectREFR_bool_BSTScatterTableHeapAllocator(TESObjectREFRBoolEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESObjectREFRBoolEntry* TESObjectREFRBoolEntryKernel::BSTScatterTableKernel_GetNewEntry_TESObjectREFR_bool_BSTScatterTableHeapAllocator(TESObjectREFRBoolEntry* entries)
{
    TESObjectREFRBoolEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectREFR_bool_BSTScatterTableHeapAllocator

// @f4 0x1401450d0
namespace ns_GetQueuedState {
struct Bucket
{
    uint64_t key;
    uint8_t flag;
    uint8_t unk09[7];
    Bucket* next;
};

extern uint8_t QueuedStateLock;
extern Bucket* QueuedStateChanges_pTable;
extern uint32_t QueuedStateChanges_uiSize;
extern Bucket* QueuedStateChanges_pTerminator;

void BSReadWriteLock_LockForRead(void* lock);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSReadWriteLock_UnlockRead(void* lock);

bool GetQueuedState(uint64_t key, int* out)
{
    BSReadWriteLock_LockForRead(&QueuedStateLock);

    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);

    Bucket* buckets = QueuedStateChanges_pTable;
    Bucket* found = nullptr;
    if (buckets != nullptr)
    {
        Bucket* bucket = &buckets[hash & (QueuedStateChanges_uiSize - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != QueuedStateChanges_pTerminator);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->flag != 0 ? 2 : 4;

    BSReadWriteLock_UnlockRead(&QueuedStateLock);

    return any;
}
}   // namespace ns_GetQueuedState

// @f4 0x140145190
namespace ns_BSAutoCloseController_GetRTTI {
class NiObject;
class NiRTTI;

extern "C" NiRTTI BSAutoCloseController_ms_RTTI;

// src: RTTI and class-name string, BSAutoCloseController::GetRTTI, slot 2.
extern "C" const NiRTTI* BSAutoCloseController_GetRTTI(const NiObject*)
{
    return &BSAutoCloseController_ms_RTTI;
}
}   // namespace ns_BSAutoCloseController_GetRTTI

// @f4 0x1401451a0
namespace ns_NiControllerManager_GetSequenceAt {
// NiControllerManager_GetSequenceAt: returns entry a_index of the pointer array whose data is at +0x50.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    void**   data;  // 50

    void* NiControllerManager_GetSequenceAt(uint32_t a_index);
};

void* Object::NiControllerManager_GetSequenceAt(uint32_t a_index)
{
    return data[a_index];
}
}   // namespace ns_NiControllerManager_GetSequenceAt

// @f4 0x1401451b0
namespace ns_NiControllerManager_GetSequenceCount {
struct Holder
{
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
    unsigned short unk58;
    unsigned short unk5a;
};

unsigned short NiControllerManager_GetSequenceCount(Holder* self)
{
    return self->unk5a;
}
}   // namespace ns_NiControllerManager_GetSequenceCount

// @f4 0x1401451c0
namespace ns_NiTArray_GetSize_NiControllerSequence {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
};

unsigned int NiTArray_GetSize_NiControllerSequence(UnkObject* self) {
    return self->unk12;
}
}   // namespace ns_NiTArray_GetSize_NiControllerSequence

// @f4 0x1401451d0
namespace ns_NiControllerSequence_GetState {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[104];
    int value;
};

// Reads the value through argument 1.
int NiControllerSequence_GetState(Owner* p) { return p->value; }
}   // namespace ns_NiControllerSequence_GetState

// @f4 0x1401451e0
namespace ns_BSTScatterTableDefaultHashPolicy_TESObjectREFR_Hash_BGSOpenCloseForm {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_TESObjectREFR_Hash_BGSOpenCloseForm(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *key, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_TESObjectREFR_Hash_BGSOpenCloseForm

// @f4 0x140145270
namespace ns_NiTimeController_IsStreamable {
// Always true (a trivial override).
bool NiTimeController_IsStreamable()
{
    return true;
}
}   // namespace ns_NiTimeController_IsStreamable

// @f4 0x140145280
namespace ns_NiTimeController_IsTransformController {
// Always false (a trivial override).
bool NiTimeController_IsTransformController()
{
    return false;
}
}   // namespace ns_NiTimeController_IsTransformController

// @f4 0x140145290
namespace ns_NiTimeController_IsVertexController {
// Always false (a trivial override).
bool NiTimeController_IsVertexController()
{
    return false;
}
}   // namespace ns_NiTimeController_IsVertexController

// @f4 0x1401452a0
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectREFR_bool_BSTScatterTableHeapAllocator {
// BSTScatterTableKernel_NoOpFunctor_TESObjectREFR_bool_BSTScatterTableHeapAllocator: does nothing.

void BSTScatterTableKernel_NoOpFunctor_TESObjectREFR_bool_BSTScatterTableHeapAllocator()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectREFR_bool_BSTScatterTableHeapAllocator

// @f4 0x1401452b0
namespace ns_FixedStrings_QCloseString {
// src: reasoned name

extern unsigned char FixedStrings_strCloseString[];

void* FixedStrings_QCloseString()
{
    return FixedStrings_strCloseString;
}
}   // namespace ns_FixedStrings_QCloseString

// @f4 0x1401452c0
namespace ns_Main_QFrameAnimTime {
extern "C" const float Main_fFrameAnimTime;

// src: reasoned — return the float constant stored at Main_fFrameAnimTime
float Main_QFrameAnimTime()
{
    return Main_fFrameAnimTime;
}
}   // namespace ns_Main_QFrameAnimTime

// @f4 0x1401452d0
namespace ns_BSTScatterTableDefaultKVStorage_TESObjectREFR_bool_QKey_BGSOpenCloseForm {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_TESObjectREFR_bool_QKey_BGSOpenCloseForm(void* self) { return self; }
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESObjectREFR_bool_QKey_BGSOpenCloseForm

// @f4 0x1401452e0
namespace ns_BSTScatterTableEntry_QKey_BGSOpenCloseForm {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSOpenCloseForm(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_QKey_BGSOpenCloseForm

// @f4 0x1401452f0
namespace ns_FixedStrings_QOpenString {
// src: reasoned name

extern unsigned char FixedStrings_strOpenString[];

void* FixedStrings_QOpenString()
{
    return FixedStrings_strOpenString;
}
}   // namespace ns_FixedStrings_QOpenString

// @f4 0x140145300
namespace ns_TESObjectDOOR_QSlidingDoor {
// An object with packed flags at +0x130.  src: reasoned name
struct Flags {
    char unknown000[0x130];
    uint8_t bits;

    uint32_t TESObjectDOOR_QSlidingDoor() const;
};

// The 1-bit field at bit 4.
uint32_t Flags::TESObjectDOOR_QSlidingDoor() const
{
    return (bits >> 4) & 1;
}
}   // namespace ns_TESObjectDOOR_QSlidingDoor

// @f4 0x140145310
namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESObjectREFR_bool_BSTScatterTableHeapAllocator {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_TESObjectREFR_bool_BSTScatterTableHeapAllocator[];

void* BSTScatterTableKernel_QTerminatorAddr_TESObjectREFR_bool_BSTScatterTableHeapAllocator()
{
    return BSTScatterTableKernel_deadbeef_TESObjectREFR_bool_BSTScatterTableHeapAllocator;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESObjectREFR_bool_BSTScatterTableHeapAllocator

// @f4 0x140145320
namespace ns_BSTScatterTableDefaultKVStorage_TESObjectREFR_bool_QValue_BGSOpenCloseForm {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_TESObjectREFR_bool_QValue_BGSOpenCloseForm(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESObjectREFR_bool_QValue_BGSOpenCloseForm

// @f4 0x140145330
namespace ns_BSTScatterTableEntry_QValue_BGSOpenCloseForm {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSOpenCloseForm(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSOpenCloseForm

// @f4 0x140145340
namespace ns_QueueStateChange {
class TESObjectREFR;

struct BSReadWriteLock
{
    uint32_t uiThreadID;
    uint32_t uiLockCount;

    void LockForWrite();
    void UnlockWrite();
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiHash, unsigned __int64 auiData, unsigned int auiSize);
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& arKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey), 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint64_t uiAllocatorHeader;
    Entry* pEntries;

    Entry* Allocate(uint32_t auiCount);
    void Deallocate(Entry* apEntries);
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    static const unsigned int kMinSize = MinSize;
};

template <class Traits>
struct BSTScatterTableKernel
{
    struct NoOpPreviousValueFunctor
    {
        void operator()(const typename Traits::mapped_type&) const {}
    };

    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::entry_type entry_type;

    uint32_t uiFlags;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    entry_type* pSentinel;

    entry_type* GetFreeEntry(entry_type* apEntries);

    template <class Functor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;

        entry_type* pBucket = &apEntries[auiHash & (uiSize - 1)];
        if (pBucket->pNext == 0)
        {
            pBucket->key = arKey;
            pBucket->value = arValue;
            pBucket->pNext = pSentinel;
            --uiFreeCount;
            return true;
        }

        for (entry_type* pCur = pBucket; pCur != pSentinel; pCur = pCur->pNext)
        {
            if (pCur->key == arKey)
            {
                arFunctor(pCur->value);
                pCur->value = arValue;
                return true;
            }
        }

        entry_type* pFree = GetFreeEntry(apEntries);
        if (!pFree)
            return false;

        unsigned int uiExistingHash = hash_policy()(pBucket->key);
        entry_type* pHome = &apEntries[uiExistingHash & (uiSize - 1)];
        if (pHome == pBucket)
        {
            pFree->key = arKey;
            pFree->value = arValue;
            pFree->pNext = pBucket->pNext;
            pBucket->pNext = pFree;
        }
        else
        {
            while (pHome->pNext != pBucket)
                pHome = pHome->pNext;

            memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
            pHome->pNext = pFree;
            pBucket->key = arKey;
            pBucket->value = arValue;
            pBucket->pNext = pSentinel;
        }

        return true;
    }
};

template <class Traits>
struct BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::allocator_type allocator_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    allocator_type kAllocator;

    void SetAt(const key_type& arKey, const mapped_type& arValue)
    {
        unsigned int uiHash = hash_policy()(arKey);
        NoOpPreviousValueFunctor kNoOp;
        while (!BSTScatterTableKernel<Traits>::SetAt(kAllocator.pEntries, uiHash, arKey, arValue, kNoOp))
        {
            Rehash();
        }
    }

private:
    void Rehash()
    {
        uint32_t uiOldSize = this->uiSize;
        entry_type* pOldEntries = kAllocator.pEntries;
        uint32_t uiNewSize = uiOldSize ? (uiOldSize * 2) : Traits::kMinSize;
        entry_type* pNewEntries = kAllocator.Allocate(uiNewSize);
        if (!pNewEntries)
            return;

        for (uint32_t i = 0; i < uiNewSize; ++i)
            pNewEntries[i].pNext = 0;

        this->uiSize = uiNewSize;
        this->uiFreeCount = uiNewSize;
        this->uiLastFree = uiNewSize;
        kAllocator.pEntries = pNewEntries;

        if (pOldEntries)
        {
            NoOpPreviousValueFunctor kNoOp;
            for (uint32_t i = 0; i < uiOldSize; ++i)
            {
                if (pOldEntries[i].pNext != 0)
                {
                    unsigned int uiHash = hash_policy()(pOldEntries[i].key);
                    BSTScatterTableKernel<Traits>::SetAt(pNewEntries, uiHash, pOldEntries[i].key, pOldEntries[i].value, kNoOp);
                }
            }
            kAllocator.Deallocate(pOldEntries);
        }
    }
};

typedef BSTScatterTableTraits<
    const TESObjectREFR*,
    bool,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<const TESObjectREFR*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESObjectREFR*, bool, BSTScatterTableDefaultKVStorage> >,
    8>
    QueuedStateTableTraits;

typedef BSTScatterTableBase<QueuedStateTableTraits> QueuedStateTable;

class TaskQueueInterface
{
public:
    void QueueSetOpenState(TESObjectREFR* apRef, bool abOpening, bool abSnap);
};

extern BSReadWriteLock QueuedStateLock;
extern QueuedStateTable QueuedStateChanges_at_8;
extern TaskQueueInterface* TaskQueueInterface_pInstance;

// src: PC_PDB_2019 0x140145340
void QueueStateChange(TESObjectREFR& arRef, bool abOpening, bool abSnap)
{
    QueuedStateLock.LockForWrite();
    QueuedStateChanges_at_8.SetAt(&arRef, abOpening);
    TaskQueueInterface_pInstance->QueueSetOpenState(&arRef, abOpening, abSnap);
    QueuedStateLock.UnlockWrite();
}
}   // namespace ns_QueueStateChange

// @f4 0x140145420
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_TESObjectREFR_bool_BSTScatterTableHeapAllocator {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_TESObjectREFR_bool_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_TESObjectREFR_bool_BSTScatterTableHeapAllocator(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_TESObjectREFR_bool_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESObjectREFR_bool_BSTScatterTableHeapAllocator
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140145550
namespace ns_BSTHashMapBase_Remove_TESObjectREFR_bool {
struct Entry
{
    const void* key;
    void* value;
    Entry* next;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);

struct EntryTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_bool(Entry* storage, uint32_t hash, const void* const& key, bool* removed);
};

struct EntryCollection
{
    const void* dispatch;
    EntryTable table;

    bool BSTHashMapBase_Remove_TESObjectREFR_bool(const void* const& key);
};

bool EntryCollection::BSTHashMapBase_Remove_TESObjectREFR_bool(const void* const& key)
{
    EntryTable& entries = table;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    bool removed;
    return entries.BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_bool(entries.entries, hash, key, &removed);
}
}   // namespace ns_BSTHashMapBase_Remove_TESObjectREFR_bool

// @f4 0x1401455a0
namespace ns_BSTScatterTableKernel_Remove_TESObjectREFR_bool {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_bool(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESObjectREFR_bool(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_bool(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESObjectREFR_bool

// @f4 0x1401455c0
namespace ns_BSTScatterTableBase_RemoveImpl_TESObjectREFR_bool {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void BSCRC32_GenerateCRC_uint64(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_bool(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName(HashedNameTable* table, const char** name)
{
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, *name, 0);
    bool inserted;
    BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_bool(table, table->buckets, hash, name, &inserted);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESObjectREFR_bool

// @f4 0x140145630
namespace ns_BSTScatterTableKernel_SetAt_TESObjectREFR_bool_BSTScatterTableHeapAllocator {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESObjectREFR_bool_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESObjectREFR_bool_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESObjectREFR_bool_BSTScatterTableHeapAllocator(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectREFR_bool_BSTScatterTableHeapAllocator

// @f4 0x140145780
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR_bool_BSTScatterTableHeapAllocator {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESObjectREFR_bool_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESObjectREFR_bool_BSTScatterTableHeapAllocator(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESObjectREFR_bool_BSTScatterTableHeapAllocator(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESObjectREFR_bool_NoOpPreviousValueFunctor(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_TESObjectREFR_bool_BSTScatterTableHeapAllocator(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR_bool_BSTScatterTableHeapAllocator

// @f4 0x1401458a0
namespace ns_BSAutoCloseController_SetTarget {
class Node;

extern "C" void NiObjectNET_PrependController(Node* a, Node* b);

class Node {
public:
    virtual void Slot0();
    virtual void Destroy();

    void Attach(Node* other);

    long refCount;
    uint8_t padc[0xc];
    Node* first;
    uint8_t pad20[0x18];
    Node* target;
    Node* next;
};

void Node::Attach(Node* other)
{
    if (!other) {
        return;
    }
    if (target == other) {
        return;
    }
    _InterlockedIncrement(&refCount);
    target = other;
    Node* n = other->first;
    if (n) {
        Node* last = 0;
        for (; n; n = n->next) {
            if (n == this) {
                goto done;
            }
            last = n;
        }
        if (last) {
            Node* old = last->next;
            if (old != this) {
                _InterlockedIncrement(&refCount);
                last->next = this;
                if (old) {
                    if (_InterlockedDecrement(&old->refCount) == 0) {
                        old->Destroy();
                    }
                }
            }
        }
    } else {
        NiObjectNET_PrependController(other, this);
    }
done:
    if (_InterlockedDecrement(&refCount) == 0) {
        Destroy();
    }
}
}   // namespace ns_BSAutoCloseController_SetTarget

// @f4 0x140145950
namespace ns_BSAutoCloseController_TargetIsRequiredType {
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* unknown038;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node NiNode_ms_RTTI;

bool BSAutoCloseController_TargetIsRequiredType(Object* object)
{
    Child* child = object->unknown038;
    if (child == nullptr)
        return false;
    Node* node = child->unknown010();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &NiNode_ms_RTTI)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace ns_BSAutoCloseController_TargetIsRequiredType

// @f4 0x1429aae30
namespace ns_init_BGSOpenCloseForm_CloseStringSC {
struct BSFixedString;
extern BSFixedString BGSOpenCloseForm_CloseStringSC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BGSOpenCloseForm_CloseStringSC();
int atexit_atonexit(void (*function)());

// Builds the global "Close" string and schedules its release.  src: STRING "Close"
int init_BGSOpenCloseForm_CloseStringSC()
{
    BSFixedString_ctor_char(&BGSOpenCloseForm_CloseStringSC, "Close");
    return atexit_atonexit(atexit_BGSOpenCloseForm_CloseStringSC);
}
}   // namespace ns_init_BGSOpenCloseForm_CloseStringSC

// @f4 0x1429aaef0
namespace ns_init_BGSOpenCloseForm_OpenStringSC {
struct BSFixedString;
extern BSFixedString BGSOpenCloseForm_OpenStringSC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BGSOpenCloseForm_OpenStringSC();
int atexit_atonexit(void (*function)());

// Builds the global "Open" string and schedules its release.  src: STRING "Open"
int init_BGSOpenCloseForm_OpenStringSC()
{
    BSFixedString_ctor_char(&BGSOpenCloseForm_OpenStringSC, "Open");
    return atexit_atonexit(atexit_BGSOpenCloseForm_OpenStringSC);
}
}   // namespace ns_init_BGSOpenCloseForm_OpenStringSC

// @f4 0x1429aaf20
namespace ns_init_BSAutoCloseController_ms_RTTI {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BSAutoCloseController_ms_RTTI;
extern uint8_t NiTimeController_ms_RTTI;
}

// src: string BSAutoCloseController; registers this Gamebryo type.
void RegisterType_BSAutoCloseController()
{
    NiRTTI_ctor(&BSAutoCloseController_ms_RTTI, "BSAutoCloseController", &NiTimeController_ms_RTTI);
}
}   // namespace ns_init_BSAutoCloseController_ms_RTTI

// @f4 0x1429aaf40
namespace ns_init_DEG_15_BGSOpenCloseForm {
extern float DEG_1_BGSOpenCloseForm;
extern float DEG_15_BGSOpenCloseForm;

// Derives one global setting from another at startup.
void init_DEG_15_BGSOpenCloseForm()
{
    DEG_15_BGSOpenCloseForm = DEG_1_BGSOpenCloseForm * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSOpenCloseForm

// @f4 0x1429aaf60
namespace ns_init_DEG_1_BGSOpenCloseForm {
extern float DEG_TO_RAD_BGSOpenCloseForm;
extern float DEG_1_BGSOpenCloseForm;

void init_DEG_1_BGSOpenCloseForm()
{
    DEG_1_BGSOpenCloseForm = DEG_TO_RAD_BGSOpenCloseForm;
}
}   // namespace ns_init_DEG_1_BGSOpenCloseForm

// @f4 0x1429aaf80
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSOpenCloseForm {
extern unsigned char EmptyIdentifierSC_BGSOpenCloseForm[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSOpenCloseForm()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSOpenCloseForm, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSOpenCloseForm

// @f4 0x1429aaf90
namespace ns_init_OpenCloseStringSC {
struct BSFixedString;
extern BSFixedString OpenCloseStringSC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_OpenCloseStringSC();
int atexit_atonexit(void (*function)());

// Builds the global "OpenClose" string and schedules its release.  src: STRING "OpenClose"
int init_OpenCloseStringSC()
{
    BSFixedString_ctor_char(&OpenCloseStringSC, "OpenClose");
    return atexit_atonexit(atexit_OpenCloseStringSC);
}
}   // namespace ns_init_OpenCloseStringSC

// @f4 0x1429aafc0
namespace ns_init_QueuedStateChanges {
extern uint8_t atexit_QueuedStateChanges;
void* atexit_atonexit(void*);

void* init_QueuedStateChanges(void) {
    return atexit_atonexit(&atexit_QueuedStateChanges);
}
}   // namespace ns_init_QueuedStateChanges

// @f4 0x1429aafd0
namespace ns_init_QueuedStateLock {
extern uint8_t QueuedStateLock;
void* BSReadWriteLock_ctor(void*);

void* init_QueuedStateLock(void) {
    return BSReadWriteLock_ctor(&QueuedStateLock);
}
}   // namespace ns_init_QueuedStateLock

// @f4 0x1429ab0b0
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSOpenCloseForm {
extern float fHk2BSScaleSC_BGSOpenCloseForm;
extern float fBS2HkScaleSC_BGSOpenCloseForm;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSOpenCloseForm()
{
    fBS2HkScaleSC_BGSOpenCloseForm = 1.0f / fHk2BSScaleSC_BGSOpenCloseForm;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSOpenCloseForm

// @f4 0x1429ab0d0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSOpenCloseForm {
extern float DEG_15_BGSOpenCloseForm;
extern float fMaxAngleToConsiderForwardC_BGSOpenCloseForm;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSOpenCloseForm()
{
    fMaxAngleToConsiderForwardC_BGSOpenCloseForm = DEG_15_BGSOpenCloseForm;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSOpenCloseForm

// @f4 0x1429ab0f0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSOpenCloseForm {
extern float DEG_1_BGSOpenCloseForm;
extern float fSmallAngleS_BGSOpenCloseForm;

void init_Movement_Constants_fSmallAngleS_BGSOpenCloseForm()
{
    fSmallAngleS_BGSOpenCloseForm = DEG_1_BGSOpenCloseForm;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSOpenCloseForm

// @f4 0x1429ab110
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSOpenCloseForm {
extern float DEG_1_BGSOpenCloseForm;
extern float fSmallAngleSpeedS_BGSOpenCloseForm;

void init_Movement_Constants_fSmallAngleSpeedS_BGSOpenCloseForm()
{
    fSmallAngleSpeedS_BGSOpenCloseForm = DEG_1_BGSOpenCloseForm;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSOpenCloseForm

// @f4 0x1429ab130
namespace ns_init_sCloseEvent {
struct BSFixedString;
extern BSFixedString sCloseEvent;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_sCloseEvent();
int atexit_atonexit(void (*function)());

// Builds the global "IsOn" string and schedules its release.  src: STRING "IsOn"
int init_sCloseEvent()
{
    BSFixedString_ctor_char(&sCloseEvent, "IsOn");
    return atexit_atonexit(atexit_sCloseEvent);
}
}   // namespace ns_init_sCloseEvent

// @f4 0x1429ab160
namespace ns_init_sOpenEvent {
struct BSFixedString;
extern BSFixedString sOpenEvent;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_sOpenEvent();
int atexit_atonexit(void (*function)());

// Builds the global "IsOff" string and schedules its release.  src: STRING "IsOff"
int init_sOpenEvent()
{
    BSFixedString_ctor_char(&sOpenEvent, "IsOff");
    return atexit_atonexit(atexit_sOpenEvent);
}
}   // namespace ns_init_sOpenEvent

// @f4 0x1429ab190
namespace ns_init_sStartCloseEvent {
struct BSFixedString;
extern BSFixedString sStartCloseEvent;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_sStartCloseEvent();
int atexit_atonexit(void (*function)());

// Builds the global "TurnOn" string and schedules its release.  src: STRING "TurnOn"
int init_sStartCloseEvent()
{
    BSFixedString_ctor_char(&sStartCloseEvent, "TurnOn");
    return atexit_atonexit(atexit_sStartCloseEvent);
}
}   // namespace ns_init_sStartCloseEvent

// @f4 0x1429ab1c0
namespace ns_init_sStartOpenEvent {
struct BSFixedString;
extern BSFixedString sStartOpenEvent;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_sStartOpenEvent();
int atexit_atonexit(void (*function)());

// Builds the global "TurnOff" string and schedules its release.  src: STRING "TurnOff"
int init_sStartOpenEvent()
{
    BSFixedString_ctor_char(&sStartOpenEvent, "TurnOff");
    return atexit_atonexit(atexit_sStartOpenEvent);
}
}   // namespace ns_init_sStartOpenEvent

// @f4 0x1429ab1f0
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSOpenCloseForm {
extern "C" float fBS2HkScaleSC_BGSOpenCloseForm;
extern "C" float vBS2HkScaleSC_BGSOpenCloseForm;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSOpenCloseForm;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSOpenCloseForm;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSOpenCloseForm()
{
    float v = fBS2HkScaleSC_BGSOpenCloseForm;
    vBS2HkScaleSC_BGSOpenCloseForm = v;
    vBS2HkScaleSC_m128_f32_1_BGSOpenCloseForm = v;
    vBS2HkScaleSC_m128_f32_2_BGSOpenCloseForm = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSOpenCloseForm

// @f4 0x1429ab220
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSOpenCloseForm {
extern "C" float fHk2BSScaleSC_BGSOpenCloseForm;
extern "C" float vHk2BSScaleSC_BGSOpenCloseForm;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSOpenCloseForm;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSOpenCloseForm;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSOpenCloseForm()
{
    float v = fHk2BSScaleSC_BGSOpenCloseForm;
    vHk2BSScaleSC_BGSOpenCloseForm = v;
    vHk2BSScaleSC_m128_f32_1_BGSOpenCloseForm = v;
    vHk2BSScaleSC_m128_f32_2_BGSOpenCloseForm = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSOpenCloseForm

// @f4 0x142b573d0
namespace ns_atexit_BGSOpenCloseForm_CloseStringSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSOpenCloseForm_CloseStringSC;
void BSFixedString_dtor(void *object);

void atexit_BGSOpenCloseForm_CloseStringSC() { BSFixedString_dtor(&BGSOpenCloseForm_CloseStringSC); }
}   // namespace ns_atexit_BGSOpenCloseForm_CloseStringSC

// @f4 0x142b573e0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSOpenCloseForm {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSOpenCloseForm

// @f4 0x142b57490
namespace ns_atexit_BGSOpenCloseForm_OpenStringSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSOpenCloseForm_OpenStringSC;
void BSFixedString_dtor(void *object);

void atexit_BGSOpenCloseForm_OpenStringSC() { BSFixedString_dtor(&BGSOpenCloseForm_OpenStringSC); }
}   // namespace ns_atexit_BGSOpenCloseForm_OpenStringSC

// @f4 0x142b574a0
namespace ns_atexit_OpenCloseStringSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OpenCloseStringSC;
void BSFixedString_dtor(void *object);

void atexit_OpenCloseStringSC() { BSFixedString_dtor(&OpenCloseStringSC); }
}   // namespace ns_atexit_OpenCloseStringSC

// @f4 0x142b574b0
namespace ns_atexit_QueuedStateChanges {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char QueuedStateChanges_at_8;
void BSTScatterTableBase_dtor_TESObjectREFR_bool_BSTScatterTableHeapAllocator(void *object);

void atexit_QueuedStateChanges() { BSTScatterTableBase_dtor_TESObjectREFR_bool_BSTScatterTableHeapAllocator(&QueuedStateChanges_at_8); }
}   // namespace ns_atexit_QueuedStateChanges

// @f4 0x142b57540
namespace ns_atexit_sCloseEvent {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sCloseEvent;
void BSFixedString_dtor(void *object);

void atexit_sCloseEvent() { BSFixedString_dtor(&sCloseEvent); }
}   // namespace ns_atexit_sCloseEvent

// @f4 0x142b57550
namespace ns_atexit_sOpenEvent {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOpenEvent;
void BSFixedString_dtor(void *object);

void atexit_sOpenEvent() { BSFixedString_dtor(&sOpenEvent); }
}   // namespace ns_atexit_sOpenEvent

// @f4 0x142b57560
namespace ns_atexit_sStartCloseEvent {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStartCloseEvent;
void BSFixedString_dtor(void *object);

void atexit_sStartCloseEvent() { BSFixedString_dtor(&sStartCloseEvent); }
}   // namespace ns_atexit_sStartCloseEvent

// @f4 0x142b57570
namespace ns_atexit_sStartOpenEvent {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStartOpenEvent;
void BSFixedString_dtor(void *object);

void atexit_sStartOpenEvent() { BSFixedString_dtor(&sStartOpenEvent); }
}   // namespace ns_atexit_sStartOpenEvent
