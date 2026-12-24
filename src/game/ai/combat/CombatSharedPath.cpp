// Functions of game/ai/combat/CombatSharedPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x1409b3f60
namespace ns_lambda_3917b636_operator_call_CombatSharedPath {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_4;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_operator_call_CombatSharedPath(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_CombatSharedPath

// @f4 0x1409b3fb0
namespace ns_lambda_4b841932_operator_call_CombatSharedPath {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_CombatSharedPath(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_CombatSharedPath

// @f4 0x1409b4000
namespace ns_CombatSharedPath_FindPartner {
struct Actor;  // src: PDB 1.10.155

// BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>, the candidate partner list.
struct PartnerArray;  // src: reasoned

// CombatTacticalUtilities::FindPartner  // src: PDB 1.10.155
extern "C" bool CombatTacticalUtilities_FindPartner(Actor* arActor, float range, uint32_t flags, PartnerArray* arPartnerArray);

// Packed movement request: the high word carries the search range, bits 32/33 the partner options.
struct CombatRequestFlags
{
    int64_t Flags;
};

// CombatSharedPath::FindPartner  // src: PDB 1.10.155
extern "C" bool CombatSharedPath_FindPartner(Actor* arActor, CombatRequestFlags aParameters, PartnerArray* arPartnerArray)
{
    const float range = static_cast<float>(static_cast<unsigned int>((aParameters.Flags >> 48) & 0xFFFF));
    const uint32_t lowOption = static_cast<uint32_t>((static_cast<uint64_t>(aParameters.Flags) >> 32) & 1) * 2;
    const uint32_t highOption = static_cast<uint32_t>((static_cast<uint64_t>(aParameters.Flags) >> 33) & 1);
    const uint32_t options = (2 * (lowOption | highOption)) | 1;
    return CombatTacticalUtilities_FindPartner(arActor, range, options, arPartnerArray);
}
}   // namespace ns_CombatSharedPath_FindPartner

// @f4 0x1409b40f0
namespace ns_CombatSharedPath_CreatePartnerPath {
class BSPathingLockData;
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefCount> class BSTSmartPointer {
public:
    T *pObject;
};

class BSPathingLocation {
public:
    BSPathingLocation &operator=(const BSPathingLocation &arLoc);
    char pad00[0x2b];
    unsigned char uiClientData;
    char pad2c[4];
};

struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
};

struct BSPathingActorAttributes {
    float fRadius;
    float fHeight;
    float fFloatHeight;
    char pad0c[4];
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spLockData;
    char pad18[8];
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    long refCount;
    char pad0c[4];
    BSPathingStart Start;
    char padGoal[0xc0 - 0x48];
    BSPathingActorAttributes ActorAttributes;
    char padAvoidance[0x140 - 0xe0];
    void SetActorAvoidanceParametersIgnoreOneActor(unsigned int aiActorID);
    void SetActorLockData(const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> &aspLockData);
};

class CombatPathingSearchArea;
class CombatPathingRequest : public BSPathingRequest {
public:
    char pad140[0x10];
    float fSearchDistance;
    char pad154[4];
    const CombatPathingSearchArea *pSearchArea;
    void AddSearchArea(const CombatPathingSearchArea *apSearchArea, unsigned short ausSearchAreaID);
};

class CombatArea {
public:
    static unsigned short GetShapeID();
};

class TESForm {
public:
    virtual ~TESForm();
    char pad08[0x14 - 8];
    unsigned int formID;
};
class Actor : public TESForm {};

class CombatPath {
public:
    virtual ~CombatPath();
    virtual void DeleteThis();
    long refCount;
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
    virtual CombatPathingRequest *GetRequest();
};

template <class T> class CombatFlagsT {
public:
    template <class F>
    CombatFlagsT(const F &arFlags) : Flags(arFlags.iFlags) {}
    T Flags;
};
struct CombatPathFlag {
    CombatPathFlag(__int64 aiFlags) : iFlags(aiFlags) {}
    __int64 iFlags;
};

class CombatPathUtilities {
public:
    static CombatPath *CreatePath(Actor *apActor, const BSPathingLocation &arLocation, float afRadius,
                                  CombatFlagsT<__int64> aParameters);
};

namespace CombatSharedPath {
CombatPath *CreatePartnerPath(const Actor &arActor, Actor &arPartner, const CombatPathingRequest &arRequest,
                              const BSPathingLocation &arStart, const BSPathingLocation &arDestination,
                              float afSearchDistance);
}

static __forceinline void AssignLocation(BSPathingLocation &arDst, const BSPathingLocation &arSrc) {
    unsigned char uiClientData = arDst.uiClientData;
    arDst = arSrc;
    arDst.uiClientData = uiClientData;
}

// src: PC_PDB_2019 0x1409b40f0
CombatPath *CombatSharedPath::CreatePartnerPath(const Actor &arActor, Actor &arPartner,
                                                const CombatPathingRequest &arRequest,
                                                const BSPathingLocation &arStart,
                                                const BSPathingLocation &arDestination, float afSearchDistance) {
    CombatPath *pPath = CombatPathUtilities::CreatePath(&arPartner, arDestination, -1.0f, CombatPathFlag(0x400415));
    AssignLocation(pPath->GetRequest()->Start.Location, arStart);
    float fRadius = arRequest.ActorAttributes.fRadius;
    float fPathRadius = pPath->GetRequest()->ActorAttributes.fRadius;
    pPath->GetRequest()->ActorAttributes.fRadius = fPathRadius > fRadius ? fPathRadius : fRadius;
    unsigned int uiActorID = arActor.formID;
    pPath->GetRequest()->SetActorAvoidanceParametersIgnoreOneActor(uiActorID);
    pPath->GetRequest()->SetActorLockData(arRequest.ActorAttributes.spLockData);
    pPath->GetRequest()->fSearchDistance = afSearchDistance;
    const CombatPathingSearchArea *pSearchArea = arRequest.pSearchArea;
    unsigned short usShapeID = CombatArea::GetShapeID();
    pPath->GetRequest()->AddSearchArea(pSearchArea, usShapeID);
    return pPath;
}
}   // namespace ns_CombatSharedPath_CreatePartnerPath

// @f4 0x1409b4350
namespace ns_CombatSharedPath_GetPartner {
class Actor;
template <unsigned A, unsigned B> class BSUntypedPointerHandle
{
public:
    uint32_t id;
};

template <class T, class Base>
class BSPointerHandle : public Base
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) { this->id = o.id; }
    BSPointerHandle& operator=(const BSPointerHandle& o) { this->id = o.id; return *this; }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;    // invalid handle

struct HandleArray
{
    ActorHandle* data;      // allocator data
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
    const ActorHandle& First() const { return size ? data[0] : BSUntypedPointerHandle_21_5_hNull; }
    ActorHandle FirstValue() const { return size ? data[0] : BSUntypedPointerHandle_21_5_hNull; }
};

class CombatPath
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual unsigned int GetObjectClassType() const;
    char pad08[0x68 - 8];
    HandleArray partners;     // 0x68
};

class CombatCoveredPath : public CombatPath
{
public:
    char pad80[0xa0 - 0x80];
    HandleArray coveredPartners;   // 0xa0
};

template <class P>
class CombatSharedPathT
{
public:
    static unsigned int GetClassType();
};

namespace CombatSharedPath {
ActorHandle GetPartner(const CombatPath& arPath);
}

// src: PC_PDB_2019 0x1409b4350
ActorHandle CombatSharedPath::GetPartner(const CombatPath& arPath)
{
    return arPath.GetObjectClassType() == CombatSharedPathT<CombatPath>::GetClassType() ? arPath.partners.First()
        : (arPath.GetObjectClassType() == CombatSharedPathT<CombatCoveredPath>::GetClassType() ? static_cast<const CombatCoveredPath&>(arPath).coveredPartners.FirstValue() : ActorHandle(BSUntypedPointerHandle_21_5_hNull));
}
}   // namespace ns_CombatSharedPath_GetPartner

// @f4 0x1409b4440
namespace ns_lambda_dedc3329_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t lambda_dedc3329_operator_call(NodeRef* a_this, Node* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace ns_lambda_dedc3329_operator_call

// @f4 0x1409b44b0
namespace ns_lambda_39ded4a7_operator_call {
struct CombatCondition
{
    uint16_t value;
    uint8_t type;
    uint8_t flags;
};

struct CombatConditionInput
{
    const CombatCondition* condition;
};

typedef bool (*CompareCondition)(const CombatCondition* actual, const CombatCondition* expected);
extern CompareCondition** CombatMathUtilities_pCheckIntersectionFunctionArray;

int lambda_39ded4a7_operator_call(const CombatConditionInput* input, const CombatCondition* condition)
{
    const uint8_t unconditional = 0x80;
    const uint8_t expectedResult = 1;
    if (!(condition->flags & unconditional))
    {
        const CombatCondition* expected = input->condition;
        const size_t expectedType = expected->type;
        const size_t type = condition->type;
        CompareCondition* comparisons = CombatMathUtilities_pCheckIntersectionFunctionArray[type];
        if (comparisons[expectedType](condition, expected) == (condition->flags & expectedResult))
            return 0;
    }

    return 1;
}
}   // namespace ns_lambda_39ded4a7_operator_call

// @f4 0x1409b4520
namespace ns_lambda_b55866cf_operator_call {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** CombatMathUtilities_pCheckIntersectionFunctionArray;  // a collision pair dispatch table, indexed by the two shape types

// src: reasoned name. The head of a collision shape: its type index at +2 and flags at +3.
struct CollisionShapeHeader {
    uint16_t unk00;  // 00
    uint8_t type;    // 02
    uint8_t flags;   // 03
};

// src: reasoned name. A query holding the shape tested against.
struct CollisionPairQuery {
    CollisionShapeHeader* other;  // 00
};

// Looks up the pair handler for the two shape types and asks it about the pair.
inline bool Handle(CollisionShapeHeader* shape, CollisionShapeHeader* other)
{
    return reinterpret_cast<bool (*)(CollisionShapeHeader*, CollisionShapeHeader*)>(
        CombatMathUtilities_pCheckIntersectionFunctionArray[shape->type][other->type])(shape, other);
}

// src: reasoned name (one instance of a collision filter template). 1 unless the shape takes part (flag 0x80) and the pair handler disagrees with its expected answer (flag bit 0).
uint32_t lambda_b55866cf_operator_call(CollisionPairQuery* query, CollisionShapeHeader* shape)
{
    if (shape->flags & 0x80) {
        if (Handle(shape, query->other) != (shape->flags & 1)) {
            return 0;
        }
    }
    return 1;
}
}   // namespace ns_lambda_b55866cf_operator_call

// @f4 0x1409b4590
namespace ns_lambda_64e8f245_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_2;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_64e8f245_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_64e8f245_operator_call

// @f4 0x1409b4610
namespace ns_lambda_a4bf5501_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_a4bf5501_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_a4bf5501_operator_call

// @f4 0x1409b46a0
namespace ns_lambda_16a96f1c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_16a96f1c_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_16a96f1c_operator_call

// @f4 0x1409b46c0
namespace ns_lambda_16a96f1c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_16a96f1c_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, object);
    return true;
}
}   // namespace ns_lambda_16a96f1c_helper_func_cdecl

// @f4 0x1409b4710
namespace ns_lambda_41e2b80d_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_41e2b80d_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_41e2b80d_operator_call

// @f4 0x1409b4760
namespace ns_lambda_41e2b80d_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_41e2b80d_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_41e2b80d_helper_func_cdecl

// @f4 0x1409b47d0
namespace ns_lambda_7592e58a_operator_call {
struct Object {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1409b47d0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object handleRef;
};

struct PathSource {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter {
    Params* params;
};

struct __declspec(align(16)) ReferenceHolder {
    Reference_1409b47d0* pointer;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t* handle, Reference_1409b47d0** reference);
float CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3(Reference_1409b47d0* reference, const void* points);

static inline const void* PointsOrNull(const PathSource* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius(const Filter* self, Reference_1409b47d0* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3(reference, PointsOrNull(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1409b47d0
int lambda_7592e58a_operator_call(Filter* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&target, &sppartner.pointer);

    Reference_1409b47d0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace ns_lambda_7592e58a_operator_call

// @f4 0x1409b48a0
namespace ns_lambda_01ec114c_operator_call {
struct Reference_1409b47d0;
struct Reference_140853bf0;

struct Object {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1409b48a0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object handleRef;
};

struct PathSource {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter {
    Params* params;
};

struct __declspec(align(16)) ReferenceHolder {
    Reference_1409b48a0* pointer;
};
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t*,Reference_1409b47d0**);
float CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3(Reference_1409b47d0*,const void*);

static inline const void* PointsOrNull(const PathSource* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius(const Filter* self, Reference_1409b48a0* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3((Reference_1409b47d0*)((Reference_140853bf0*)reference), PointsOrNull(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1409b48a0
int lambda_01ec114c_operator_call(Filter* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&target, (Reference_1409b47d0**)((Reference_140853bf0**)&sppartner.pointer));

    Reference_1409b48a0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace ns_lambda_01ec114c_operator_call

// @f4 0x142a730b0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatSharedPath {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatSharedPath();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatSharedPath() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatSharedPath);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatSharedPath

// @f4 0x142a730e0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatSharedPath {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatSharedPath()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatSharedPath

// @f4 0x142a730f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatSharedPath {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_CombatSharedPath;

void init_BSResource_StreamerTraits_MaxKeyValue_CombatSharedPath()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_CombatSharedPath);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatSharedPath

// @f4 0x142a73100
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatSharedPath_2 {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_CombatSharedPath_2;

void init_BSResource_StreamerTraits_MaxKeyValue_CombatSharedPath_2()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_CombatSharedPath_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatSharedPath_2

// @f4 0x142a73110
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatSharedPath_3 {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_CombatSharedPath_3;

void init_BSResource_StreamerTraits_MaxKeyValue_CombatSharedPath_3()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_CombatSharedPath_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatSharedPath_3

// @f4 0x142a73120
namespace ns_init_CombatEventT_CombatMovementRequestEvent_uiEventID_CombatSharedPath {
extern uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern uint32_t CombatEventT_CombatMovementRequestEvent_uiEventID;

void init_CombatEventT_CombatMovementRequestEvent_uiEventID_CombatSharedPath()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatMovementRequestEvent_uiEventID = value;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value + 1;
}
}   // namespace ns_init_CombatEventT_CombatMovementRequestEvent_uiEventID_CombatSharedPath

// @f4 0x142a73140
namespace ns_init_DEG_15_CombatSharedPath {
extern float DEG_1_CombatSharedPath;
extern float real_41700000;
extern float DEG_15_CombatSharedPath;

void init_DEG_15_CombatSharedPath()
{
	DEG_15_CombatSharedPath = real_41700000 * DEG_1_CombatSharedPath;
}
}   // namespace ns_init_DEG_15_CombatSharedPath

// @f4 0x142a73160
namespace ns_init_DEG_1_CombatSharedPath {
extern float DEG_TO_RAD_CombatSharedPath;
extern float DEG_1_CombatSharedPath;

void init_DEG_1_CombatSharedPath()
{
    DEG_1_CombatSharedPath = DEG_TO_RAD_CombatSharedPath;
}
}   // namespace ns_init_DEG_1_CombatSharedPath

// @f4 0x142a73180
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatSharedPath {
extern unsigned char EmptyIdentifierSC_CombatSharedPath[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatSharedPath()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_CombatSharedPath, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatSharedPath

// @f4 0x142a73190
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatSharedPath {
extern float fHk2BSScaleSC_CombatSharedPath;
extern float fBS2HkScaleSC_CombatSharedPath;

float init_bhkConvert_fBS2HkScaleSC_CombatSharedPath()
{
    fBS2HkScaleSC_CombatSharedPath = 1.0f / fHk2BSScaleSC_CombatSharedPath;
    return 1.0f / fHk2BSScaleSC_CombatSharedPath;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatSharedPath

// @f4 0x142a731b0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatSharedPath {
extern float DEG_15_CombatSharedPath;
extern float fMaxAngleToConsiderForwardC_CombatSharedPath;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatSharedPath()
{
    fMaxAngleToConsiderForwardC_CombatSharedPath = DEG_15_CombatSharedPath;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatSharedPath

// @f4 0x142a731d0
namespace ns_init_Movement_Constants_fSmallAngleS_CombatSharedPath {
extern float DEG_1_CombatSharedPath;
extern float fSmallAngleS_CombatSharedPath;

void init_Movement_Constants_fSmallAngleS_CombatSharedPath()
{
    fSmallAngleS_CombatSharedPath = DEG_1_CombatSharedPath;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatSharedPath

// @f4 0x142a731f0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatSharedPath {
extern float DEG_1_CombatSharedPath;
extern float fSmallAngleSpeedS_CombatSharedPath;

void init_Movement_Constants_fSmallAngleSpeedS_CombatSharedPath()
{
    fSmallAngleSpeedS_CombatSharedPath = DEG_1_CombatSharedPath;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatSharedPath

// @f4 0x142a73210
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatSharedPath {
extern float fBS2HkScaleSC_CombatSharedPath;
extern float vBS2HkScaleSC_CombatSharedPath;
extern float vBS2HkScaleSC_m128_f32_1_CombatSharedPath;
extern float vBS2HkScaleSC_m128_f32_2_CombatSharedPath;

void init_bhkConvert_vBS2HkScaleSC_CombatSharedPath()
{
	vBS2HkScaleSC_CombatSharedPath = fBS2HkScaleSC_CombatSharedPath;
	vBS2HkScaleSC_m128_f32_1_CombatSharedPath = fBS2HkScaleSC_CombatSharedPath;
	vBS2HkScaleSC_m128_f32_2_CombatSharedPath = fBS2HkScaleSC_CombatSharedPath;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatSharedPath

// @f4 0x142a73240
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatSharedPath {
extern float fHk2BSScaleSC_CombatSharedPath;
extern float vHk2BSScaleSC_CombatSharedPath;
extern float vHk2BSScaleSC_m128_f32_1_CombatSharedPath;
extern float vHk2BSScaleSC_m128_f32_2_CombatSharedPath;

void init_bhkConvert_vHk2BSScaleSC_CombatSharedPath()
{
	vHk2BSScaleSC_CombatSharedPath = fHk2BSScaleSC_CombatSharedPath;
	vHk2BSScaleSC_m128_f32_1_CombatSharedPath = fHk2BSScaleSC_CombatSharedPath;
	vHk2BSScaleSC_m128_f32_2_CombatSharedPath = fHk2BSScaleSC_CombatSharedPath;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatSharedPath

// @f4 0x142bc5d30
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatSharedPath {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatSharedPath

// @f4 0x142bc5d90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatSharedPath {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatSharedPath()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatSharedPath

// @f4 0x142bc5da0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatSharedPath_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatSharedPath_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatSharedPath_2

// @f4 0x142bc5db0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatSharedPath_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatSharedPath_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatSharedPath_3
