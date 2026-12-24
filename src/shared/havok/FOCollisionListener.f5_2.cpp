// Functions of shared/havok/FOCollisionListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1406314d0
namespace ns_FOCollisionListener_StoreObjectDamageHelper {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    bool DropReference() { return _InterlockedDecrement(&refCount) == 0; }

private:
    volatile long refCount;
};

class bhkNPCollisionObject : public NiRefObject {};

class ActorCause
{
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }

private:
    void* source;
    void* target;
    unsigned actorHandle;
    volatile long refCount;
};

class TESObjectREFR
{
public:
    bool IsDestructible() const { return (static_cast<unsigned char>(formFlags >> 24) & 1) != 0; }
    bool IsDestroyed() const { return (static_cast<unsigned char>(formFlags >> 23) & 1) != 0; }

    void* GetDamageBlocker()
    {
        typedef void* (*Query)(TESObjectREFR*);
        return reinterpret_cast<Query>(dispatch[0x5b0 / sizeof(void*)])(this);
    }

    ActorCause* GetActorCause()
    {
        typedef ActorCause* (*Query)(TESObjectREFR*);
        return reinterpret_cast<Query>(dispatch[0x330 / sizeof(void*)])(this);
    }

private:
    void** dispatch;
    void* formData;
    unsigned formFlags;
};

extern "C" float bhkNPCollisionObject_GetMass(const bhkNPCollisionObject* body);
extern "C" float TESHavokUtilities_GetDamageForImpact(float mass, float velocity);
extern "C" void ActorCause_DecRefCount(ActorCause* cause);
extern const float real_461c4000;

class CollisionObjectPtr
{
public:
    CollisionObjectPtr() : object(0) {}

    void Reset(bhkNPCollisionObject* body)
    {
        if (body != object)
        {
            if (body)
                body->IncRefCount();
            if (object && object->DropReference())
                object->DeleteThis();
            object = body;
        }
    }

    ~CollisionObjectPtr()
    {
        if (object && object->DropReference())
            object->DeleteThis();
    }

private:
    bhkNPCollisionObject* object;
};

class ActorCausePtr
{
public:
    ActorCausePtr() : cause(0) {}
    void Reset(ActorCause* source)
    {
        if (source != cause)
        {
            if (source)
                source->IncRefCount();
            if (cause)
                ActorCause_DecRefCount(cause);
            cause = source;
        }
    }
    ~ActorCausePtr()
    {
        if (cause)
            ActorCause_DecRefCount(cause);
    }

private:
    ActorCause* cause;
};

class FOCollisionListener
{
    struct ObjectDamageImpactData
    {
        CollisionObjectPtr body;
        ActorCausePtr cause;
        float damage;
    };

protected:
    void StoreObjectDamageHelper(float velocity, bhkNPCollisionObject* bodyA,
        bhkNPCollisionObject* bodyB, TESObjectREFR* refA, TESObjectREFR* refB);
};

// src: PC_PDB_2019 0x1406314d0
void FOCollisionListener::StoreObjectDamageHelper(float velocity, bhkNPCollisionObject* bodyA,
    bhkNPCollisionObject* bodyB, TESObjectREFR* refA, TESObjectREFR* refB)
{
    if (!refA || !refA->IsDestructible() || refA->IsDestroyed() || refA->GetDamageBlocker())
        return;

    if (refB && refB->GetDamageBlocker())
        return;

    float mass = bodyB ? bhkNPCollisionObject_GetMass(bodyB) : 0.0f;
    if (mass == 0.0f)
        mass = real_461c4000;
    const float damage = TESHavokUtilities_GetDamageForImpact(mass, velocity);
    if (damage > 0.0f)
    {
        ObjectDamageImpactData data;
        data.body.Reset(bodyA);
        if (refB)
            data.cause.Reset(refB->GetActorCause());
        data.damage = damage;
    }
}
}   // namespace ns_FOCollisionListener_StoreObjectDamageHelper
