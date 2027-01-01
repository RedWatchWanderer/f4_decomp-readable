// BSFaceGenNiNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFaceGenAnimationData.h"
#include "NiMatrix3.h"
#include "NiPointer.h"
#include "SEX.h"
#include "types/NiNode.h"

class BSFaceGenAnimationData;
class BSTriShape;
struct FaceGenUpdateData;
class NiCloningProcess;
class NiNode;
class NiObject;
class NiRTTI;
class NiUpdateData;

class NiMatrix3;
class BSFaceGenNiNode : public NiNode
{
public:
    // src: PC_PDB_2019
    enum eFaceNodeFlags
    {
        FNF_FORCE_BASE_MORPH = 1,
        FNF_FIXED_NORMALS,
        FNF_ANIMATION_UPDATE = 4,
        FNF_ROTATED_LAST_UPDATE = 8,
        FNF_APPLY_ROTATION_TO_PARENT = 16,
        FNF_PLAYER_CHARACTER = 32,
        FNF_IN_DIALOGUE = 64,
        FNF_DISABLE_MORPH_UPDATES = 128,
        FNF_FORCE_MORPH_UPDATES = 256,
        FNF_HAS_CURR_HEAD_TARGET = 1024,
        FNF_ACTOR_IS_IN_RANGE = 2048,
        FNF_IN_DIALOGUE_WITH_PLAYER = 4096,
        FNF_FEMALE = 8192,
    };

    virtual ~BSFaceGenNiNode();
    virtual void FixSkinInstances(NiNode *, bool);
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSFaceGenNiNode *, NiCloningProcess &);
    bool GetFlag(unsigned short) const;
    void SetFlag(int, bool);
    const NiPointer<BSFaceGenAnimationData> &GetAnimationData() const;
    void SetAnimationData(BSFaceGenAnimationData *);
    bool GetAnimationUpdate() const;
    bool GetForceBaseMorphs() const;
    bool GetDisableMorphUpdates() const;
    bool GetForceMorphUpdates() const;
    SEX GetSex() const;
    void FixSkinInstances(NiNode *, BSTriShape *, bool);
    void UpdateAllChildrenMorphData(bool);
    void ApplyFacialMorphs(FaceGenUpdateData &);
    void ApplyMorphToChildren(unsigned int, float);
    void UpdateMorphing(NiUpdateData &);

    NiMatrix3 BaseRotation;   // 0x140
    NiPointer<BSFaceGenAnimationData> spAnimationData;   // 0x170
    float fLastTime;   // 0x178
    unsigned short usFlags;   // 0x17c
    __declspec(align(8)) uint8_t SourceModel[0x8];   // BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo, 0x180

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetBaseRotation(const NiMatrix3 &);
    bool QMorphLoaded(unsigned char) const;
    void ResetFaceBaseMorphData();
    void ClearMorphingDataFromChildren();
};   // 0x190
