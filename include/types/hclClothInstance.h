// hclClothInstance: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "shared/hkArray.h"

class hclAction;
class hclBuffer;
class hclClothData;
class hclOperatorExecutionData;
class hclSimClothInstance;
class hclTransformSet;
class hclWorld;
class hkAabb;
class hkBool;
class hkTransformf;

class hclClothInstance : public hkReferencedObject
{
public:
    enum AabbType
    {
        PARTICLES_AABB = 0,
        COLLISION_PARTICLES_AABB = 1,
        LANDSCAPE_COLLISION_PARTICLES_AABB = 2,
    };
    // virtual functions of this class in vftable order
    virtual ~hclClothInstance();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclClothInstance(const hclClothData *, unsigned int, const hkTransformf &);
    unsigned int getCurrentState() const;
    void setCurrentState(unsigned int);
    void setBuffer(unsigned int, hclBuffer *);
    void setTransformSet(unsigned int, hclTransformSet *);
    void addAction(const hclAction *);
    void removeAction(const hclAction *);
    void getActiveSimClothIndices(unsigned int, hkArray<unsigned int,hkContainerHeapAllocator> &) const;
    hkBool getAabb(hkAabb &, hclClothInstance::AabbType) const;
    hclBuffer * _getBufferOrShadow(unsigned int) const;
    hkBool _checkInstanceValidity() const;
    void _preExecuteCloth(hclOperatorExecutionData &);
    void _postExecuteCloth(hclOperatorExecutionData &);
    void * _prepareTempBuffers(const hclWorld *, void *) const;
    hkBool isLandscapeCollisionRequired() const;
    const hclClothData * m_clothData;   // 0x10
    unsigned int m_currentState;   // 0x18
    float m_stateTiming;   // 0x1c
    hkArray<hclSimClothInstance *,hkContainerHeapAllocator> m_simClothInstances;   // 0x20
    hkArray<hclBuffer *,hkContainerHeapAllocator> m_buffers;   // 0x30
    hkArray<hclTransformSet *,hkContainerHeapAllocator> m_transformSets;   // 0x40
    hkArray<hclAction const *,hkContainerHeapAllocator> m_actions;   // 0x50
};   // size 0x60

static_assert(sizeof(hclClothInstance) == 0x60, "sizeof(hclClothInstance)");
static_assert(offsetof(hclClothInstance, m_clothData) == 0x10, "offsetof(hclClothInstance, m_clothData)");
static_assert(offsetof(hclClothInstance, m_currentState) == 0x18, "offsetof(hclClothInstance, m_currentState)");
static_assert(offsetof(hclClothInstance, m_stateTiming) == 0x1c, "offsetof(hclClothInstance, m_stateTiming)");
static_assert(offsetof(hclClothInstance, m_simClothInstances) == 0x20, "offsetof(hclClothInstance, m_simClothInstances)");
static_assert(offsetof(hclClothInstance, m_buffers) == 0x30, "offsetof(hclClothInstance, m_buffers)");
static_assert(offsetof(hclClothInstance, m_transformSets) == 0x40, "offsetof(hclClothInstance, m_transformSets)");
static_assert(offsetof(hclClothInstance, m_actions) == 0x50, "offsetof(hclClothInstance, m_actions)");
