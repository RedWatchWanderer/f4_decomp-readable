// Functions of gamebryo/corelibs/nimain/NiBSPNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141bd0870
namespace ns_NiBSPNode_CreateObject {
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
// src: PC_PDB_2019 0x141bd0870
class NiObject{public:virtual ~NiObject();long refs;unsigned fC;};class ChildrenArray{public:virtual ~ChildrenArray();void*data;unsigned short capacity,count,occupied,growth;void NiTArray_SetSize_NiAVObject_NiTNewInterface(unsigned);};class __declspec(align(16)) NiNode:public NiObject{public:void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;void*f98;void*fa0;void*fa8;void*fb0;void*fb8;void*fc0;void*fc8;void*fd0;void*fd8;void*fe0;void*fe8;void*ff0;void*ff8;void*f100;void*f108;void*f110;void*f118;ChildrenArray children;void*field138;NiNode(unsigned);};class NiPlane{public:float x,y,z,d;NiPlane();};class NiBSPNode:public NiNode{public:NiPlane m_kModelPlane,m_kWorldPlane;NiBSPNode():NiNode(0){}virtual ~NiBSPNode();static NiObject*CreateObject();};
NiObject* NiBSPNode::CreateObject(){Tag tag(0x3b);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void*memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(NiBSPNode),0x10,true);NiBSPNode*result;if(memory){result=new(memory)NiBSPNode;result->children.NiTArray_SetSize_NiAVObject_NiTNewInterface(2);result->children.growth=0;}else result=0;return result;}
}   // namespace ns_NiBSPNode_CreateObject
