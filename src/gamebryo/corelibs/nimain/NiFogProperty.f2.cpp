// Functions of gamebryo/corelibs/nimain/NiFogProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x141bd1f00  gamebryo/corelibs/nimain/NiFogProperty.cpp:96
// Reference: saved FNV nifogproperty.cpp equality logic; target compares two three-float color values. No inherited volatile casts used.
struct Color {float r,g,b;bool operator==(const Color& other)const{return r==other.r && g==other.g && b==other.b;}};
struct Object {void* field0;void* field8;void* m_kName;void* m_spControllers;void* pExtra;unsigned short m_uFlags,field2a;float m_fDepth;Color m_kNearColor,m_kFarColor;bool Enabled()const{return ((unsigned char)m_uFlags&1)!=0;}unsigned Function()const{return m_uFlags&6;}bool NiProperty_IsEqual(const Object*);bool NiFogProperty_IsEqual(const Object*);};
bool Object::NiFogProperty_IsEqual(const Object* pkObject){if(NiProperty_IsEqual(pkObject) && pkObject->Enabled()==Enabled() && m_fDepth==pkObject->m_fDepth && pkObject->Function()==Function() && m_kNearColor==pkObject->m_kNearColor && m_kFarColor==pkObject->m_kFarColor)return true;return false;}
