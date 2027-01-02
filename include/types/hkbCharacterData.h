// hkbCharacterData: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkbCharacterControllerSetup.h"
#include "types/hkVector4f.h"
#include "shared/hkArray.h"
#include "shared/hkRefPtr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkMatrix4f;
class hkReferencedObject;
class hkaBoneAttachment;
class hkbCharacterStringData;
class hkbFootIkDriverInfo;
class hkbHandIkDriverInfo;
class hkbMirroredSkeletonInfo;
class hkbVariableInfo;
class hkbVariableValueSet;

class hkbCharacterData : public hkReferencedObject
{
public:
    // virtual functions of this class in vftable order
    virtual ~hkbCharacterData();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbCharacterData(hkFinishLoadedObjectFlag);
    hkbCharacterData();
    const hkbCharacterStringData * getStringData() const;
    hkbCharacterStringData * accessStringData();
    void setStringData(hkbCharacterStringData *);
    const hkbMirroredSkeletonInfo * getMirroredSkeletonInfo() const;
    void setMirroredSkeletonInfo(hkbMirroredSkeletonInfo *);
    int addCharacterPropertyObject(const char *, hkReferencedObject *);
    void getBoneAttachment(int, hkaBoneAttachment &) const;
    int getNumBoneAttachments() const;
    static const hkInternalClassMember Members[0];
    hkbCharacterControllerSetup m_characterControllerSetup;   // 0x10
    hkVector4f m_modelUpMS;   // 0x40
    hkVector4f m_modelForwardMS;   // 0x50
    hkVector4f m_modelRightMS;   // 0x60
    hkArray<hkbVariableInfo,hkContainerHeapAllocator> m_characterPropertyInfos;   // 0x70
    hkArray<int,hkContainerHeapAllocator> m_numBonesPerLod;   // 0x80
    hkRefPtr<hkbVariableValueSet> m_characterPropertyValues;   // 0x90
    hkRefPtr<hkbFootIkDriverInfo> m_footIkDriverInfo;   // 0x98
    hkRefPtr<hkbHandIkDriverInfo> m_handIkDriverInfo;   // 0xa0
    hkRefPtr<hkReferencedObject> m_aiControlDriverInfo;   // 0xa8
    hkRefPtr<hkbCharacterStringData> m_stringData;   // 0xb0
    hkRefPtr<hkbMirroredSkeletonInfo> m_mirroredSkeletonInfo;   // 0xb8
    hkArray<short,hkContainerHeapAllocator> m_boneAttachmentBoneIndices;   // 0xc0
    hkArray<hkMatrix4f,hkContainerHeapAllocator> m_boneAttachmentTransforms;   // 0xd0
    float m_scale;   // 0xe0
    short m_numHands;   // 0xe4
    short m_numFloatSlots;   // 0xe6
};   // size 0xf0

static_assert(sizeof(hkbCharacterData) == 0xf0, "sizeof(hkbCharacterData)");
static_assert(offsetof(hkbCharacterData, m_characterControllerSetup) == 0x10, "offsetof(hkbCharacterData, m_characterControllerSetup)");
static_assert(offsetof(hkbCharacterData, m_modelUpMS) == 0x40, "offsetof(hkbCharacterData, m_modelUpMS)");
static_assert(offsetof(hkbCharacterData, m_modelForwardMS) == 0x50, "offsetof(hkbCharacterData, m_modelForwardMS)");
static_assert(offsetof(hkbCharacterData, m_modelRightMS) == 0x60, "offsetof(hkbCharacterData, m_modelRightMS)");
static_assert(offsetof(hkbCharacterData, m_characterPropertyInfos) == 0x70, "offsetof(hkbCharacterData, m_characterPropertyInfos)");
static_assert(offsetof(hkbCharacterData, m_numBonesPerLod) == 0x80, "offsetof(hkbCharacterData, m_numBonesPerLod)");
static_assert(offsetof(hkbCharacterData, m_characterPropertyValues) == 0x90, "offsetof(hkbCharacterData, m_characterPropertyValues)");
static_assert(offsetof(hkbCharacterData, m_footIkDriverInfo) == 0x98, "offsetof(hkbCharacterData, m_footIkDriverInfo)");
static_assert(offsetof(hkbCharacterData, m_handIkDriverInfo) == 0xa0, "offsetof(hkbCharacterData, m_handIkDriverInfo)");
static_assert(offsetof(hkbCharacterData, m_aiControlDriverInfo) == 0xa8, "offsetof(hkbCharacterData, m_aiControlDriverInfo)");
static_assert(offsetof(hkbCharacterData, m_stringData) == 0xb0, "offsetof(hkbCharacterData, m_stringData)");
static_assert(offsetof(hkbCharacterData, m_mirroredSkeletonInfo) == 0xb8, "offsetof(hkbCharacterData, m_mirroredSkeletonInfo)");
static_assert(offsetof(hkbCharacterData, m_boneAttachmentBoneIndices) == 0xc0, "offsetof(hkbCharacterData, m_boneAttachmentBoneIndices)");
static_assert(offsetof(hkbCharacterData, m_boneAttachmentTransforms) == 0xd0, "offsetof(hkbCharacterData, m_boneAttachmentTransforms)");
static_assert(offsetof(hkbCharacterData, m_scale) == 0xe0, "offsetof(hkbCharacterData, m_scale)");
static_assert(offsetof(hkbCharacterData, m_numHands) == 0xe4, "offsetof(hkbCharacterData, m_numHands)");
static_assert(offsetof(hkbCharacterData, m_numFloatSlots) == 0xe6, "offsetof(hkbCharacterData, m_numFloatSlots)");
