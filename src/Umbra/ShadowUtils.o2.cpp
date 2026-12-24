// Functions of Umbra/ShadowUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x14291b200
namespace ns_Umbra_ShadowUtils_normalizePlaneEquation {
// Reference: saved FNV plane normalization; vector value/assignment helpers from locally matched quaternion family. Target has no near-zero guard.
extern float sqrtf_2(float);
struct Vector3 {float x,y,z;Vector3(float a,float b,float c):x(a),y(b),z(c){}Vector3(const Vector3& b):x(b.x),y(b.y),z(b.z){}Vector3& operator=(const Vector3& b){x=b.x;y=b.y;z=b.z;return *this;}Vector3 operator*(float s)const{return Vector3(s*x,s*y,s*z);}};
struct Plane {Vector3 normal;float w;Plane& Umbra_ShadowUtils_normalizePlaneEquation(const Plane&);};
Plane& Plane::Umbra_ShadowUtils_normalizePlaneEquation(const Plane& input){Vector3 value(input.normal);float scale=1.0f/sqrtf_2(value.y*value.y+value.x*value.x+value.z*value.z);value=value*scale;normal=value;w=scale*input.w;return *this;}
}   // namespace ns_Umbra_ShadowUtils_normalizePlaneEquation
