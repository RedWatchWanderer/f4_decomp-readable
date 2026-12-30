#include "f4_common.h"

extern const float real_3f800000;

class FadeTarget {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual void Unk2e();
    virtual void Unk2f();
    virtual void Unk30();
    virtual void Unk31();
    virtual void SetAlpha(float alpha);
};

struct FadeGeometry {
    uint8_t unk00[0x138];
    FadeTarget* target;
};

class FadeNode {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual FadeGeometry* GetGeometry();
};

struct NiNode {
    uint8_t unk00[0x28];
    struct FadeList* list;
};
struct FadeList;
void BGSDecalNode_RemoveFromDecalList(FadeList* list, class BSTempEffectGeometryDecal* controller);

class BSTempEffectGeometryDecal {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual void Update();
    virtual FadeNode* GetNode();

    bool BSTempEffectGeometryDecal_Update();
    bool BSTempEffect_Update();
    void BSTempEffectGeometryDecal_DetachFromWorld();

    uint64_t unk08;
    float fLifetime;
    uint32_t unk14;
    uint64_t pCell;
    float fAge;
    uint8_t unk24[0x3c];
    NiNode* spDecalParent;
    uint8_t unk68[0x62];
    bool bFading;
};

// Advances the fade; true when it just started.
bool BSTempEffectGeometryDecal::BSTempEffectGeometryDecal_Update() {
    bool started = BSTempEffect_Update();
    if (!spDecalParent) {
        return false;
    }
    if (bFading) {
        if (GetNode()) {
            FadeGeometry* geometry = GetNode()->GetGeometry();
            if (geometry && geometry->target) {
                float alpha = real_3f800000 - fAge / fLifetime;
                float clamped = 0.0f;
                if (alpha >= 0.0f) {
                    clamped = alpha;
                }
                geometry->target->SetAlpha(clamped);
            }
        }
    } else if (!(fLifetime >= fAge)) {
        fAge = 0.0f;
        fLifetime = 1.0f;
        bFading = true;
        started = true;
    }
    if (bFading && !started) {
        if (FadeList* list = spDecalParent->list) {
            BGSDecalNode_RemoveFromDecalList(list, this);
        }
        BSTempEffectGeometryDecal_DetachFromWorld();
    }
    return started;
}
