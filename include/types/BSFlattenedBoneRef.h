// BSFlattenedBoneRef: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPointer.h"

class BSFixedString;
class BSFlattenedBoneSmartRef;
class NiAVObject;
class NiMatrix3;
class NiPoint3;
class NiQuaternion;
class NiTransform;

class BSFlattenedBoneRef
{
public:
    BSFlattenedBoneRef(const BSFlattenedBoneSmartRef &);
    BSFlattenedBoneRef(NiAVObject *, int);
    BSFlattenedBoneRef();
    BSFlattenedBoneRef & operator=(const BSFlattenedBoneSmartRef &);
    bool QValid() const;
    NiAVObject * QBaseObject() const;
    int QBoneIndex() const;
    bool QIsRealObject() const;
    void SetBaseObject(NiAVObject *);
    void SetBoneIndex(int);
    NiAVObject * DemandBoneNode() const;
    const BSFixedString & GetName() const;
    unsigned int GetChildCount() const;
    bool GetParent(BSFlattenedBoneSmartRef &) const;
    bool GetParent(BSFlattenedBoneRef &) const;
    void SetTranslate(float, float, float) const;
    void SetTranslate(const NiPoint3 &) const;
    const NiPoint3 & GetTranslate() const;
    void SetRotate(const NiQuaternion &) const;
    void SetRotate(float, float, float, float) const;
    void SetRotate(const NiMatrix3 &) const;
    void GetRotate(NiQuaternion &) const;
    void GetRotate(float &, float &, float &, float &) const;
    const NiMatrix3 & GetRotate() const;
    void SetRotateAboutCenter(const NiMatrix3 &, const NiPoint3 &, const NiPoint3 &) const;
    void SetScale(float) const;
    float GetScale() const;
    const NiTransform & GetLocalTransform() const;
    const NiPoint3 & GetWorldTranslate() const;
    const NiMatrix3 & GetWorldRotate() const;
    float GetWorldScale() const;
    const NiTransform & GetWorldTransform() const;
    NiPointer<NiAVObject> spBaseObj;   // 0x0
    int iBone;   // 0x8
};   // size 0x10

static_assert(sizeof(BSFlattenedBoneRef) == 0x10, "sizeof(BSFlattenedBoneRef)");
static_assert(offsetof(BSFlattenedBoneRef, spBaseObj) == 0x0, "offsetof(BSFlattenedBoneRef, spBaseObj)");
static_assert(offsetof(BSFlattenedBoneRef, iBone) == 0x8, "offsetof(BSFlattenedBoneRef, iBone)");
