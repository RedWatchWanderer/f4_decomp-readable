// Functions of gamebryo/corelibs/nimain/NiPointLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x141ba83c0  gamebryo/corelibs/nimain/NiPointLight.cpp:34
// src: checked FO4 clone template; target RTTI identifies NiPointLight. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};
struct Clone;struct __declspec(align(16)) Ctor_NiLight_ctor{virtual ~Ctor_NiLight_ctor();void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;Ctor_NiLight_ctor();void NiLight_CopyMembers(Ctor_NiLight_ctor*,Clone*);};struct Point{float m_fAtten0,m_fAtten1,m_fAtten2;Point& operator=(const Point& p){m_fAtten0=p.m_fAtten0;m_fAtten1=p.m_fAtten1;m_fAtten2=p.m_fAtten2;return *this;}Point(){}Point(float a,float b,float c):m_fAtten0(a),m_fAtten1(b),m_fAtten2(c){}};
struct NiPointLight:Ctor_NiLight_ctor{Point direction,other;NiPointLight(){direction.m_fAtten0=0;direction.m_fAtten1=1;direction.m_fAtten2=2;}virtual ~NiPointLight();NiPointLight* CreateClone(Clone&);};
NiPointLight* NiPointLight::CreateClone(Clone& kCloning){Tag tag(0x3b);void* memory=MemoryManager::Instance().Allocate(sizeof(NiPointLight),16,true);NiPointLight* result=memory?new(memory)NiPointLight:0;NiLight_CopyMembers(result,&kCloning);result->direction=direction;return result;}
