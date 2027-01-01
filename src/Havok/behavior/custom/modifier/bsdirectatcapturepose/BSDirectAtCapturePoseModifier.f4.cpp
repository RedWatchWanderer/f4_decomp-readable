// Functions of Havok/behavior/custom/modifier/bsdirectatcapturepose/BSDirectAtCapturePoseModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141f65340  Havok/behavior/custom/modifier/bsdirectatcapturepose/BSDirectAtCapturePoseModifier.cpp:99
struct hkReferencedObject { virtual void Delete(unsigned);virtual void slot1();virtual void getClassType();virtual void Release();
 union {long refs;struct {unsigned short count,flags;};};unsigned unk0c;
 void Add(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old+1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);}}
 void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}
};
struct RefPtr { hkReferencedObject* m_pntr;RefPtr(hkReferencedObject* p=0):m_pntr(p){if(m_pntr)m_pntr->Add();}RefPtr(const RefPtr& p){if(p.m_pntr)p.m_pntr->Add();m_pntr=p.m_pntr;}~RefPtr(){if(m_pntr)m_pntr->Drop();} };
struct Lifo {unsigned long long unk00,m_impl;int m_slabSize;unsigned unk14;char* m_cur;char* m_end;char* m_firstNonLifoEnd;
 void* hkLifoAllocator_allocateFromNewSlab(int);void hkLifoAllocator_slowBlockFree(void*,int);
 void* alloc(int size){size=(size+127)&~127;char* result=m_cur;char* next=result+size;if(size>m_slabSize||next>m_end)return hkLifoAllocator_allocateFromNewSlab(size);m_cur=next;return result;}
 void free(void* data,int size){size=(size+127)&~127;int aligned=(size+15)&~15;if(size<=m_slabSize&&(char*)data+aligned==m_cur&&m_firstNonLifoEnd!=data)m_cur=(char*)data;else hkLifoAllocator_slowBlockFree(data,aligned);}
};
extern unsigned hkMemoryRouter_s_memoryRouter;extern void* (__stdcall* imp_TlsGetValue)(unsigned);

struct Transform {__m128 translation,rotation,scale;};
struct Skeleton:hkReferencedObject {unsigned long long m_name,m_parentIndices_m_data,unk20,m_bones_m_data;int m_bones_m_size;unsigned m_bones_m_capacityAndFlags;unsigned long long m_referencePose_m_data,unk40,m_referenceFloats_m_data,unk50,m_floatSlots_m_data;int m_floatSlots_m_size;};
struct Setup{unsigned long long unk00,unk08,m_retargetingSkeletonMappers_m_data,unk18;RefPtr m_animationSkeleton;RefPtr GetSkeleton(){return m_animationSkeleton;}};
struct hkbCharacter{unsigned long long unk00;unsigned long long unk08;unsigned long long m_nearbyCharacters_m_data;unsigned long long unk18;unsigned long long m_userData;unsigned long long unk28;unsigned long long m_generatorOutput;unsigned long long m_name;unsigned long long m_ragdollDriver;unsigned long long m_ragdollInterface;unsigned long long m_characterControllerDriver;unsigned long long m_footIkDriver;unsigned long long m_handIkDriver;unsigned long long m_dockingDriver;unsigned long long m_aiControlDriver; Setup* m_setup;};struct hkbContext{hkbCharacter* m_character;};
struct Tracks{unsigned unk00;int type;unsigned long long unk08,unk10,unk18,unk20,unk28;short unk30,count,offset,unk36;unsigned unk38;unsigned char flags;unsigned char unk3d,unk3e,unk3f;unsigned long long unk40,unk48;unsigned unk50;short modelOffset,unk56;float weight;
 int size()const{return type>2&&!(flags&0x10)?count:0;}
 bool valid()const{return type>2&&!(flags&0x10);}
 Transform* local(){return reinterpret_cast<Transform*>(reinterpret_cast<char*>(this)+offset);}
 Transform* model(){return reinterpret_cast<Transform*>(reinterpret_cast<char*>(this)+modelOffset);}
};
struct hkbGeneratorOutput{Tracks* m_tracks;void hkbLodUtils_initPoseFromPartialPoseLocal(Skeleton*,float*,Transform*,int);};
template<class T>struct Array{T* data;int size,capacity;};
struct Pose {Skeleton* m_skeleton;Array<Transform> local,model;Array<unsigned> m_boneFlags;bool m_modelInSync,m_localInSync;unsigned short unk3a;unsigned unk3c;Array<float> m_floatSlotValues;Array<Transform>& hkaPose_accessUnsyncedPoseLocalSpace();Transform* hkaPose_calculateBoneModelSpace(int);void hkaPose_dtor();};
// src: PC_PDB_2019 0x141f65340
struct BSDirectAtCapturePoseModifier {unsigned long long unk00,unk08,m_variableBindingSet,m_cachedBindables_m_data,unk20,unk28,m_userData,m_name,unk40,m_nodeInfo,unk50;int m_capturePoseEventId;bool m_capturePoseOnActivate,m_capturePose;void modify(const hkbContext&,hkbGeneratorOutput&);};
__declspec(nothrow) void BSDirectAtCapturePoseModifier::modify(const hkbContext& context,hkbGeneratorOutput& inOut){
 if(!m_capturePose)return;Skeleton* skeleton=(Skeleton*)(context.m_character&&context.m_character->m_setup?context.m_character->m_setup->GetSkeleton():RefPtr()).m_pntr;
 if(skeleton&&inOut.m_tracks->valid()){
 // Q14: byte offset of the model pose declared with the buffer locals.
 long long boneBytes=0;int bytes=(((skeleton->m_bones_m_size+3)&~3)*25+((skeleton->m_floatSlots_m_size+3)&~3))*4;bytes=(bytes+15)&~15;Lifo* alloc=(Lifo*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);bytes=(bytes+127)&~127;char* buffer=alloc->m_cur;char* next=buffer+bytes;if(bytes>alloc->m_slabSize||next>alloc->m_end)buffer=(char*)alloc->hkLifoAllocator_allocateFromNewSlab(bytes);else alloc->m_cur=next;
 int bones=skeleton->m_bones_m_size;Pose pose;pose.m_skeleton=skeleton;pose.local.data=(Transform*)buffer;pose.local.size=bones;pose.local.capacity=bones|0x80000000;boneBytes=bones*(long long)sizeof(Transform);pose.model.data=(Transform*)(buffer+boneBytes);pose.model.size=bones;pose.model.capacity=bones|0x80000000;pose.m_boneFlags.data=(unsigned*)((char*)pose.model.data+boneBytes);pose.m_boneFlags.size=bones;pose.m_boneFlags.capacity=bones|0x80000000;pose.m_modelInSync=false;pose.m_localInSync=false;pose.m_floatSlotValues.data=(float*)(pose.m_boneFlags.data+bones);pose.m_floatSlotValues.size=skeleton->m_floatSlots_m_size;pose.m_floatSlotValues.capacity=((pose.m_floatSlotValues.size+3)&~3)|0x80000000;
 Transform* local=pose.hkaPose_accessUnsyncedPoseLocalSpace().data;Tracks* tracks=inOut.m_tracks;Transform* trackLocal=tracks->local();int extra=tracks->valid()?tracks->count+1:0;float* weights=(float*)(trackLocal+tracks->count)+((extra+3)&~3);inOut.hkbLodUtils_initPoseFromPartialPoseLocal(skeleton,weights,local,bones);
 Tracks* captured=inOut.m_tracks;Transform* dest=captured->model();for(int i=0;i<inOut.m_tracks->size();++i){Transform* transform=!(pose.m_boneFlags.data[i]&2)?pose.model.data+i:pose.hkaPose_calculateBoneModelSpace(i);dest[i].translation=transform->translation;dest[i].rotation=transform->rotation;dest[i].scale=transform->scale;}captured->weight=1.0f;pose.hkaPose_dtor();
 alloc=(Lifo*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);int aligned=(bytes+15)&~15;if(bytes<=alloc->m_slabSize&&buffer+aligned==alloc->m_cur&&alloc->m_firstNonLifoEnd!=buffer)alloc->m_cur=buffer;else alloc->hkLifoAllocator_slowBlockFree(buffer,aligned);
 }m_capturePose=false;
}
