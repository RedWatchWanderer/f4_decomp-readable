// Functions of bsshader/BSCombinedNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include "NiExtraData.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "shared/Scratch.h"
#include "enums/BSVisit.h"

// @f4 0x1428a24b0
namespace ns_BSCombinedNode_ctor {
struct BSCombinedNode;

struct BSCombinedNode
{
	void** pVtable;
};

extern void* BSCombinedNode_vftable[];
void NiNode_ctor(BSCombinedNode*, unsigned int);

BSCombinedNode* BSCombinedNode_ctor(BSCombinedNode* apThis)
{
	NiNode_ctor(apThis, 0);
	apThis->pVtable = BSCombinedNode_vftable;
	return apThis;
}
}   // namespace ns_BSCombinedNode_ctor

// @f4 0x1428a2500
void* BSVisit_TraverseScenegraphGeometries_lambda_92e46936(void* object, Scratch* scratch, void* argument);

// Calls BSVisit_TraverseScenegraphGeometries_lambda_92e46936 with a scratch output it does not read back.
void* BSCombinedNode_UpdateDownwardPass(void* object, void* unused, void* argument)
{
    Scratch scratch;
    return BSVisit_TraverseScenegraphGeometries_lambda_92e46936(object, &scratch, argument);
}

// @f4 0x1428a2520
void* BSVisit_TraverseScenegraphGeometries_lambda_47e35658(void* object, Scratch* scratch, void* argument);

// Calls BSVisit_TraverseScenegraphGeometries_lambda_47e35658 with a scratch output it does not read back.
void* BSCombinedNode_UpdateSelectedDownwardPass(void* object, void* unused, void* argument)
{
    Scratch scratch;
    return BSVisit_TraverseScenegraphGeometries_lambda_47e35658(object, &scratch, argument);
}

// @f4 0x1428a2540
void* BSVisit_TraverseScenegraphGeometries_lambda_aa06b2d0(void* object, Scratch* scratch, void* argument);

// Calls BSVisit_TraverseScenegraphGeometries_lambda_aa06b2d0 with a scratch output it does not read back.
void* BSCombinedNode_UpdateRigidDownwardPass(void* object, void* unused, void* argument)
{
    Scratch scratch;
    return BSVisit_TraverseScenegraphGeometries_lambda_aa06b2d0(object, &scratch, argument);
}

// @f4 0x1428a2560
namespace ns_BSCombinedNode_lambda_92e46936_operator_call {
class Object {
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
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Run();  // slot 51
};

// Calls slot 51 of the second argument and returns 0.
uint32_t BSCombinedNode_lambda_92e46936_operator_call(void* context, Object* apGeometry)
{
    apGeometry->Run();
    return BSVisit::Continue;
}
}   // namespace ns_BSCombinedNode_lambda_92e46936_operator_call

// @f4 0x1428a2580
namespace ns_BSCombinedNode_lambda_92e46936_helper_func_cdecl {
class BSGeometry {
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
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void Run();  // slot 51
};

// Calls slot 51 and returns 0.
uint32_t BSCombinedNode_lambda_92e46936_helper_func_cdecl(BSGeometry* apGeometry)
{
    apGeometry->Run();
    return BSVisit::Continue;
}
}   // namespace ns_BSCombinedNode_lambda_92e46936_helper_func_cdecl

// @f4 0x1428a25b0
namespace ns_BSCombinedNode_lambda_47e35658_operator_call {
class Object {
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
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Run();  // slot 51
};

// Calls slot 51 of the second argument and returns 0.
uint32_t BSCombinedNode_lambda_47e35658_operator_call(void* context, Object* apGeometry)
{
    apGeometry->Run();
    return BSVisit::Continue;
}
}   // namespace ns_BSCombinedNode_lambda_47e35658_operator_call

// @f4 0x1428a25d0
// Forwards to the handler in the fifty-second virtual slot of the object's table.
typedef void (*NotifyHandler)(void* self);

unsigned int BSCombinedNode_lambda_47e35658_helper_func_cdecl(void* self)
{
	(*reinterpret_cast<NotifyHandler*>(*reinterpret_cast<char**>(self) + 0x198))(self);
	return 0;
}

// @f4 0x1428a2600
namespace ns_BSCombinedNode_lambda_aa06b2d0_operator_call {
class Object {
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
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Run();  // slot 51
};

// Calls slot 51 of the second argument and returns 0.
uint32_t BSCombinedNode_lambda_aa06b2d0_operator_call(void* context, Object* apGeometry)
{
    apGeometry->Run();
    return BSVisit::Continue;
}
}   // namespace ns_BSCombinedNode_lambda_aa06b2d0_operator_call

// @f4 0x1428a2620
namespace ns_BSCombinedNode_lambda_aa06b2d0_helper_func_cdecl {
class BSGeometry {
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
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void Run();  // slot 51
};

// Calls slot 51 and returns 0.
uint32_t BSCombinedNode_lambda_aa06b2d0_helper_func_cdecl(BSGeometry* apGeometry)
{
    apGeometry->Run();
    return BSVisit::Continue;
}
}   // namespace ns_BSCombinedNode_lambda_aa06b2d0_helper_func_cdecl

// @f4 0x1428a2650
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_47e35658 {
struct NiNode;
struct BSGeom {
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
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void VisitAction();
};
struct NiAVObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeom* IsGeometry();
};
struct NiNode : public NiAVObject {
    uint8_t pad08[0x120];
    NiAVObject** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor {

    uint32_t operator()(BSGeom* g) const {
        g->VisitAction();
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x1428a2650
uint32_t Traverse(NiAVObject* apAVObject, Functor& visitor) {
    uint32_t res = 0;
    if (apAVObject) {
        BSGeom* geom = apAVObject->IsGeometry();
        if (geom) {
            res = visitor(geom);
        } else {
            NiNode* node = apAVObject->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject* child = node->children[i];
                    res = Traverse(child, visitor);
                }
            }
        }
    }
    return res;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_47e35658

// @f4 0x1428a2710
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_92e46936 {
struct NiNode;
struct BSGeom {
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
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void VisitAction();
};
struct NiAVObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeom* IsGeometry();
};
struct NiNode : public NiAVObject {
    uint8_t pad08[0x120];
    NiAVObject** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor {

    uint32_t operator()(BSGeom* g) const {
        g->VisitAction();
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x1428a2710
uint32_t Traverse(NiAVObject* apAVObject, Functor& visitor) {
    uint32_t res = 0;
    if (apAVObject) {
        BSGeom* geom = apAVObject->IsGeometry();
        if (geom) {
            res = visitor(geom);
        } else {
            NiNode* node = apAVObject->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject* child = node->children[i];
                    res = Traverse(child, visitor);
                }
            }
        }
    }
    return res;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_92e46936

// @f4 0x1428a27d0
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_aa06b2d0 {
struct NiNode;
struct BSGeom {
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
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void VisitAction();
};
struct NiAVObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeom* IsGeometry();
};
struct NiNode : public NiAVObject {
    uint8_t pad08[0x120];
    NiAVObject** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor {

    uint32_t operator()(BSGeom* g) const {
        g->VisitAction();
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x1428a27d0
uint32_t Traverse(NiAVObject* apAVObject, Functor& visitor) {
    uint32_t res = 0;
    if (apAVObject) {
        BSGeom* geom = apAVObject->IsGeometry();
        if (geom) {
            res = visitor(geom);
        } else {
            NiNode* node = apAVObject->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject* child = node->children[i];
                    res = Traverse(child, visitor);
                }
            }
        }
    }
    return res;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_aa06b2d0

// @f4 0x1428a2890
extern const void* const BSCombinedNode_vftable[];
void NiNode_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSCombinedNode; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSCombinedNode(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BSCombinedNode_vftable;
    NiNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, true);
    }
    return object;
}
