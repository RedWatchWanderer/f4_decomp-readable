// Functions of shared/facegen/BSFaceGenMorphData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x140685000
namespace ns_BSFaceGenMorphData_IsLight {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsLight(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace ns_BSFaceGenMorphData_IsLight

// @f4 0x140685010
namespace ns_BSFaceGenMorphData_IsLinesGeom {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsLinesGeom(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace ns_BSFaceGenMorphData_IsLinesGeom

// @f4 0x140685020
namespace ns_BSFaceGenMorphData_IsMultiBoundNode {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsMultiBoundNode(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace ns_BSFaceGenMorphData_IsMultiBoundNode

// @f4 0x140685030
namespace ns_BSFaceGenMorphData_IsNiGeometry {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsNiGeometry(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace ns_BSFaceGenMorphData_IsNiGeometry

// @f4 0x140685040
namespace ns_BSFaceGenMorphData_IsNiTriBasedGeom {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsNiTriBasedGeom(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace ns_BSFaceGenMorphData_IsNiTriBasedGeom

// @f4 0x140685050
namespace ns_BSFaceGenMorphData_IsNiTriShape {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsNiTriShape(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace ns_BSFaceGenMorphData_IsNiTriShape

// @f4 0x140685060
namespace ns_BSFaceGenMorphData_IsNode_BSFaceGenMorphData {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsNode_BSFaceGenMorphData(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace ns_BSFaceGenMorphData_IsNode_BSFaceGenMorphData

// @f4 0x140685070
namespace ns_BSFaceGenMorphData_IsNode_BSFaceGenMorphData_2 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsNode_BSFaceGenMorphData_2(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace ns_BSFaceGenMorphData_IsNode_BSFaceGenMorphData_2

// @f4 0x140685080
namespace ns_BSFaceGenMorphData_IsParticleSystem {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsParticleSystem(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace ns_BSFaceGenMorphData_IsParticleSystem

// @f4 0x140685090
namespace ns_BSFaceGenMorphData_IsParticlesGeom {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsParticlesGeom(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace ns_BSFaceGenMorphData_IsParticlesGeom

// @f4 0x1406850a0
namespace ns_BSFaceGenMorphData_IsSegmentedTriShape {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsSegmentedTriShape(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace ns_BSFaceGenMorphData_IsSegmentedTriShape

// @f4 0x1406850b0
namespace ns_BSFaceGenMorphData_IsSubIndexTriShape {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsSubIndexTriShape(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace ns_BSFaceGenMorphData_IsSubIndexTriShape

// @f4 0x1406850c0
namespace ns_BSFaceGenMorphData_IsSwitchNode {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsSwitchNode(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace ns_BSFaceGenMorphData_IsSwitchNode

// @f4 0x1406850d0
namespace ns_BSFaceGenMorphData_IsTriShape {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsTriShape(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace ns_BSFaceGenMorphData_IsTriShape

// @f4 0x1406850e0
namespace ns_BSFaceGenMorphData_IsTriStrips {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsTriStrips(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace ns_BSFaceGenMorphData_IsTriStrips

// @f4 0x1406850f0
namespace ns_BSFaceGenMorphData_IsbhkNPCollisionObject {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsbhkNPCollisionObject(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace ns_BSFaceGenMorphData_IsbhkNPCollisionObject

// @f4 0x140685100
namespace ns_FffTriFileDataS_NumAdditionalVerts {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140685100 {
    uint8_t unknown0[64];
    int value;
};

// Reads the value through argument 1.
int FffTriFileDataS_NumAdditionalVerts(Owner_140685100* p) { return p->value; }
}   // namespace ns_FffTriFileDataS_NumAdditionalVerts

// @f4 0x140685110
namespace ns_FffTriMorphS_QName {
// Returns the object itself.
void* FffTriMorphS_QName(void* self) { return self; }
}   // namespace ns_FffTriMorphS_QName

// @f4 0x140685120
namespace ns_BSResource_ID_Set {
void BSResource_ID_GenerateFromPath(void* apThis);

void* BSResource_ID_Set(void* apThis)
{
	BSResource_ID_GenerateFromPath(apThis);
	return apThis;
}
}   // namespace ns_BSResource_ID_Set
