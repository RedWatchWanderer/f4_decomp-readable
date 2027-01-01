// Functions of gamebryo/corelibs/nianimation/NiBlendQuaternionInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "NiObject.h"
#include "shared/NiQuaternion.h"
#include "MemoryManager.h"

// @f4 0x141c32dc0  gamebryo/corelibs/nianimation/NiBlendQuaternionInterpolator.cpp:184
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};
class NiBlendInterpolator:public NiObject{public:void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;protected:NiBlendInterpolator();};extern NiQuaternion NiInterpolator_INVALID_QUATERNION;class NiBlendQuaternionInterpolator:public NiBlendInterpolator{public:NiQuaternion m_kQuaternionValue;NiBlendQuaternionInterpolator():m_kQuaternionValue(NiInterpolator_INVALID_QUATERNION){}virtual ~NiBlendQuaternionInterpolator();static NiObject*CreateObject();};
NiObject* NiBlendQuaternionInterpolator::CreateObject(){Tag tag(0x74);void*memory=MemoryManager::Instance().Allocate(sizeof(NiBlendQuaternionInterpolator),0,false);return memory?new(memory)NiBlendQuaternionInterpolator:0;}
