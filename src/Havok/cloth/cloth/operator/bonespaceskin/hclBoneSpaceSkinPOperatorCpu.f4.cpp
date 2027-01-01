// Functions of Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinPOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141e600d0  Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinPOperatorCpu.cpp:27
// Reference: FNV hkxattributeholder.cpp and local matched array helper. This target releases two 256-byte-element arrays then calls its base destructor.
struct hkMemoryAllocator {virtual void slot0();virtual void blockAlloc();virtual void blockFree();virtual void bufAlloc();virtual void bufFree(void*,int);};extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
template<class T>struct Array {T* m_data;int m_size,m_capacityAndFlags;void Clear(hkMemoryAllocator& allocator){m_size=0;if((m_capacityAndFlags&0x80000000)==0)allocator.bufFree(m_data,(m_capacityAndFlags&0x3fffffff)*sizeof(T));m_data=0;m_capacityAndFlags=0x80000000;}};
// src: target vtable hclBoneSpaceSkinPOperator; base destructor 0x141f80330 installs hclBoneSpaceSkinOperator vtable. Address suffix binds that external destructor.
struct hclBoneSpaceSkinOperator_dtor_ {virtual ~hclBoneSpaceSkinOperator_dtor_();
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
};
struct Entry256 {
unsigned __int64 field0;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
unsigned __int64 field68;
unsigned __int64 field70;
unsigned __int64 field78;
unsigned __int64 field80;
unsigned __int64 field88;
unsigned __int64 field90;
unsigned __int64 field98;
unsigned __int64 fielda0;
unsigned __int64 fielda8;
unsigned __int64 fieldb0;
unsigned __int64 fieldb8;
unsigned __int64 fieldc0;
unsigned __int64 fieldc8;
unsigned __int64 fieldd0;
unsigned __int64 fieldd8;
unsigned __int64 fielde0;
unsigned __int64 fielde8;
unsigned __int64 fieldf0;
unsigned __int64 fieldf8;
};
struct hclBoneSpaceSkinPOperator:hclBoneSpaceSkinOperator_dtor_ {Array<Entry256> m_localPs,m_localUnpackedPs;virtual ~hclBoneSpaceSkinPOperator();};
hclBoneSpaceSkinPOperator::~hclBoneSpaceSkinPOperator(){m_localUnpackedPs.Clear(hkContainerHeapAllocator_s_alloc);m_localPs.Clear(hkContainerHeapAllocator_s_alloc);}
