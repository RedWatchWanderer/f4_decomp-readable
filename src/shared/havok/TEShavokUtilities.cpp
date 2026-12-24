// Functions of shared/havok/TEShavokUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <emmintrin.h>
#include <utility>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14063e400
namespace ns_lambda_b390bd1b_operator_call {
uint64_t bhkNPCollisionObject_GetShape(uint64_t);
uint64_t bhkUtilFunctions_GetTriangleCountOfShape(uint64_t);

uint32_t lambda_b390bd1b_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = bhkNPCollisionObject_GetShape(arg2);
    const uint64_t callResult2 = bhkUtilFunctions_GetTriangleCountOfShape(callResult1);
    *reinterpret_cast<uint32_t*>(value1) = (*reinterpret_cast<const uint32_t*>(value1) + static_cast<uint32_t>(callResult2));
    return 0;
}
}   // namespace ns_lambda_b390bd1b_operator_call

// @f4 0x14063e440
namespace ns_lambda_622235e1_operator_call {
struct Info
{
	char pad00[0x40];
	uint32_t flags;             // 0x40
};

struct Counts
{
	uint32_t a;     // 0x0
	uint32_t b;     // 0x4
	uint32_t c;     // 0x8
};

struct Obj;
Info* bhkNPCollisionObject_GetBody(Obj* obj);
int* bhkNPCollisionObject_GetBodyId(Obj* obj, int* out);

struct Holder
{
	Counts* counts;
	int lambda_622235e1_operator_call(Obj* obj);
};

int Holder::lambda_622235e1_operator_call(Obj* obj)
{
	int value;
	if (*bhkNPCollisionObject_GetBodyId(obj, &value) != 0x7fffffff) {
		Info* info = bhkNPCollisionObject_GetBody(obj);
		if (info) {
			uint32_t flags = info->flags;
			if (flags & 1)
				++counts->c;
			else if (flags & 4)
				++counts->b;
			else
				++counts->a;
		}
	}
	return 0;
}
}   // namespace ns_lambda_622235e1_operator_call

// @f4 0x14063e4d0
namespace ns_lambda_499c6ed8_operator_call {
float bhkNPCollisionObject_GetMass(uint64_t);

uint32_t lambda_499c6ed8_operator_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
        if (!(value91 == 0)) {
            const uint8_t value181 = *reinterpret_cast<const uint8_t*>(value91 + 0x108);
            if (!((value181 & 1) != 0)) {
                const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg1);
                const float callResult381 = bhkNPCollisionObject_GetMass(arg2);
                const float value431 = *reinterpret_cast<const float*>(value321);
                *reinterpret_cast<float*>(value321) = (callResult381 + value431);
            }
        }
    }
    return 0;
}
}   // namespace ns_lambda_499c6ed8_operator_call

// @f4 0x14063eb00
namespace ns_lambda_dcd4d85f_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_dcd4d85f_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(&BSTSingletonSDMBase_pinstanceS->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_dcd4d85f_operator_call

// @f4 0x14063eb80
namespace ns_lambda_16ae1485_operator_call {
extern char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* registry, void* item, uint32_t value);

struct ItemRegisterVisitor {
    uint32_t value;

    bool operator()(void* const& item) const;
};

// src: reasoned name (visitor: registers each non-null item with the global registry; never stops the walk)
bool ItemRegisterVisitor::operator()(void* const& item) const
{
    if (item)
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, item, value);
    return false;
}
}   // namespace ns_lambda_16ae1485_operator_call

// @f4 0x14063ec10
namespace ns_lambda_88ea4e13_operator_call {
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

extern Dispatcher* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(DispatchSink* sink, Record* record);

bool lambda_88ea4e13_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_88ea4e13_operator_call

// @f4 0x14063ec60
namespace ns_lambda_88ea4e13_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_88ea4e13_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_88ea4e13_helper_func_cdecl

// @f4 0x14063ece0
namespace ns_lambda_3a4f4276_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_3a4f4276_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_3a4f4276_operator_call

// @f4 0x14063ed00
namespace ns_lambda_3a4f4276_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_3a4f4276_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_3a4f4276_helper_func_cdecl

// @f4 0x14063ed30
namespace ns_bhkNPCollisionObject_GetProperty_unsigned_int {
struct hknpBodyId
{
    enum { INVALID = 0x7fffffff };
    bool isValid() const { return m_value != INVALID; }
    uint32_t m_value;
};

class hknpThreadSafetyCheck
{
public:
    // acquireReadAccess
    void hknpThreadSafetyCheck_acquireReadAccess() throw();
    // releaseReadAccess
    void hknpThreadSafetyCheck_releaseReadAccess() throw();
};

namespace hknpBodyManager
{
struct PropertyBuffer
{
    char pad00[8];
    uint32_t* m_occupancy;          // 0x08
    char pad10[8];
    uint32_t m_numEntries;          // 0x18
    char pad1c[4];
    char* m_data;                   // 0x20

    bool isOccupied(uint32_t id) const { return (m_occupancy[(int)id >> 5] >> (id & 0x1f)) & 1; }
};
}

template <class K> struct hkMapOperations {};

template <class K, class V, class Ops>
class hkMapBase
{
public:
    // getWithDefault
    V hkMapBase_getWithDefault_u_short_hknpBodyManager_PropertyBuffer(K key, V def) const throw();
    void* m_elem;
    uint32_t m_numElems;
    uint32_t m_hashMod;
};

class hknpBSWorld
{
public:
    char pad000[0x58];
    hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer*, hkMapOperations<unsigned short> > m_propertyMap;   // 0x58
    char pad068[0x690 - 0x68];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690

    struct ReadLock
    {
        ReadLock(hknpThreadSafetyCheck& c) : m_check(c) { m_check.hknpThreadSafetyCheck_acquireReadAccess(); }
        ~ReadLock() { m_check.hknpThreadSafetyCheck_releaseReadAccess(); }
        hknpThreadSafetyCheck& m_check;
    };
    template <class T>
    __forceinline T* getProp(hknpBodyId id, unsigned short key) const
    {
        hknpBodyManager::PropertyBuffer* buffer = m_propertyMap.hkMapBase_getWithDefault_u_short_hknpBodyManager_PropertyBuffer(key, 0);
        if (buffer && buffer->m_numEntries > id.m_value && buffer->isOccupied(id.m_value))
            return (T*)buffer->m_data + id.m_value;
        return 0;
    }
    template <class T>
    __forceinline T* getBodyProperty(hknpBodyId id, unsigned short key) const
    {
        ReadLock lock(m_threadSafetyCheck);
        return getProp<T>(id, key);
    }
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* bhkPhysicsSystem_getWorld() const throw();   // getWorld
};

template <class T>
class NiPointer { public: T* m_pObject; };

class bhkNPCollisionObject_14063ed30
{
public:
    bool bhkNPCollisionObject_GetProperty_unsigned_int(unsigned short key, unsigned int& arPropOut) const;
    hknpBodyId bhkNPCollisionObject_GetBodyId() const throw();   // GetBodyId

    char pad00[0x20];
    NiPointer<bhkPhysicsSystem> spSystem;       // 0x20
    uint32_t uiSystemBodyIdx;                   // 0x28
};

// addr: 0x14063ed30
// src: public symbol name, PC_PDB_2019 0x14063ed30
// bhkNPCollisionObject::GetProperty<unsigned int>(key, arPropOut)
bool bhkNPCollisionObject_14063ed30::bhkNPCollisionObject_GetProperty_unsigned_int(unsigned short key, unsigned int& arPropOut) const
{
    uint32_t* prop = 0;
    hknpBodyId bodyId = bhkNPCollisionObject_GetBodyId();
    if (bodyId.isValid())
    {
        prop = spSystem.m_pObject->bhkPhysicsSystem_getWorld()->getBodyProperty<uint32_t>(bodyId, key);
        if (prop)
            arPropOut = *prop;
    }
    return prop != 0;
}
}   // namespace ns_bhkNPCollisionObject_GetProperty_unsigned_int

// @f4 0x14063ee00
namespace ns_bhkNPCollisionObject_GetProperty_float {
struct hknpBodyId
{
    enum { INVALID = 0x7fffffff };
    bool isValid() const { return m_value != INVALID; }
    uint32_t m_value;
};

class hknpThreadSafetyCheck
{
public:
    // acquireReadAccess
    void hknpThreadSafetyCheck_acquireReadAccess() throw();
    // releaseReadAccess
    void hknpThreadSafetyCheck_releaseReadAccess() throw();
};

namespace hknpBodyManager
{
struct PropertyBuffer
{
    char pad00[8];
    uint32_t* m_occupancy;          // 0x08
    char pad10[8];
    uint32_t m_numEntries;          // 0x18
    char pad1c[4];
    char* m_data;                   // 0x20

    bool isOccupied(uint32_t id) const { return (m_occupancy[(int)id >> 5] >> (id & 0x1f)) & 1; }
};
}

template <class K> struct hkMapOperations {};

template <class K, class V, class Ops>
class hkMapBase
{
public:
    // getWithDefault
    V hkMapBase_getWithDefault_u_short_hknpBodyManager_PropertyBuffer(K key, V def) const throw();
    void* m_elem;
    uint32_t m_numElems;
    uint32_t m_hashMod;
};

class hknpBSWorld
{
public:
    char pad000[0x58];
    hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer*, hkMapOperations<unsigned short> > m_propertyMap;   // 0x58
    char pad068[0x690 - 0x68];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690

    struct ReadLock
    {
        ReadLock(hknpThreadSafetyCheck& c) : m_check(c) { m_check.hknpThreadSafetyCheck_acquireReadAccess(); }
        ~ReadLock() { m_check.hknpThreadSafetyCheck_releaseReadAccess(); }
        hknpThreadSafetyCheck& m_check;
    };
    template <class T>
    __forceinline T* getProp(hknpBodyId id, unsigned short key) const
    {
        hknpBodyManager::PropertyBuffer* buffer = m_propertyMap.hkMapBase_getWithDefault_u_short_hknpBodyManager_PropertyBuffer(key, 0);
        if (buffer && buffer->m_numEntries > id.m_value && buffer->isOccupied(id.m_value))
            return (T*)buffer->m_data + id.m_value;
        return 0;
    }
    template <class T>
    __forceinline T* getBodyProperty(hknpBodyId id, unsigned short key) const
    {
        ReadLock lock(m_threadSafetyCheck);
        return getProp<T>(id, key);
    }
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* bhkPhysicsSystem_getWorld() const throw();   // getWorld
};

template <class T>
class NiPointer { public: T* m_pObject; };

class bhkNPCollisionObject_14063ed30
{
public:
    bool bhkNPCollisionObject_GetProperty_float(unsigned short key, unsigned int& arPropOut) const;
    hknpBodyId bhkNPCollisionObject_GetBodyId() const throw();   // GetBodyId

    char pad00[0x20];
    NiPointer<bhkPhysicsSystem> spSystem;       // 0x20
    uint32_t uiSystemBodyIdx;                   // 0x28
};

// addr: 0x14063ed30
// src: public symbol name, PC_PDB_2019 0x14063ed30
// bhkNPCollisionObject::GetProperty<unsigned int>(key, arPropOut)
bool bhkNPCollisionObject_14063ed30::bhkNPCollisionObject_GetProperty_float(unsigned short key, unsigned int& arPropOut) const
{
    uint32_t* prop = 0;
    hknpBodyId bodyId = bhkNPCollisionObject_GetBodyId();
    if (bodyId.isValid())
    {
        prop = spSystem.m_pObject->bhkPhysicsSystem_getWorld()->getBodyProperty<uint32_t>(bodyId, key);
        if (prop)
            arPropOut = *prop;
    }
    return prop != 0;
}
}   // namespace ns_bhkNPCollisionObject_GetProperty_float

// @f4 0x14063f110
namespace ns_bhkNPCollisionObject_SetProperty_unsigned_int {
// addr: 0x14063f190
// src: public symbol names, PC_PDB_2019 0x14063f190

struct BodyId {
    unsigned int value;
    BodyId() {}
};

struct ThreadSafetyCheck {
    uint8_t unk00[8];
};

struct BodyManager {
    uint8_t unk00[0x680];
};

struct World {
    uint8_t unk00[0x10];
    BodyManager bodyManager;
    ThreadSafetyCheck threadSafety;
};

struct PhysicsSystem;

struct CollisionObject {
    uint8_t unk00[0x20];
    PhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
    BodyId bhkNPCollisionObject_GetBodyId() const throw();
    bool bhkNPCollisionObject_SetProperty_unsigned_int(unsigned short key, const float& arProp);
};

World* bhkPhysicsSystem_accessWorld(PhysicsSystem* system) throw();
void hknpThreadSafetyCheck_acquireWriteAccess(ThreadSafetyCheck* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(ThreadSafetyCheck* check) throw();
void hknpBodyManager_setProperty_unsigned_int(BodyManager* manager, BodyId id, unsigned short key, const float& value) throw();

struct WriteGuard {
    ThreadSafetyCheck& check;
    WriteGuard(ThreadSafetyCheck& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

bool CollisionObject::bhkNPCollisionObject_SetProperty_unsigned_int(unsigned short key, const float& arProp)
{
    BodyId tmp = bhkNPCollisionObject_GetBodyId();
    BodyId bodyId = tmp;
    if (bodyId.value != 0x7fffffff) {
        World* world = bhkPhysicsSystem_accessWorld(spSystem);
        WriteGuard guard(world->threadSafety);
        hknpBodyManager_setProperty_unsigned_int(&world->bodyManager, bodyId, key, arProp);
    }
    return false;
}
}   // namespace ns_bhkNPCollisionObject_SetProperty_unsigned_int

// @f4 0x14063f190
namespace ns_bhkNPCollisionObject_SetProperty_float {
// addr: 0x14063f190
// src: public symbol names, PC_PDB_2019 0x14063f190

struct BodyId {
    unsigned int value;
    BodyId() {}
};

struct ThreadSafetyCheck {
    uint8_t unk00[8];
};

struct BodyManager {
    uint8_t unk00[0x680];
};

struct World {
    uint8_t unk00[0x10];
    BodyManager bodyManager;
    ThreadSafetyCheck threadSafety;
};

struct PhysicsSystem;

struct CollisionObject {
    uint8_t unk00[0x20];
    PhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
    BodyId bhkNPCollisionObject_GetBodyId() const throw();
    bool bhkNPCollisionObject_SetProperty_float(unsigned short key, const float& arProp);
};

World* bhkPhysicsSystem_accessWorld(PhysicsSystem* system) throw();
void hknpThreadSafetyCheck_acquireWriteAccess(ThreadSafetyCheck* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(ThreadSafetyCheck* check) throw();
void hknpBodyManager_setProperty_float(BodyManager* manager, BodyId id, unsigned short key, const float& value) throw();

struct WriteGuard {
    ThreadSafetyCheck& check;
    WriteGuard(ThreadSafetyCheck& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

bool CollisionObject::bhkNPCollisionObject_SetProperty_float(unsigned short key, const float& arProp)
{
    BodyId tmp = bhkNPCollisionObject_GetBodyId();
    BodyId bodyId = tmp;
    if (bodyId.value != 0x7fffffff) {
        World* world = bhkPhysicsSystem_accessWorld(spSystem);
        WriteGuard guard(world->threadSafety);
        hknpBodyManager_setProperty_float(&world->bodyManager, bodyId, key, arProp);
    }
    return false;
}
}   // namespace ns_bhkNPCollisionObject_SetProperty_float

// @f4 0x14063f210
namespace ns_bhkNPCollisionObject_SetProperty_bool {
// addr: 0x14063f190
// src: public symbol names, PC_PDB_2019 0x14063f190

struct BodyId {
    unsigned int value;
    BodyId() {}
};

struct ThreadSafetyCheck {
    uint8_t unk00[8];
};

struct BodyManager {
    uint8_t unk00[0x680];
};

struct World {
    uint8_t unk00[0x10];
    BodyManager bodyManager;
    ThreadSafetyCheck threadSafety;
};

struct PhysicsSystem;

struct CollisionObject {
    uint8_t unk00[0x20];
    PhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
    BodyId bhkNPCollisionObject_GetBodyId() const throw();
    bool bhkNPCollisionObject_SetProperty_bool(unsigned short key, const float& arProp);
};

World* bhkPhysicsSystem_accessWorld(PhysicsSystem* system) throw();
void hknpThreadSafetyCheck_acquireWriteAccess(ThreadSafetyCheck* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(ThreadSafetyCheck* check) throw();
void hknpBodyManager_setProperty_bool(BodyManager* manager, BodyId id, unsigned short key, const float& value) throw();

struct WriteGuard {
    ThreadSafetyCheck& check;
    WriteGuard(ThreadSafetyCheck& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

bool CollisionObject::bhkNPCollisionObject_SetProperty_bool(unsigned short key, const float& arProp)
{
    BodyId tmp = bhkNPCollisionObject_GetBodyId();
    BodyId bodyId = tmp;
    if (bodyId.value != 0x7fffffff) {
        World* world = bhkPhysicsSystem_accessWorld(spSystem);
        WriteGuard guard(world->threadSafety);
        hknpBodyManager_setProperty_bool(&world->bodyManager, bodyId, key, arProp);
    }
    return false;
}
}   // namespace ns_bhkNPCollisionObject_SetProperty_bool

// @f4 0x14063f290
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_499c6ed8 {
struct Node;
struct Leaf;

class Object {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node* AsNode();
};

class SubObject {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void* UnkC8();
};

struct Node {
    uint8_t unk00[0x100];
    SubObject* sub;
    uint8_t unk108[0x20];
    Object** children;
    uint16_t capacity;
    uint16_t count;
};

struct SubInner {
    uint8_t unk00[0x10];
    void* unk10;
};

struct SubInner2 {
    uint8_t unk00[0x108];
    uint8_t flags;
};

float bhkNPCollisionObject_GetMass(SubObject* sub);

int BSVisit_TraverseScenegraphNPCollision_lambda_499c6ed8(Object* object, float** accumulator)
{
    int result = 0;
    if (object) {
        SubObject* sub = ((Node*)object)->sub;
        if (sub) {
            if (sub->UnkC8()) {
                SubInner* inner = (SubInner*)sub;
                if (inner->unk10) {
                    SubInner2* inner2 = (SubInner2*)inner->unk10;
                    if (!(inner2->flags & 1)) {
                        float* target = *accumulator;
                        float value = bhkNPCollisionObject_GetMass(sub);
                        *target = *target + value;
                    }
                }
                result = 0;
            }
        }

        Node* node = object->AsNode();
        if (node) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphNPCollision_lambda_499c6ed8(child, accumulator);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_499c6ed8

// @f4 0x14063f370
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4e443c26 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_4e443c26_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_4e443c26(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_4e443c26_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_4e443c26(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4e443c26

// @f4 0x14063f450
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_622235e1 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_622235e1_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_622235e1(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_622235e1_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_622235e1(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_622235e1

// @f4 0x14063f530
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_b390bd1b {
extern "C" void* bhkNPCollisionObject_GetShape(void* c);
extern "C" uint32_t bhkUtilFunctions_GetTriangleCountOfShape(void* p);

struct NiNode;
struct ColObj {
    virtual void v0();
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
    virtual void* Check();

};
struct NiAVObject {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode* IsNode();
    uint8_t pad08[0xf8];
    ColObj* colObj;
};
struct NiNode : public NiAVObject {
    uint8_t pad108[0x20];
    NiAVObject** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor {
    uint32_t* pTotal;
    uint32_t operator()(ColObj* c) const {
        *pTotal += bhkUtilFunctions_GetTriangleCountOfShape(bhkNPCollisionObject_GetShape(c));
        return 0;
    }
};

// Recursively traverses scenegraph collision objects and applies the visitor.
// src: PC_PDB_2019 0x14063f530
uint32_t Traverse(NiAVObject* obj, Functor& fn) {
    uint32_t res = 0;
    if (obj) {
        ColObj* col = obj->colObj;
        if (col && col->Check()) {
            res = fn(col);
        }
        NiNode* node = obj->IsNode();
        if (node) {
            uint32_t count = node->childrenCount;
            for (uint32_t i = 0; i < count && res != 1; ++i) {
                NiAVObject* child = node->children[i];
                res = Traverse(child, fn);
            }
        }
    }
    return res;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_b390bd1b

// @f4 0x14063f600
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_f5df66df {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_f5df66df_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_f5df66df(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_f5df66df_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_f5df66df(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_f5df66df

// @f4 0x14063f8c0
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_TEShavokUtilities {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransform
{
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_translation;
};

struct QueryFilterData
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_compoundVsShape_TEShavokUtilities(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransform* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_TEShavokUtilities(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData* targetFilterData, void* queryInfo, const hkTransform* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_compoundVsShape_TEShavokUtilities(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_TEShavokUtilities

// @f4 0x14063fa40
namespace ns_hknpBodyManager_getProperty_unsigned_int {
// The lookup table that owns the bit set and its entries.  src: reasoned name
struct BitTable
{
    char pad0[8];
    unsigned int* m_pBits;      // +0x08
    char pad10[8];
    unsigned int m_uiCount;     // +0x18
    char pad1C[4];
    unsigned int* m_pEntries;   // +0x20
};

// Resolves the table for the id.  src: reasoned name
void* hkMapBase_getWithDefault_u_short_hknpBodyManager_PropertyBuffer(void* aOwner, unsigned int aId, unsigned int aFlags);

// The index the lookup uses.  src: reasoned name
struct IndexArg
{
    int m_iIndex;  // +0x00
};

// Returns the entry for the index when the table has it and its bit is set.
// src: reasoned name
unsigned int* hknpBodyManager_getProperty_unsigned_int(void* aOwner, IndexArg aIndexArg, unsigned short aId)
{
    BitTable* table = (BitTable*)hkMapBase_getWithDefault_u_short_hknpBodyManager_PropertyBuffer((char*)aOwner + 0x48, aId, 0);
    unsigned int* result = NULL;
    unsigned int index = aIndexArg.m_iIndex;
    if (table && table->m_uiCount > index
        && ((table->m_pBits[(int)index >> 5] >> (index & 0x1F)) & 1) != 0)
        result = &table->m_pEntries[index];
    return result;
}
}   // namespace ns_hknpBodyManager_getProperty_unsigned_int

// @f4 0x14063faa0
namespace ns_hknpBodyManager_getProperty_float {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;
typedef unsigned int hkBool32;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

class hkBitField
{
public:
    int get(int index) const { return (m_words.m_data[index >> 5] >> (index & 31)) & 1; }
    void set(int index) { m_words.m_data[index >> 5] |= 1 << (index & 31); }

    hkArray<hkUint32, hkContainerHeapAllocator> m_words;
    int m_numBits;
};

template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;
    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY>, typename Allocator = hkContainerHeapAllocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkUint32 m_memSizeAndRefCount;
};

class hkLocalFrame : public hkReferencedObject
{
};

class hknpCharacterProxy;

struct hknpCharacterProxyProperty
{
    hknpCharacterProxy* m_proxyController;
};

struct hkSimplePropertyValue
{
    hkUint64 m_data;
};

class hknpBody;
class hknpWorld;
class hknpMotionManager;

class hknpBodyManager
{
public:
    // Per-body property storage of one property key: occupancy bits + one value slot per body.
    struct PropertyBuffer
    {
        static PropertyBuffer* construct(int propertySize, int capacity, const PropertyBuffer* oldBuffer);
        static void destruct(PropertyBuffer* buffer);

        int m_bufferSize;
        hkBitField m_occupancy;
        void* m_properties;
    };

    // Returns body `id`'s value of property `key`, or null if it has none.
    // src: PC_PDB_2019 0x14063faa0
    template<typename T>
    T* getProperty(hknpBodyId id, hkUint16 key) const
    {
        const PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (buffer && static_cast<unsigned int>(buffer->m_occupancy.m_numBits) > id.value() && buffer->m_occupancy.get(id.value()))
        {
            return &static_cast<T*>(buffer->m_properties)[id.value()];
        }
        return 0;
    }

    // Sets property `key` of body `id`, growing (or creating) the key's buffer as needed.
        template<typename T>
    void setProperty(hknpBodyId id, hkUint16 key, const T& value)
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (!buffer)
        {
            buffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), 0);
            m_propertyMap.insert(key, buffer);
        }
        else if (id.value() >= static_cast<unsigned int>(buffer->m_occupancy.m_numBits))
        {
            PropertyBuffer* newBuffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), buffer);
            PropertyBuffer::destruct(buffer);
            buffer = newBuffer;
            m_propertyMap.insert(key, buffer);
        }
        buffer->m_occupancy.set(id.value());
        static_cast<T*>(buffer->m_properties)[id.value()] = value;
    }

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    char m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<int, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<void*, hkContainerHeapAllocator> m_bodyNames;
    hkMap<hkUint16, PropertyBuffer*> m_propertyMap;
};

template float* hknpBodyManager::getProperty<float>(hknpBodyId id, hkUint16 key) const;
}   // namespace ns_hknpBodyManager_getProperty_float

// @f4 0x14063fb00
namespace ns_hknpBodyManager_getProperty_bool {
struct hknpBodyId { unsigned m_value; };
template<class Key> struct hkMapOperations {};
template<class Key, class Value, class Ops> class hkMapBase {
public:
    Value getWithDefault(Key key, Value fallback) const;
};
struct BodyArray { void* data; int size; unsigned capacityAndFlags; };
// src: PC_PDB_2019 0x14063fb00
class hknpBodyManager {
public:
    struct PropertyBuffer {
        unsigned long long elementSize;
        unsigned* words;
        int wordCount;
        int capacity;
        unsigned bitCount;
        void* values;
        bool contains(int bit) const {
            return ((words[static_cast<intptr_t>(bit) >> 5] >> (bit & 31)) & 1) != 0;
        }
    };
    void* world;
    void* motionManager;
    BodyArray bodies;
    bool userOwned;
    hknpBodyId firstFree;
    BodyArray previousAabbs;
    BodyArray names;
    hkMapBase<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short> > propertyMap;

    template<class T> T* getProperty(hknpBodyId bodyId, unsigned short key) const {
        PropertyBuffer* buffer = propertyMap.getWithDefault(key, 0);
        if (buffer && buffer->bitCount > bodyId.m_value && buffer->contains(bodyId.m_value))
            return static_cast<T*>(buffer->values) + bodyId.m_value;
        return 0;
    }
};
template bool* hknpBodyManager::getProperty<bool>(hknpBodyId, unsigned short) const;
}   // namespace ns_hknpBodyManager_getProperty_bool

// @f4 0x14063fb60
namespace ns_hknpWorld_setBodyProperty_unsigned_int {
// addr: 0x14063fbd0
// src: public symbol names, PC_PDB_2019 0x14063fbd0

struct BodyId {
    unsigned int value;
    BodyId() {}
};

struct ThreadSafetyCheck {
    uint8_t unk00[8];
};

struct BodyManager {
    uint8_t unk00[0x680];
};

void hknpThreadSafetyCheck_acquireWriteAccess(ThreadSafetyCheck* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(ThreadSafetyCheck* check) throw();
void hknpBodyManager_setProperty_unsigned_int(BodyManager* manager, BodyId id, unsigned short key, const float& value) throw();

struct World {
    uint8_t unk00[0x10];
    BodyManager bodyManager;
    ThreadSafetyCheck threadSafety;
    void hknpWorld_setBodyProperty_unsigned_int(BodyId bodyId, unsigned short key, const float& value);
};

struct WriteGuard {
    ThreadSafetyCheck& check;
    WriteGuard(ThreadSafetyCheck& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

void World::hknpWorld_setBodyProperty_unsigned_int(BodyId bodyId, unsigned short key, const float& value)
{
    WriteGuard guard(threadSafety);
    hknpBodyManager_setProperty_unsigned_int(&bodyManager, bodyId, key, value);
}
}   // namespace ns_hknpWorld_setBodyProperty_unsigned_int

// @f4 0x14063fbd0
namespace ns_hknpWorld_setBodyProperty_float {
// addr: 0x14063fbd0
// src: public symbol names, PC_PDB_2019 0x14063fbd0

struct BodyId {
    unsigned int value;
    BodyId() {}
};

struct ThreadSafetyCheck {
    uint8_t unk00[8];
};

struct BodyManager {
    uint8_t unk00[0x680];
};

void hknpThreadSafetyCheck_acquireWriteAccess(ThreadSafetyCheck* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(ThreadSafetyCheck* check) throw();
void hknpBodyManager_setProperty_float(BodyManager* manager, BodyId id, unsigned short key, const float& value) throw();

struct World {
    uint8_t unk00[0x10];
    BodyManager bodyManager;
    ThreadSafetyCheck threadSafety;
    void hknpWorld_setBodyProperty_float(BodyId bodyId, unsigned short key, const float& value);
};

struct WriteGuard {
    ThreadSafetyCheck& check;
    WriteGuard(ThreadSafetyCheck& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

void World::hknpWorld_setBodyProperty_float(BodyId bodyId, unsigned short key, const float& value)
{
    WriteGuard guard(threadSafety);
    hknpBodyManager_setProperty_float(&bodyManager, bodyId, key, value);
}
}   // namespace ns_hknpWorld_setBodyProperty_float

// @f4 0x14063fc40
namespace ns_hknpWorld_setBodyProperty_bool {
// addr: 0x14063fbd0
// src: public symbol names, PC_PDB_2019 0x14063fbd0

struct BodyId {
    unsigned int value;
    BodyId() {}
};

struct ThreadSafetyCheck {
    uint8_t unk00[8];
};

struct BodyManager {
    uint8_t unk00[0x680];
};

void hknpThreadSafetyCheck_acquireWriteAccess(ThreadSafetyCheck* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(ThreadSafetyCheck* check) throw();
void hknpBodyManager_setProperty_bool(BodyManager* manager, BodyId id, unsigned short key, const float& value) throw();

struct World {
    uint8_t unk00[0x10];
    BodyManager bodyManager;
    ThreadSafetyCheck threadSafety;
    void hknpWorld_setBodyProperty_bool(BodyId bodyId, unsigned short key, const float& value);
};

struct WriteGuard {
    ThreadSafetyCheck& check;
    WriteGuard(ThreadSafetyCheck& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

void World::hknpWorld_setBodyProperty_bool(BodyId bodyId, unsigned short key, const float& value)
{
    WriteGuard guard(threadSafety);
    hknpBodyManager_setProperty_bool(&bodyManager, bodyId, key, value);
}
}   // namespace ns_hknpWorld_setBodyProperty_bool

// @f4 0x14063fcb0
namespace ns_hknpBodyManager_setProperty_unsigned_int {
struct Chunk
{
    char pad00[8];
    uint32_t* bits;             // 0x08
    char pad10[8];
    uint32_t size;              // 0x18
    uint32_t* values;           // 0x20
};

struct Index { int value; };

struct Map
{
    char pad00[0x1c];
    uint32_t capacityAndFlags;  // 0x1c
    char pad20[0x28];
    char entries[0x14];         // 0x48

    void hknpBodyManager_setProperty_unsigned_int(Index index, uint16_t key, const uint32_t* value);
};

Chunk* hkMapBase_getWithDefault_u_short_hknpBodyManager_PropertyBuffer(void* map, uint16_t key, void* extra) throw();
Chunk* hknpBodyManager_PropertyBuffer_construct(int count, uint32_t capacity, Chunk* old) throw();
void hknpBodyManager_PropertyBuffer_destruct(Chunk* old) throw();
void hkMapBase_insert_hkMemoryAllocator_u_short_hknpBodyManager_PropertyBuffer(void* map, void* table, uint16_t key, Chunk* chunk) throw();
extern char hkContainerHeapAllocator_s_alloc;

void Map::hknpBodyManager_setProperty_unsigned_int(Index idx, uint16_t key, const uint32_t* value)
{
    Chunk* chunk = hkMapBase_getWithDefault_u_short_hknpBodyManager_PropertyBuffer(&entries, key, 0);
    if (!chunk) {
        chunk = hknpBodyManager_PropertyBuffer_construct(4, capacityAndFlags & 0x3fffffff, 0);
        hkMapBase_insert_hkMemoryAllocator_u_short_hknpBodyManager_PropertyBuffer(&entries, &hkContainerHeapAllocator_s_alloc, key, chunk);
    } else if ((uint32_t)idx.value >= chunk->size) {
        Chunk* bigger = hknpBodyManager_PropertyBuffer_construct(4, capacityAndFlags & 0x3fffffff, chunk);
        hknpBodyManager_PropertyBuffer_destruct(chunk);
        chunk = bigger;
        hkMapBase_insert_hkMemoryAllocator_u_short_hknpBodyManager_PropertyBuffer(&entries, &hkContainerHeapAllocator_s_alloc, key, chunk);
    }
    int64_t word = (int64_t)idx.value >> 5;
    uint32_t* bits = chunk->bits;
    uint32_t mask = 1 << (idx.value & 0x1f);
    bits[word] |= mask;
    chunk->values[(uint32_t)idx.value] = *value;
}
}   // namespace ns_hknpBodyManager_setProperty_unsigned_int

// @f4 0x14063fd90
namespace ns_hknpBodyManager_setProperty_float {
class hkMemoryAllocator;

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hknpBodyId {
    unsigned int m_serialAndIndex;
};

template <typename KEY>
struct hkMapOperations {};

template <typename KEY, typename VAL, typename OPS>
class hkMapBase {
public:
    void* m_elem;
    int m_numElems;
    int m_hashMod;

    VAL getWithDefault(KEY key, VAL def) const;
    unsigned int insert(hkMemoryAllocator& alloc, KEY key, VAL val);
};

class hknpBodyManager {
public:
    struct PropertyBuffer {
        unsigned char pad00[0x08];
        unsigned int* m_validBits;
        unsigned char pad10[0x08];
        unsigned int m_capacity;
        unsigned char pad1C[0x04];
        void* m_data;

        static PropertyBuffer* construct(int elementSize, int capacity, const PropertyBuffer* oldBuffer);
        static void destruct(PropertyBuffer* buffer);
    };

    unsigned char pad00[0x1C];
    int m_bodiesCapacityAndFlags;
    unsigned char pad20[0x28];
    hkMapBase<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short>> m_propertyMap;

    template <typename T>
    void setProperty(hknpBodyId bodyId, unsigned short key, const T& value);
};

// src: PC_PDB_2019 0x14063fd90
template <>
void hknpBodyManager::setProperty<float>(hknpBodyId bodyId, unsigned short key, const float& value) {
    PropertyBuffer* buf = m_propertyMap.getWithDefault(key, nullptr);
    if (!buf) {
        buf = PropertyBuffer::construct(sizeof(float), m_bodiesCapacityAndFlags & 0x3fffffff, nullptr);
        m_propertyMap.insert(hkContainerHeapAllocator_s_alloc, key, buf);
    } else if (bodyId.m_serialAndIndex >= buf->m_capacity) {
        PropertyBuffer* newBuf = PropertyBuffer::construct(sizeof(float), m_bodiesCapacityAndFlags & 0x3fffffff, buf);
        PropertyBuffer::destruct(buf);
        buf = newBuf;
        m_propertyMap.insert(hkContainerHeapAllocator_s_alloc, key, buf);
    }

    int idx = static_cast<int>(bodyId.m_serialAndIndex);
    buf->m_validBits[idx >> 5] |= (1u << (idx & 31));
    static_cast<float*>(buf->m_data)[bodyId.m_serialAndIndex] = value;
}
}   // namespace ns_hknpBodyManager_setProperty_float

// @f4 0x14063fe70
namespace ns_hknpBodyManager_setProperty_bool {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;
typedef unsigned int hkBool32;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

class hkBitField
{
public:
    int get(int index) const { return (m_words.m_data[index >> 5] >> (index & 31)) & 1; }
    void set(int index) { m_words.m_data[index >> 5] |= 1 << (index & 31); }

    hkArray<hkUint32, hkContainerHeapAllocator> m_words;
    int m_numBits;
};

template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;
    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY>, typename Allocator = hkContainerHeapAllocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkUint32 m_memSizeAndRefCount;
};

class hkLocalFrame : public hkReferencedObject
{
};

class hknpCharacterProxy;

struct hknpCharacterProxyProperty
{
    hknpCharacterProxy* m_proxyController;
};

struct hkSimplePropertyValue
{
    hkUint64 m_data;
};

class hknpBody;
class hknpWorld;
class hknpMotionManager;

class hknpBodyManager
{
public:
    // Per-body property storage of one property key: occupancy bits + one value slot per body.
    struct PropertyBuffer
    {
        static PropertyBuffer* construct(int propertySize, int capacity, const PropertyBuffer* oldBuffer);
        static void destruct(PropertyBuffer* buffer);

        int m_bufferSize;
        hkBitField m_occupancy;
        void* m_properties;
    };

        // Sets property `key` of body `id`, growing (or creating) the key's buffer as needed.
    // src: PC_PDB_2019 0x14063fe70
    template<typename T>
    void setProperty(hknpBodyId id, hkUint16 key, const T& value)
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (!buffer)
        {
            buffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), 0);
            m_propertyMap.insert(key, buffer);
        }
        else if (id.value() >= static_cast<unsigned int>(buffer->m_occupancy.m_numBits))
        {
            PropertyBuffer* newBuffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), buffer);
            PropertyBuffer::destruct(buffer);
            buffer = newBuffer;
            m_propertyMap.insert(key, buffer);
        }
        buffer->m_occupancy.set(id.value());
        static_cast<T*>(buffer->m_properties)[id.value()] = value;
    }

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    char m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<int, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<void*, hkContainerHeapAllocator> m_bodyNames;
    hkMap<hkUint16, PropertyBuffer*> m_propertyMap;
};

template void hknpBodyManager::setProperty<bool>(hknpBodyId id, hkUint16 key, const bool& value);
}   // namespace ns_hknpBodyManager_setProperty_bool

// @f4 0x14063ff60
namespace ns_hknpShapeKeyIterator_64_ctor {
struct Source
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual uint32_t Slot20(uint32_t* a, uint32_t b, uint32_t c, void* d);
};

struct Params
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

struct Holder
{
    Source* source;   // 0x00
    Params params;    // 0x08
    uint32_t id;                // 0x20
    char pad[0xfc];
    uint32_t result;            // 0x120
    uint32_t result2;           // 0x124
};

Holder* hknpShapeKeyIterator_64_ctor(Holder* self, Source* source, const Params* params)
{
    self->source = source;
    Params* p = &self->params;
    p->a = params->a;
    p->b = params->b;
    p->c = params->c;
    uint32_t* pid = &self->id;
    *pid = 0xffffffff;
    self->result = self->source->Slot20(pid, 0x40, 0xffffffff, p);
    self->result2 = 0;
    return self;
}
}   // namespace ns_hknpShapeKeyIterator_64_ctor

// @f4 0x142b70600
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TEShavokUtilities {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TEShavokUtilities

// @f4 0x142b70660
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TEShavokUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TEShavokUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TEShavokUtilities

// @f4 0x142b70670
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TEShavokUtilities_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TEShavokUtilities_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TEShavokUtilities_2

// @f4 0x142b70680
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TEShavokUtilities_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TEShavokUtilities_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TEShavokUtilities_3
