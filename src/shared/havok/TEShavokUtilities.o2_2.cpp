// Functions of shared/havok/TEShavokUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <string.h>
#include "NiExtraData.h"
#include "NiObject.h"
#include "Setting.h"
#include "havok_base.h"
#include "NiRefObject.h"

// @f4 0x14063b7c0
namespace ns_lambda_3917b636_operator_call_TEShavokUtilities {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_operator_call_TEShavokUtilities(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(&BSTSingletonSDMBase_pinstanceS_4->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_TEShavokUtilities

// @f4 0x14063b810
namespace ns_lambda_4b841932_operator_call_TEShavokUtilities {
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

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(DispatchSink* sink, Record* record);

bool lambda_4b841932_operator_call_TEShavokUtilities(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_4;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_TEShavokUtilities

// @f4 0x14063b860
namespace ns_TESHavokUtilities_GetSceneGraphMass {
// Reads the value into the record.  src: reasoned name
extern "C" void BSVisit_TraverseScenegraphNPCollision_lambda_499c6ed8(void* a1, void* aRecord);

// Reads the value and returns it.
// src: reasoned name
float TESHavokUtilities_GetSceneGraphMass(void* a1)
{
    float value = 0.0f;
    void* record = &value;
    BSVisit_TraverseScenegraphNPCollision_lambda_499c6ed8(a1, &record);
    return value;
}
}   // namespace ns_TESHavokUtilities_GetSceneGraphMass

// @f4 0x14063b8a0
namespace ns_TESHavokUtilities_GetTotalBuoyancy {
class hkAabb;
class hkcdVertex;
class hkVector4f;
class hkTransformf;
class hknpShapeSignals;
struct hknpShapeKeyMask;

struct hknpShapeType {
    enum Enum : unsigned char;
};

class hknpShape : public hkReferencedObject {
public:
    enum { IS_COMPOSITE = 4 };

    struct GetShapeKeysConfig {
        unsigned int m_key;
        int m_numKeyBits;
        const hknpShapeKeyMask* m_mask;
        unsigned int m_flags;

        GetShapeKeysConfig() : m_key(~0u), m_numKeyBits(0), m_mask(0), m_flags(0) {}
    };

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(const hkVector4f&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(const unsigned char*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual void getFaceVertices();
    virtual void getSupportingFace();
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances();
    virtual void getSignedDistanceContacts();
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, const GetShapeKeysConfig&) const;

    unsigned short m_flags;
};

template <int BatchSize>
class hknpShapeKeyIterator {
public:
    hknpShapeKeyIterator(const hknpShape& shape, const hknpShape::GetShapeKeysConfig& config)
        : m_shape(&shape), m_config(config)
    {
        fetch(~0u);
    }

    bool isValid() const { return m_index < m_count; }
    unsigned int getKey() const { return m_keys[m_index]; }

    void next()
    {
        ++m_index;
        if (m_count == BatchSize && m_index >= BatchSize)
            fetch(m_keys[BatchSize - 1]);
    }

private:
    void fetch(unsigned int previous)
    {
        m_keys[0] = ~0u;
        m_count = m_shape->getShapeKeys(m_keys, BatchSize, previous, m_config);
        m_index = 0;
    }

    const hknpShape* m_shape;
    hknpShape::GetShapeKeysConfig m_config;
    unsigned int m_keys[BatchSize];
    int m_count;
    int m_index;
};

class CFilter {
public:
    explicit CFilter(unsigned int filter) : m_filter(filter) {}

    int GetLayer() const { return m_filter & 0x7f; }
    int GetBipedPart() const { return (m_filter >> 8) & 0x1f; }

private:
    unsigned int m_filter;
};

class hknpBody {
public:
    unsigned char m_transformAndFlags[0x44];
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
};

class BGSMaterialType {
public:
    static BGSMaterialType* GetMaterialFromID(unsigned int id);

    unsigned char m_formAndMaterial[0x78];
    float fBuoyancy;
};

namespace bhkUtilFunctions {
    unsigned int GetMaterialForShape(const hknpShape* shape, unsigned int key);
}

extern SettingT<GameSettingCollection> fBuoyancyMultBody;
extern SettingT<GameSettingCollection> fBuoyancyMultExtremity;
extern "C" const float real_3f800000;

namespace TESHavokUtilities {

// src: PC_PDB_2019 0x14063b8a0
float GetTotalBuoyancy(const hknpBody& arBody)
{
    float buoyancy = 0.0f;
    if (arBody.m_shape->m_flags & hknpShape::IS_COMPOSITE) {
        int count = 0;
        for (hknpShapeKeyIterator<64> it(*arBody.m_shape, hknpShape::GetShapeKeysConfig());
             it.isValid(); it.next()) {
            const unsigned int materialId = bhkUtilFunctions::GetMaterialForShape(arBody.m_shape, it.getKey());
            float shapeBuoyancy = 0.0f;
            const BGSMaterialType* material = BGSMaterialType::GetMaterialFromID(materialId);
            if (material)
                shapeBuoyancy = material->fBuoyancy;
            buoyancy += shapeBuoyancy;
            ++count;
        }
        if (count > 0)
            buoyancy /= static_cast<float>(count);
    } else {
        const unsigned int materialId = bhkUtilFunctions::GetMaterialForShape(arBody.m_shape, ~0u);
        buoyancy = 0.0f;
        const BGSMaterialType* material = BGSMaterialType::GetMaterialFromID(materialId);
        if (material)
            buoyancy = material->fBuoyancy;
    }

    const CFilter filter(arBody.m_collisionFilterInfo);
    const int layer = filter.GetLayer();
    float multiplier = real_3f800000;
    if (layer == 8 || layer == 32 || layer == 33) {
        if (buoyancy > 0.0f) {
            switch (filter.GetBipedPart()) {
            case 6: case 7: case 9: case 10: case 12:
            case 13: case 15: case 16: case 22:
                multiplier = fBuoyancyMultExtremity.uValue.f;
                break;
            case 17: case 18: case 19: case 20: case 21:
                multiplier = 0.0f;
                break;
            case 1: case 2: case 3: case 4: case 5:
            case 8: case 11: case 14:
                multiplier = fBuoyancyMultBody.uValue.f;
                break;
            }
        } else {
            multiplier = fBuoyancyMultBody.uValue.f;
        }
    }
    return multiplier * buoyancy;
}

}
}   // namespace ns_TESHavokUtilities_GetTotalBuoyancy

// @f4 0x14063bac0
namespace ns_TESHavokUtilities_GetMaterialBuoyancy {
struct Result0;

struct Result0
{
	char pad00[0x78];
	float f78;
};

Result0* BGSMaterialType_GetMaterialFromID();

float TESHavokUtilities_GetMaterialBuoyancy()
{
	Result0* r0 = BGSMaterialType_GetMaterialFromID();
	Result0* v0 = r0;
	if (v0)
	{
	return v0->f78;
	}
	return 0.0f;
}
}   // namespace ns_TESHavokUtilities_GetMaterialBuoyancy

// @f4 0x14063baf0
namespace ns_TESHavokUtilities_FindBodyIdRef {
// src: PC_PDB_2019 0x14063baf0
void* bhkNPCollisionObject_Getbhk_hknpBSWorld_hknpBodyId(void* world, const void* bodyId);
void* TESObjectREFR_FindReferenceFor3D(void* obj);

struct BodyId { uint32_t value; };
struct BhkBody { uint8_t pad[0x10]; void* node; };
struct Ref { uint32_t pad; };

Ref* TESHavokUtilities_FindBodyIdRef(void* world, BodyId id)
{
    Ref* result = nullptr;
    BhkBody* body = (BhkBody*)bhkNPCollisionObject_Getbhk_hknpBSWorld_hknpBodyId(world, &id);
    if (body)
        result = (Ref*)TESObjectREFR_FindReferenceFor3D(body->node);
    return result;
}
}   // namespace ns_TESHavokUtilities_FindBodyIdRef

// @f4 0x14063bbe0
namespace ns_TESHavokUtilities_NotifyReferenceOfDynamicMovement {
class NiAVObject;
class Actor;

class TESObjectREFR {
public:
    NiAVObject* Get3D() const { return virtuals->Get3D(this); }

    const Actor* AsActor() const {
        const uint8_t kActorReference = 0x41;
        return formType == kActorReference ? reinterpret_cast<const Actor*>(this) : nullptr;
    }

private:
    struct Virtuals {
        void (*precedingSlots[140])();
        NiAVObject* (*Get3D)(const TESObjectREFR*);
    };
    const Virtuals* virtuals;
    unsigned char formState[0x12];
    uint8_t formType;
};

class NiRTTI {
public:
    const char* name;
    const NiRTTI* parent;

    bool DerivesFrom(const NiRTTI& base) const {
        for (const NiRTTI* type = this; type; type = type->parent) {
            if (type == &base) {
                return true;
            }
        }
        return false;
    }
};

extern "C" const NiRTTI bhkNPCollisionProxyObject_ms_RTTI;

class NiCollisionObject {
public:
    virtual ~NiCollisionObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
};

class NiAVObject {
public:
    unsigned char sceneObjectState[0x100];
    NiCollisionObject* collisionObject;
};

class bhkNPCollisionObjectBase : public NiCollisionObject {
public:
    bool IsDynamicMoving() const { return state.dynamicMoving != 0; }

    void SetDynamicMoving(bool moving) {
        if (moving) {
            state.dynamicMoving = 1;
        } else {
            state.dynamicMoving = 0;
        }
    }
    void MarkMovementChanged() { state.movementChanged = 1; }

private:
    unsigned char collisionState[0x10];
    struct {
        uint16_t : 2;
        uint16_t dynamicMoving : 1;
        uint16_t movementChanged : 1;
    } state;
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* object);
};

class bhkNPCollisionProxyObject : public bhkNPCollisionObjectBase {};

namespace bhkUtilFunctions {
bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* object);
}

namespace TESHavokUtilities {
// src: PC_PDB_2019 0x14063bbe0
bool NotifyReferenceOfDynamicMovement(const TESObjectREFR& reference, bool moving) {
    bool updated = false;
    NiAVObject* object = reference.Get3D();
    bhkNPCollisionObjectBase* collision = nullptr;
    if (reference.AsActor()) {
        collision = bhkUtilFunctions::FindFirstCollisionObject(object);
    } else if (object && object->collisionObject) {
        collision = bhkNPCollisionObject::GetbhkNPCollisionObject(object);
        if (!collision) {
            NiCollisionObject* attached = object->collisionObject;
            if (attached) {
                const NiRTTI* type = attached->GetRTTI();
                if (type && type->DerivesFrom(bhkNPCollisionProxyObject_ms_RTTI)) {
                    collision = static_cast<bhkNPCollisionProxyObject*>(object->collisionObject);
                }
            }
        }
    }
    if (collision && collision->IsDynamicMoving() != moving) {
        updated = true;
        collision->SetDynamicMoving(moving);
        if (moving) {
            collision->MarkMovementChanged();
        }
    }
    return updated;
}
}
}   // namespace ns_TESHavokUtilities_NotifyReferenceOfDynamicMovement

// @f4 0x14063bcd0
namespace ns_TESHavokUtilities_CheckTransChangeCallback {
struct Task
{
    uint8_t unknown000[0x100];
    void* queue;
};

struct Info
{
    uint32_t state;
    uint32_t flags;
    uint32_t counter;
};

struct Wrapper
{
    Info* info;
};

bool BSVisit_TraverseScenegraphNPCollision_lambda_622235e1(Task* task, Wrapper* wrapper);

bool TESHavokUtilities_CheckTransChangeCallback(Task* task)
{
    if (task == NULL || task->queue != NULL)
        return true;
    Info info = {};
    Wrapper wrapper = { &info };
    BSVisit_TraverseScenegraphNPCollision_lambda_622235e1(task, &wrapper);
    if (info.state == 0 || info.counter != 0 || info.flags != 0)
        return true;
    return false;
}
}   // namespace ns_TESHavokUtilities_CheckTransChangeCallback

// @f4 0x14063bd30
namespace ns_TESHavokUtilities_InspectHavokObjects {
// Second argument points at an 8-byte value the callee reads.
void BSVisit_TraverseScenegraphNPCollision_lambda_b390bd1b(void* owner, void* value);

void TESHavokUtilities_InspectHavokObjects(void* owner, void* value)
{
    void* saved = value;
    BSVisit_TraverseScenegraphNPCollision_lambda_b390bd1b(owner, &saved);
}
}   // namespace ns_TESHavokUtilities_InspectHavokObjects

// @f4 0x14063bdc0
namespace ns_TESHavokUtilities_Should3DRagDoll {
struct FORM;
struct BSTDefaultScatterTable;
struct BSTSmartPointerIntrusiveRefCount;
struct BGSBehaviorRootData;
class BaseFormComponent;
class TESFile;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class BSFixedString;
class BGSLocation;
class NiPoint3;
class NiPoint3A;
class NiTransform;
class NiNode;
class DialogueResponse;
class ActorCause;
class BGSObjectInstance;
class BGSEquipSlot;
class BGSEquipIndex;
class TESBoundObject;
class ExtraDataList;
class MagicCaster;
class MagicTarget;
class TESModel;
class BipedAnim;
class TESObjectWEAP;
class TESContainer;
class TESObjectCELL;
class NiAVObject;
template <class Key, class Value, class Table> class BSTHashMap;
template <class T, class RefManager> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BGSObjectInstanceT;
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle;
template <class T, class Handle> class BSPointerHandle;
enum ITEM_REMOVE_REASON;
namespace MagicSystem { enum CastingSource; }

// Virtual slot names come from the symbol map (TESForm and TESObjectREFR vtables);
// slots it does not name are UnknownVirtual<offset>. Parameter names are guesses.
class TESForm
{
public:
    virtual ~TESForm();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void CopyComponent(BaseFormComponent* component);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* file);
    virtual void UnknownVirtual050();
    virtual bool LoadEdit(TESFile* file);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* map);
    virtual bool AddChange(int flags);
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual bool CheckSaveGame(BGSSaveFormBuffer* buf) const;
    virtual void SaveGame(BGSSaveFormBuffer* buf);
    virtual void LoadGame(BGSLoadFormBuffer* buf);
    virtual void InitLoadGame(BGSLoadFormBuffer* buf);
    virtual void FinishLoadGame(BGSLoadFormBuffer* buf);
    virtual void Revert(BGSLoadFormBuffer* buf);
    virtual void InitItemImpl();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void GetFormDetailedString(char* buffer, unsigned int size) const;
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual bool GetObstacle() const;
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual const char* GetTextForParsedSubTag(const BSFixedString& tag) const;
    virtual void Copy(TESForm* src);
    virtual bool BelongsInGroup(FORM* group, bool a, bool b);
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void SetFormID(unsigned int formID, bool updateFile);
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;
};

class TESObjectREFR : public TESForm
{
public:
    struct RemoveItemData;

    virtual void Predestroy();
    virtual void UnknownVirtual258();
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool GetEditorLocation(NiPoint3& position, NiPoint3& rotation, TESForm*& location, TESForm* defaultLocation);
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void Update3DPosition(bool warp);
    virtual void UpdateSoundCallBack(bool endSound);
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual bool UpdateInDialogue(DialogueResponse* response, bool unused);
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void StopCurrentDialogue(bool force);
    virtual void FadeCurrentDialogue();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void SetActorCause(ActorCause* cause);
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual float GetActorHeightOrRefBound() const;
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void SetStartingPosition(const NiPoint3& position);
    virtual void UpdateRefLight(float delta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData& data);
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance& object, const BGSEquipSlot* slot);
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void AddObjecttoContainer(TESBoundObject* object, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> extra, int count, TESObjectREFR* oldContainer, ITEM_REMOVE_REASON reason);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource source);
    virtual MagicTarget* GetMagicTarget();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual bool DetachHavok(NiAVObject* object3D);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool backgroundLoading);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject* object3D, bool queue3DTasks);
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual NiAVObject* Get3D(bool firstPerson) const;
    virtual NiAVObject* Get3D() const;
    virtual void UnknownVirtual468();
    virtual void UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual TESModel* GetTESModel() const;
    virtual void UnknownVirtual488();
    virtual void GetPhysicsTransform(NiTransform& transform) const;
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual bool GetBehaviorRootData(bool firstPerson, BSScrapArray<BGSBehaviorRootData>& data) const;
    virtual void UnknownVirtual4C0();
protected:
    virtual bool InitNonNPCAnimation(NiNode& node);
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode& node);
public:
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UpdateAnimation(float delta);
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetCurrentBiped() const;
    virtual void UnknownVirtual520();
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& weapon, BGSEquipIndex index);
    virtual void UnknownVirtual530();
    virtual void CreateInventoryList(const TESContainer* container);
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void SetObjectReference(TESBoundObject* object);
    virtual void UnknownVirtual558();
    virtual void GetLinearVelocity(NiPoint3& velocity) const;
    virtual void ApplyMovementDelta(float delta, const NiPoint3A& translation, const NiPoint3& rotation);
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void Disable();
    virtual void ResetInventory(bool leveledOnly);
    virtual NiAVObject* GetCurrent3D() const;
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();
    virtual void UnknownVirtual5C8();
    virtual void UnknownVirtual5D0();
    virtual void UnknownVirtual5D8();
    virtual void UnknownVirtual5E0();
    virtual void SaveGameTest();
    virtual void UnknownVirtual5F0();
    virtual void SetParentCell(TESObjectCELL* cell);
    virtual bool IsDead(bool notEssential) const;
};

class Actor : public TESObjectREFR
{
public:
    bool IsKnockedOut() const;
};

class NiObjectNET {};
class NiAVObject : public NiObjectNET {};

class NiIntegerExtraData : public NiExtraData
{
public:
    int m_iValue;
};

class BSXFlags : public NiIntegerExtraData
{
public:
    static BSXFlags* Find(NiObjectNET*);
};

namespace TESHavokUtilities
{
// src: PC_PDB_2019 0x14063bdc0
bool Should3DRagDoll(const TESObjectREFR* apRef, NiAVObject* ap3D)
{
    enum { FORM_TYPE_ACTOR = 0x41 };
    bool bRagDoll = false;
    const Actor* pActor = 0;
    if (apRef)
        pActor = apRef->cFormType == FORM_TYPE_ACTOR ? static_cast<const Actor*>(apRef) : 0;
    if (pActor)
    {
        if (apRef->IsDead(false) || pActor->IsKnockedOut())
            bRagDoll = true;
    }
    else
    {
        const BSXFlags* pFlags = BSXFlags::Find(ap3D);
        const int ragDollMask = 0x48;
        const int ragDollFlags = pFlags ? (pFlags->m_iValue & ragDollMask) : 0;
        if (ragDollFlags == ragDollMask)
            bRagDoll = true;
    }
    return bRagDoll;
}
}
}   // namespace ns_TESHavokUtilities_Should3DRagDoll

// @f4 0x14063bf40
namespace ns_TESHavokUtilities_AddExplosionImpulse {
struct Output
{
    void* result;
    uint32_t state;
};

struct CallArgs
{
    void** value4Addr;
    float* value3Addr;
    void* value2;
    Output* output;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_4e443c26(void* context, CallArgs* args);
void hknpBSWorld_unmarkForRead(void* result);
void hknpBSWorld_unmarkForWrite(void* result);

void TESHavokUtilities_AddExplosionImpulse(void* context, void* value2, float value3, void* value4)
{
    CallArgs args;
    Output output;

    args.value2 = value2;
    output.result = 0;
    args.value4Addr = &value4;
    args.value3Addr = &value3;
    output.state = 2;
    args.output = &output;

    BSVisit_TraverseScenegraphNPCollision_lambda_4e443c26(context, &args);

    if (output.result != 0)
    {
        if (output.state == 0)
            hknpBSWorld_unmarkForRead(output.result);
        else
            hknpBSWorld_unmarkForWrite(output.result);
    }
}
}   // namespace ns_TESHavokUtilities_AddExplosionImpulse
