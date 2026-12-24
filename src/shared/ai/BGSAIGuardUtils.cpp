// Functions of shared/ai/BGSAIGuardUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1406a2100
namespace ns_BGSAIGuardUtils_lambda_3917b636_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSAIGuardUtils_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSAIGuardUtils_lambda_3917b636_operator_call

// @f4 0x1406a2150
namespace ns_BGSAIGuardUtils_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BGSAIGuardUtils_lambda_4b841932_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSAIGuardUtils_lambda_4b841932_operator_call

// @f4 0x1406a21a0
namespace ns_GuardUtils_CheckSuspicionsVsForm {
template <class T>
class BSTArrayIterator // src: PC_PDB_2019 0x140343d10
{
public:
    template <class Array>
    BSTArrayIterator(const Array& array, uint32_t index) : item(nullptr)
    {
        if (array.size)
            item = static_cast<T*>(array.data) + index;
    }
    T& operator*() const { return *item; }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }
    BSTArrayIterator& operator++()
    {
        ++item;
        return *this;
    }

private:
    T* item; // src: reasoned name for the element being visited
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase // src: PC_PDB_2019 0x1400a3b90
{
public:
    BSTArrayIterator<T> begin()
    {
        return BSTArrayIterator<T>(*this, 0);
    }

    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(*this, size);
    }
};

class TESFile;

// src: PC_PDB_2019 0x1406a21a0
struct TESFileContainer
{
    BSTArray<TESFile*>* array; // src: reasoned name for the source file array
};

class BaseFormComponent // src: RTTI
{
public:
    virtual ~BaseFormComponent();
};

// src: modding community (record type IDs)
enum ENUM_FORM_ID : int
{
    kFormType_Keyword = 4,
    kFormType_Faction = 14,
    kFormType_NPC = 45,
    kFormType_List = 94
};

// src: PC_PDB_2019 0x1406a21a0
class TESForm : public BaseFormComponent
{
public:
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); } // src: modding community

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: RTTI (form classes)
class BGSKeyword : public TESForm {};
class TESFaction : public TESForm {};
class TESObject : public TESForm {};
class TESBoundObject : public TESObject {};
class TESBoundAnimObject : public TESBoundObject {};
class TESActorBase : public TESBoundAnimObject {};
namespace BSContainer
{
    enum class ForEachResult { Continue, Stop }; // src: PC_PDB_2019 0x1406a23e0
}

class BGSListForm : public TESForm
{
public:
    // src: PC_PDB_2019 0x1406a2b30
    template <class Visitor>
    void ForEachInList(Visitor& visitor)
    {
        for (TESForm* form : arrayOfForms)
        {
            if (visitor(form) == BSContainer::ForEachResult::Stop)
                return;
        }
    }

    BSTArray<TESForm*> arrayOfForms; // src: modding community
};

class TBO_InstanceData;

class BSHandleRefObject : public NiRefObject {};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;

namespace BGSInventoryListEvent
{
    struct Event;
}

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* keyword, const TBO_InstanceData* instanceData) const; // src: modding community
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase
{};

// src: PC_PDB_2019 0x1406a21a0
class Actor : public TESObjectREFR
{
public:
    TESActorBase* GetActorBase() const; // src: PC_PDB_2019 0x140d702a0
    int GetFactionRank(const TESFaction* faction, bool isPlayer) const; // src: PC_PDB_2019 0x140da3a30
};

extern Actor* TESObjectREFR_pPlayerRefr;

namespace GuardUtils
{
    bool CheckSuspicionsVsForm(TESForm* apForm, Actor& arActor);

    // src: PC_PDB_2019 0x1406a2b30
    struct CheckSuspicionsVsFormList
    {
        Actor& actor; // src: reasoned name for the actor being checked
        bool matches; // src: reasoned name for the search result

        BSContainer::ForEachResult operator()(TESForm* form)
        {
            if (CheckSuspicionsVsForm(form, actor))
            {
                matches = true;
                return BSContainer::ForEachResult::Stop;
            }
            return BSContainer::ForEachResult::Continue;
        }
    };

    // src: PC_PDB_2019 0x1406a21a0
    bool CheckSuspicionsVsForm(TESForm* apForm, Actor& arActor)
    {
        const ENUM_FORM_ID type = apForm->GetFormType();
        switch (type)
        {
        case kFormType_Keyword:
            return arActor.HasKeyword(static_cast<BGSKeyword*>(apForm), nullptr);
        case kFormType_Faction:
        {
            const int rank = arActor.GetFactionRank(static_cast<TESFaction*>(apForm), &arActor == TESObjectREFR_pPlayerRefr);
            if (rank < 0)
                return false;
            return true;
        }
        case kFormType_NPC:
            if (arActor.GetActorBase() != apForm)
                return false;
            return true;
        default:
            break;
        }

        if (type == kFormType_List)
        {
            BGSListForm* list = static_cast<BGSListForm*>(apForm);
            CheckSuspicionsVsFormList visitor = {arActor, false};
            list->ForEachInList(visitor);
            return visitor.matches;
        }
        return false;
    }
}
}   // namespace ns_GuardUtils_CheckSuspicionsVsForm

// @f4 0x1406a22d0
namespace ns_GuardUtils_CheckSuspicionsVsFormList_operator_call {
extern "C" {
bool GuardUtils_CheckSuspicionsVsForm(void* node, void* expected);
}

// A matcher that holds a target node at +0 and records a hit at +8.
struct NodeMatcher {
    void* target;
    char matched;
};

int GuardUtils_CheckSuspicionsVsFormList_operator_call(NodeMatcher* self, void* node)
{
    if (GuardUtils_CheckSuspicionsVsForm(node, self->target)) {
        self->matched = 1;
        return 0;
    }
    return 1;
}
}   // namespace ns_GuardUtils_CheckSuspicionsVsFormList_operator_call

// @f4 0x1406a2310
namespace ns_GuardUtils_FindActorToWarn_ctor {
struct __declspec(align(16)) NiPoint3A : NiPoint3
{
};

class TESBoundObject;

struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR
{
public:
    bool GetHasOwner() const;
    const NiPoint3A& GetLocation() const { return data.Location; }

    uint64_t vtable;
    uint64_t formFlags;
    uint64_t formId;
    uint64_t sourceFiles;
    uint64_t handleRefObject;
    uint64_t extraData;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    OBJ_REFR data;
};

class Actor : public TESObjectREFR
{
};

class TESQuest;
class PackageTarget;

class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation* Clone();
    virtual void RecycleChildren();
    virtual bool IsInSameSpaceAs(TESObjectREFR* apRef);
    virtual float GetRefDistanceSqFrom(TESObjectREFR* apRef);
    virtual bool IsRefAt(TESObjectREFR* apRef);
    virtual float GetOrientation();
    virtual const NiPoint3* GetLocationCoord() const;
};

namespace GuardUtils
{
struct FindActorToWarn
{
    FindActorToWarn(Actor& arActor, TESQuest* apQuest, TESObjectREFR* apGuardedRef, PackageTarget* apSuspiciousOf,
                    Actor* apActorAlreadyBeingWarned, IAIWorldLocation const* apWarnLocation,
                    IAIWorldLocation const* apWarnAttackLocation, IAIWorldLocation const* apAttackLocation);

    TESObjectREFR* pGuardedRef;
    Actor& rActor;
    TESQuest* pQuest;
    Actor* pActorToWarn;
    Actor* pActorAlreadyBeingWarned;
    PackageTarget* pSuspiciousOf;
    bool bOwned;
    float fAlreadyWarningActorRadius2;
    IAIWorldLocation const* pWarnLocation;
    IAIWorldLocation const* pWarnAttackLocation;
    IAIWorldLocation const* pAttackLocation;
};
} // namespace GuardUtils

struct NiPoint2
{
    float x;
    float y;

    NiPoint2(float afX, float afY) : x(afX), y(afY) {}
    float SqrDistance(const NiPoint3& arOther) const
    {
        float fDX = x - arOther.x;
        float fDY = y - arOther.y;
        return fDX * fDX + fDY * fDY;
    }
};

// src: PC_PDB_2019 0x1406a2310
GuardUtils::FindActorToWarn::FindActorToWarn(Actor& arActor, TESQuest* apQuest, TESObjectREFR* apGuardedRef,
                                             PackageTarget* apSuspiciousOf, Actor* apActorAlreadyBeingWarned,
                                             IAIWorldLocation const* apWarnLocation,
                                             IAIWorldLocation const* apWarnAttackLocation,
                                             IAIWorldLocation const* apAttackLocation)
    : pGuardedRef(apGuardedRef)
    , rActor(arActor)
    , pQuest(apQuest)
    , pActorAlreadyBeingWarned(apActorAlreadyBeingWarned)
    , pSuspiciousOf(apSuspiciousOf)
{
    this->pActorToWarn = 0;
    this->bOwned = apGuardedRef != 0 && apGuardedRef->GetHasOwner();
    this->pWarnLocation = apWarnLocation;
    this->fAlreadyWarningActorRadius2 = 0.0f;
    this->pWarnAttackLocation = apWarnAttackLocation;
    this->pAttackLocation = apAttackLocation;

    if (apActorAlreadyBeingWarned != 0 && apWarnAttackLocation != 0)
    {
        const NiPoint3* pWarnCoord = apWarnAttackLocation->GetLocationCoord();
        NiPoint2 kWarn2D(pWarnCoord->x, pWarnCoord->y);
        this->fAlreadyWarningActorRadius2 = kWarn2D.SqrDistance(this->pActorAlreadyBeingWarned->GetLocation());
    }
}
}   // namespace ns_GuardUtils_FindActorToWarn_ctor

// @f4 0x1406a2610
namespace ns_GuardUtils_FindActorToWarn_CheckSuspicions {
// src: PC_PDB_2019 0x1406a2610
// GuardUtils::FindActorToWarn::CheckSuspicions(Actor* apSuspect)

class TESObjectREFR;
class TESForm;
class Actor;
class TESQuest;
class PackageTarget;
class IAIWorldLocation;
class HandleManager;

enum PACK_TARG_TYPE {
    PACK_TARG_TYPE_NONE = 0,
    PACK_TARG_TYPE_OBJECT = 1,
    PACK_TARG_TYPE_ACTOR = 2,
    PACK_TARG_TYPE_LOCATION = 3,
    PACK_TARG_TYPE_UNKNOWN4 = 4,
    PACK_TARG_TYPE_UNKNOWN5 = 5,
    PACK_TARG_TYPE_UNKNOWN6 = 6,
    PACK_TARG_TYPE_UNKNOWN7 = 7,
    PACK_TARG_TYPE_UNKNOWN8 = 8
};

template <int N, int M> class BSUntypedPointerHandle {};

template <class T, class U>
class BSPointerHandle {
public:
    unsigned int m_bits;
};

class AITargetContext {
public:
    Actor* pActor;
    TESQuest* pQuest;
};

struct RefObj {
    void** m_vtable;
    volatile long m_refCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() {}
    ~NiPointer() throw() { Release(); }
    operator T*() const throw() { return m_pObject; }

    void Release()
    {
        if (!m_pObject)
            return;
        RefObj* rc = (RefObj*)((char*)m_pObject + 0x20);
        long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            typedef void (*ReleaseFn)(RefObj*) throw();
            ((ReleaseFn)rc->m_vtable[1])(rc);
        }
    }
};

struct SmartPtr { void* m_pObject; };

bool ResolveHandle(unsigned int const* pHandle, SmartPtr& aOut) throw();

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21,5> > const& aHandle,
                                NiPointer<T>& aOut) throw()
    {
        aOut.m_pObject = 0;
        return ResolveHandle(
            (unsigned int const*)&aHandle, *(SmartPtr*)&aOut);
    }
};

class PackageTarget {
public:
    PACK_TARG_TYPE GetTargType() const throw();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
        GetRef(AITargetContext& arContext) const throw();
};

namespace GuardUtils {

bool CheckSuspicionsVsForm(TESForm* pForm, Actor& arActor) throw();

class FindActorToWarn {
public:
    TESObjectREFR* pGuardedRef;
    Actor* pActor;
    TESQuest* pQuest;
    Actor* pActorToWarn;
    Actor* pActorAlreadyBeingWarned;
    PackageTarget* pSuspiciousOf;
    bool bOwned;
    char pad34[3];
    float fAlreadyWarningActorRadius2;
    const IAIWorldLocation* pWarnLocation;
    const IAIWorldLocation* pWarnAttackLocation;
    const IAIWorldLocation* pAttackLocation;

    bool CheckSuspicions(Actor* apSuspect) throw();
};

}

extern "C" void* PackageTarget_GetTargObject(PackageTarget*) throw();
extern "C" void* PackageTarget_GetTargKeyword(PackageTarget*) throw();

bool GuardUtils::FindActorToWarn::CheckSuspicions(Actor* apSuspect)
{
    bool bResult = true;
    Actor* pActorLocal = pActor;
    TESQuest* pQuestLocal = pQuest;
    PackageTarget* pTarget = pSuspiciousOf;
    if (pTarget) {
        switch (pTarget->GetTargType()) {
        case PACK_TARG_TYPE_NONE:
        case PACK_TARG_TYPE_LOCATION:
        case PACK_TARG_TYPE_UNKNOWN4:
        case PACK_TARG_TYPE_UNKNOWN6:
        case PACK_TARG_TYPE_UNKNOWN8:
            {
                AITargetContext targContext;
                targContext.pActor = pActorLocal;
                targContext.pQuest = pQuestLocal;
                NiPointer<TESObjectREFR> sprefSuspicious;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                    pTarget->GetRef(targContext), sprefSuspicious);
                TESObjectREFR* pSuspicious = sprefSuspicious;
                bResult = (apSuspect == (Actor*)pSuspicious) || (pSuspicious == 0);
            }
            break;

        case PACK_TARG_TYPE_OBJECT:
            bResult = CheckSuspicionsVsForm((TESForm*)PackageTarget_GetTargObject(pTarget), *apSuspect);
            break;

        case PACK_TARG_TYPE_ACTOR:
            break;

        case PACK_TARG_TYPE_UNKNOWN5:
            bResult = false;
            break;

        case PACK_TARG_TYPE_UNKNOWN7:
            bResult = CheckSuspicionsVsForm((TESForm*)PackageTarget_GetTargKeyword(pTarget), *apSuspect);
            break;

        default:
            bResult = false;
            break;
        }
    }
    return bResult;
}
}   // namespace ns_GuardUtils_FindActorToWarn_CheckSuspicions

// @f4 0x1406a2750
namespace ns_BGSAIGuardUtils_lambda_88e59851_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSAIGuardUtils_lambda_88e59851_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSAIGuardUtils_lambda_88e59851_operator_call

// @f4 0x1406a2780
namespace ns_BGSAIGuardUtils_lambda_9ffb68e8_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSAIGuardUtils_lambda_9ffb68e8_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSAIGuardUtils_lambda_9ffb68e8_operator_call

// @f4 0x1406a27a0
namespace ns_BGSAIGuardUtils_lambda_6e249cc3_operator_call {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSAIGuardUtils_lambda_6e249cc3_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace ns_BGSAIGuardUtils_lambda_6e249cc3_operator_call

// @f4 0x1406a27d0
namespace ns_BGSAIGuardUtils_lambda_6e249cc3_helper_func_cdecl {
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
int BGSAIGuardUtils_lambda_6e249cc3_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_BGSAIGuardUtils_lambda_6e249cc3_helper_func_cdecl

// @f4 0x1406a2810
namespace ns_BGSAIGuardUtils_lambda_c90b8ee3_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSAIGuardUtils_lambda_c90b8ee3_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSAIGuardUtils_lambda_c90b8ee3_operator_call

// @f4 0x1406a2890
namespace ns_BGSAIGuardUtils_lambda_5a74b067_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSAIGuardUtils_lambda_5a74b067_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSAIGuardUtils_lambda_5a74b067_operator_call

// @f4 0x1406a2940
namespace ns_BGSAIGuardUtils_lambda_e045e2ee_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSAIGuardUtils_lambda_e045e2ee_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSAIGuardUtils_lambda_e045e2ee_operator_call

// @f4 0x1406a2960
namespace ns_BGSAIGuardUtils_lambda_e045e2ee_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSAIGuardUtils_lambda_e045e2ee_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSAIGuardUtils_lambda_e045e2ee_helper_func_cdecl

// @f4 0x1406a29b0
namespace ns_BGSAIGuardUtils_lambda_707f830e_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BGSAIGuardUtils_lambda_707f830e_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSAIGuardUtils_lambda_707f830e_operator_call

// @f4 0x1406a2a00
namespace ns_BGSAIGuardUtils_lambda_707f830e_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAIGuardUtils_lambda_707f830e_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSAIGuardUtils_lambda_707f830e_helper_func_cdecl

// @f4 0x1406a2a80
namespace ns_BGSAIGuardUtils_lambda_9a5e2330_operator_call {
class TESForm;
class FormEntryArray;

struct FormEntry {
    TESForm* form;
};

struct FormTypeCollector {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace ns_BGSAIGuardUtils_lambda_9a5e2330_operator_call

// @f4 0x1406a2ac0
namespace ns_BGSAIGuardUtils_lambda_c4323135_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSAIGuardUtils_lambda_c4323135_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_BGSAIGuardUtils_lambda_c4323135_operator_call

// @f4 0x1406a2b00
namespace ns_BGSAIGuardUtils_lambda_7db1ec80_operator_call {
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
int BGSAIGuardUtils_lambda_7db1ec80_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_BGSAIGuardUtils_lambda_7db1ec80_operator_call

// @f4 0x1406a2b30
namespace ns_BGSListForm_ForEachInList_GuardUtils_CheckSuspicionsVsFormList {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class TESForm;
class Actor;

namespace GuardUtils
{
    bool CheckSuspicionsVsForm(TESForm* form, Actor& actor);

    struct CheckSuspicionsVsFormList
    {
        Actor* actor;
        uint8_t unknown008;
    };
}

class BGSListForm
{
public:
    void ForEachInList(GuardUtils::CheckSuspicionsVsFormList& arFunc);

    uint8_t unknown000[0x20];
    struct Array
    {
        TESForm** data;
        uint8_t unknown008[0x8];
        uint32_t count;
        uint8_t unknown014[0x4];
    } ArrayOfForms;
};

void BGSListForm::ForEachInList(GuardUtils::CheckSuspicionsVsFormList& arFunc)
{
    TESForm** begin = ArrayOfForms.count == 0 ? 0 : ArrayOfForms.data;
    TESForm** end = ArrayOfForms.count == 0 ? 0 : ArrayOfForms.data + ArrayOfForms.count;
    for (TESForm** it = begin; it != end; ++it)
    {
        if (GuardUtils::CheckSuspicionsVsForm(*it, *arFunc.actor))
        {
            arFunc.unknown008 = 1;
            break;
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_GuardUtils_CheckSuspicionsVsFormList

// @f4 0x142a55a70
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIGuardUtils {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIGuardUtils();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIGuardUtils() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIGuardUtils);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIGuardUtils

// @f4 0x142a55aa0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSAIGuardUtils {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSAIGuardUtils(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSAIGuardUtils

// @f4 0x142a55ab0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIGuardUtils {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIGuardUtils;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIGuardUtils(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIGuardUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIGuardUtils

// @f4 0x142a55ac0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIGuardUtils {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIGuardUtils;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIGuardUtils(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIGuardUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIGuardUtils

// @f4 0x142a55ad0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSAIGuardUtils {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSAIGuardUtils;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSAIGuardUtils(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSAIGuardUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSAIGuardUtils

// @f4 0x142a55ae0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAIGuardUtils {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAIGuardUtils;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAIGuardUtils(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAIGuardUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAIGuardUtils

// @f4 0x142a55af0
namespace ns_init_DEG_15_BGSAIGuardUtils {
extern float DEG_1_BGSAIGuardUtils;
extern float real_41700000;
extern float DEG_15_BGSAIGuardUtils;

void init_DEG_15_BGSAIGuardUtils()
{
	DEG_15_BGSAIGuardUtils = real_41700000 * DEG_1_BGSAIGuardUtils;
}
}   // namespace ns_init_DEG_15_BGSAIGuardUtils

// @f4 0x142a55b10
namespace ns_init_DEG_1_BGSAIGuardUtils {
extern float DEG_TO_RAD_BGSAIGuardUtils;
extern float DEG_1_BGSAIGuardUtils;

void init_DEG_1_BGSAIGuardUtils()
{
    DEG_1_BGSAIGuardUtils = DEG_TO_RAD_BGSAIGuardUtils;
}
}   // namespace ns_init_DEG_1_BGSAIGuardUtils

// @f4 0x142a55b30
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSAIGuardUtils {
extern unsigned char EmptyIdentifierSC_BGSAIGuardUtils[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSAIGuardUtils()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSAIGuardUtils, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSAIGuardUtils

// @f4 0x142a55b40
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSAIGuardUtils {
extern float fHk2BSScaleSC_BGSAIGuardUtils;
extern float fBS2HkScaleSC_BGSAIGuardUtils;

// Start-up initialiser: stores the reciprocal of a tuning value.
void init_bhkConvert_fBS2HkScaleSC_BGSAIGuardUtils()
{
    fBS2HkScaleSC_BGSAIGuardUtils = 1.0f / fHk2BSScaleSC_BGSAIGuardUtils;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSAIGuardUtils

// @f4 0x142a55b60
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAIGuardUtils {
extern float DEG_15_BGSAIGuardUtils;
extern float fMaxAngleToConsiderForwardC_BGSAIGuardUtils;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAIGuardUtils()
{
    fMaxAngleToConsiderForwardC_BGSAIGuardUtils = DEG_15_BGSAIGuardUtils;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAIGuardUtils

// @f4 0x142a55b80
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSAIGuardUtils {
extern float DEG_15_BGSAIGuardUtils;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSAIGuardUtils;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSAIGuardUtils()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSAIGuardUtils = DEG_15_BGSAIGuardUtils;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSAIGuardUtils

// @f4 0x142a55ba0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSAIGuardUtils {
extern float DEG_1_BGSAIGuardUtils;
extern float fSmallAngleS_BGSAIGuardUtils;

void init_Movement_Constants_fSmallAngleS_BGSAIGuardUtils()
{
    fSmallAngleS_BGSAIGuardUtils = DEG_1_BGSAIGuardUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSAIGuardUtils

// @f4 0x142a55bc0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSAIGuardUtils {
extern float DEG_1_BGSAIGuardUtils;
extern float fSmallAngleSpeedS_BGSAIGuardUtils;

void init_Movement_Constants_fSmallAngleSpeedS_BGSAIGuardUtils()
{
    fSmallAngleSpeedS_BGSAIGuardUtils = DEG_1_BGSAIGuardUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSAIGuardUtils

// @f4 0x142a55be0
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSAIGuardUtils {
extern float fBS2HkScaleSC_BGSAIGuardUtils;
extern float vBS2HkScaleSC_BGSAIGuardUtils;
extern float vBS2HkScaleSC_m128_f32_1_BGSAIGuardUtils;
extern float vBS2HkScaleSC_m128_f32_2_BGSAIGuardUtils;

void init_bhkConvert_vBS2HkScaleSC_BGSAIGuardUtils()
{
	vBS2HkScaleSC_BGSAIGuardUtils = fBS2HkScaleSC_BGSAIGuardUtils;
	vBS2HkScaleSC_m128_f32_1_BGSAIGuardUtils = fBS2HkScaleSC_BGSAIGuardUtils;
	vBS2HkScaleSC_m128_f32_2_BGSAIGuardUtils = fBS2HkScaleSC_BGSAIGuardUtils;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSAIGuardUtils

// @f4 0x142a55c10
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSAIGuardUtils {
extern float fHk2BSScaleSC_BGSAIGuardUtils;
extern float vHk2BSScaleSC_BGSAIGuardUtils;
extern float vHk2BSScaleSC_m128_f32_1_BGSAIGuardUtils;
extern float vHk2BSScaleSC_m128_f32_2_BGSAIGuardUtils;

void init_bhkConvert_vHk2BSScaleSC_BGSAIGuardUtils()
{
	vHk2BSScaleSC_BGSAIGuardUtils = fHk2BSScaleSC_BGSAIGuardUtils;
	vHk2BSScaleSC_m128_f32_1_BGSAIGuardUtils = fHk2BSScaleSC_BGSAIGuardUtils;
	vHk2BSScaleSC_m128_f32_2_BGSAIGuardUtils = fHk2BSScaleSC_BGSAIGuardUtils;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSAIGuardUtils

// @f4 0x142bb8160
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIGuardUtils {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIGuardUtils

// @f4 0x142bb81c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIGuardUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIGuardUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIGuardUtils

// @f4 0x142bb81d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIGuardUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIGuardUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIGuardUtils

// @f4 0x142bb81e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSAIGuardUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSAIGuardUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSAIGuardUtils

// @f4 0x142bb81f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAIGuardUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAIGuardUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAIGuardUtils
