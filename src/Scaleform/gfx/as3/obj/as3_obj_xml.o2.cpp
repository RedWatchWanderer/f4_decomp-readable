// Functions of Scaleform/gfx/as3/obj/as3_obj_xml in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <math.h>
#include <string.h>

// @f4 0x14216bf60
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLText_dtor {
// src: PC_PDB_2019 0x14216bf60
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};
		}
	}
}

namespace Scaleform
{
	namespace GFx
	{
		class ASStringNode
		{
		public:
			char m_pad[0x18];
			int m_uiRefCount;

			void ReleaseNode() throw();
		};
	}
}

void Scaleform_GFx_AS3_Instance_dtor(void* apObject);

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			namespace Instances
			{
				namespace fl
				{
					extern char Scaleform_GFx_AS3_Instances_fl_XML_vftable;

					class __declspec(novtable) XMLText
					{
					public:
						~XMLText();

						void* m_pad0[8];
						GFx::ASStringNode* m_pNode;
						RefCountBaseGC<328>* m_pObject;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216bf60
Scaleform::GFx::AS3::Instances::fl::XMLText::~XMLText()
{
	*(const void**)this = &Scaleform::GFx::AS3::Instances::fl::Scaleform_GFx_AS3_Instances_fl_XML_vftable;

	if (m_pObject != 0)
	{
		if (reinterpret_cast<uintptr_t>(m_pObject) & 1)
			m_pObject = reinterpret_cast<Scaleform::GFx::AS3::RefCountBaseGC<328>*>(
				reinterpret_cast<uintptr_t>(m_pObject) - 1);
		else
			m_pObject->Release();
	}

	Scaleform::GFx::ASStringNode* pNode = m_pNode;
	if (--pNode->m_uiRefCount == 0)
		pNode->ReleaseNode();

	Scaleform_GFx_AS3_Instance_dtor(this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLText_dtor

// @f4 0x14216c040
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_uint_dtor {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: Scaleform SDK (garbage-collected ref count: count in the low 22 bits)
template <int Stat>
class RefCountBaseGC
{
public:
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const throw();

    char m_pad[0x20];
    uint32_t RefCount;  // +0x20
};

// src: Scaleform SDK (AS3 strong pointer; a set low bit marks a pointer that holds no reference)
template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject)
        {
            if ((size_t)pObject & 1)
                pObject = (T*)((size_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

// src: RTTI
class Traits
{
public:
    virtual ~Traits() throw();

    char m_pad[0xc0];
};

namespace InstanceTraits {
// src: RTTI
class Traits : public RefCountBaseGC<328>
{
};
}

namespace ClassTraits {
// src: RTTI
class Traits : public AS3::Traits
{
public:
    SPtr<InstanceTraits::Traits> ITraits;  // +0xc8
};

namespace fl {
// src: RTTI
class Object : public ClassTraits::Traits
{
};

// src: RTTI
class __declspec(novtable) uint : public fl::Object
{
public:
    virtual ~uint();
};

// src: PC_PDB_2019 0x14216c040
uint::~uint()
{
}

}  // fl
}  // ClassTraits
}  // AS3
}  // GFx
}  // Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_uint_dtor

// @f4 0x14216c0e0
namespace ns_Scaleform_NewOverrideBase_338_operator_new {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(void*, void*, void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;

void Scaleform_NewOverrideBase_338_operator_new(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 0x152;
    Scaleform_Memory_pGlobalHeap->vf14(apArg2, apArg1, &tmp);
}
}   // namespace ns_Scaleform_NewOverrideBase_338_operator_new

// @f4 0x14216c1a0
namespace ns_Scaleform_ArrayBase_operator_assign_AS3_Obj_All {
// Scaleform::ArrayBase<ArrayData<SPtr<fl::XML>,AllocatorLH<SPtr<fl::XML>,2>,ArrayDefaultPolicy>>::operator=
// Copy-assignment for an AS3 SPtr<fl::XML> array: resize storage, clear freshly appended slots,
// then per element strong-acquire the source, drop the destination's old reference (skip release
// when GC-tagged), store source pointer. Slots whose addresses coincide are left alone.
// src: PC_PDB_2019 0x14216c1a0   Original: Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp

extern void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_19(void*, void*, size_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(const void*);

// The GFx AS3 instance header. Only the refcount word at +0x20 is touched by this function.
class XML_Instance_Min
{
public:
    void*             m_vtable;           // +0x00
    unsigned __int64  m_objectIdentity;   // +0x08
    unsigned __int64  m_gcHeader[2];      // +0x10
    int               m_refCountAndFlags; // +0x20, unsigned in practice (low 22 bits = count)
};

// ArrayBase<ArrayData<...>> flattened: the single ArrayData field is at offset 0, so the
// layout is just (array ptr, size, capacity) — 24 bytes total.
struct ScaleformArrayBase_XML
{
    void**   m_Array;      // +0x00
    size_t   m_Size;       // +0x08
    size_t   m_Capacity;   // +0x10

    const ScaleformArrayBase_XML& Scaleform_ArrayBase_operator_assign_AS3_Obj_All(const ScaleformArrayBase_XML& a);
};

const ScaleformArrayBase_XML& ScaleformArrayBase_XML::Scaleform_ArrayBase_operator_assign_AS3_Obj_All(const ScaleformArrayBase_XML& a)
{
    const size_t count = a.m_Size;
    const size_t start = m_Size;

    Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_19(this, this, count);

    if (count > start)
    {
        void** p = m_Array + start;
        for (size_t i = count - start; i != 0; --i)
        {
            if (p) *p = 0;
            ++p;
        }
    }

    for (size_t i = 0; i < m_Size; ++i)
    {
        void** s = a.m_Array + i;
        void** d = m_Array + i;

        if (s != d)
        {
            XML_Instance_Min* src = (XML_Instance_Min*)*s;
            if (src)
                src->m_refCountAndFlags = (src->m_refCountAndFlags + 1) & ~0x70400000;

            XML_Instance_Min* dst = (XML_Instance_Min*)*d;
            if (dst)
            {
                if ((unsigned __int64)dst & 1)
                    *d = (void*)((char*)dst - 1);
                else if (dst->m_refCountAndFlags & 0x3fffff)
                {
                    --dst->m_refCountAndFlags;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(dst);
                }
            }

            *d = *s;
        }
    }

    return *this;
}
}   // namespace ns_Scaleform_ArrayBase_operator_assign_AS3_Obj_All

// @f4 0x14216c280
namespace ns_Scaleform_ArrayBase_operator_assign_AS3_Obj_All_2 {
void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(uint64_t, uint64_t);
void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_23(int64_t *a1,uint64_t a2,uint64_t a3);

int64_t * Scaleform_ArrayBase_operator_assign_AS3_Obj_All_2(int64_t *a1,int64_t * __restrict a2)
{
  uint64_t u1;
  uint32_t *pu2;
  uint64_t u3;
  uint64_t l4;
  uint64_t u5;

  u5 = (uint64_t)a2[1];
  u1 = (uint64_t)a1[1];
  Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_23(a1,(uint64_t)a1[3],u5);
  u3 = 0;
  if (u5 > u1) {
    pu2 = (uint32_t *)(u1 * 0x20 + *a1);
    for (l4 = u5 - u1; l4; l4 = l4 + -1) {
      if (pu2 != (uint32_t *)0x0) {
        *pu2 = 0;
        *(uint64_t *)(pu2 + 2) = 0;
      }
      pu2 = pu2 + 8;
    }
  }
  if ((uint64_t)a1[1] > u3) {
    u5 = u3;
    do {
      Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(*a1 + u5,*a2 + u5);
      u3 = u3 + 1;
      u5 = u5 + 0x20;
    } while (u3 < (uint64_t)a1[1]);
  }
  return a1;
}
}   // namespace ns_Scaleform_ArrayBase_operator_assign_AS3_Obj_All_2

// @f4 0x14216c330
namespace ns_Scaleform_ArrayDH_operator_assign_AS3_Obj_All {
void Scaleform_ArrayBase_operator_assign_AS3_Obj_All_2(void*);

void* Scaleform_ArrayDH_operator_assign_AS3_Obj_All(void* apArg1)
{
    Scaleform_ArrayBase_operator_assign_AS3_Obj_All_2(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayDH_operator_assign_AS3_Obj_All

// @f4 0x14216c350
namespace ns_Scaleform_ArrayLH_operator_assign {
void Scaleform_ArrayBase_operator_assign_AS3_Obj_All(void*);

void* Scaleform_ArrayLH_operator_assign(void* apArg1)
{
    Scaleform_ArrayBase_operator_assign_AS3_Obj_All(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayLH_operator_assign

// @f4 0x14216c370
namespace ns_Scaleform_Hash_operator_assign {
extern void Scaleform_HashSetBase_Assign_AS3_Obj_All(uint64_t, uint64_t, uint64_t);

void Scaleform_Hash_operator_assign(int64_t argument1,int64_t argument2)
{
  Scaleform_HashSetBase_Assign_AS3_Obj_All((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 8)), (uint64_t)(argument2));
  *(uint64_t *)(argument1 + 8) = *(uint64_t *)(argument2 + 8);
  return;
}
}   // namespace ns_Scaleform_Hash_operator_assign

// @f4 0x14216c3a0
namespace ns_Scaleform_HashDH_operator_assign {
extern void Scaleform_HashSetBase_Assign_AS3_Obj_All(uint64_t, uint64_t, uint64_t);

void Scaleform_HashDH_operator_assign(int64_t argument1,int64_t argument2)
{
  Scaleform_HashSetBase_Assign_AS3_Obj_All((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 8)), (uint64_t)(argument2));
  *(uint64_t *)(argument1 + 8) = *(uint64_t *)(argument2 + 8);
  return;
}
}   // namespace ns_Scaleform_HashDH_operator_assign

// @f4 0x14216c3f0
namespace ns_Scaleform_HashNode_operator_assign_AS3_Obj_All {
// Reference-counted pointer member: its assignment operator keeps the count in
// the header ahead of the pointee.
struct RefPtr {
    void* pointee;
};

// Assigns the reference-counted pointer member at offset 8 from another object.
void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

// Copy assignment: copies the first member and assigns the counted pointer.
RefCountedHolder* Scaleform_HashNode_operator_assign_AS3_Obj_All(RefCountedHolder* self, const RefCountedHolder* rhs)
{
    self->unk00 = rhs->unk00;
    Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(&self->unk08, &rhs->unk08);
    return self;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_AS3_Obj_All

// @f4 0x14216c440
namespace ns_Scaleform_HashSetDH_operator_assign {
extern void Scaleform_HashSetBase_Assign_AS3_Obj_All(uint64_t, uint64_t, uint64_t);

void Scaleform_HashSetDH_operator_assign(int64_t argument1,int64_t argument2)
{
  Scaleform_HashSetBase_Assign_AS3_Obj_All((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 8)), (uint64_t)(argument2));
  *(uint64_t *)(argument1 + 8) = *(uint64_t *)(argument2 + 8);
  return;
}
}   // namespace ns_Scaleform_HashSetDH_operator_assign

// @f4 0x14216c470
namespace ns_Scaleform_Pair_operator_assign {
namespace Scaleform {
namespace GFx {
class ASStringNode {
public:
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
    void ReleaseNode();
    uint64_t unk00, unk08, unk10;
    unsigned RefCount;   // 18
};
class ASString {
public:
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    ASString& operator=(const ASString& src) { AssignNode(src.pNode); return *this; }
    void AssignNode(ASStringNode* pnode) { pnode->AddRef(); pNode->Release(); pNode = pnode; }
    ASStringNode* pNode;
};
}
namespace GFx { namespace AS3 { class Value; } }
template <class T1, class T2> struct Pair {
    Pair& operator=(const Pair& src);
    T1 First;
    T2 Second;
};
}

using namespace Scaleform;

typedef Pair<GFx::ASString, const GFx::AS3::Value*> StrValPair;

// src: PC_PDB_2019 0x14216c470
template <>
StrValPair& StrValPair::operator=(const StrValPair& src) {
    First = src.First;
    Second = src.Second;
    return *this;
}
}   // namespace ns_Scaleform_Pair_operator_assign

// @f4 0x14216c4e0
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_NamespaceInstanceFactory_operator_assign_Scaleform_GFx_AS3_NamespaceInstanceFactory {
// src: PC_PDB_2019 0x14216c4e0
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class NamespaceInstanceFactory;
		}
	}
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::AS3::NamespaceInstanceFactory>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_NamespaceInstanceFactory_operator_assign_Scaleform_GFx_AS3_NamespaceInstanceFactory

// @f4 0x14216c520
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_NamespaceInstanceFactory_operator_assign_Scaleform_Ptr_Scaleform_GFx_AS3_NamespaceInstanceFactory {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_AS3_NamespaceInstanceFactory_operator_assign(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_NamespaceInstanceFactory_operator_assign_Scaleform_Ptr_Scaleform_GFx_AS3_NamespaceInstanceFactory

// @f4 0x14216c560
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_All {
// src: PC_PDB_2019 0x14216c560
// Scaleform AS3 SPtr<Namespace>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
class Namespace : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<Instances::fl::Namespace const>& SPtr<Instances::fl::Namespace const>::operator=(Pickable<Instances::fl::Namespace const> v)
{
    return Pick(v);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_All

// @f4 0x14216c5d0
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_Domain {
// src: PC_PDB_2019 0x14216c5d0
// Scaleform AS3 SPtr<Domain>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
class Domain : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<Instances::fl::Domain>& SPtr<Instances::fl::Domain>::operator=(Pickable<Instances::fl::Domain> v)
{
    return Pick(v);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_Domain

// @f4 0x14216c630
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_All_2 {
// src: PC_PDB_2019 0x14216c630
// Scaleform AS3 SPtr<MethodInd>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace InstanceTraits
{
class MethodInd : public Object
{
};
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<InstanceTraits::MethodInd>& SPtr<InstanceTraits::MethodInd>::operator=(Pickable<InstanceTraits::MethodInd> v)
{
    return Pick(v);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_All_2

// @f4 0x14216c690
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_All_3 {
// src: PC_PDB_2019 0x14216c690
// Scaleform AS3 SPtr<Namespace>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
class Namespace : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<Instances::fl::Namespace>& SPtr<Instances::fl::Namespace>::operator=(Pickable<Instances::fl::Namespace> v)
{
    return Pick(v);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_All_3

// @f4 0x14216c6f0
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_Object {
// src: PC_PDB_2019 0x14216c6f0
// Scaleform AS3 SPtr<Object>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
class Object : public AS3::Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<Instances::fl::Object>& SPtr<Instances::fl::Object>::operator=(Pickable<Instances::fl::Object> v)
{
    return Pick(v);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_Object

// @f4 0x14216c750
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_QName {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class QName
{
public:
    uint8_t pad0[0x20];
    unsigned int RefCount;
};
}
}

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Instances::fl::QName*, const void*);

template <class T>
class SPtr
{
public:
    SPtr& operator=(const SPtr& other);
    T* pObject;
};

// src: PC_PDB_2019 0x14216c750
template <>
SPtr<Instances::fl::QName>& SPtr<Instances::fl::QName>::operator=(const SPtr& other)
{
    if (&other != this)
    {
        if (other.pObject != 0)
        {
            other.pObject->RefCount = (other.pObject->RefCount + 1) & 0x8fbfffff;
        }
        if (pObject != 0)
        {
            if ((((unsigned __int64)pObject) & 1) != 0)
            {
                pObject = (Instances::fl::QName*)((uint8_t*)pObject - 1);
            }
            else
            {
                if ((pObject->RefCount & 0x3fffff) != 0)
                {
                    Instances::fl::QName* old = pObject;
                    pObject->RefCount = pObject->RefCount - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old, &other);
                }
            }
        }
        pObject = other.pObject;
    }
    return *this;
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_QName

// @f4 0x14216c7e0
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_InstanceTraits_Thunk {
// src: PC_PDB_2019 0x14216c7e0
// Scaleform AS3 SPtr<Thunk>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace InstanceTraits
{
class Thunk : public Object
{
};
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<InstanceTraits::Thunk>& SPtr<InstanceTraits::Thunk>::operator=(Pickable<InstanceTraits::Thunk> v)
{
    return Pick(v);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_InstanceTraits_Thunk

// @f4 0x14216c840
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_All_4 {
// src: PC_PDB_2019 0x14216c840
// Scaleform AS3 SPtr<ThunkFunction>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace InstanceTraits
{
class ThunkFunction : public Object
{
};
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<InstanceTraits::ThunkFunction>& SPtr<InstanceTraits::ThunkFunction>::operator=(Pickable<InstanceTraits::ThunkFunction> v)
{
    return Pick(v);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_All_4

// @f4 0x14216c8a0
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAppDomain_operator_assign {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, Object*);

void* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAppDomain_operator_assign(Object3* apArg1, Object* apArg2)
{
    if ((void*)apArg2 != (void*)apArg1)
    {
        if (apArg2->m0 != 0)
        {
            apArg2->m0->m20 = (apArg2->m0->m20 + 1) & 0x8fbfffff;
        }
        if (apArg1->m0 != 0)
        {
            if ((((unsigned __int64)apArg1->m0) & 1) != 0)
            {
                apArg1->m0 = (Object4*)((uint8_t*)apArg1->m0 - 1);
            }
            else
            {
                if ((apArg1->m0->m20 & 0x3fffff) != 0)
                {
                    void* value3 = apArg1->m0;
                    apArg1->m0->m20 = apArg1->m0->m20 - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value3, apArg2);
                }
            }
        }
        apArg1->m0 = (Object4*)apArg2->m0;
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAppDomain_operator_assign

// @f4 0x14216c920
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_All_5 {
// src: PC_PDB_2019 0x14216c920
// Scaleform AS3 SPtr<VTableInd>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace InstanceTraits
{
class VTableInd : public Object
{
};
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<InstanceTraits::VTableInd>& SPtr<InstanceTraits::VTableInd>::operator=(Pickable<InstanceTraits::VTableInd> v)
{
    return Pick(v);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_All_5

// @f4 0x14216c980
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, Object*);

void* Scaleform_GFx_AS3_SPtr_operator_assign_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML(Object3* apArg1, Object* apArg2)
{
    if ((void*)apArg2 != (void*)apArg1)
    {
        if (apArg2->m0 != 0)
        {
            apArg2->m0->m20 = (apArg2->m0->m20 + 1) & 0x8fbfffff;
        }
        if (apArg1->m0 != 0)
        {
            if ((((unsigned __int64)apArg1->m0) & 1) != 0)
            {
                apArg1->m0 = (Object4*)((uint8_t*)apArg1->m0 - 1);
            }
            else
            {
                if ((apArg1->m0->m20 & 0x3fffff) != 0)
                {
                    void* value3 = apArg1->m0;
                    apArg1->m0->m20 = apArg1->m0->m20 - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value3, apArg2);
                }
            }
        }
        apArg1->m0 = (Object4*)apArg2->m0;
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML

// @f4 0x14216ca00
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_All_6 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, Object*);

void* Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_All(Object3* apArg1, Object* apArg2)
{
    if ((void*)apArg2 != (void*)apArg1)
    {
        if (apArg2->m0 != 0)
        {
            apArg2->m0->m20 = (apArg2->m0->m20 + 1) & 0x8fbfffff;
        }
        if (apArg1->m0 != 0)
        {
            if ((((unsigned __int64)apArg1->m0) & 1) != 0)
            {
                apArg1->m0 = (Object4*)((uint8_t*)apArg1->m0 - 1);
            }
            else
            {
                if ((apArg1->m0->m20 & 0x3fffff) != 0)
                {
                    void* value3 = apArg1->m0;
                    apArg1->m0->m20 = apArg1->m0->m20 - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value3, apArg2);
                }
            }
        }
        apArg1->m0 = (Object4*)apArg2->m0;
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_All_6

// @f4 0x14216ca70
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_XMLAttr {
// src: PC_PDB_2019 0x14216ca70
// Scaleform AS3 SPtr<XMLAttr>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
class XMLAttr : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<Instances::fl::XMLAttr>& SPtr<Instances::fl::XMLAttr>::operator=(Pickable<Instances::fl::XMLAttr> v)
{
    return Pick(v);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_XMLAttr

// @f4 0x14216cae0
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_XMLList {
// src: PC_PDB_2019 0x14216cae0
// Scaleform AS3 SPtr<XMLList>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
class XMLList : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<Instances::fl::XMLList>& SPtr<Instances::fl::XMLList>::operator=(Pickable<Instances::fl::XMLList> v)
{
    return Pick(v);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_XMLList

// @f4 0x14216cb40
namespace ns_Scaleform_GFx_AS3_Impl_Triple_operator_assign {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object3
{
    Object4* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

void Scaleform_GFx_ASStringNode_ReleaseNode(void*, Object*);

void* Scaleform_GFx_AS3_Impl_Triple_operator_assign(Object3* apArg1, Object* apArg2)
{
    void* value = apArg2->m0;
    ++apArg2->m0->m18;
    void* value2 = apArg1->m0;
    if (--apArg1->m0->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(value2, apArg2);
    }
    apArg1->m0 = (Object4*)value;
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Triple_operator_assign

// @f4 0x14216cb90
namespace ns_Scaleform_GFx_AS3_Instances_fl_Namespace_operator_assign {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14216cb90
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
                  class AltHashF = HashF,
                  int SID = Stat_Default_Mem >
class HashSetUncachedLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    Scaleform_RefCountImpl_AddRef();
     void    Scaleform_RefCountImpl_Release();
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->Scaleform_RefCountImpl_AddRef();
        if (pObject) pObject->Scaleform_RefCountImpl_Release();
        pObject = src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    void    Scaleform_RefCountImpl_AddRef()
    {
        RefCount++;
    }
    void    Scaleform_RefCountImpl_Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
};
struct ASStringNodeHolder
{
    ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
public:
    void        operator = (const ASString& src)
    {
        AssignNode(src.pNode);
    }
    inline void    AssignNode(ASStringNode *pnode)
    {
        pnode->Scaleform_RefCountImpl_AddRef();
        pNode->Scaleform_RefCountImpl_Release();
        pNode = pnode;
    }
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
	AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
	AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
namespace Abc
{
    enum NamespaceKind
    {
        NS_Undefined = -1,
        NS_Public,
        NS_Protected,
        NS_StaticProtected,
        NS_Private,
        NS_Explicit,
        NS_PackageInternal
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class Value
{
public:
    typedef Double Number;
public:
    void Assign(const Value& other);
public:
    Value& operator =(const Value& other) { Assign(other); return *this; }
private:
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
};
template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
private:
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class NamespaceInstanceFactory;
namespace InstanceTraits { namespace fl
{
    class Namespace;
}}
namespace Instances { namespace fl
{
    class Namespace : public GASRefCountBase
    {
    public:
        virtual void AS3Constructor(unsigned argc, const Value* argv);
        Namespace& operator =(const Namespace& other);
    private:
        SPInt                           Kind:4;
        VM&                             VMRef;
        ASString                        Uri;
        Ptr<NamespaceInstanceFactory>   pFactory;
        Value                           Prefix;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
struct NamespaceKey
{
};
class NamespaceInstanceFactory : public RefCountBase<NamespaceInstanceFactory, StatMV_VM_ITraits_Mem>
{
};
namespace Instances { namespace fl
{
    Namespace& Namespace::operator =(const Namespace& other)
    {
        if (this != &other)
        {
            Prefix = other.Prefix;
            Uri = other.Uri;
            Kind = other.Kind;
            pFactory = other.pFactory;
        }
        return *this;
    }
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Namespace_operator_assign

// @f4 0x14216cc20
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_operator_assign {
void Scaleform_GFx_AS3_Impl_SparseArray_Assign(void*);

void* Scaleform_GFx_AS3_Impl_SparseArray_operator_assign(void* apArg1)
{
    Scaleform_GFx_AS3_Impl_SparseArray_Assign(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_operator_assign

// @f4 0x14216cc40
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Scaleform_GFx_AS3_Instances_fl_Namespace {
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class GASRefCountBase {
public:
    char pad[0x20];
    mutable uint32_t RefCount;
    char pad2[4];
};

namespace Instances {
namespace fl {
class Namespace : public GASRefCountBase {
public:
    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
};
} // namespace fl
} // namespace Instances

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure
    };

    enum {
        kindMask = 0x1F,
        weakRefMask = 0x200
    };

    union V1U {
        Instances::fl::Namespace* VNs;
        uint64_t dummy;
    };
    union V2U {
        void* p;
        uint64_t dummy;
    };
    struct VStruct {
        V1U _1;
        V2U _2;
    };
    union VU {
        VStruct VS;
        uint64_t dummy[2];

        VU() {}
        VU(Instances::fl::Namespace* v) {
            VS._1.VNs = v;
        }
    };

    uint32_t Flags;
    uint32_t pad04;
    uint64_t Bonus;
    VU value;

private:
    void ReleaseWeakRef();

public:
    KindType GetKind() const {
        return static_cast<KindType>(Flags & kindMask);
    }
    bool IsRefCounted() const {
        return GetKind() > kClassTraits;
    }
    bool IsWeakRef() const {
        return (Flags & weakRefMask) != 0;
    }

    void SetKind(KindType v) {
        Flags = (Flags & ~kindMask) | static_cast<uint32_t>(v);
    }

    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    void Assign(Instances::fl::Namespace* v) {
        Release();
        SetKind(kNamespace);
        value = v;
        if (v)
            v->AddRef();
    }

    // src: PC_PDB_2019 0x14216cc40
    Value& operator=(Instances::fl::Namespace* v);
};

Value& Value::operator=(Instances::fl::Namespace* v) {
    Assign(v);
    return *this;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Scaleform_GFx_AS3_Instances_fl_Namespace

// @f4 0x14216d2c0
namespace ns_Scaleform_GFx_AS3_Impl_CompareAsString_operator_call {
int Scaleform_GFx_AS3_Impl_CompareAsString_Compare();

bool Scaleform_GFx_AS3_Impl_CompareAsString_operator_call()
{
    return (Scaleform_GFx_AS3_Impl_CompareAsString_Compare() < 0);
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_CompareAsString_operator_call

// @f4 0x14216d2e0
namespace ns_Scaleform_GFx_AS3_Impl_CompareOn_operator_call {
namespace Scaleform {

template <class T, class U>
struct Pair {
    T first;
    U second;
};

namespace GFx {
namespace AS3 {

class Value {};

namespace Impl {

class CompareOn {
public:
    bool operator()(Pair<Value const*, unsigned long> const& a,
                    Pair<Value const*, unsigned long> const& b) const;

private:
    double Compare(Value const& a, Value const& b) const;
};

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14216d2e0
bool Scaleform::GFx::AS3::Impl::CompareOn::operator()(
    Scaleform::Pair<Scaleform::GFx::AS3::Value const*, unsigned long> const& a,
    Scaleform::Pair<Scaleform::GFx::AS3::Value const*, unsigned long> const& b) const
{
    return 0.0 > Compare(*a.first, *b.first);
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_CompareOn_operator_call

// @f4 0x14216d300
namespace ns_Scaleform_GFx_AS3_Impl_CompareValuePtr_operator_call {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

int Scaleform_GFx_AS3_Impl_CompareValuePtr_Compare(Object*, void*, void*);

bool Scaleform_GFx_AS3_Impl_CompareValuePtr_operator_call(Object* apArg1, Object2* apArg2, Object3* apArg3)
{
    if (apArg1->m0 != 0)
    {
        return ((Scaleform_GFx_AS3_Impl_CompareValuePtr_Compare(apArg1, apArg3->m0, apArg2->m0)) < 0);
    }
    return ((Scaleform_GFx_AS3_Impl_CompareValuePtr_Compare(apArg1, apArg2->m0, apArg3->m0)) < 0);
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_CompareValuePtr_operator_call

// @f4 0x14216d3b0
namespace ns_Scaleform_GFx_AS3_Impl_Value2NumberCollector_operator_call {
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace Scaleform {

struct ArrayDefaultPolicy {};

template<class T, int SID>
struct AllocatorDH {};

template<class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;                  // +0x00
    unsigned __int64 Size;    // +0x08
    unsigned __int64 Capacity;// +0x10
    const void* pHeap;        // +0x18

    void Reserve(const void* pheap, unsigned __int64 newCapacity);

    void ResizeNoConstruct(const void* pheap, unsigned __int64 newSize) {
        if (newSize < Size) {
            if (newSize < (Capacity >> 1)) {
                Reserve(pheap, newSize);
            }
        } else if (newSize > Capacity) {
            Reserve(pheap, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    void PushBack(const T& val) {
        ResizeNoConstruct(pHeap, Size + 1);
        void* p = &Data[Size - 1];
        if (p) {
            new (p) T(val);
        }
    }
};

namespace GFx {
namespace AS3 {

class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};

class Value {
public:
    CheckResult Convert2Number(double& result) const;
};

namespace Impl {

template<class T1, class T2, class T3>
struct Triple {
    T1 First;
    T2 Second;
    T3 Third;
    Triple(const T1& a, const T2& b, const T3& c) : First(a), Second(b), Third(c) {}
};

}

typedef Impl::Triple<double, const Value*, unsigned long> Triple_14216d3b0;
typedef ArrayDataBase<Triple_14216d3b0, AllocatorDH<Triple_14216d3b0, 2>, ArrayDefaultPolicy> Array;

struct Host {
    void* vftable;
    Array* pArr; // +0x08

    void Func(unsigned long idx, const Value& v);
};

void Host::Func(unsigned long idx, const Value& v) {
    double num;
    if (v.Convert2Number(num)) {
        Triple_14216d3b0 t(num, &v, idx);
        pArr->PushBack(t);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Value2NumberCollector_operator_call

// @f4 0x14216d480
namespace ns_Scaleform_GFx_AS3_Impl_Value2StrCollector_operator_call {
namespace Scaleform {

struct ArrayDefaultPolicy { uint64_t Capacity; };
template<class T, int N> struct AllocatorDH { void* pHeap; };

namespace GFx {

struct ASStringNode
{
    char pad00[0x18];
    long RefCount;          // 0x18
    void ReleaseNode() throw();
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->RefCount; }
    ASString(const ASString& s) throw() : pNode(s.pNode) { ++pNode->RefCount; }
    ~ASString() throw() { ASStringNode* node = pNode; if (--node->RefCount == 0) node->ReleaseNode(); }
    ASStringNode* pNode;
};

namespace AS3 {

struct StringBuiltins
{
    char pad00[0x40];
    ASStringNode emptyNode;     // 0x40
};

struct StringManager
{
    char pad00[0x208];
    StringBuiltins* pBuiltins;  // 0x208
};

class CheckResult
{
public:
    operator bool() const { return Result; }
    bool Result;
};

class Value
{
public:
    CheckResult Convert2String(ASString& v) const throw();
    char data[0x20];
};

class VM
{
public:
    char pad00[0x10];
    StringManager& StringManagerRef;    // 0x10
};

namespace Impl {

template <class A, class B, class C>
struct Triple
{
    Triple(const A& a, const B& b, const C& c) throw() : first(a), second(b), third(c) {}
    A first;
    B second;
    C third;
};

}}}

template<class T, class A, class P>
class ArrayDataBase
{
public:
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize) throw();
    T* Data;
    unsigned __int64 Size;
    P Policy;
    A Alloc;

    void PushBack(const T& val) throw()
    {
        ResizeNoConstruct(Alloc.pHeap, Size + 1);
        ::new (Data + Size - 1) T(val);
    }
};

namespace GFx { namespace AS3 { namespace Impl {

typedef Triple<ASString, const Value*, unsigned long> StrTriple;

class ArrayFunc
{
public:
    virtual void operator()(unsigned long ind, const Value& v);
};

class Value2StrCollector : public ArrayFunc
{
public:
    virtual void operator()(unsigned long ind, const Value& v);

    VM& Vm;
    ArrayDataBase<StrTriple, AllocatorDH<StrTriple, 2>, ArrayDefaultPolicy>& Pairs;
};

// src: PC_PDB_2019 0x14216d480
void Value2StrCollector::operator()(unsigned long ind, const Value& v)
{
    ASString str(&Vm.StringManagerRef.pBuiltins->emptyNode);
    if (v.Convert2String(str))
        Pairs.PushBack(StrTriple(str, &v, ind));
}

}}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Value2StrCollector_operator_call

// @f4 0x14216d550
namespace ns_Scaleform_GFx_AS3_Impl_ValuePtrCollector_operator_call {
struct Element {
    void* ptr;
    uint32_t value;
    uint32_t unk0C;
};

struct Array;
void Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_3(Array* array, void* allocator, uint64_t newCapacity);
struct Array {
    Element* data;
    uint64_t size;
    uint64_t capacity;
    void* allocator;
    void ResizeNoConstruct(void* pheapAddr, uint64_t newSize)
    {
        if (newSize < size)
        {
            if (newSize < capacity / 2)
                Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_3(this, pheapAddr, newSize);
        }
        else if (newSize > capacity)
        {
            Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_3(this, pheapAddr, newSize + newSize / 4);
        }
        size = newSize;
    }
};

struct Container {
    uint64_t unk00;
    Array* array;
};


void Scaleform_GFx_AS3_Impl_ValuePtrCollector_operator_call(Container* container, uint32_t value, void* ptr)
{
    Array* array = container->array;
    Element entry;
    entry.value = value;
    entry.ptr = ptr;

    array->ResizeNoConstruct(array->allocator, array->size + 1);
    Element* slot = array->data + (array->size - 1);
    if (slot)
        *slot = entry;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ValuePtrCollector_operator_call

// @f4 0x14216d5f0
namespace ns_Scaleform_HashNode_scalar_deleting_dtor_AS3_Obj_All {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void operator_delete_void(Object*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(void*, int, unsigned int);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void*, int, unsigned int);

Object* Scaleform_HashNode_scalar_deleting_dtor_AS3_Obj_All(Object* apArg1, int apArg2)
{
    if (((int)(apArg1->m8 & 0x1f)) > 9)
    {
        if ((((unsigned int)apArg1->m8 >> 9) & 1) != 0)
        {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&apArg1->m8, apArg2, (unsigned int)apArg1->m8 >> 9);
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(&apArg1->m8, apArg2, (unsigned int)apArg1->m8 >> 9);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_scalar_deleting_dtor_AS3_Obj_All

// @f4 0x14216d650
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_AS3_Obj_All {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_AS3_Obj_All(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_AS3_Obj_All

// @f4 0x14216d690
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_AS3_Obj_All {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_AS3_Obj_All(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_AS3_Obj_All

// @f4 0x14216d6d0
namespace ns_Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_AS3_Obj_All {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void operator_delete_void(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_AS3_Obj_All(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        if ((((unsigned __int64)apArg1->m0) & 1) != 0)
        {
            apArg1->m0 = (Object2*)((uint8_t*)apArg1->m0 - 1);
        }
        else
        {
            if ((apArg1->m0->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m0;
                apArg1->m0->m20 = apArg1->m0->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_AS3_Obj_All

// @f4 0x14216d730
namespace ns_Scaleform_GFx_AS3_Impl_Triple_scalar_deleting_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

void operator_delete_void(void*);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*, int);

struct ASStringNode
{
    uint8_t pad0[0x18];
    int RefCount;
};

struct ASString
{
    ASStringNode* pNode;
};

struct AS3Triple
{
    ASString First;
};

// src: PC_PDB_2019 0x14216d730 (Scaleform::GFx::AS3::Impl::Triple<ASString, const Value*, unsigned long> scalar deleting destructor)
void* AS3TripleASString_ScalarDeletingDestructor(AS3Triple* self, int flags)
{
    void* node = self->First.pNode;
    if (--self->First.pNode->RefCount == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(node, flags);
    }
    if ((flags & 1) != 0)
    {
        operator_delete_void(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Triple_scalar_deleting_dtor

// @f4 0x14216d770
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Activation_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_RTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_Activation_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_RTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Activation_scalar_deleting_dtor

// @f4 0x14216d7b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ArgumentError_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Traits_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_ClassTraits_fl_ArgumentError_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ArgumentError_scalar_deleting_dtor

// @f4 0x14216d820
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Array_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Traits_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_ClassTraits_fl_Array_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Array_scalar_deleting_dtor

// @f4 0x14216d890
namespace ns_Scaleform_GFx_AS3_Classes_fl_Array_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_Array_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Array_scalar_deleting_dtor

// @f4 0x14216d8d0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Array_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_Array_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Array_scalar_deleting_dtor

// @f4 0x14216d910
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_scalar_deleting_dtor {
struct Manager_14216b560;
struct Owner;
struct SubPart;

struct Object;
void Scaleform_HashSetBase_dtor_AS3_Obj_All_2(SubPart*);
void Scaleform_ArrayDataBase_dtor_AS3_All_19(SubPart*);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(uint32_t*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(uint32_t*);
void Scaleform_GFx_AS3_Instance_dtor(Owner*);

struct Manager_14216d910 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(Object* object);
};

extern Manager_14216b560* Scaleform_Memory_pGlobalHeap;

struct Object {
    uint8_t unk00[0x58];
    uint32_t flags;
    uint8_t unk5c[0x1c];
    uint8_t field78[0x20];
    uint8_t field98[0x20];
};

Object* Scaleform_GFx_AS3_Instances_fl_Array_scalar_deleting_dtor(Object* object, int destroy)
{
    Scaleform_HashSetBase_dtor_AS3_Obj_All_2(reinterpret_cast<SubPart*>(&object->field98));
    Scaleform_ArrayDataBase_dtor_AS3_All_19(reinterpret_cast<SubPart*>(&object->field78));

    uint32_t flags = object->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        if ((uint8_t)(flags >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(reinterpret_cast<uint32_t*>(&object->flags));
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(reinterpret_cast<uint32_t*>(&object->flags));
    }

    Scaleform_GFx_AS3_Instance_dtor(reinterpret_cast<Owner*>(object));

    if (destroy & 1)
    {
        Manager_14216d910* manager = (*reinterpret_cast<Manager_14216d910**>(&Scaleform_Memory_pGlobalHeap));
        manager->unk60(object);
    }

    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_scalar_deleting_dtor

// @f4 0x14216d990
namespace ns_Scaleform_GFx_AS3_Impl_ArrayFunc_scalar_deleting_dtor {
void operator_delete_void(void *object);

extern void *Scaleform_GFx_AS3_Impl_ArrayFunc_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Scaleform_GFx_AS3_Impl_ArrayFunc_scalar_deleting_dtor(UnkObject *object, unsigned char flags)
{
    object->vftable = &Scaleform_GFx_AS3_Impl_ArrayFunc_vftable;
    if (flags & 1)
        operator_delete_void(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ArrayFunc_scalar_deleting_dtor

// @f4 0x14216d9c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_AttrGet_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_XMLElement_CallBack_vftable[];
void operator_delete_void(Object*, unsigned char);

void* Scaleform_GFx_AS3_Instances_fl_AttrGet_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_XMLElement_CallBack_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_AttrGet_scalar_deleting_dtor

// @f4 0x14216d9f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_AttrGetFirst_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_XMLElement_CallBack_vftable[];
extern unsigned char Scaleform_GFx_AS3_Instances_fl_AttrGetFirst_vftable[];
void operator_delete_void(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_AttrGetFirst_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_AttrGetFirst_vftable;
    if (apArg1->m10 != 0)
    {
        if ((((unsigned __int64)apArg1->m10) & 1) != 0)
        {
            apArg1->m10 = (Object2*)((uint8_t*)apArg1->m10 - 1);
        }
        else
        {
            if ((apArg1->m10->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m10;
                apArg1->m10->m20 = apArg1->m10->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_XMLElement_CallBack_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_AttrGetFirst_scalar_deleting_dtor

// @f4 0x14216da60
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Boolean_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Traits_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_ClassTraits_fl_Boolean_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Boolean_scalar_deleting_dtor

// @f4 0x14216dad0
namespace ns_Scaleform_GFx_AS3_Classes_fl_Boolean_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_Boolean_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Boolean_scalar_deleting_dtor

// @f4 0x14216db10
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Boolean_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_Boolean_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Boolean_scalar_deleting_dtor

// @f4 0x14216db50
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_CallBack_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_XMLElement_CallBack_vftable[];
void operator_delete_void(Object*, unsigned char);

void* Scaleform_GFx_AS3_Instances_fl_XMLElement_CallBack_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_XMLElement_CallBack_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_CallBack_scalar_deleting_dtor

// @f4 0x14216db80
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_CallBack_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_XMLList_CallBack_vftable[];
void operator_delete_void(Object*, unsigned char);

void* Scaleform_GFx_AS3_Instances_fl_XMLList_CallBack_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_XMLList_CallBack_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_CallBack_scalar_deleting_dtor

// @f4 0x14216dbb0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Catch_scalar_deleting_dtor {
class Allocator
{
public:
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
    virtual void Free(void* memory);
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

struct Shared
{
    char pad00[0x20];
    uint32_t refCount;          // 0x20
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Shared* object) throw();

class Base_Scaleform_GFx_AS3_Traits_dtor
{
public:
    ~Base_Scaleform_GFx_AS3_Traits_dtor() throw();
    char pad[0xc8];
};

class Obj : public Base_Scaleform_GFx_AS3_Traits_dtor
{
public:
    static void operator delete(void* memory)
    {
        Scaleform_Memory_pGlobalHeap->Free(memory);
    }

    void* Scaleform_GFx_AS3_ClassTraits_fl_Catch_scalar_deleting_dtor(uint32_t flags);

    Shared* shared;   // 0xC8
};

void* Obj::Scaleform_GFx_AS3_ClassTraits_fl_Catch_scalar_deleting_dtor(uint32_t flags)
{
    Shared* object = shared;
    if (object)
    {
        if ((uintptr_t)object & 1)
        {
            shared = (Shared*)((uintptr_t)object - 1);
        }
        else
        {
            uint32_t count = object->refCount;
            if (count & 0x3fffff)
            {
                object->refCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
            }
        }
    }
    this->Base_Scaleform_GFx_AS3_Traits_dtor::~Base_Scaleform_GFx_AS3_Traits_dtor();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Catch_scalar_deleting_dtor

// @f4 0x14216dc20
namespace ns_Scaleform_GFx_AS3_Classes_fl_Catch_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_Catch_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Catch_scalar_deleting_dtor

// @f4 0x14216dc60
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Catch_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_Catch_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Catch_scalar_deleting_dtor

// @f4 0x14216dca0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Catch_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instance_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_Catch_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instance_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Catch_scalar_deleting_dtor

// @f4 0x14216dce0
namespace ns_Scaleform_GFx_AS3_Instances_CheckTypeTF_scalar_deleting_dtor {
class CheckTypeTF;
void* Scaleform_GFx_AS3_Instances_CheckTypeTF_scalar_deleting_dtor(CheckTypeTF* object, unsigned int flags);

extern void* Scaleform_GFx_AS3_Instances_FunctionBase_vftable;
extern void Scaleform_GFx_AS3_Instance_dtor(void* self);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <unsigned Stat>
class RefCountBaseGC
{
public:
    uint8_t unknown00[0x20];   // +0x00
    unsigned int refCount;     // +0x20
private:
    void ReleaseInternal() const;
    friend void* ns_Scaleform_GFx_AS3_Instances_CheckTypeTF_scalar_deleting_dtor::Scaleform_GFx_AS3_Instances_CheckTypeTF_scalar_deleting_dtor(CheckTypeTF*, unsigned int);
};

}
}
}

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void GetName();
    virtual void GetType();
    virtual void GetFlags();
    virtual void GetLimit();
    virtual void SetLimit();
    virtual void GetUsedSpace();
    virtual void GetTotalSpace();
    virtual void GetPeakUsedSpace();
    virtual void GetAllocCount();
    virtual void GetPeakAllocCount();
    virtual void GetHeapInfo();
    virtual void Free(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class Instance
{
public:
    void* vtable;              // +0x00
    uint8_t unknown08[0x38];   // +0x08
};

class CheckTypeTF : public Instance
{
public:
    Scaleform::GFx::AS3::RefCountBaseGC<328>* pObject;   // +0x40
};

void* Scaleform_GFx_AS3_Instances_CheckTypeTF_scalar_deleting_dtor(CheckTypeTF* object, unsigned int flags)
{
    object->vtable = &Scaleform_GFx_AS3_Instances_FunctionBase_vftable;
    Scaleform::GFx::AS3::RefCountBaseGC<328>* p = object->pObject;
    if (p)
    {
        if ((uintptr_t)p & 1)
        {
            object->pObject = (Scaleform::GFx::AS3::RefCountBaseGC<328>*)((uintptr_t)p - 1);
        }
        else if (p->refCount & 0x3fffff)
        {
            --p->refCount;
            p->ReleaseInternal();
        }
    }
    Scaleform_GFx_AS3_Instance_dtor(object);
    if (flags & 1)
    {
        Scaleform_Memory_pGlobalHeap->Free(object);
    }
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_CheckTypeTF_scalar_deleting_dtor

// @f4 0x14216dd60
namespace ns_Scaleform_GFx_AS3_Instances_fl_ChildGet_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_XMLElement_CallBack_vftable[];
void operator_delete_void(Object*, unsigned char);

void* Scaleform_GFx_AS3_Instances_fl_ChildGet_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_XMLElement_CallBack_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_ChildGet_scalar_deleting_dtor

// @f4 0x14216dd90
namespace ns_Scaleform_GFx_AS3_Instances_fl_ChildGetFirst_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_XMLElement_CallBack_vftable[];
extern unsigned char Scaleform_GFx_AS3_Instances_fl_ChildGetFirst_vftable[];
void operator_delete_void(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_ChildGetFirst_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_ChildGetFirst_vftable;
    if (apArg1->m10 != 0)
    {
        if ((((unsigned __int64)apArg1->m10) & 1) != 0)
        {
            apArg1->m10 = (Object2*)((uint8_t*)apArg1->m10 - 1);
        }
        else
        {
            if ((apArg1->m10->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m10;
                apArg1->m10->m20 = apArg1->m10->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_XMLElement_CallBack_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_ChildGetFirst_scalar_deleting_dtor

// @f4 0x14216de00
namespace ns_Scaleform_GFx_AS3_ClassCallConstruct_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_ClassCallConstruct_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassCallConstruct_scalar_deleting_dtor

// @f4 0x14216de40
namespace ns_Scaleform_GFx_AS3_ClassTraits_ClassClass_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Traits_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_ClassTraits_ClassClass_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_ClassClass_scalar_deleting_dtor

// @f4 0x14216deb0
namespace ns_Scaleform_GFx_AS3_Classes_ClassClass_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_Classes_ClassClass_vftable[];
void Scaleform_GFx_AS3_Class_dtor(Object*, int);

void* Scaleform_GFx_AS3_Classes_ClassClass_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_Classes_ClassClass_vftable;
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_ClassClass_scalar_deleting_dtor

// @f4 0x14216df00
namespace ns_Scaleform_GFx_AS3_InstanceTraits_ClassClass_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_ClassClass_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_ClassClass_scalar_deleting_dtor

// @f4 0x14216df40
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Date_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Traits_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_ClassTraits_fl_Date_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Date_scalar_deleting_dtor

// @f4 0x14216dfb0
namespace ns_Scaleform_GFx_AS3_Classes_fl_Date_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_Date_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Date_scalar_deleting_dtor

// @f4 0x14216dff0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Date_scalar_deleting_dtor {
// The engine heap (Scaleform::Memory::pGlobalHeap); its Free() is vtable slot 12 (offset 0x60).
extern unsigned __int64 Scaleform_Memory_pGlobalHeap;

struct GlobalHeap {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Free(void* block) {}
};

namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits { namespace fl {

class Object {};

// Date traits object  // src: PDB 1.10.155
class Date : public Object {
public:
    void* Scaleform_GFx_AS3_InstanceTraits_fl_Date_scalar_deleting_dtor(unsigned int flags);
};

// Base destructor of the traits object.  // src: PDB 1.10.155
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(Date* pTraits);

} } } } }

// Destroys the traits object; the low flag bit also returns the block to the engine heap.
// src: PC_PDB_2019 0x14216dff0
void* Scaleform::GFx::AS3::InstanceTraits::fl::Date::Scaleform_GFx_AS3_InstanceTraits_fl_Date_scalar_deleting_dtor(unsigned int flags)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(this);
    if ((flags & 1) != 0)
        ((GlobalHeap*)Scaleform_Memory_pGlobalHeap)->Free(this);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Date_scalar_deleting_dtor

// @f4 0x14216e030
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instance_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_Date_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instance_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_scalar_deleting_dtor

// @f4 0x14216e070
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_DefinitionError_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void* Scaleform_GFx_AS3_Traits_dtor(void*);
void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_ClassTraits_fl_DefinitionError_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_DefinitionError_scalar_deleting_dtor

// @f4 0x14216e0e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Domain_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Traits_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_ClassTraits_fl_Domain_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Domain_scalar_deleting_dtor

// @f4 0x14216e150
namespace ns_Scaleform_GFx_AS3_Classes_fl_Domain_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_Domain_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Domain_scalar_deleting_dtor

// @f4 0x14216e190
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Domain_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_Domain_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Domain_scalar_deleting_dtor

// @f4 0x14216e1d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Domain_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_Domain_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_Domain_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_Domain_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Domain_scalar_deleting_dtor

// @f4 0x14216e210
namespace ns_Scaleform_GFx_AS3_Instances_fl_EmptyCallBack_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_XMLElement_CallBack_vftable[];
void operator_delete_void(Object*, unsigned char);

void* Scaleform_GFx_AS3_Instances_fl_EmptyCallBack_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_XMLElement_CallBack_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_EmptyCallBack_scalar_deleting_dtor

// @f4 0x14216e240
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Error_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Traits_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_ClassTraits_fl_Error_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Error_scalar_deleting_dtor

// @f4 0x14216e2b0
namespace ns_Scaleform_GFx_AS3_Classes_fl_Error_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_Error_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Error_scalar_deleting_dtor

// @f4 0x14216e2f0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Error_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_Error_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Error_scalar_deleting_dtor

// @f4 0x14216e330
namespace ns_Scaleform_GFx_AS3_Instances_fl_Error_scalar_deleting_dtor {
class Allocator
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator* Scaleform_Memory_pGlobalHeap;
inline Allocator& GetAllocator() { return *Scaleform_Memory_pGlobalHeap; }

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad[0x18];
    int RefCount;
    void ReleaseNode();
};

class ASString
{
public:
    ~ASString() { ASStringNode* node = pNode; if (--node->RefCount == 0) node->ReleaseNode(); }
    ASStringNode* pNode;
};

namespace AS3 { namespace Instances { namespace fl {

class Object_Scaleform_GFx_AS3_Instance_dtor
{
public:
    virtual ~Object_Scaleform_GFx_AS3_Instance_dtor() throw();
    char pad08[0x40 - 8];
};

class __declspec(novtable) Error : public Object_Scaleform_GFx_AS3_Instance_dtor
{
public:
    virtual ~Error() throw() {}

    static void operator delete(void* p) { GetAllocator().Free(p); }

    void* Scaleform_GFx_AS3_Instances_fl_Error_scalar_deleting_dtor(uint32_t flags);

    ASString message;   // 0x40
    ASString name;      // 0x48
    int ID;             // 0x50
};

void* Error::Scaleform_GFx_AS3_Instances_fl_Error_scalar_deleting_dtor(uint32_t flags)
{
    this->Error::~Error();
    if (flags & 1)
        operator delete(this);
    return this;
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Error_scalar_deleting_dtor

// @f4 0x14216e390
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_EvalError_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Traits_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_ClassTraits_fl_EvalError_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_EvalError_scalar_deleting_dtor

// @f4 0x14216e400
namespace ns_Scaleform_GFx_AS3_ClassTraits_Function_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_ClassTraits_Function_dtor(void*, int);

void* Scaleform_GFx_AS3_ClassTraits_Function_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_ClassTraits_Function_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Function_scalar_deleting_dtor

// @f4 0x14216e440
namespace ns_Scaleform_GFx_AS3_Classes_Function_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_Function_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_Function_scalar_deleting_dtor

// @f4 0x14216e480
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_Function_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_Function_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_Function_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_scalar_deleting_dtor

// @f4 0x14216e4c0
namespace ns_Scaleform_GFx_AS3_Instances_Function_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_Function_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_Function_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_Function_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_Function_scalar_deleting_dtor

// @f4 0x14216e500
namespace ns_Scaleform_GFx_AS3_Instances_FunctionAOT_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    Object2* m40; // +0x40
    uint8_t pad48[0x8];
    unsigned char m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf9();
    virtual void vf8();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_Instances_FunctionBase_vftable[];
void* Scaleform_ArrayDataBase_dtor_AS3_All_19(void*, int);
void* Scaleform_GFx_AS3_Instance_dtor(void*);
void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

void* Scaleform_GFx_AS3_Instances_FunctionAOT_scalar_deleting_dtor(Object* apArg1, unsigned int apArg2)
{
    Scaleform_ArrayDataBase_dtor_AS3_All_19(&apArg1->m50, apArg2);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_FunctionBase_vftable;
    if ((&apArg1->m40)[0])
    {
        if (0 != (((unsigned __int64)apArg1->m40) & 1))
        {
            apArg1->m40 = (Object2*)(((uint8_t*)apArg1->m40) - 1);
        }
        else
        {
            if ((apArg1->m40->m20 & 0x3fffff) != 0)
            {
                void* value3 = apArg1->m40;
                apArg1->m40->m20 = (&apArg1->m40->m20)[0] - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value3);
            }
        }
    }
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
    if ((1 & apArg2) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_FunctionAOT_scalar_deleting_dtor

// @f4 0x14216e580
namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_Instances_FunctionBase_vftable[];
void Scaleform_GFx_AS3_Instance_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_Instances_FunctionBase_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_Instances_FunctionBase_vftable;
    if (apArg1->m40 != 0)
    {
        if ((((unsigned __int64)apArg1->m40) & 1) != 0)
        {
            apArg1->m40 = (Object2*)((uint8_t*)apArg1->m40 - 1);
        }
        else
        {
            if ((apArg1->m40->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m40;
                apArg1->m40->m20 = apArg1->m40->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_scalar_deleting_dtor

// @f4 0x14216e600
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObject_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObject_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObject_scalar_deleting_dtor

// @f4 0x14216e640
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObject_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_Instances_fl_GlobalObject_vftable[];
void Scaleform_GFx_AS3_Instance_dtor(Object*, int);

void* Scaleform_GFx_AS3_Instances_fl_GlobalObject_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_GlobalObject_vftable;
    Scaleform_GFx_AS3_Instance_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObject_scalar_deleting_dtor

// @f4 0x14216e690
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_scalar_deleting_dtor

// @f4 0x14216e6d0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xf0];
    Object2* mf0; // +0xf0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->mf0 != 0)
    {
        if ((((unsigned __int64)apArg1->mf0) & 1) != 0)
        {
            apArg1->mf0 = (Object2*)((uint8_t*)apArg1->mf0 - 1);
        }
        else
        {
            if ((apArg1->mf0->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mf0;
                apArg1->mf0->m20 = apArg1->mf0->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_scalar_deleting_dtor

// @f4 0x14216e740
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_Instances_fl_GlobalObject_vftable[];
void Scaleform_GFx_AS3_Instance_dtor(Object*, int);

void* Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_GlobalObject_vftable;
    Scaleform_GFx_AS3_Instance_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_scalar_deleting_dtor

// @f4 0x14216e790
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Interface_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_Interface_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Interface_scalar_deleting_dtor

// @f4 0x14216e7d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_ListGet_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_XMLList_CallBack_vftable[];
void operator_delete_void(Object*, unsigned char);

void* Scaleform_GFx_AS3_Instances_fl_ListGet_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_XMLList_CallBack_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_ListGet_scalar_deleting_dtor

// @f4 0x14216e800
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Math_scalar_deleting_dtor {
class MemoryHeap
{
public:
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
    virtual void Free(void* ptr);       // 0x60
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace InstanceTraits { class Thunk; }

template <int N>
class RefCountBaseGC
{
public:
    uint32_t RefCount;
private:
    friend class InstanceTraits::Thunk;
    void ReleaseInternal() const throw();
};

namespace InstanceTraits {
class Thunk : public RefCountBaseGC<328>
{
public:
    char pad[0x20 - 4];
    uint32_t refCountFlags;             // 0x20
    void Release() const
    {
        uint32_t c = refCountFlags;
        if (c & 0x3FFFFF)
        {
            const_cast<Thunk*>(this)->refCountFlags = c - 1;
            ReleaseInternal();
        }
    }
};
}

template <class T>
class SPtr
{
public:
    ~SPtr() throw()
    {
        T* p = pObject;
        if (p)
        {
            if ((uintptr_t)p & 1)
                pObject = (T*)((uintptr_t)p - 1);
            else
                p->Release();
        }
    }
    T* pObject;
};

class Scaleform_GFx_AS3_Traits_dtor_
{
public:
    virtual ~Scaleform_GFx_AS3_Traits_dtor_() throw();
    char pad[0xc8 - 8];
};

namespace ClassTraits {
namespace fl {

class Math : public Scaleform_GFx_AS3_Traits_dtor_
{
public:
    static void operator delete(void* ptr)
    {
        Scaleform_Memory_pGlobalHeap->Free(ptr);
    }
    void* Scaleform_GFx_AS3_ClassTraits_fl_Math_scalar_deleting_dtor(uint32_t flags);

    SPtr<InstanceTraits::Thunk> spInstanceTraits;     // 0xc8
};

// src: PC_PDB_2019 0x14216e800
void* Math::Scaleform_GFx_AS3_ClassTraits_fl_Math_scalar_deleting_dtor(uint32_t flags)
{
    this->Math::~Math();
    if (flags & 1)
        operator delete(this);
    return this;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Math_scalar_deleting_dtor

// @f4 0x14216e870
namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_Math_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_scalar_deleting_dtor

// @f4 0x14216e8b0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_MethodInd_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_MethodInd_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_MethodInd_scalar_deleting_dtor

// @f4 0x14216e8f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Namespace_scalar_deleting_dtor {
class Allocator
{
public:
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
    virtual void Free(void* memory);
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

struct Shared
{
    char pad00[0x20];
    uint32_t refCount;          // 0x20
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Shared* object) throw();

class Base_Scaleform_GFx_AS3_Traits_dtor
{
public:
    ~Base_Scaleform_GFx_AS3_Traits_dtor() throw();
    char pad[0xc8];
};

class Obj : public Base_Scaleform_GFx_AS3_Traits_dtor
{
public:
    static void operator delete(void* memory)
    {
        Scaleform_Memory_pGlobalHeap->Free(memory);
    }

    void* Scaleform_GFx_AS3_ClassTraits_fl_Namespace_scalar_deleting_dtor(uint32_t flags);

    Shared* shared;   // 0xC8
};

void* Obj::Scaleform_GFx_AS3_ClassTraits_fl_Namespace_scalar_deleting_dtor(uint32_t flags)
{
    Shared* object = shared;
    if (object)
    {
        if ((uintptr_t)object & 1)
        {
            shared = (Shared*)((uintptr_t)object - 1);
        }
        else
        {
            uint32_t count = object->refCount;
            if (count & 0x3fffff)
            {
                object->refCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
            }
        }
    }
    this->Base_Scaleform_GFx_AS3_Traits_dtor::~Base_Scaleform_GFx_AS3_Traits_dtor();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Namespace_scalar_deleting_dtor

// @f4 0x14216e960
namespace ns_Scaleform_GFx_AS3_Classes_fl_Namespace_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_Namespace_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Namespace_scalar_deleting_dtor

// @f4 0x14216e9a0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xe8];
    Object2* mf0; // +0xf0
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*);
void Scaleform_RefCountImpl_Release(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_vftable;
    apArg1->mf0->m18 = 0;
    if (apArg1->mf0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->mf0, apArg2);
    }
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_scalar_deleting_dtor

// @f4 0x14216ea10
namespace ns_Scaleform_GFx_AS3_Instances_fl_Namespace_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_Namespace_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_Namespace_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_Namespace_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Namespace_scalar_deleting_dtor

// @f4 0x14216ea50
namespace ns_Scaleform_GFx_AS3_NamespaceInstanceFactory_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_NamespaceInstanceFactory_dtor(void*, int);

void* Scaleform_GFx_AS3_NamespaceInstanceFactory_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_NamespaceInstanceFactory_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_NamespaceInstanceFactory_scalar_deleting_dtor

// @f4 0x14216ea90
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Number_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Traits_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_ClassTraits_fl_Number_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Number_scalar_deleting_dtor

// @f4 0x14216eb00
namespace ns_Scaleform_GFx_AS3_Classes_fl_Number_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_Number_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Number_scalar_deleting_dtor

// @f4 0x14216eb40
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Number_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_Number_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Number_scalar_deleting_dtor

// @f4 0x14216eb80
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Object_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Traits_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_ClassTraits_fl_Object_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Object_scalar_deleting_dtor

// @f4 0x14216ebf0
namespace ns_Scaleform_GFx_AS3_Classes_fl_Object_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_Object_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Object_scalar_deleting_dtor

// @f4 0x14216ec30
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Object_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_Object_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Object_scalar_deleting_dtor

// @f4 0x14216ec70
namespace ns_Scaleform_GFx_AS3_Instances_fl_Object_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instance_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_Object_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instance_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Object_scalar_deleting_dtor

// @f4 0x14216ecb0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_QName_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void* Scaleform_GFx_AS3_Traits_dtor(void*);
void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_ClassTraits_fl_QName_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_QName_scalar_deleting_dtor

// @f4 0x14216ed20
namespace ns_Scaleform_GFx_AS3_Classes_fl_QName_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_QName_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_QName_scalar_deleting_dtor

// @f4 0x14216ed60
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_QName_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_QName_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_QName_scalar_deleting_dtor

// @f4 0x14216eda0
namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_scalar_deleting_dtor {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
    uint64_t unk00, unk08, unk10, unk18;
public:
    uint32_t RefCount;   // 20
};
class Object : public RefCountBaseGC<328> {};
template <class T> class Pickable { public: Pickable(T* p) : pV(p) {} T* GetPtr() const { return pV; } T* pV; };
template <class T>
class SPtr {
public:
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() { Release(); }
    SPtr& operator=(const Pickable<T>& v) {
        if (v.GetPtr() != pObject) {
            Release();
            pObject = v.GetPtr();
        }
        return *this;
    }
    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* pObject;
private:
    void Release() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
};
class Namespace : public RefCountBaseGC<328> {};
}}}
namespace Scaleform { namespace GFx {
class ASStringNode { public: void Release() { if (--RefCount == 0) ReleaseNode(); } void ReleaseNode(); uint8_t pad[0x18]; int RefCount; };
class ASString { public: ~ASString() { pNode->Release(); } ASStringNode* pNode; };
namespace AS3 { namespace Instances { namespace fl {
class QName {
public:
    virtual ~QName();
    void Scaleform_GFx_AS3_Instance_dtor();                // base (Instances::fl::Object) dtor body, unnamed
    void* Scaleform_GFx_AS3_Instances_fl_QName_scalar_deleting_dtor(unsigned flags); // scalar deleting destructor
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    ASString LocalName;   // 40
    SPtr<Namespace> Ns;   // 48
};
}}}}}

namespace Scaleform { class MemoryHeap { public: virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58(); virtual void Free(void* p); }; }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// unnamed: Instances::fl::QName scalar deleting destructor
void* Instances::fl::QName::Scaleform_GFx_AS3_Instances_fl_QName_scalar_deleting_dtor(unsigned flags) {
    Ns.~SPtr<Namespace>();
    LocalName.~ASString();
    Scaleform_GFx_AS3_Instance_dtor();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_scalar_deleting_dtor

// @f4 0x14216ee90
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ReferenceError_scalar_deleting_dtor {
namespace Scaleform {

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void Free(void* p);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <int Stat> class NewOverrideBase {};

namespace GFx {
namespace AS3 {

template <int Stat> class RefCountBaseGC : public NewOverrideBase<Stat> {
public:
    void Release() {
        if ((RefCount & 0x3fffff) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

    const void* const* vtable; // +0x00
    void* unk08;               // +0x08
    void* unk10;               // +0x10
    void* unk18;               // +0x18
    uint32_t RefCount;         // +0x20

private:
    void ReleaseInternal() const;
};

class Object : public RefCountBaseGC<328> {};

template <class T> class SPtr {
public:
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            } else {
                pObject->Release();
            }
        }
    }

    T* pObject;
};

class Traits {
public:
    virtual ~Traits();
};

namespace ClassTraits {
namespace fl {

class ReferenceError : public Traits {
public:
    void* Scaleform_GFx_AS3_ClassTraits_fl_ReferenceError_scalar_deleting_dtor(unsigned int flags);

    // The object reference held at +0xC8.
    SPtr<Object>& HeldObjectRef() { return *reinterpret_cast<SPtr<Object>*>(reinterpret_cast<uint8_t*>(this) + 0xC8); }
};

// Scalar deleting destructor: drops the held reference, destroys the traits base and frees the block when asked.
void* ReferenceError::Scaleform_GFx_AS3_ClassTraits_fl_ReferenceError_scalar_deleting_dtor(unsigned int flags)
{
    HeldObjectRef().~SPtr<Object>();
    this->Traits::~Traits();
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}

} // namespace fl
} // namespace ClassTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ReferenceError_scalar_deleting_dtor

// @f4 0x14216ef00
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_RegExp_scalar_deleting_dtor {
class Allocator
{
public:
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
    virtual void Free(void* memory);
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

struct Shared
{
    char pad00[0x20];
    uint32_t refCount;          // 0x20
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Shared* object) throw();

class Base_Scaleform_GFx_AS3_Traits_dtor
{
public:
    ~Base_Scaleform_GFx_AS3_Traits_dtor() throw();
    char pad[0xc8];
};

class Obj : public Base_Scaleform_GFx_AS3_Traits_dtor
{
public:
    static void operator delete(void* memory)
    {
        Scaleform_Memory_pGlobalHeap->Free(memory);
    }

    void* Scaleform_GFx_AS3_ClassTraits_fl_RegExp_scalar_deleting_dtor(uint32_t flags);

    Shared* shared;   // 0xC8
};

void* Obj::Scaleform_GFx_AS3_ClassTraits_fl_RegExp_scalar_deleting_dtor(uint32_t flags)
{
    Shared* object = shared;
    if (object)
    {
        if ((uintptr_t)object & 1)
        {
            shared = (Shared*)((uintptr_t)object - 1);
        }
        else
        {
            uint32_t count = object->refCount;
            if (count & 0x3fffff)
            {
                object->refCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
            }
        }
    }
    this->Base_Scaleform_GFx_AS3_Traits_dtor::~Base_Scaleform_GFx_AS3_Traits_dtor();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_RegExp_scalar_deleting_dtor

// @f4 0x14216ef70
namespace ns_Scaleform_GFx_AS3_Classes_fl_RegExp_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_RegExp_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_RegExp_scalar_deleting_dtor

// @f4 0x14216efb0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_RegExp_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_RegExp_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_RegExp_scalar_deleting_dtor

// @f4 0x14216eff0
namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    uint8_t pad48[0x8];
    void* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};


extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_Instances_fl_RegExp_vftable[];
extern void* (*pcre_free_2)(void*, int);
void* Scaleform_GFx_AS3_Instance_dtor(void*);

void* Scaleform_GFx_AS3_Instances_fl_RegExp_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_RegExp_vftable;
    pcre_free_2(apArg1->m40, apArg2);
    void* value2 = apArg1->m50;
    apArg1->m40 = 0;
    Object2* sub = (Object2*)(((unsigned __int64)value2) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_scalar_deleting_dtor

// @f4 0x14216f070
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_SecurityError_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Traits_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_ClassTraits_fl_SecurityError_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_SecurityError_scalar_deleting_dtor

// @f4 0x14216f0e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_String_scalar_deleting_dtor {
class Allocator
{
public:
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
    virtual void Free(void* memory);
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

struct Shared
{
    char pad00[0x20];
    uint32_t refCount;          // 0x20
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Shared* object) throw();

class Base_Scaleform_GFx_AS3_Traits_dtor
{
public:
    ~Base_Scaleform_GFx_AS3_Traits_dtor() throw();
    char pad[0xc8];
};

class Obj : public Base_Scaleform_GFx_AS3_Traits_dtor
{
public:
    static void operator delete(void* memory)
    {
        Scaleform_Memory_pGlobalHeap->Free(memory);
    }

    void* Scaleform_GFx_AS3_ClassTraits_fl_String_scalar_deleting_dtor(uint32_t flags);

    Shared* shared;   // 0xC8
};

void* Obj::Scaleform_GFx_AS3_ClassTraits_fl_String_scalar_deleting_dtor(uint32_t flags)
{
    Shared* object = shared;
    if (object)
    {
        if ((uintptr_t)object & 1)
        {
            shared = (Shared*)((uintptr_t)object - 1);
        }
        else
        {
            uint32_t count = object->refCount;
            if (count & 0x3fffff)
            {
                object->refCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
            }
        }
    }
    this->Base_Scaleform_GFx_AS3_Traits_dtor::~Base_Scaleform_GFx_AS3_Traits_dtor();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_String_scalar_deleting_dtor

// @f4 0x14216f150
namespace ns_Scaleform_GFx_AS3_Classes_fl_String_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_String_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_String_scalar_deleting_dtor

// @f4 0x14216f190
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_String_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_String_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_String_scalar_deleting_dtor

// @f4 0x14216f1d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_SyntaxError_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Traits_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_ClassTraits_fl_SyntaxError_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_SyntaxError_scalar_deleting_dtor

// @f4 0x14216f240
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Thunk_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_Thunk_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Thunk_scalar_deleting_dtor

// @f4 0x14216f280
namespace ns_Scaleform_GFx_AS3_InstanceTraits_ThunkFunction_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_ThunkFunction_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_ThunkFunction_scalar_deleting_dtor

// @f4 0x14216f2c0
namespace ns_Scaleform_GFx_AS3_Instances_ThunkFunction_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_Instances_FunctionBase_vftable[];
void Scaleform_GFx_AS3_Instance_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_Instances_ThunkFunction_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_Instances_FunctionBase_vftable;
    if (apArg1->m40 != 0)
    {
        if ((((unsigned __int64)apArg1->m40) & 1) != 0)
        {
            apArg1->m40 = (Object2*)((uint8_t*)apArg1->m40 - 1);
        }
        else
        {
            if ((apArg1->m40->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m40;
                apArg1->m40->m20 = apArg1->m40->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_ThunkFunction_scalar_deleting_dtor

// @f4 0x14216f340
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_TypeError_scalar_deleting_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct TypeErrorTraits;
struct Object2;
struct Object3;

struct TypeErrorTraits
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void* Scaleform_GFx_AS3_Traits_dtor(void*);
void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

// src: PC_PDB_2019 0x14216f340 (Scaleform::GFx::AS3::ClassTraits::fl::TypeError scalar deleting destructor)
void* TypeErrorTraits_ScalarDeletingDestructor(TypeErrorTraits* self, int flags)
{
    if (self->mc8 != 0)
    {
        if ((((unsigned __int64)self->mc8) & 1) != 0)
        {
            self->mc8 = (Object2*)((uint8_t*)self->mc8 - 1);
        }
        else
        {
            if ((self->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = self->mc8;
                self->mc8->m20 = self->mc8->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, flags);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if ((flags & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_TypeError_scalar_deleting_dtor

// @f4 0x14216f3b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_URIError_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Traits_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_ClassTraits_fl_URIError_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_URIError_scalar_deleting_dtor

// @f4 0x14216f420
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_UninitializedError_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Traits_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_ClassTraits_fl_UninitializedError_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_UninitializedError_scalar_deleting_dtor

// @f4 0x14216f490
namespace ns_Scaleform_GFx_AS3_ClassTraits_UserDefined_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_ClassTraits_UserDefined_dtor(void*, int);

void* Scaleform_GFx_AS3_ClassTraits_UserDefined_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_ClassTraits_UserDefined_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_UserDefined_scalar_deleting_dtor

// @f4 0x14216f4d0
namespace ns_Scaleform_GFx_AS3_Classes_UserDefined_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_Classes_UserDefined_vftable[];
void Scaleform_GFx_AS3_Classes_UDBase_dtor(Object*, int);

void* Scaleform_GFx_AS3_Classes_UserDefined_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_Classes_UserDefined_vftable;
    Scaleform_GFx_AS3_Classes_UDBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_UserDefined_scalar_deleting_dtor

// @f4 0x14216f520
namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_scalar_deleting_dtor {
struct Manager_14216b560;
struct Object_14216b9b0;

struct RefCounted
{
    uint8_t unk00[0x20];
    uint32_t flags;
};

struct Object_14216f520
{
    uint8_t unk00[0xd8];
    uintptr_t unkD8;
};

struct Manager_14216f520
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(Object_14216f520* object);
};

extern Manager_14216b560* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void Scaleform_GFx_AS3_InstanceTraits_RTraits_dtor(Object_14216b9b0*);

Object_14216f520* Scaleform_GFx_AS3_InstanceTraits_UserDefined_scalar_deleting_dtor(Object_14216f520* object, int destroy)
{
    uintptr_t ref = object->unkD8;
    if (ref != 0)
    {
        if (ref & 1)
        {
            object->unkD8 = ref - 1;
        }
        else
        {
            RefCounted* counted = (RefCounted*)ref;
            uint32_t flags = counted->flags;
            if ((flags & 0x3fffff) != 0)
            {
                counted->flags = flags - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }

    Scaleform_GFx_AS3_InstanceTraits_RTraits_dtor(reinterpret_cast<Object_14216b9b0*>(object));

    if (destroy & 1)
    {
        Manager_14216f520* manager = (*reinterpret_cast<Manager_14216f520**>(&Scaleform_Memory_pGlobalHeap));
        manager->unk60(object);
    }

    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_scalar_deleting_dtor

// @f4 0x14216f590
namespace ns_Scaleform_GFx_AS3_InstanceTraits_VTableInd_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_VTableInd_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_VTableInd_scalar_deleting_dtor

// @f4 0x14216f5d0
namespace ns_Scaleform_GFx_AS3_Impl_Value2NumberCollector_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Impl_ArrayFunc_vftable[];
void operator_delete_void(Object*, unsigned char);

void* Scaleform_GFx_AS3_Impl_Value2NumberCollector_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_Impl_ArrayFunc_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Value2NumberCollector_scalar_deleting_dtor

// @f4 0x14216f600
namespace ns_Scaleform_GFx_AS3_Impl_Value2StrCollector_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Impl_ArrayFunc_vftable[];
void operator_delete_void(Object*, unsigned char);

void* Scaleform_GFx_AS3_Impl_Value2StrCollector_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_Impl_ArrayFunc_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Value2StrCollector_scalar_deleting_dtor

// @f4 0x14216f630
namespace ns_Scaleform_GFx_AS3_Impl_ValuePtrCollector_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Impl_ArrayFunc_vftable[];
void operator_delete_void(Object*, unsigned char);

void* Scaleform_GFx_AS3_Impl_ValuePtrCollector_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_Impl_ArrayFunc_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ValuePtrCollector_scalar_deleting_dtor

// @f4 0x14216f660
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_VerifyError_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Traits_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_ClassTraits_fl_VerifyError_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_VerifyError_scalar_deleting_dtor

// @f4 0x14216f6d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_XML_scalar_deleting_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct XMLClassTraits;
struct Object2;
struct Object3;

struct XMLClassTraits
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void* Scaleform_GFx_AS3_Traits_dtor(void*);
void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

// src: PC_PDB_2019 0x14216f6d0 (Scaleform::GFx::AS3::ClassTraits::fl::XML vector deleting destructor)
void* XMLClassTraits_VectorDeletingDestructor(XMLClassTraits* self, int flags)
{
    if (self->mc8 != 0)
    {
        if ((((unsigned __int64)self->mc8) & 1) != 0)
        {
            self->mc8 = (Object2*)((uint8_t*)self->mc8 - 1);
        }
        else
        {
            if ((self->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = self->mc8;
                self->mc8->m20 = self->mc8->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, flags);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if ((flags & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_XML_scalar_deleting_dtor

// @f4 0x14216f740
namespace ns_Scaleform_GFx_AS3_Classes_fl_XML_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_XML_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_XML_scalar_deleting_dtor

// @f4 0x14216f780
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_XML_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_scalar_deleting_dtor

// @f4 0x14216f7c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    Object3* m40; // +0x40
    Object2* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object4* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_Instances_fl_XML_vftable[];
void Scaleform_GFx_AS3_Instance_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void* Scaleform_GFx_AS3_Instances_fl_XML_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_XML_vftable;
    if (apArg1->m48 != 0)
    {
        if ((((unsigned __int64)apArg1->m48) & 1) != 0)
        {
            apArg1->m48 = (Object2*)((uint8_t*)apArg1->m48 - 1);
        }
        else
        {
            if ((apArg1->m48->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m48;
                apArg1->m48->m20 = apArg1->m48->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    void* value4 = apArg1->m40;
    if (--apArg1->m40->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(value4);
    }
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_scalar_deleting_dtor

// @f4 0x14216f840
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_XMLAttr_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_XMLAttr_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_XMLAttr_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_scalar_deleting_dtor

// @f4 0x14216f880
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLComment_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    Object3* m40; // +0x40
    Object2* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object4* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_Instances_fl_XML_vftable[];
void Scaleform_GFx_AS3_Instance_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void* Scaleform_GFx_AS3_Instances_fl_XMLComment_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_XML_vftable;
    if (apArg1->m48 != 0)
    {
        if ((((unsigned __int64)apArg1->m48) & 1) != 0)
        {
            apArg1->m48 = (Object2*)((uint8_t*)apArg1->m48 - 1);
        }
        else
        {
            if ((apArg1->m48->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m48;
                apArg1->m48->m20 = apArg1->m48->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    void* value4 = apArg1->m40;
    if (--apArg1->m40->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(value4);
    }
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLComment_scalar_deleting_dtor

// @f4 0x14216f900
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_XMLElement_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_XMLElement_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_XMLElement_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_scalar_deleting_dtor

// @f4 0x14216f940
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_XMLList_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Traits_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_ClassTraits_fl_XMLList_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_XMLList_scalar_deleting_dtor

// @f4 0x14216f9b0
namespace ns_Scaleform_GFx_AS3_Classes_fl_XMLList_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_XMLList_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_XMLList_scalar_deleting_dtor

// @f4 0x14216f9f0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_scalar_deleting_dtor

// @f4 0x14216fa30
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_XMLList_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_XMLList_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_XMLList_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_scalar_deleting_dtor

// @f4 0x14216fa70
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_scalar_deleting_dtor

// @f4 0x14216fab0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLText_scalar_deleting_dtor {
// Refcounted base of every AS3 object; only the reference count is used here.
// src: PDB 1.10.155 RefCountBaseGC<328>
struct RefCountBaseGC {
    const void* __vftable;    // 0x00
    unsigned char pad0[0x18]; // 0x08
    unsigned int RefCount;    // 0x20
    unsigned char pad1[0x1C]; // 0x24
};

// src: PDB 1.10.155 Scaleform::GFx::ASStringNode
struct ASStringNode {
    const char* pData;      // 0x00
    void* pManager;         // 0x08
    ASStringNode* pLower;   // 0x10
    unsigned int RefCount;  // 0x18
    unsigned int HashFlags; // 0x1C
    unsigned int Size;      // 0x20
};

// src: PDB 1.10.155 Scaleform::GFx::ASString
struct ASString {
    ASStringNode* pNode;
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::SPtr
template <class T>
struct SPtr {
    T* pObject;
};

struct XML;

// src: PDB 1.10.155 Scaleform::GFx::AS3::Instances::fl::XML
struct XML : RefCountBaseGC {
    ASString Text;    // 0x40
    SPtr<XML> Parent; // 0x48
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::Instances::fl::XMLText
struct XMLText : XML {};

// src: PDB 1.10.155 Scaleform::MemoryHeap; Free() is vtable slot 12 (offset 0x60)
class MemoryHeap {
public:
    virtual void Destructor();
    virtual void CreateArena(unsigned __int64 arena, void* sysAlloc);
    virtual void DestroyArena(unsigned __int64 arena);
    virtual bool ArenaIsEmpty(unsigned __int64 arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(unsigned __int64 limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
    virtual void* Alloc_2(unsigned __int64 size, const void* info);
    virtual void* Realloc(void* ptr, unsigned __int64 size);
    virtual void Free(void* ptr);
};

extern const unsigned char Scaleform_GFx_AS3_Instances_fl_XML_vftable[]; // Scaleform::GFx::AS3::Instances::fl::XML vftable
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;           // src: PDB 1.10.155 Scaleform::Memory::pGlobalHeap

extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* pObject); // src: PDB 1.10.155 RefCountBaseGC<328>::ReleaseInternal
extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* pNode); // src: PDB 1.10.155 ASStringNode::ReleaseNode
extern void Scaleform_GFx_AS3_Instance_dtor(void* pInstance);     // src: PDB 1.10.155 Instance::~Instance

// Scaleform::GFx::AS3::Instances::fl::XMLText::`scalar deleting destructor'
// src: PC_PDB_2019 0x14216fab0
void* Scaleform_GFx_AS3_Instances_fl_XMLText_scalar_deleting_dtor(XMLText* self, int a2)
{
    self->__vftable = Scaleform_GFx_AS3_Instances_fl_XML_vftable;

    XML* pParent = self->Parent.pObject;
    if (pParent != nullptr) {
        if ((reinterpret_cast<unsigned __int64>(pParent) & 1) != 0) {
            self->Parent.pObject = reinterpret_cast<XML*>(reinterpret_cast<char*>(pParent) - 1);
        } else {
            unsigned int refCount = pParent->RefCount;
            if ((refCount & 0x3FFFFF) != 0) {
                pParent->RefCount = refCount - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(pParent);
            }
        }
    }

    ASStringNode* pNode = self->Text.pNode;
    if (--pNode->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(pNode);

    Scaleform_GFx_AS3_Instance_dtor(self);

    if ((a2 & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(self);

    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLText_scalar_deleting_dtor

// @f4 0x14216fb30
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_int_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Traits_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_ClassTraits_fl_int_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_int_scalar_deleting_dtor

// @f4 0x14216fba0
namespace ns_Scaleform_GFx_AS3_Classes_fl_int_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_int_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_int_scalar_deleting_dtor

// @f4 0x14216fbe0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_int_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_int_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_int_scalar_deleting_dtor

// @f4 0x14216fc20
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_uint_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Traits_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_ClassTraits_fl_uint_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_uint_scalar_deleting_dtor

// @f4 0x14216fc90
namespace ns_Scaleform_GFx_AS3_Classes_fl_uint_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_uint_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_uint_scalar_deleting_dtor

// @f4 0x14216fcd0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_uint_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_uint_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_uint_scalar_deleting_dtor

// @f4 0x14216fd10
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_AS3Constructor {
extern "C" double modf(double x, double* intpart);

namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    const char* pData;       // 0x00
    char pad08[0x10];
    unsigned int RefCount;   // 0x18
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult() throw() {}
    bool ok;
};

class Value
{
public:
    CheckResult Convert2Number(double& v) const;
    unsigned long Flags;
    char pad[4];
    void* Bonus;
    double number;
    int GetKind() const { return Flags & 0x1f; }
};

class VM
{
public:
    enum ErrorID { eOutOfRangeError = 0x3ed };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw()
        {
            ASStringNode* node = Message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        int ID;
        ASStringNode* Message;   // 0x08
    };

    void ThrowSecurityError(const Error& err) throw();
};

struct Traits
{
    char pad00[0x80];
    VM* pVM;                // 0x80
};

namespace Impl {
class SparseArray
{
public:
    void Append(unsigned argc, const Value* argv);
    void Resize(uint64_t newSize);
};
}

namespace Instances { namespace fl {

class Object
{
public:
    virtual void v0();
    char pad08[0x20];
    Traits* pTraits;                // 0x28
    char pad30[0x10];
};

class Array : public Object
{
public:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);
    Impl::SparseArray SA;           // 0x40
};

// src: PC_PDB_2019 0x14216fd10
void Array::AS3Constructor(unsigned int argc, const Value* argv)
{
    if (argc == 1 && (unsigned)(argv[0].GetKind() - 2) <= 2)
    {
        double num;
        double intp;
        bool bad = false;
        if (argv[0].GetKind() == 4 && modf(argv[0].number, &intp) != 0.0)
            bad = true;
        else
        {
            if (!argv[0].Convert2Number(num).ok)
                return;
            if (num < 0.0)
                bad = true;
        }
        if (bad)
        {
            VM& vm = *pTraits->pVM;
            vm.ThrowSecurityError(VM::Error(VM::eOutOfRangeError, vm));
            return;
        }
        SA.Resize((unsigned int)(int64_t)num);
    }
    else
        SA.Append(argc, argv);
}

}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_AS3Constructor

// @f4 0x142170180
namespace ns_Scaleform_GFx_AS3_Instances_fl_Error_AS3Constructor {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on Convert (GFx/AS3/AS3_Marshalling.h:230).
// src: PC_PDB_2019 0x142170180
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
}
namespace Scaleform {
class String
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
                  class AltHashF = HashF,
                  int SID = Stat_Default_Mem >
class HashSetUncachedLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    UInt32              HashFlags;
    unsigned            Size;
    ASStringManager*   GetManager() const
    {
        return pManager;
    }
    void    AddRef()
    {
        RefCount++;
    }
    void    Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
};
struct ASStringNodeHolder
{
    ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder
{
public:
    ASStringManager*    GetManager() const { return pNode->GetManager(); }
};
class ASString : public ASConstString
{
public:
    void        SetNull();
    inline void    AssignNode(ASStringNode *pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }
};
template<class C>
class ASStringNodeHashFunc
{
};
typedef HashSetUncachedLH<ASStringNode*,
                           ASStringNodeHashFunc<ASStringNode*>,
                           ASStringNodeHashFunc<ASStringNode*>,
                           StatMV_ASString_Mem> ASStringNodeHash;
class ASStringManager : public RefCountBase<ASStringManager, StatMV_ASString_Mem>
{
    ASStringNodeHash StringSet;
    MemoryHeap*      pHeap;
    struct StringNodePage
    {
    };
    struct TextPage
    {
        struct Entry
        {
        };
    };
    ASStringNode*   pFreeStringNodes;
    StringNodePage* pStringNodePages;
    TextPage::Entry* pFreeTextBuffers;
    TextPage*       pTextBufferPages;
    ASStringNode    EmptyStringNode;
    ASStringNode    NullStringNode;
public:
    ASStringNode* GetNullStringNode() { return &NullStringNode;  }
};
inline
void ASString::SetNull()
{
    AssignNode(GetManager()->GetNullStringNode());
}
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
namespace Abc
{
    typedef SInt32 SInd;
    class MiInd
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class CheckResult
{
public:
    void DoNotCheck() const
    {
    }
    operator bool() const
    {
        return Result;
    }
private:
    bool Result;
};
struct ThunkInfo
{
};
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
public:
    CheckResult Convert2Int32(SInt32& result) const;
    CheckResult Convert2String(ASString& result) const;
public:
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }
    static bool IsString(const KindType k) { return k == kString; }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
private:
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
    class VMAbcFile;
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
public:
    enum
    {
        aReadOnlyOffset     = 0,
        aDontEnumOffset     = 1,
        aDontDeleteOffset   = 2,
        aInternalOffset     = 3,
        aCppBindingOffset   = 4,
        aBindingTypeOffset  = 5,
        aValueIndOffset     = 9
    };
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
class Class : public Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
public:
    typedef Value ValueType;
};
class VRFBase
{
};
class ValueRegisterFile : public VRFBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
    template <typename FROM, typename TO>
    class Convert
    {
    };
    template <>
    class Convert<Value, ASString>
    {
    public:
        typedef ASString TO;
        typedef Value FROM;
    public:
        inline
        Convert(TO& to, const FROM& from)
        {
            if (from.IsNull())
                to.SetNull();
            else
                from.Convert2String(to).DoNotCheck();
        }
    };
    template <>
    class Convert<Value, int>
    {
    public:
        typedef int TO;
        typedef Value FROM;
    public:
        inline
        Convert(TO& to, const FROM& from)
        {
            SInt32 v;
            if (from.Convert2Int32(v))
                to = v;
        }
    };
}
template <typename TO, typename FROM>
__forceinline
void Convert(TO& to, const FROM& from)
{
    Impl::Convert<FROM, TO>(to, from);
}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Error : public Instances::fl::Object
    {
    public:
        virtual void AS3Constructor(unsigned argc, const Value* argv);
    public:
        ASString message;
        ASString name;
        int ID;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    void Error::AS3Constructor(unsigned argc, const Value* argv)
    {
        if (argc > 0)
            AS3::Convert(message, argv[0]);
        if (argc > 1)
            AS3::Convert(ID, argv[1]);
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Error_AS3Constructor

// @f4 0x142171290
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3Replace_Scaleform_GFx_AS3_Multiname_Scaleform_GFx_AS3_Value {
// src: PC_PDB_2019 0x142171290
// Scaleform::GFx::AS3::Instances::fl::XML::AS3Replace
// The XML instance does not implement Replace; the operation reports success.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Multiname
{
public:
	char m_data[48];
};

class Value
{
public:
	char m_data[32];
};

// Result of an AS3 operation: one boolean.
class CheckResult
{
public:
	CheckResult(bool a_result) : m_result(a_result) {}

private:
	bool m_result;
};

namespace Instances
{
namespace fl
{

class XML
{
public:
	virtual CheckResult AS3Replace(const Multiname& prop_name, const Value& value);
};

CheckResult XML::AS3Replace(const Multiname& prop_name, const Value& value)
{
	return CheckResult(true);
}

}   // namespace fl
}   // namespace Instances
}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3Replace_Scaleform_GFx_AS3_Multiname_Scaleform_GFx_AS3_Value

// @f4 0x142171540
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3addNamespace {
struct Variant {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

struct Resolver {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void resolve(Variant* out, int32_t flag, Variant* input, bool extraFlag);
};

struct Mid {
    uint8_t unk00[0xc8];
    void* unkc8;

    inline void* GetUnkc8() const;
};

struct SubObject {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
    uint8_t unkA9[0x137];
    Mid* unk1e0;
};

struct Outer {
    uint8_t unk00[0x80];
    SubObject* unk80;
};

struct Self {
    void** vtbl;
    uint8_t unk08[0x20];
    Outer* unk28;
};

typedef void (*ProcessFn)(Self* self, uint64_t value);

Resolver* Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(void* arg);
void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML_SetPtr(void* context, Self* self);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);

inline void* Mid::GetUnkc8() const
{
    return unkc8;
}

inline void Variant::Release()
{
    int32_t type = bits;
    if ((type & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)type >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
}

void Scaleform_GFx_AS3_Instances_fl_XML_AS3addNamespace(Self* self, void* context, Variant* variant)
{
    uint32_t type = (uint32_t)variant->bits & 0x1f;
    if (type != 0) {
        if (!(((type - 0xc) <= 3 || type == 0xa) && variant->extra == 0)) {
            Outer* outer = self->unk28;
            SubObject* sub = outer->unk80;
            Variant local;
            local.bits = 0;
            local.value = 0;
            Mid* mid = sub->unk1e0;
            Resolver* resolver = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(mid->GetUnkc8());
            resolver->resolve(&local, 1, variant, true);
            if (sub->flagA8 != 0) {
                local.Release();
                return;
            }
            ((ProcessFn)self->vtbl[0x15])(self, local.extra);
            local.Release();
        }
    }
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML_SetPtr(context, self);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3addNamespace

// @f4 0x142171670
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3addNamespace_Scaleform_GFx_AS3_Value {
struct RefCounted_1421768b0;

struct RefCounted_142171670 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void** unk58;
    uint64_t unk60;
};

struct Result {
    uint64_t unk00;
    RefCounted_142171670* unk08;
};

void* Scaleform_GFx_AS3_VM_Error_ctor(void* out, uint32_t id, void* arg);
void Scaleform_GFx_AS3_VM_ThrowTypeError(void* arg, void* value);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted_1421768b0*);
void Scaleform_GFx_AS3_Instances_fl_XML_AS3addNamespace(void* arg);

Result* Scaleform_GFx_AS3_Instances_fl_XMLList_AS3addNamespace_Scaleform_GFx_AS3_Value(Owner* owner, Result* result)
{
    result->unk00 = 0;

    if (owner->unk60 != 1) {
        void* arg = *(void**)((uint8_t*)owner->unk28 + 0x80);
        uint8_t buffer[0x10];
        void* ret = Scaleform_GFx_AS3_VM_Error_ctor(buffer, 0x43e, arg);
        Scaleform_GFx_AS3_VM_ThrowTypeError(arg, ret);
        RefCounted_142171670* ref = *(RefCounted_142171670**)(buffer + 8);
        if (--ref->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted_1421768b0*)ref);
    } else {
        Scaleform_GFx_AS3_Instances_fl_XML_AS3addNamespace(*owner->unk58);
    }

    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3addNamespace_Scaleform_GFx_AS3_Value

// @f4 0x1421716f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3addNamespace_AS3_Obj_All {
// src: PC_PDB_2019 0x1421716f0 (Instances::fl::XMLList::AS3<method>, forwarding to the single child's XML method)
// XMLList forwarder: with exactly one child, forward the call to that child; otherwise throw the
// "uninitialized" error. The error's message string is released when the error goes out of scope.
void Scaleform_GFx_AS3_Instances_fl_XML_AS3addNamespace(void *child, void *first, void *second) throw();
namespace Scaleform { namespace GFx {
class ASStringNode {
public:
    void ReleaseNode() throw();
    char header[0x18];
    int RefCount;
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eUninitializedError = 0x43e };
    class Error {
    public:
        Error(ErrorID id, VM &vm) throw();
        ~Error() throw()
        {
            ASStringNode *node = message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        void *header;
        ASStringNode *message;
    };
    void ThrowUninitializedError(const Error &error) throw();
};
} } }
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

struct XMLListHolder { char pad[0x80]; VM *vm; };
struct XMLList {
    char pad0[0x28];
    XMLListHolder *holder;
    char pad1[0x28];
    void **children;
    unsigned long long count;
};

void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3addNamespace_AS3_Obj_All(XMLList *self, void *first, void *second)
{
    if (self->count != 1) {
        VM *vm = self->holder->vm;
        vm->ThrowUninitializedError(VM::Error(VM::eUninitializedError, *vm));
    } else {
        Scaleform_GFx_AS3_Instances_fl_XML_AS3addNamespace(*self->children, first, second);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3addNamespace_AS3_Obj_All

// @f4 0x142171760
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3appendChild {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22(void*);
};


void Scaleform_GFx_AS3_Instances_fl_XML_AS3appendChild(Object* apArg1)
{
    __int64 tmp;
    apArg1->vf22(&tmp);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3appendChild

// @f4 0x142171780
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3appendChild_Scaleform_GFx_AS3_Value {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode() throw();
    char pad[0x18];
    int RefCount;       // 0x18
};


namespace AS3 {

class Value;

class VM
{
public:
    enum ErrorID { eXMLOnlyWorksWithOneItemLists = 0x43e };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { ASStringNode* node = Message; if (--node->RefCount == 0) node->ReleaseNode(); }
        ErrorID Id;                 // 0x00
        ASStringNode* Message;      // 0x08
    };

    void ThrowUninitializedError(const Error& err) throw();
};

struct VMHolder
{
    char pad[0x80];
    VM* vm;                         // 0x80
};

namespace Instances {
namespace fl {

class XML;
struct XMLPtr { XML* pObject; };

class Object
{
public:
    char pad00[0x28];
    VMHolder* pTraits;              // 0x28
    VM& GetVM() { return *pTraits->vm; }
    char pad30[0x40 - 0x30];
};

class XML : public Object
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    virtual void AS3appendChild(XMLPtr& result, const Value& child);
};

class XMLList : public Object
{
public:
    XMLPtr AS3appendChild(const Value& child);

    char pad40[0x58 - 0x40];
    XMLPtr* ListData;               // 0x58
    uint64_t ListSize;              // 0x60
};

// src: PC_PDB_2019 0x142171780
XMLPtr XMLList::AS3appendChild(const Value& child)
{
    XMLPtr result;
    result.pObject = 0;
    if (ListSize != 1) {
        VM& vm = GetVM();
        vm.ThrowUninitializedError(VM::Error(VM::eXMLOnlyWorksWithOneItemLists, vm));
    } else {
        XMLPtr tmp;
        ListData[0].pObject->AS3appendChild(tmp, child);
    }
    return result;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3appendChild_Scaleform_GFx_AS3_Value

// @f4 0x142171800
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3appendChild_AS3_Obj_All {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x28];
    Object4* m58;
    void* m60;
    void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3appendChild() throw();
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    uint32_t m18;
};

struct Object4
{
    Object5* m0;
};

struct Object5
{
    virtual void vf1();
    virtual void vf0();
    virtual void vf3();
    virtual void vf4();
    virtual void vf6();
    virtual void vf2();
    virtual void vf5() throw();
    virtual void vf8();
    virtual void vf7();
    virtual void vf10();
    virtual void vf9();
    virtual void vf13();
    virtual void vf12();
    virtual void vf11();
    virtual void vf18();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf19();
    virtual void vf20();
    virtual void vf17();
    virtual void vf21() throw();
    virtual void* vf22(void*) throw();
};

struct StackObj20
{
    int8_t pad0[0x8];
    Object3* __restrict m8;
};

extern "C" void* Scaleform_GFx_AS3_VM_Error_ctor(void*, uint32_t, void*);
extern "C" void* Scaleform_GFx_AS3_VM_ThrowTypeError(void*, void*);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void Object::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3appendChild()
{
    __int64 tmp2;
    StackObj20 tmp;
    if ((unsigned __int64)this->m60 != 1)
    {
        void* value = this->m28->m80;
        Scaleform_GFx_AS3_VM_ThrowTypeError(value, Scaleform_GFx_AS3_VM_Error_ctor(&tmp, 0x43eu, value));
        Object3* node = tmp.m8;
        if (--node->m18 != 0)
        {
            return;
        }
        Scaleform_GFx_ASStringNode_ReleaseNode(node);
        return;
    }
    (&this->m58->m0)[0]->vf22(&tmp2);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3appendChild_AS3_Obj_All

// @f4 0x142171870
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3attribute_Scaleform_GFx_AS3_Value {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_XML_AS3attribute_AS3_Obj_All(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_XML_AS3attribute_Scaleform_GFx_AS3_Value(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_XML_AS3attribute_AS3_Obj_All(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3attribute_Scaleform_GFx_AS3_Value

// @f4 0x142171b60
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3attributes_void {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_XML_AS3attributes_AS3_Obj_All(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_XML_AS3attributes_void(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_XML_AS3attributes_AS3_Obj_All(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3attributes_void

// @f4 0x142171b80
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3attributes_AS3_Obj_All {
extern const void* const Scaleform_GFx_AS3_Instances_fl_XMLList_vftable[];

void* Scaleform_GFx_AS3_Traits_Alloc(void* arg);
void Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void* object, void* arg);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* object);

struct RefCounted
{
    uint8_t unk00[0x20];
    uint32_t refAndFlags;
};

struct Holder
{
    void* ptr;
};

struct Inner
{
    uint8_t unk00[0x38];
    void* unk38;
};

struct Outer
{
    uint8_t unk00[0x80];
    Inner* unk80;
};

struct Owner
{
    uint8_t unk00[0x28];
    Outer* unk28;
};

struct Self
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160(void* arg);
};

void Scaleform_GFx_AS3_Instances_fl_XML_AS3attributes_AS3_Obj_All(Self* self, Holder* holder)
{
    Owner* owner = (Owner*)self;
    Outer* outer = owner->unk28;
    Inner* inner = outer->unk80;
    void* unk38 = inner->unk38;
    void* vtable = *(void**)unk38;
    void* result = ((void* (*)(void*))(*((void***)vtable + 12)))(unk38);
    void* arg = *(void**)((uint8_t*)result + 0xc8);

    void* object = Scaleform_GFx_AS3_Traits_Alloc(arg);
    void* created;
    if (object)
    {
        Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(object, arg);
        *(const void* const**)object = Scaleform_GFx_AS3_Instances_fl_XMLList_vftable;
        *(void**)((uint8_t*)object + 0x40) = 0;
        *(void**)((uint8_t*)object + 0x48) = 0;
        *(void**)((uint8_t*)object + 0x50) = 0;
        *(void**)((uint8_t*)object + 0x58) = 0;
        *(void**)((uint8_t*)object + 0x60) = 0;
        *(void**)((uint8_t*)object + 0x68) = 0;
        created = object;
    }
    else
    {
        created = object;
    }

    void* old = holder->ptr;
    if (created != old)
    {
        if (old)
        {
            if ((uintptr_t)old & 1)
            {
                holder->ptr = (void*)((uintptr_t)old - 1);
            }
            else
            {
                RefCounted* rc = (RefCounted*)old;
                uint32_t count = rc->refAndFlags;
                if ((count & 0x3fffff) != 0)
                {
                    rc->refAndFlags = count - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(rc);
                }
            }
        }
        holder->ptr = created;
    }

    void* selfVtable = *(void**)self;
    ((void (*)(void*, void*))(*((void***)selfVtable + 44)))(self, created);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3attributes_AS3_Obj_All

// @f4 0x142172040
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3child_Scaleform_GFx_AS3_Value {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_XML_AS3child_AS3_Obj_All(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_XML_AS3child_Scaleform_GFx_AS3_Value(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_XML_AS3child_AS3_Obj_All(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3child_Scaleform_GFx_AS3_Value

// @f4 0x142172460
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3childIndex {
struct Context
{
    void** m_pVtable;
};

// addr: 0x142172460
// src: reasoned name
void Scaleform_GFx_AS3_Instances_fl_XML_AS3childIndex(Context* self, int* result)
{
    *result = -1;
    char found;
    int value;
    typedef char* (__fastcall* QueryFunc)(Context*, char*, int*);
    char* status = ((QueryFunc)(self->m_pVtable[38]))(self, &found, &value);
    if (*status != 0)
    {
        *result = value;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3childIndex

// @f4 0x1421724a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3childIndex {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x28];
    Object4* m58;
    void* m60;
    void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3childIndex(Object5* apArg2);
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    uint32_t m18;
};

struct Object4
{
    Object6* m0;
};

struct Object5
{
    uint32_t m0;
};

struct Object6
{
    virtual void vf3();
    virtual void vf1();
    virtual void vf0();
    virtual void vf4();
    virtual void vf2();
    virtual void vf5();
    virtual void vf8();
    virtual void vf6();
    virtual void vf7();
    virtual void vf10() throw();
    virtual void vf9();
    virtual void vf11();
    virtual void vf14();
    virtual void vf12();
    virtual void vf15();
    virtual void vf13() throw();
    virtual void vf16() throw();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf17();
    virtual void vf23();
    virtual void vf22();
    virtual void vf24();
    virtual void vf26();
    virtual void vf25();
    virtual void vf27();
    virtual void vf29();
    virtual void vf28();
    virtual void vf30();
    virtual void vf32();
    virtual void vf33();
    virtual void vf31();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual Object7* vf38(void*, void*);
};

struct Object7
{
    uint8_t m0;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object3* m8;
};

extern "C" void* Scaleform_GFx_AS3_VM_Error_ctor(void*, int, void*);
extern "C" void Scaleform_GFx_AS3_VM_ThrowTypeError(void*, void*);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void Object::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3childIndex(Object5* apArg2)
{
    StackObj20 tmp;
    unsigned int tmp2;
    uint8_t tmp3;
    if ((unsigned __int64)this->m60 != 1)
    {
        void* value = this->m28->m80;
        Scaleform_GFx_AS3_VM_ThrowTypeError(value, Scaleform_GFx_AS3_VM_Error_ctor(&tmp, 0x43e, value));
        Object3* node = tmp.m8;
        if (--node->m18 != 0)
        {
            return;
        }
        Scaleform_GFx_ASStringNode_ReleaseNode(node);
        return;
    }
    Object6* value6 = this->m58->m0;
    apArg2->m0 = 0xffffffff;
    if (((Object7*)value6->vf38(&tmp3, &tmp2))->m0)
    {
        apArg2->m0 = tmp2;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3childIndex

// @f4 0x142172520
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3children_void {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_XML_AS3children_AS3_Obj_All(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_XML_AS3children_void(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_XML_AS3children_AS3_Obj_All(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3children_void

// @f4 0x142172540
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3children_AS3_Obj_All {
// src: PC_PDB_2019 0x142172540

namespace Scaleform { namespace GFx { namespace AS3 {

class Global;

// The XMLList instance vtable.
extern "C" const char Scaleform_GFx_AS3_Instances_fl_XMLList_vftable[];

// Base of the class-traits and instance-traits objects.
class Traits
{
public:
    void* Alloc() const;

    void*     unk00;
    void*     unk08;
    void*     unk10;
    void*     unk18;
    void*     unk20;
    void*     unk28;
    void*     unk30;
    void*     unk38;
    void*     unk40;
    void*     unk48;
    void*     unk50;
    void*     unk58;
    void*     unk60;
    unsigned  unk68;
    unsigned  unk6C;
    void*     unk70;
    void*     unk78;
    Global*   pGlobal;      // 0x80
};

namespace InstanceTraits
{
class Traits : public Scaleform::GFx::AS3::Traits
{
};
}

namespace ClassTraits { namespace fl
{
class XMLList
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    Scaleform::GFx::AS3::InstanceTraits::Traits* pInstanceTraits;   // 0xC8
};
}}

// The XML object that backs the ActionScript XML support.
class XMLSupport
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual ClassTraits::fl::XMLList* GetXMLListClass();   // 0x60
};

class Global
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    XMLSupport* pXMLSupport;    // 0x38
};

template <class T> class SPtr;

// Reference-counted base of every ActionScript instance.
template <unsigned Size>
class RefCountBaseGC
{
public:
    const void* vfptr;                     // 0x00
    void* unk08;                           // 0x08
    void* unk10;                           // 0x10
    void* unk18;                           // 0x18
    unsigned RefCount;                     // 0x20
    unsigned unk24;                        // 0x24

private:
    void ReleaseInternal() const;
    template <class T> friend class SPtr;
};

// ActionScript object base of every instance.
class Instance : public RefCountBaseGC<328>
{
public:
    InstanceTraits::Traits* pTraits;       // 0x28
    void* unk30;                           // 0x30
    void* unk38;                           // 0x38

    explicit Instance(InstanceTraits::Traits& t) throw();
};

template <class T>
class SPtr
{
public:
    T* pObject;

    SPtr& operator=(T* pobj)
    {
        if (pobj != pObject)
        {
            T* pold = pObject;
            if (pold)
            {
                if ((uintptr_t)pold & 1)
                    pObject = (T*)((uintptr_t)pold - 1);
                else if (pold->RefCount & 0x3fffff)
                {
                    pold->RefCount = pold->RefCount - 1;
                    pold->ReleaseInternal();
                }
            }
            pObject = pobj;
        }
        return *this;
    }
};

namespace Instances { namespace fl
{

class XMLList : public Scaleform::GFx::AS3::Instance
{
public:
    void* unk40;    // 0x40
    void* unk48;    // 0x48
    void* unk50;    // 0x50
    void* unk58;    // 0x58
    void* unk60;    // 0x60
    void* unk68;    // 0x68

    explicit XMLList(Scaleform::GFx::AS3::InstanceTraits::Traits& t)
        : Scaleform::GFx::AS3::Instance(t)
    {
        vfptr = Scaleform_GFx_AS3_Instances_fl_XMLList_vftable;
        unk40 = 0;
        unk48 = 0;
        unk50 = 0;
        unk58 = 0;
        unk60 = 0;
        unk68 = 0;
    }
};

class XML
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual void v98();
    virtual void vA0();
    virtual void vA8();
    virtual void vB0();
    virtual void vB8();
    virtual void vC0();
    virtual void vC8();
    virtual void vD0();
    virtual void vD8();
    virtual void vE0();
    virtual void vE8();
    virtual void vF0();
    virtual void vF8();
    virtual void v100();
    virtual void v108();
    virtual void v110();
    virtual void v118();
    virtual void BuildChildren(XMLList* plist, bool bFirst, bool bDeep);   // 0x120

private:
    void* unk08;                           // 0x08
    void* unk10;                           // 0x10
    void* unk18;                           // 0x18
    unsigned RefCount;                     // 0x20
    unsigned unk24;                        // 0x24

public:
    InstanceTraits::Traits* pTraits;       // 0x28

    void AS3children(Scaleform::GFx::AS3::SPtr<XMLList>& result);
};

void XML::AS3children(Scaleform::GFx::AS3::SPtr<XMLList>& result)
{
    InstanceTraits::Traits* listTraits =
        pTraits->pGlobal->pXMLSupport->GetXMLListClass()->pInstanceTraits;

    XMLList* plist = (XMLList*)listTraits->Alloc();
    plist = plist ? new (plist) XMLList(*listTraits) : NULL;

    result = plist;

    BuildChildren(plist, false, false);
}

}}

} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3children_AS3_Obj_All

// @f4 0x142172880
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3comments_void {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_XML_AS3comments_AS3_Obj_All(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_XML_AS3comments_void(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_XML_AS3comments_AS3_Obj_All(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3comments_void

// @f4 0x1421728a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3comments_AS3_Obj_All {
extern const unsigned char Scaleform_GFx_AS3_Instances_fl_XMLList_vftable[];

extern "C" {
void Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(__int64, __int64);   // Instance::Instance
__int64 Scaleform_GFx_AS3_Traits_Alloc(__int64);         // Traits::Alloc
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(__int64);            // RefCountBaseGC<328>::ReleaseInternal
void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_SetPtr_AS3_All_2(__int64, __int64);   // SPtr<Namespace>::SetPtr
void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(__int64, __int64);   // SPtr<Object>::SetPtr
void Scaleform_GFx_ASStringNode_ReleaseNode(__int64);            // ASStringNode::ReleaseNode
}

// src: PDB 1.10.155 Scaleform::GFx::ASStringNode
struct ASStringNode {
    const char* pData;          // 0x00
    void* pManager;             // 0x08
    ASStringNode* pLower;       // 0x10
    unsigned int RefCount;      // 0x18
    unsigned int HashFlags;     // 0x1C
    unsigned int Size;          // 0x20
};

struct ASString {
    ASStringNode* pNode;        // 0x00
};

template <class T>
struct SPtr {
    T* pObject;                 // 0x00
};

struct Namespace;
struct Object;
struct XMLList;

// src: PDB 1.10.155 Scaleform::GFx::AS3::Instances::fl::XML
// The vtable pointer occupies offset 0; 36 virtual slots precede GetChildren (slot 0x120).
struct XMLBase {
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    unsigned char pad0[0x18];   // 0x08
    unsigned int RefCount;      // 0x20
    SPtr<void> pTraits;         // 0x28
};

struct XML : XMLBase {
    virtual void GetChildren(XMLList* list, int kind, const ASString* name); // slot 0x120
};

struct Namespace {};

// src: PDB 1.10.155 Scaleform::GFx::AS3::Instances::fl::Object
struct Object : XMLBase {
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::Traits
struct Traits {
    unsigned char pad0[0x80];   // 0x00
    void* pVM;                  // 0x80
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::XMLSupport
struct ClassTraitsResult {
    unsigned char pad0[0xc8];   // 0x00
    SPtr<Traits> ITraits;       // 0xc8
};
struct XMLSupport {
    virtual void s00();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10();
    virtual void s11();
    virtual ClassTraitsResult* GetClassTraitsXMLList(); // slot 0x60
};

// src: PDB 1.10.155 Scaleform::GFx::ASStringManager
struct StringManagerRefObj {
    unsigned char pad0[0x208];  // 0x00
    void* pStringManager;       // 0x208
};
struct StringManager {
    unsigned char pad0[0x68];      // 0x00
    ASStringNode NullStringNode;   // 0x68
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::VM
struct VM {
    unsigned char pad0[0x10];                 // 0x00
    StringManagerRefObj* StringManagerRef;    // 0x10
    unsigned char pad1[0x20];                 // 0x18
    void* XMLSupport_;                        // 0x38
    unsigned char pad2[0x168];                // 0x40
    SPtr<Namespace> PublicNamespace;          // 0x1a8
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::Instances::fl::XMLList
struct XMLList {
    void** __vftable;                     // 0x00
    unsigned char pad0[0x18];             // 0x08
    unsigned int RefCount;                // 0x20
    unsigned char pad1[0x1c];             // 0x24
    SPtr<Object> TargetObject;            // 0x40
    ASStringNode* TargetProperty;         // 0x48
    SPtr<Namespace> TargetNamespace;      // 0x50
    void* ListData;                       // 0x58
    size_t ListSize;                      // 0x60
    size_t ListCapacity;                  // 0x68
};

__forceinline ASString CreateNullString(VM* pVM)
{
    ASString s;
    s.pNode = &((StringManager*)pVM->StringManagerRef->pStringManager)->NullStringNode;
    ++s.pNode->RefCount;
    return s;
}

// Scaleform::GFx::AS3::Instances::fl::XML::AS3comments  // src: PC_PDB_2019 0x1421728a0
void Scaleform_GFx_AS3_Instances_fl_XML_AS3comments_AS3_Obj_All(XML* thisPtr, SPtr<XMLList>& result)
{
    Traits* ownTraits = (Traits*)thisPtr->pTraits.pObject;
    VM* pVM = (VM*)ownTraits->pVM;
    Namespace* pObject = pVM->PublicNamespace.pObject;
    ASString nullString = CreateNullString(pVM);
    ASStringNode* pNullStringNode = nullString.pNode;

    XMLSupport* xmlSupport = (XMLSupport*)((VM*)((Traits*)thisPtr->pTraits.pObject)->pVM)->XMLSupport_;
    Traits* traits = xmlSupport->GetClassTraitsXMLList()->ITraits.pObject;
    XMLList* list = (XMLList*)Scaleform_GFx_AS3_Traits_Alloc((__int64)traits);
    if (list != nullptr)
    {
        Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits((__int64)list, (__int64)traits);
        list->__vftable = (void**)Scaleform_GFx_AS3_Instances_fl_XMLList_vftable;
        list->TargetObject.pObject = nullptr;
        list->TargetProperty = nullptr;
        list->TargetNamespace.pObject = nullptr;
        list->ListData = nullptr;
        list->ListSize = 0;
        list->ListCapacity = 0;
    }
    else
    {
        list = nullptr;
    }

    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr((__int64)&list->TargetObject, (__int64)thisPtr);

    ASStringNode* oldProperty = list->TargetProperty;
    if (oldProperty != nullptr)
    {
        if (--oldProperty->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode((__int64)oldProperty);
    }

    list->TargetProperty = pNullStringNode;
    ++pNullStringNode->RefCount;
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_SetPtr_AS3_All_2((__int64)&list->TargetNamespace, (__int64)pObject);
    if (--pNullStringNode->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((__int64)pNullStringNode);

    XMLList* oldResult = result.pObject;
    if (list != oldResult)
    {
        if (oldResult != nullptr)
        {
            if (((unsigned char)(__int64)oldResult & 1) != 0)
            {
                result.pObject = (XMLList*)((char*)oldResult - 1);
            }
            else
            {
                unsigned int refCount = oldResult->RefCount;
                if ((refCount & 0x3fffff) != 0)
                {
                    oldResult->RefCount = refCount - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((__int64)oldResult);
                }
            }
        }
        result.pObject = list;
    }

    thisPtr->GetChildren(list, 3, nullptr);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3comments_AS3_Obj_All

// @f4 0x142172b90
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_AS3concat {
__int64 Scaleform_GFx_AS3_Traits_Alloc(__int64);
__int64 Scaleform_GFx_AS3_VM_GetValueTraits(__int64, __int64);
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(__int64, __int64);
__int64 Scaleform_GFx_AS3_Instances_fl_Array_ctor(__int64, __int64);
void Scaleform_GFx_AS3_Impl_SparseArray_Append_Scaleform_GFx_AS3_Impl_SparseArray_u_int64_u_int64(__int64, __int64, int, __int64);
void Scaleform_GFx_AS3_Impl_SparseArray_Append_u_int_Scaleform_GFx_AS3_Value(__int64, int, __int64);
void Scaleform_GFx_AS3_Impl_SparseArray_Assign(__int64, __int64);

void Scaleform_GFx_AS3_Instances_fl_Array_AS3concat(__int64 obj, __int64 value, int value2, __int64 obj2)
{
    __int64 value3;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 ptr;
    __int64 ptr2;
    value3 = *(__int64*)((char*)obj + 0x28);
    value4 = Scaleform_GFx_AS3_Traits_Alloc(value3);
    if (value4 != 0) {
        value5 = Scaleform_GFx_AS3_Instances_fl_Array_ctor(value4, value3);
    } else {
        value5 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(value, value5);
    if (value5 != obj) {
        Scaleform_GFx_AS3_Impl_SparseArray_Assign(value5 + 64, obj + 64);
    }
    value6 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x28) + 0x80);
    ptr = Scaleform_GFx_AS3_VM_GetValueTraits(value6, obj2);
    if ((unsigned int)value2 == 1) {
        if (*(int*)((char*)ptr + 0x78) == 7) {
            if (((unsigned char)(unsigned int)value2 & (unsigned char)~(unsigned char)((unsigned char)(unsigned int)*(unsigned char*)((char*)ptr + 0x70) >> 5)) != 0) {
                ptr2 = *(__int64*)((char*)obj2 + 0x10);
                Scaleform_GFx_AS3_Impl_SparseArray_Append_Scaleform_GFx_AS3_Impl_SparseArray_u_int64_u_int64(value5 + 64, ptr2 + 64, 0, *(__int64*)((char*)ptr2 + 0x40));
                goto done;
            }
        }
    }
    Scaleform_GFx_AS3_Impl_SparseArray_Append_u_int_Scaleform_GFx_AS3_Value(value5 + 64, (unsigned int)value2, obj2);
    done:
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_AS3concat

// @f4 0x142172d60
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3contains {
struct Data
{
    uint32_t kind;
    uint32_t unk04;
    uint64_t unk08;
    void* target;
};

struct Obj
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual int unkd8(void* arg) = 0;
};

bool Scaleform_GFx_AS3_IsXMLObject_Scaleform_GFx_AS3_Object(void* arg);

void Scaleform_GFx_AS3_Instances_fl_XML_AS3contains(Obj* obj, bool* out, Data* data)
{
    *out = false;
    switch (data->kind & 0x1f)
    {
    case 12:
    case 13:
    case 14:
    case 15:
        if (Scaleform_GFx_AS3_IsXMLObject_Scaleform_GFx_AS3_Object(data->target))
            *out = obj->unkd8(data->target) == 1;
        break;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3contains

// @f4 0x142172dc0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3contains {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class Object;
			bool IsXMLObject(Object* obj);

			enum Boolean3 { undefined3, true3, false3 };

			class Value
			{
			public:
				enum KindType { kObject = 12, kClass, kFunction, kThunkFunction };
				KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
				bool IsObject() const
				{
					switch (GetKind()) {
					case kObject:
					case kClass:
					case kFunction:
					case kThunkFunction:
						return true;
					default:
						break;
					}
					return false;
				}
				Object* GetObject() const { return value.VObj; }
				unsigned Flags;
				void* Bonus;
				union { Object* VObj; } value;  // 10
			};

			namespace Instances
			{
				namespace fl
				{
					class XML
					{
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
						virtual void Unk0A();
						virtual void Unk0B();
						virtual void Unk0C();
						virtual void Unk0D();
						virtual void Unk0E();
						virtual void Unk0F();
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
						virtual void Unk1A();
						virtual Boolean3 EqualsXML(const XML& other) const;  // D8
					};

					class XMLList
					{
					public:
						void AS3contains(bool& result, const Value& value);
						uint8_t unk00[0x58];
						XML** pListData;    // 58
						size_t ListSize;    // 60
					};

					// src: PC_PDB_2019 0x142172dc0
					void XMLList::AS3contains(bool& result, const Value& value)
					{
						result = false;
						if (value.IsObject() && IsXMLObject(value.GetObject())) {
							const XML& other = *reinterpret_cast<XML*>(value.GetObject());
							const size_t size = ListSize;
							for (size_t i = 0; i < size && !result; ++i) {
								if (pListData[i]->EqualsXML(other) == true3)
									result = true;
							}
						}
					}
				}
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3contains

// @f4 0x142172e60
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3copy {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf8();
    virtual void vf7() throw();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13() throw();
    virtual void vf14();
    virtual void vf15();
    virtual void vf17();
    virtual void vf16();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf22();
    virtual void vf21();
    virtual void vf23();
    virtual void vf24();
    virtual void vf26();
    virtual void vf25();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual Object3* vf35(void*, uint32_t);
    void Scaleform_GFx_AS3_Instances_fl_XML_AS3copy(Object2* __restrict apArg2);
};

struct Object2
{
    union
    {
        Object4* __restrict m0; // +0x0
        Object4* volatile vm0; // +0x0
    };
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    int8_t pad0[0x20];
    int32_t m20; // +0x20
};

void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

void Object::Scaleform_GFx_AS3_Instances_fl_XML_AS3copy(Object2* apArg2)
{
    __int64 tmp;
    Object3* result;
    result = (Object3*)(this->vf35(&tmp, 0));
    void* value10;
    value10 = (&result->m0)[0];
    if ((void*)result->m0 != (void*)apArg2->m0)
    {
        void* value9 = (&result->m0)[0];
        if (apArg2->m0)
        {
            if (0 != (((unsigned __int64)apArg2->m0) & 1))
            {
                auto t1 = (int8_t*)apArg2->m0;
                apArg2->vm0 = (Object4*)(t1 - 0x1);
                apArg2->m0 = (Object4*)value9;
                return;
            }
            void* value8 = result->m0;
            if ((apArg2->m0->m20 & 0x3fffff) != 0)
            {
                void* __restrict value5 = apArg2->m0;
                void* value6 = result->m0;
                (&apArg2->m0->m20)[0] = ((&apArg2->m0->m20)[0]) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value5);
                value8 = value6;
            }
            value9 = value8;
        }
        apArg2->m0 = (Object4*)value9;
        value10 = value9;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3copy

// @f4 0x142172ed0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3copy {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC
{
public:
    void* vtable;
    void* pPrev;
    void* pNext;
    void* pRCCNext;
    uint32_t RefCount;

    void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal() const;
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
    }
};

template <typename T>
class Pickable
{
public:
    T* pV;
};

template <typename T>
class SPtr
{
public:
    T* pObject;

    SPtr& SetPtr(T* object)
    {
        if (object != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((char*)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = object;
        }
        return *this;
    }

    SPtr& operator=(Pickable<T> other)
    {
        return SetPtr(other.pV);
    }
};

namespace Instances {
namespace fl {

class XML;

class XMLList : public RefCountBaseGC<328>
{
public:
    Pickable<XMLList> DeepCopy(XML* parent);
    void AS3copy(SPtr<XMLList>& result);
};

// src: PC_PDB_2019 0x142172ed0
void XMLList::AS3copy(SPtr<XMLList>& result)
{
    result = DeepCopy(0);
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3copy

// @f4 0x1421740c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_AS3exec_Scaleform_GFx_ASString {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_RegExp_AS3exec_AS3_Obj_All(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_RegExp_AS3exec_Scaleform_GFx_ASString(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_RegExp_AS3exec_AS3_Obj_All(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_AS3exec_Scaleform_GFx_ASString

// @f4 0x142174fe0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getDate {
// src: PC_PDB_2019 0x142174fe0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

// fl::Object is 0x40 bytes of AS3 object internals that this getter does not touch.
class Object
{
public:
    unsigned char m_internals[0x40];
};

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    static int DateFromTime(double time);
    int GetLocalTZA() const;

    void AS3getDate(double& result);
};

void Date::AS3getDate(double& result)
{
    union
    {
        double d;
        unsigned __int64 u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    if (isNaN)
    {
        result = TimeValue;
        return;
    }

    const double localTime = static_cast<double>(GetLocalTZA()) + TimeValue;
    result = static_cast<double>(DateFromTime(localTime));
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getDate

// @f4 0x142175070
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getDay {
namespace Scaleform {
namespace GFx {

namespace NumberUtil {

// Whether the value is not a number.  src: PC_PDB_2019
inline bool IsNaN(double v)
{
    union {
        uint64_t i;
        double d;
    } u;
    u.d = v;
    return (u.i & 0x7FF0000000000000ULL) == 0x7FF0000000000000ULL && (u.i & 0x000FFFFFFFFFFFFFULL) != 0;
}

}  // namespace NumberUtil

namespace AS3 {
namespace Instances {
namespace fl {

// The base of script object instances.  src: PC_PDB_2019
class Object {
public:
    char pad00[0x40];
};

// A script Date object.  src: PC_PDB_2019
class Date : public Object {
public:
    void AS3getDay(double& result);
    int GetLocalTZA() const;

    int LocalTZA;      // 0x40
    bool UseDST;       // 0x44
    double TimeValue;  // 0x48
};

static const double msPerDay = 86400000.0;

// src: PC_PDB_2019 0x142175070
void Date::AS3getDay(double& result)
{
    if (NumberUtil::IsNaN(TimeValue)) {
        result = TimeValue;
        return;
    }
    int iDay = (int)fmod(floor((GetLocalTZA() + TimeValue) / msPerDay) + 4.0, 7.0);
    if (iDay < 0)
        iDay += 7;
    result = iDay;
}

}  // namespace fl
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getDay

// @f4 0x142175120
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getFullYear {
// src: PC_PDB_2019 0x142175120

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

// fl::Object is 0x40 bytes of AS3 object internals that this getter does not touch.
class Object
{
public:
    unsigned char m_internals[0x40];
};

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    int GetLocalTZA() const;
    static double YearFromTime(double time);

    void AS3getFullYear(double& result);
};

void Date::AS3getFullYear(double& result)
{
    union
    {
        double   d;
        uint64_t u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    result = isNaN ? TimeValue : YearFromTime(TimeValue + GetLocalTZA());
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getFullYear

// @f4 0x1421751a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getHours {
// src: PC_PDB_2019 0x1421751a0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

// fl::Object is 0x40 bytes of AS3 object internals that this getter does not touch.
class Object
{
public:
    unsigned char m_internals[0x40];
};

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    static int DateFromTime(double time);
    int GetLocalTZA() const;

    void AS3getHours(double& result);
};

void Date::AS3getHours(double& result)
{
    union
    {
        double d;
        unsigned __int64 u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    if (isNaN)
    {
        result = TimeValue;
        return;
    }

    double hours = fmod(floor((static_cast<double>(GetLocalTZA()) + TimeValue) / 3600000.0), 24.0);
    if (0 > hours)
        hours += 24.0;
    result = hours;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getHours

// @f4 0x142175250
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getMilliseconds {
// src: PC_PDB_2019 0x142175250

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

class Object
{
public:
    unsigned char m_internals[0x40];
};

extern double real_40ed4c0000000000;
extern double real_404e000000000000;
extern double real_408f400000000000;

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    int GetLocalTZA() const;

    static int MonthFromTime(double time);

    void AS3getMilliseconds(double& result);
};

void Date::AS3getMilliseconds(double& result)
{
    union
    {
        double   d;
        uint64_t u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    if (isNaN)
    {
        result = TimeValue;
        return;
    }

    double value = fmod(TimeValue + GetLocalTZA(), real_408f400000000000);
    if (value < 0)
        value += real_408f400000000000;
    result = value;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getMilliseconds

// @f4 0x1421752f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getMinutes {
// src: PC_PDB_2019 0x1421752f0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

class Object
{
public:
    unsigned char m_internals[0x40];
};

extern double real_40ed4c0000000000;
extern double real_404e000000000000;

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    int GetLocalTZA() const;

    static int MonthFromTime(double time);

    void AS3getMinutes(double& result);
};

void Date::AS3getMinutes(double& result)
{
    union
    {
        double   d;
        uint64_t u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    if (isNaN)
    {
        result = TimeValue;
        return;
    }

    double value = fmod(floor((TimeValue + GetLocalTZA()) / real_40ed4c0000000000), real_404e000000000000);
    if (value < 0)
        value += real_404e000000000000;
    result = value;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getMinutes

// @f4 0x1421753a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getMonth {
// src: PC_PDB_2019 0x1421753a0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

class Object
{
public:
    unsigned char m_internals[0x40];
};

extern double real_40ed4c0000000000;
extern double real_404e000000000000;

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    int GetLocalTZA() const;

    static int MonthFromTime(double time);

    void AS3getMonth(double& result);
};

void Date::AS3getMonth(double& result)
{
    union
    {
        double   d;
        uint64_t u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    if (isNaN)
    {
        result = TimeValue;
        return;
    }

    result = MonthFromTime(TimeValue + GetLocalTZA());
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getMonth

// @f4 0x142175430
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getSeconds {
// src: PC_PDB_2019 0x142175430

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

class Object
{
public:
    unsigned char m_internals[0x40];
};

extern double real_408f400000000000;
extern double real_404e000000000000;

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    int GetLocalTZA() const;

    static int MonthFromTime(double time);

    void AS3getSeconds(double& result);
};

void Date::AS3getSeconds(double& result)
{
    union
    {
        double   d;
        uint64_t u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    if (isNaN)
    {
        result = TimeValue;
        return;
    }

    double value = fmod(floor((TimeValue + GetLocalTZA()) / real_408f400000000000), real_404e000000000000);
    if (value < 0)
        value += real_404e000000000000;
    result = value;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getSeconds

// @f4 0x1421754e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getTime {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl {

class Date
{
public:
    void getTime(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40;
    double timeValue;
};

// src: STRING "getTime" (method of the ActionScript class Date)
void Date::getTime(double& result)
{
    result = timeValue;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getTime

// @f4 0x1421754f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getTimezoneOffset {
// src: PC_PDB_2019 0x1421754f0

// Milliseconds per minute.
extern const double real_40ed4c0000000000;

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

// fl::Object is 0x40 bytes of AS3 object internals that this getter does not touch.
class Object
{
public:
    unsigned char m_internals[0x40];
};

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    int GetLocalTZA() const;

    void AS3getTimezoneOffset(double& result);
};

void Date::AS3getTimezoneOffset(double& result)
{
    union
    {
        double   d;
        uint64_t u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    if (isNaN)
    {
        result = TimeValue;
        return;
    }

    const double localTime = TimeValue + GetLocalTZA();
    result = (TimeValue - localTime) / real_40ed4c0000000000;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getTimezoneOffset

// @f4 0x142175570
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCDate {
// src: PC_PDB_2019 0x142175570

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

// fl::Object is 0x40 bytes of AS3 object internals that this getter does not touch.
class Object
{
public:
    unsigned char m_internals[0x40];
};

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    static int DateFromTime(double time);

    void AS3getUTCDate(double& result);
};

void Date::AS3getUTCDate(double& result)
{
    union
    {
        double d;
        uint64_t u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    result = isNaN ? TimeValue : (double)DateFromTime(TimeValue);
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCDate

// @f4 0x1421755d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCDay {
// src: PC_PDB_2019 0x1421755d0

extern "C" double __cdecl floor(double v);
extern "C" double __cdecl fmod(double x, double y);

// Milliseconds per day, days per week, and the weekday of day zero.
extern const double real_4194997000000000;
extern const double real_401c000000000000;
extern const double real_4010000000000000;

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

// fl::Object is 0x40 bytes of AS3 object internals that this getter does not touch.
class Object
{
public:
    unsigned char m_internals[0x40];
};

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    void AS3getUTCDay(double& result);
};

void Date::AS3getUTCDay(double& result)
{
    union
    {
        double   d;
        uint64_t u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    if (isNaN)
    {
        result = TimeValue;
        return;
    }

    int day = (int)::fmod(::floor(TimeValue / real_4194997000000000) + real_4010000000000000, real_401c000000000000);
    if (day < 0)
        day += 7;
    result = day;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCDay

// @f4 0x142175650
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCFullYear {
// src: PC_PDB_2019 0x142175650

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

// fl::Object is 0x40 bytes of AS3 object internals that this getter does not touch.
class Object
{
public:
    unsigned char m_internals[0x40];
};

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    static double YearFromTime(double time);

    void AS3getUTCFullYear(double& result);
};

void Date::AS3getUTCFullYear(double& result)
{
    union
    {
        double   d;
        uint64_t u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    result = isNaN ? TimeValue : YearFromTime(TimeValue);
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCFullYear

// @f4 0x1421756a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCHours {
// src: PC_PDB_2019 0x1421756a0

extern "C" double __cdecl floor(double v);
extern "C" double __cdecl fmod(double x, double y);

// Milliseconds per hour, and hours per day.
extern const double real_414b774000000000;
extern const double real_4038000000000000;

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

// fl::Object is 0x40 bytes of AS3 object internals that this getter does not touch.
class Object
{
public:
    unsigned char m_internals[0x40];
};

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    void AS3getUTCHours(double& result);
};

void Date::AS3getUTCHours(double& result)
{
    union
    {
        double   d;
        uint64_t u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    if (isNaN)
    {
        result = TimeValue;
        return;
    }

    double hours = ::floor(TimeValue / real_414b774000000000);
    hours = ::fmod(hours, real_4038000000000000);
    if (hours < 0)
        hours += real_4038000000000000;
    result = hours;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCHours

// @f4 0x142175720
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCMilliseconds {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern double real_408f400000000000;

double fmod_2(double value, double modulus);

class Date
{
public:
    void AS3getUTCMilliseconds(double& result);

    uint8_t unknown000[0x48];
    double unknown048;
};

void Date::AS3getUTCMilliseconds(double& result)
{
    double value = unknown048;
    uint64_t bits;
    memcpy(&bits, &value, sizeof(bits));
    if ((bits & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL && (bits & 0xfffffffffffffULL) != 0)
    {
        result = value;
        return;
    }
    value = fmod_2(value, real_408f400000000000);
    if (0.0 > value)
        value += real_408f400000000000;
    result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCMilliseconds

// @f4 0x142175790
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCMinutes {
// src: PC_PDB_2019 0x142175790

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

// fl::Object is 0x40 bytes of AS3 object internals that this getter does not touch.
class Object
{
public:
    unsigned char m_internals[0x40];
};

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    void AS3getUTCMinutes(double& result);
};

void Date::AS3getUTCMinutes(double& result)
{
    union
    {
        double d;
        unsigned __int64 u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    if (isNaN)
    {
        result = TimeValue;
        return;
    }

    double minutes = fmod(floor(TimeValue / 60000.0), 60.0);
    if (0 > minutes)
        minutes += 60.0;
    result = minutes;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCMinutes

// @f4 0x142175810
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCMonth {
struct FloatHolder
{
    uint8_t unk00[0x48];
    double value;
};

uint32_t Scaleform_GFx_AS3_Instances_fl_Date_MonthFromTime();

void Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCMonth(const FloatHolder* holder, double* out)
{
    double value = holder->value;
    uint64_t bits;
    memcpy(&bits, &value, sizeof(bits));

    if ((bits & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL &&
        (bits & 0xfffffffffffffULL) != 0)
        *out = value;
    else
        *out = (double)(int32_t)Scaleform_GFx_AS3_Instances_fl_Date_MonthFromTime();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCMonth

// @f4 0x142175870
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCSeconds {
// src: PC_PDB_2019 0x142175870

extern "C" double __cdecl floor(double v);
extern "C" double __cdecl fmod(double x, double y);

// Milliseconds per second, and seconds per minute.
extern const double real_408f400000000000;
extern const double real_404e000000000000;

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

// fl::Object is 0x40 bytes of AS3 object internals that this getter does not touch.
class Object
{
public:
    unsigned char m_internals[0x40];
};

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    void AS3getUTCSeconds(double& result);
};

void Date::AS3getUTCSeconds(double& result)
{
    union
    {
        double   d;
        uint64_t u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    if (isNaN)
    {
        result = TimeValue;
        return;
    }

    double seconds = ::floor(TimeValue / real_408f400000000000);
    seconds = ::fmod(seconds, real_404e000000000000);
    if (seconds < 0)
        seconds += real_404e000000000000;
    result = seconds;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3getUTCSeconds

// @f4 0x1421758f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3hasComplexContent {
typedef uint64_t (*Callback0R)(void);

void Scaleform_GFx_AS3_Instances_fl_XML_AS3hasComplexContent(int64_t *argument1,uint64_t argument2)
{
  char value1;

  value1 = (char)(((Callback0R)(*(uint64_t *)(*argument1 + 0xe0)))());
  *(bool *)argument2 = value1 == '\0';
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3hasComplexContent

// @f4 0x142175910
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3hasComplexContent {
extern void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3hasSimpleContent(void);

void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3hasComplexContent(uint64_t argument1,char *argument2)
{
  Scaleform_GFx_AS3_Instances_fl_XMLList_AS3hasSimpleContent();
  *argument2 = *argument2 == '\0';
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3hasComplexContent

// @f4 0x142175b20
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3hasOwnProperty {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual unsigned char vf29(void*, void*);
};

struct Object2
{
    unsigned char m0; // +0x0
};


void Scaleform_GFx_AS3_Instances_fl_XML_AS3hasOwnProperty(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg2->m0 = apArg1->vf29(apArg3, apArg3);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3hasOwnProperty

// @f4 0x142175b40
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3hasSimpleContent {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual unsigned char vf28(void*);
};

struct Object2
{
    unsigned char m0; // +0x0
};


void Scaleform_GFx_AS3_Instances_fl_XML_AS3hasSimpleContent(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf28(apArg2);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3hasSimpleContent

// @f4 0x142175b60
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3hasSimpleContent {
class XML
{
public:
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
    virtual int GetKind();           // slot 26
    virtual void v27();
    virtual bool HasSimpleContent(); // slot 28
};

struct XMLListArray
{
    XML** pData;   // 0x58
    unsigned __int64 Size;  // 0x60
};

class XMLList
{
public:
    void AS3hasSimpleContent(bool& result);
    char pad00[0x58];
    XMLListArray List;
};

// src: PC_PDB_2019 0x142175b60
void XMLList::AS3hasSimpleContent(bool& result)
{
    unsigned __int64 size = List.Size;
    switch (size)
    {
    case 0:
        result = true;
        return;
    case 1:
        result = List.pData[0]->HasSimpleContent();
        return;
    default:
        break;
    }
    result = true;
    for (unsigned __int64 i = 0; i < size; ++i)
    {
        if (List.pData[i]->GetKind() == 1)
        {
            result = false;
            break;
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3hasSimpleContent

// @f4 0x142175c10
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3inScopeNamespaces_void {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_XML_AS3inScopeNamespaces_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_XML_AS3inScopeNamespaces_void(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_XML_AS3inScopeNamespaces_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3inScopeNamespaces_void

// @f4 0x1421760c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3inScopeNamespaces_void {
struct RefCounted_1421768b0;

struct RefCounted_1421760c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void** unk58;
    uint64_t unk60;
};

struct Result {
    uint64_t unk00;
    RefCounted_1421760c0* unk08;
};

void* Scaleform_GFx_AS3_VM_Error_ctor(void* out, uint32_t id, void* arg);
void Scaleform_GFx_AS3_VM_ThrowTypeError(void* arg, void* value);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted_1421768b0*);
void Scaleform_GFx_AS3_Instances_fl_XML_AS3inScopeNamespaces_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array(void* arg);

Result* Scaleform_GFx_AS3_Instances_fl_XMLList_AS3inScopeNamespaces_void(Owner* owner, Result* result)
{
    result->unk00 = 0;

    if (owner->unk60 != 1) {
        void* arg = *(void**)((uint8_t*)owner->unk28 + 0x80);
        uint8_t buffer[0x10];
        void* ret = Scaleform_GFx_AS3_VM_Error_ctor(buffer, 0x43e, arg);
        Scaleform_GFx_AS3_VM_ThrowTypeError(arg, ret);
        RefCounted_1421760c0* ref = *(RefCounted_1421760c0**)(buffer + 8);
        if (--ref->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted_1421768b0*)ref);
    } else {
        Scaleform_GFx_AS3_Instances_fl_XML_AS3inScopeNamespaces_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array(*owner->unk58);
    }

    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3inScopeNamespaces_void

// @f4 0x142176140
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3inScopeNamespaces_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array {
// src: PC_PDB_2019 0x142176140 (Instances::fl::XMLList::AS3<method>, forwarding to the single child's XML method)
// XMLList forwarder: with exactly one child, forward the call to that child; otherwise throw the
// "uninitialized" error. The error's message string is released when the error goes out of scope.
void Scaleform_GFx_AS3_Instances_fl_XML_AS3inScopeNamespaces_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array(void *child, void *first, void *second) throw();
namespace Scaleform { namespace GFx {
class ASStringNode {
public:
    void ReleaseNode() throw();
    char header[0x18];
    int RefCount;
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eUninitializedError = 0x43e };
    class Error {
    public:
        Error(ErrorID id, VM &vm) throw();
        ~Error() throw()
        {
            ASStringNode *node = message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        void *header;
        ASStringNode *message;
    };
    void ThrowUninitializedError(const Error &error) throw();
};
} } }
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

struct XMLListHolder { char pad[0x80]; VM *vm; };
struct XMLList {
    char pad0[0x28];
    XMLListHolder *holder;
    char pad1[0x28];
    void **children;
    unsigned long long count;
};

void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3inScopeNamespaces_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array(XMLList *self, void *first, void *second)
{
    if (self->count != 1) {
        VM *vm = self->holder->vm;
        vm->ThrowUninitializedError(VM::Error(VM::eUninitializedError, *vm));
    } else {
        Scaleform_GFx_AS3_Instances_fl_XML_AS3inScopeNamespaces_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array(*self->children, first, second);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3inScopeNamespaces_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array

// @f4 0x142176290
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3insertChildAfter {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class XMLBase
{
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
};

namespace Instances
{
namespace fl
{
class XML : public XMLBase
{
public:
    virtual CheckResult InsertChildAfter(const Value& child1, const Value& child2);

    void AS3insertChildAfter(Value& result, const Value& child1, const Value& child2);
};
}
}
}
}
}

extern "C" void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Object(void* apValue, void* apObject);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x142176290
void Scaleform::GFx::AS3::Instances::fl::XML::AS3insertChildAfter(
    Scaleform::GFx::AS3::Value& result, const Scaleform::GFx::AS3::Value& child1,
    const Scaleform::GFx::AS3::Value& child2)
{
    if (InsertChildAfter(child1, child2).Result)
    {
        Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Object(&result, this);
        return;
    }
    if ((result.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(result.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&result);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
    }
    result.Flags &= 0xffffffe0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3insertChildAfter

// @f4 0x142176380
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3insertChildBefore {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class XMLBase
{
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
};

namespace Instances
{
namespace fl
{
class XML : public XMLBase
{
public:
    virtual void Unused40();
    virtual CheckResult InsertChildBefore(const Value& child1, const Value& child2);

    void AS3insertChildBefore(Value& result, const Value& child1, const Value& child2);
};
}
}
}
}
}

extern "C" void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Object(void* apValue, void* apObject);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x142176380
void Scaleform::GFx::AS3::Instances::fl::XML::AS3insertChildBefore(
    Scaleform::GFx::AS3::Value& result, const Scaleform::GFx::AS3::Value& child1,
    const Scaleform::GFx::AS3::Value& child2)
{
    if (InsertChildBefore(child1, child2).Result)
    {
        Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Object(&result, this);
        return;
    }
    if ((result.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(result.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&result);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
    }
    result.Flags &= 0xffffffe0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3insertChildBefore

// @f4 0x142176400
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3insertChildBefore {
// src: PC_PDB_2019 0x142176400 (Instances::fl::XMLList::AS3<method>, forwarding to the single child's XML method)
// XMLList forwarder: with exactly one child, forward the call to that child; otherwise throw the
// "uninitialized" error. The error's message string is released when the error goes out of scope.
void Scaleform_GFx_AS3_Instances_fl_XML_AS3insertChildBefore(void *child, void *first, void *second) throw();
namespace Scaleform { namespace GFx {
class ASStringNode {
public:
    void ReleaseNode() throw();
    char header[0x18];
    int RefCount;
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eUninitializedError = 0x43e };
    class Error {
    public:
        Error(ErrorID id, VM &vm) throw();
        ~Error() throw()
        {
            ASStringNode *node = message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        void *header;
        ASStringNode *message;
    };
    void ThrowUninitializedError(const Error &error) throw();
};
} } }
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

struct XMLListHolder { char pad[0x80]; VM *vm; };
struct XMLList {
    char pad0[0x28];
    XMLListHolder *holder;
    char pad1[0x28];
    void **children;
    unsigned long long count;
};

void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3insertChildBefore(XMLList *self, void *first, void *second)
{
    if (self->count != 1) {
        VM *vm = self->holder->vm;
        vm->ThrowUninitializedError(VM::Error(VM::eUninitializedError, *vm));
    } else {
        Scaleform_GFx_AS3_Instances_fl_XML_AS3insertChildBefore(*self->children, first, second);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3insertChildBefore

// @f4 0x142176890
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3length {
void Scaleform_GFx_AS3_Instances_fl_XML_AS3length(void*, unsigned* result)
{
    *result = 1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3length

// @f4 0x1421768a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3length {
// Same code as 0x1422cfb80 (matched). Original name unknown.

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {

class Object {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

namespace fl_vec {

template <typename T>
class VectorBase {
public:
    T* Data;
    unsigned Count;
    unsigned Capacity;
    void* unk50;
    void* unk58;
    unsigned long Length;
    unsigned long unk64;
    unsigned long unk68;
    unsigned long unk6c;
    void* unk70;
};

class Vector_uint : public Object {
public:
    VectorBase<unsigned long> V;
    void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3length(unsigned long& result);
};

void Vector_uint::Scaleform_GFx_AS3_Instances_fl_XMLList_AS3length(unsigned long& result)
{
    result = V.Length;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3length

// @f4 0x1421768b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3localName {
struct RefCounted_1421768b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    RefCounted_1421768b0* target;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted_1421768b0* object);

void Scaleform_GFx_AS3_Instances_fl_XML_AS3localName(Owner* owner, RefCounted_1421768b0** slot)
{
    RefCounted_1421768b0* incoming = owner->target;
    ++incoming->refCount;

    RefCounted_1421768b0* previous = *slot;
    if (--previous->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(previous);

    *slot = incoming;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3localName

// @f4 0x1421768f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3localName {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode() throw();
    char pad[0x18];
    int RefCount;       // 0x18
};

class ASString
{
public:
    ASString& operator=(const ASString& src) throw()
    {
        ASStringNode* node = src.pNode;
        node->RefCount++;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0) old->ReleaseNode();
        pNode = node;
        return *this;
    }
    ASStringNode* pNode;
};

namespace AS3 {

class Value;

class VM
{
public:
    enum ErrorID { eXMLOnlyWorksWithOneItemLists = 0x43e };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { ASStringNode* node = Message; if (--node->RefCount == 0) node->ReleaseNode(); }
        ErrorID Id;                 // 0x00
        ASStringNode* Message;      // 0x08
    };

    void ThrowUninitializedError(const Error& err) throw();
};

struct VMHolder
{
    char pad[0x80];
    VM* vm;                         // 0x80
};

namespace Instances {
namespace fl {

class XML;

class Object
{
public:
    char pad00[0x28];
    VMHolder* pTraits;              // 0x28
    VM& GetVM() { return *pTraits->vm; }
    char pad30[0x40 - 0x30];
};

class XML : public Object
{
public:
    void AS3setLocalName(const Value& result, const Value& name) throw();
    ASString LocalName;             // 0x40
};

struct XMLPtr { XML* pObject; };

class XMLList : public Object
{
public:
    void AS3localName(ASString& result);

    char pad40[0x58 - 0x40];
    XMLPtr* ListData;               // 0x58
    uint64_t ListSize;              // 0x60
};

// src: PC_PDB_2019 0x1421768f0
void XMLList::AS3localName(ASString& result)
{
    if (ListSize != 1) {
        VM& vm = GetVM();
        vm.ThrowUninitializedError(VM::Error(VM::eXMLOnlyWorksWithOneItemLists, vm));
        return;
    }
    result = ListData[0].pObject->LocalName;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3localName

// @f4 0x142177360
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3name_void {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_XML_AS3name_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_QName(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_XML_AS3name_void(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_XML_AS3name_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_QName(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3name_void

// @f4 0x142177420
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3name_void {
struct RefCounted_1421768b0;

struct RefCounted_142177420 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void** unk58;
    uint64_t unk60;
};

struct Result {
    uint64_t unk00;
    RefCounted_142177420* unk08;
};

void* Scaleform_GFx_AS3_VM_Error_ctor(void* out, uint32_t id, void* arg);
void Scaleform_GFx_AS3_VM_ThrowTypeError(void* arg, void* value);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted_1421768b0*);
void Scaleform_GFx_AS3_Instances_fl_XML_AS3name_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_QName(void* arg);

Result* Scaleform_GFx_AS3_Instances_fl_XMLList_AS3name_void(Owner* owner, Result* result)
{
    result->unk00 = 0;

    if (owner->unk60 != 1) {
        void* arg = *(void**)((uint8_t*)owner->unk28 + 0x80);
        uint8_t buffer[0x10];
        void* ret = Scaleform_GFx_AS3_VM_Error_ctor(buffer, 0x43e, arg);
        Scaleform_GFx_AS3_VM_ThrowTypeError(arg, ret);
        RefCounted_142177420* ref = *(RefCounted_142177420**)(buffer + 8);
        if (--ref->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted_1421768b0*)ref);
    } else {
        Scaleform_GFx_AS3_Instances_fl_XML_AS3name_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_QName(*owner->unk58);
    }

    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3name_void

// @f4 0x1421774a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3name_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_QName {
// src: PC_PDB_2019 0x1421774a0 (Instances::fl::XMLList::AS3<method>, forwarding to the single child's XML method)
// XMLList forwarder: with exactly one child, forward the call to that child; otherwise throw the
// "uninitialized" error. The error's message string is released when the error goes out of scope.
void Scaleform_GFx_AS3_Instances_fl_XML_AS3name_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_QName(void *child, void *first, void *second) throw();
namespace Scaleform { namespace GFx {
class ASStringNode {
public:
    void ReleaseNode() throw();
    char header[0x18];
    int RefCount;
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eUninitializedError = 0x43e };
    class Error {
    public:
        Error(ErrorID id, VM &vm) throw();
        ~Error() throw()
        {
            ASStringNode *node = message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        void *header;
        ASStringNode *message;
    };
    void ThrowUninitializedError(const Error &error) throw();
};
} } }
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

struct XMLListHolder { char pad[0x80]; VM *vm; };
struct XMLList {
    char pad0[0x28];
    XMLListHolder *holder;
    char pad1[0x28];
    void **children;
    unsigned long long count;
};

void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3name_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_QName(XMLList *self, void *first, void *second)
{
    if (self->count != 1) {
        VM *vm = self->holder->vm;
        vm->ThrowUninitializedError(VM::Error(VM::eUninitializedError, *vm));
    } else {
        Scaleform_GFx_AS3_Instances_fl_XML_AS3name_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_QName(*self->children, first, second);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3name_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_QName

// @f4 0x142177510
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3namespaceDeclarations_void {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_XML_AS3namespaceDeclarations_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_XML_AS3namespaceDeclarations_void(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_XML_AS3namespaceDeclarations_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3namespaceDeclarations_void

// @f4 0x142177a50
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3namespaceDeclarations_void {
struct RefCounted_1421768b0;

struct RefCounted_142177a50 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void** unk58;
    uint64_t unk60;
};

struct Result {
    uint64_t unk00;
    RefCounted_142177a50* unk08;
};

void* Scaleform_GFx_AS3_VM_Error_ctor(void* out, uint32_t id, void* arg);
void Scaleform_GFx_AS3_VM_ThrowTypeError(void* arg, void* value);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted_1421768b0*);
void Scaleform_GFx_AS3_Instances_fl_XML_AS3namespaceDeclarations_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array(void* arg);

Result* Scaleform_GFx_AS3_Instances_fl_XMLList_AS3namespaceDeclarations_void(Owner* owner, Result* result)
{
    result->unk00 = 0;

    if (owner->unk60 != 1) {
        void* arg = *(void**)((uint8_t*)owner->unk28 + 0x80);
        uint8_t buffer[0x10];
        void* ret = Scaleform_GFx_AS3_VM_Error_ctor(buffer, 0x43e, arg);
        Scaleform_GFx_AS3_VM_ThrowTypeError(arg, ret);
        RefCounted_142177a50* ref = *(RefCounted_142177a50**)(buffer + 8);
        if (--ref->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted_1421768b0*)ref);
    } else {
        Scaleform_GFx_AS3_Instances_fl_XML_AS3namespaceDeclarations_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array(*owner->unk58);
    }

    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3namespaceDeclarations_void

// @f4 0x142177ad0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3namespaceDeclarations_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array {
// src: PC_PDB_2019 0x142177ad0 (Instances::fl::XMLList::AS3<method>, forwarding to the single child's XML method)
// XMLList forwarder: with exactly one child, forward the call to that child; otherwise throw the
// "uninitialized" error. The error's message string is released when the error goes out of scope.
void Scaleform_GFx_AS3_Instances_fl_XML_AS3namespaceDeclarations_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array(void *child, void *first, void *second) throw();
namespace Scaleform { namespace GFx {
class ASStringNode {
public:
    void ReleaseNode() throw();
    char header[0x18];
    int RefCount;
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eUninitializedError = 0x43e };
    class Error {
    public:
        Error(ErrorID id, VM &vm) throw();
        ~Error() throw()
        {
            ASStringNode *node = message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        void *header;
        ASStringNode *message;
    };
    void ThrowUninitializedError(const Error &error) throw();
};
} } }
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

struct XMLListHolder { char pad[0x80]; VM *vm; };
struct XMLList {
    char pad0[0x28];
    XMLListHolder *holder;
    char pad1[0x28];
    void **children;
    unsigned long long count;
};

void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3namespaceDeclarations_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array(XMLList *self, void *first, void *second)
{
    if (self->count != 1) {
        VM *vm = self->holder->vm;
        vm->ThrowUninitializedError(VM::Error(VM::eUninitializedError, *vm));
    } else {
        Scaleform_GFx_AS3_Instances_fl_XML_AS3namespaceDeclarations_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array(*self->children, first, second);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3namespaceDeclarations_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array

// @f4 0x142177c20
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3namespace {
// src: PC_PDB_2019 0x142177c20 (Instances::fl::XMLList::AS3<method>, forwarding to the single child's XML method)
// XMLList forwarder: with exactly one child, forward the call to that child; otherwise throw the
// "uninitialized" error. The error's message string is released when the error goes out of scope.
void Scaleform_GFx_AS3_Instances_fl_XML_AS3namespace(void *child, void *first, void *second) throw();
namespace Scaleform { namespace GFx {
class ASStringNode {
public:
    void ReleaseNode() throw();
    char header[0x18];
    int RefCount;
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eUninitializedError = 0x43e };
    class Error {
    public:
        Error(ErrorID id, VM &vm) throw();
        ~Error() throw()
        {
            ASStringNode *node = message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        void *header;
        ASStringNode *message;
    };
    void ThrowUninitializedError(const Error &error) throw();
};
} } }
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

struct XMLListHolder { char pad[0x80]; VM *vm; };
struct XMLList {
    char pad0[0x28];
    XMLListHolder *holder;
    char pad1[0x28];
    void **children;
    unsigned long long count;
};

void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3namespace(XMLList *self, void *first, void *second)
{
    if (self->count != 1) {
        VM *vm = self->holder->vm;
        vm->ThrowUninitializedError(VM::Error(VM::eUninitializedError, *vm));
    } else {
        Scaleform_GFx_AS3_Instances_fl_XML_AS3namespace(*self->children, first, second);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3namespace

// @f4 0x142177c90
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3nodeKind {
struct Node {
    virtual int unk00();
    virtual int unk08();
    virtual int unk10();
    virtual int unk18();
    virtual int unk20();
    virtual int unk28();
    virtual int unk30();
    virtual int unk38();
    virtual int unk40();
    virtual int unk48();
    virtual int unk50();
    virtual int unk58();
    virtual int unk60();
    virtual int unk68();
    virtual int unk70();
    virtual int unk78();
    virtual int unk80();
    virtual int unk88();
    virtual int unk90();
    virtual int unk98();
    virtual int unka0();
    virtual int unka8();
    virtual int unkb0();
    virtual int unkb8();
    virtual int unkc0();
    virtual int unkc8();
    virtual int unkd0();
};

void Scaleform_GFx_ASString_operator_assign_char(void* out, const char* name);

void Scaleform_GFx_AS3_Instances_fl_XML_AS3nodeKind(Node* node, void* out)
{
    const char* name = 0;
    switch (node->unkd0())
    {
    case 1: name = "element"; break;
    case 2: name = "text"; break;
    case 3: name = "comment"; break;
    case 4: name = "processing-instruction"; break;
    case 5: name = "attribute"; break;
    }
    Scaleform_GFx_ASString_operator_assign_char(out, name);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3nodeKind

// @f4 0x142177d00
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3nodeKind {
// src: PC_PDB_2019 0x142177d00 (Instances::fl::XMLList::AS3<method>, forwarding to the single child's XML method)
// XMLList forwarder: with exactly one child, forward the call to that child; otherwise throw the
// "uninitialized" error. The error's message string is released when the error goes out of scope.
void Scaleform_GFx_AS3_Instances_fl_XML_AS3nodeKind(void *child, void *first, void *second) throw();
namespace Scaleform { namespace GFx {
class ASStringNode {
public:
    void ReleaseNode() throw();
    char header[0x18];
    int RefCount;
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eUninitializedError = 0x43e };
    class Error {
    public:
        Error(ErrorID id, VM &vm) throw();
        ~Error() throw()
        {
            ASStringNode *node = message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        void *header;
        ASStringNode *message;
    };
    void ThrowUninitializedError(const Error &error) throw();
};
} } }
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

struct XMLListHolder { char pad[0x80]; VM *vm; };
struct XMLList {
    char pad0[0x28];
    XMLListHolder *holder;
    char pad1[0x28];
    void **children;
    unsigned long long count;
};

void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3nodeKind(XMLList *self, void *first, void *second)
{
    if (self->count != 1) {
        VM *vm = self->holder->vm;
        vm->ThrowUninitializedError(VM::Error(VM::eUninitializedError, *vm));
    } else {
        Scaleform_GFx_AS3_Instances_fl_XML_AS3nodeKind(*self->children, first, second);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3nodeKind

// @f4 0x142177d70
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3normalize {
// Scaleform GFx AS3 XML instance and the smart pointer that owns it.
// src: PDB 1.10.155
namespace Scaleform
{
namespace GFx
{
class ASString
{
public:
    void* pNode; // +0x00
};

namespace AS3
{
template <class T>
class SPtr
{
public:
    T* pObject; // +0x00

    SPtr<T>& SetPtr(T* pobject);
};

namespace Instances
{
namespace fl
{
class XML
{
public:
    void** vtable;      // +0x00
    char m_pad08[0x38]; // +0x08
    ASString Text;      // +0x40
    SPtr<XML> Parent;   // +0x48

    void AS3normalize(SPtr<XML>& result);
};

// src: PC_PDB_2019 0x142177d70
void XML::AS3normalize(SPtr<XML>& result)
{
    typedef void (*NormalizeProc)(XML*);

    // The result pointer is still in the second argument slot for the call.
    ((NormalizeProc)this->vtable[46])(this);
    result.SetPtr(this);
}
} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3normalize

// @f4 0x142177da0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3normalize {
typedef void (*Callback0V)(void);
extern void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XMLList_SetPtr(uint64_t, uint64_t);

void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3normalize(int64_t argument1,uint64_t argument2)
{
  uint64_t value1;
  uint64_t value2;

  Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XMLList_SetPtr((uint64_t)(argument2), (uint64_t)(argument1));
  value1 = *(uint64_t *)(argument1 + 0x60);
  value2 = 0;
  if (value1 != 0) {
    do {
      ((Callback0V)(*(uint64_t *)(**(int64_t **)(*(int64_t *)(argument1 + 0x58) + value2 * 8) + 0x170)))();
      value2 = value2 + 1;
    } while (value2 < value1);
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3normalize

// @f4 0x142177e00
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3parent {
struct DelegateState
{
    uint8_t unk00[0x48];
    void* unk48;
};

void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Object(uint32_t* value, void* delegate);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(uint32_t* value);
void Scaleform_GFx_AS3_Value_ReleaseInternal(uint32_t* value);

void Scaleform_GFx_AS3_Instances_fl_XML_AS3parent(DelegateState* state, uint32_t* value)
{
    void* delegate = state->unk48;
    if (delegate == 0)
    {
        uint32_t flags = *value;
        if ((int32_t)(flags & 0x1f) > 9)
        {
            if (((uint8_t)(flags >> 9) & 1) != 0)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(value);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(value);
        }
        *value &= 0xffffffe0;
        return;
    }
    Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Object(value, delegate);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3parent

// @f4 0x142177e60
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3parent {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142177e60
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template <typename T>
class Pickable
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    ObjType* operator->() const
    {
        return pObject;
    }
    operator ObjType*() const
    {
        return pObject;
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
namespace Abc
{
    typedef SInt32 SInd;
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
public:
    void Assign(Object* v);
public:
    Value& operator =(Object* v) { Assign(v); return *this; }
public:
    void SetUndefined()
    {
        Release();
        SetKind(kUndefined);
    }
public:
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
public:
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    void ReleaseInternal();
    void ReleaseWeakRef();
    inline
    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
private:
    inline
    void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
    }
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
};
template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    enum States
    {
        State_InUse     = 0,
        State_InCycle   = 1,
        State_Garbage   = 2,
        State_Root      = 3,
        State_Removed   = 4,
        State_TempInUse = 5
    };
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class XML : public Instances::fl::Object
    {
    public:
        XML* GetParent() const { return Parent; }
    protected:
        ASString    Text;
        SPtr<XML>   Parent;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class XMLList : public Instances::fl::Object
    {
    public:
        void AS3parent(Value& result);
    private:
        SPtr<Object>        TargetObject;
        ASStringNode*       TargetProperty;
        SPtr<Namespace>     TargetNamespace;
    public:
        ArrayLH<SPtr<XML> > List;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    void XMLList::AS3parent(Value& result)
    {
        const UPInt size = List.GetSize();
        if (size == 0)
            return result.SetUndefined();
        XML* parent = List[0]->GetParent();
        for (UPInt i = 1; i < size; ++i)
        {
            XML* cur_parent = List[i]->GetParent();
            if (parent != cur_parent)
                return result.SetUndefined();
        }
        if (parent)
            result = parent;
        else
            result.SetUndefined();
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3parent

// @f4 0x142177f10
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_AS3pop {
struct Container
{
    uint64_t count;
};

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Container list;
};

void* Scaleform_GFx_AS3_Impl_SparseArray_At(Container* list, uint64_t index);
void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(void* arg, void* element);
void Scaleform_GFx_AS3_Impl_SparseArray_RemoveMultipleAt(Container* list, uint64_t index, uint32_t arg3, uint32_t arg4);

void Scaleform_GFx_AS3_Instances_fl_Array_AS3pop(Object* self, void* arg)
{
    Container* list = &self->list;

    uint64_t count = list->count;
    if (count != 0)
    {
        void* element = Scaleform_GFx_AS3_Impl_SparseArray_At(list, count - 1);
        Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(arg, element);

        count = list->count;
        if (count != 0)
        {
            Scaleform_GFx_AS3_Impl_SparseArray_RemoveMultipleAt(list, count - 1, 1, 0);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_AS3pop

// @f4 0x142177f70
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3prependChild {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142177f70
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    enum MemReportType
    {
        MemReportBrief,
        MemReportFull,
        MemReportFileSummary,
        MemReportHeapDetailed
    };
public:
    void  MemReport(class StringBuffer& buffer, MemReportType detailed, bool xmlFormat = false);
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template <typename T>
class Pickable
{
};
template<class C>
class Ptr
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
class VMAppDomain;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
    typedef SPtr<T> SelfType;
public:
    SelfType& operator =(ObjType* p)
    {
        return SetPtr(p);
    }
public:
    SelfType& SetPtr(ObjType* p)
    {
        if (p != pObject)
        {
            if (p)
                p->AddRef();
            Release();
            pObject = p;
        }
        return *this;
    }
private:
    void Release()
    {
        if (pObject)
        {
            if ((Scaleform::UPInt)pObject & 1)
                pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
namespace Abc
{
    typedef SInt32 SInd;
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class CheckResult
{
public:
    operator bool() const
    {
        return Result;
    }
private:
    bool Result;
};
struct ThunkInfo
{
};
class Value
{
};
template <int Stat> class RefCountCollector;
enum Boolean3 { undefined3, true3, false3 };
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(class GlobalSlotIndex ind);
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
    template <typename T> friend class SPtr;
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    enum
    {
        Flag_InRootList     = 0x80000000u,
        Mask_State          = 0x7,
        Shift_State         = 28,
        Flag_DeleteLast     = 0x8000000,
        Flag_HasWeakRef     = 0x4000000,
        Flag_HasFinalize    = 0x2000000,
        Flag_InList         = 0x1000000,
        Flag_DelayedRelease = 0x0800000,
        Flag_ToBeFinalized  = 0x0400000,
        Mask_RefCount       = 0x03FFFFF
    };
    enum States
    {
        State_InUse     = 0,
        State_InCycle   = 1,
        State_Garbage   = 2,
        State_Root      = 3,
        State_Removed   = 4,
        State_TempInUse = 5
    };
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
    void Increment() const;
    unsigned Decrement() const
    {;
        return ((--RefCount) & Mask_RefCount);
    }
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void SetState(States c) const;
    void ReleaseInternal() const;
protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC() ;
private:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
private:
    void Release() const;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
template <int Stat>
inline
void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;
    Decrement();
    ReleaseInternal();
}
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
public:
    enum
    {
        aReadOnlyOffset     = 0,
        aDontEnumOffset     = 1,
        aDontDeleteOffset   = 2,
        aInternalOffset     = 3,
        aCppBindingOffset   = 4,
        aBindingTypeOffset  = 5,
        aValueIndOffset     = 9
    };
    enum Attribute
    {
        aNone       = 0,
        aReadOnly   = 1 << aReadOnlyOffset,
        aDontEnum   = 1 << aDontEnumOffset,
        aDontDelete = 1 << aDontDeleteOffset,
        aInternal   = 1 << aInternalOffset,
        aCppBinding = 1 << aCppBindingOffset
    };
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class XMLList;
}}
class Multiname
{
};
class PropRef
{
};
class Object : public GASRefCountBase
{
public:
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
    virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
    virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
    virtual CheckResult DeleteProperty(const Multiname& prop_name);
    virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
    virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
    virtual void AS3Constructor(unsigned argc, const Value* argv);
    virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall = false) = 0;
    virtual void InitInstance(bool  = false) ;
public:
    virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v,
        SlotInfo::Attribute a = SlotInfo::aNone);
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
public:
    virtual PropRef FindDynamicSlot(const Multiname& mn);
public:
    virtual const SlotInfo* InitializeOnDemand(
        const SlotInfo* si,
        const ASString& name,
        const Instances::fl::Namespace& ns,
        UPInt& index);
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
public:
    typedef Value ValueType;
};
class VRFBase
{
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
class NamespaceArray
{
};
namespace Instances { namespace fl
{
    class XML : public Instances::fl::Object
    {
    public:
        typedef ArrayLH<SPtr<Namespace> > NamespaceH;
        enum Kind {kNone, kElement, kText, kComment, kInstruction, kAttr};
    public:
        virtual const NamespaceH* GetInScopeNamespaces() const;
        virtual void AddInScopeNamespace(const Namespace& ns);
        virtual void AppendChild(const SPtr<XML>& child);
        virtual CheckResult AppendChild(const Value& child);
        virtual void ToString(StringBuffer& buf, SInt32 ident);
        virtual void ToXMLString(StringBuffer& buf, SInt32 ident, const NamespaceArray* ancestorNamespaces, const NamespaceArray* usedNotDeclared);
        virtual Kind GetKind() const;
        virtual Boolean3 EqualsInternal(const XML& other);
        virtual bool HasSimpleContent() const;
        virtual bool HasOwnProperty(const ASString& p);
        virtual const ASString& GetName() const;
        virtual const Namespace& GetNamespace() const;
        virtual void SetNamespace(Namespace& ns);
        virtual void SetNamespace2(Namespace& ns);
        virtual Namespace& GetCurrNamespace() const;
        virtual Pickable<XML> DeepCopy(XML* parent);
        virtual void GetChildren(Instances::fl::XMLList& list, const Multiname& prop_name);
        virtual CheckResult GetChildIndex(UPInt& ind) const;
        virtual CheckResult InsertChildAt(UPInt pos, const Value& child);
        virtual void GetChildren(Instances::fl::XMLList& list, Kind k, const ASString* name = 0);
    public:
        void AS3prependChild(SPtr<Instances::fl::XML>& result, const Value& value);
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    void XML::AS3prependChild(SPtr<Instances::fl::XML>& result, const Value& value)
    {
        if (InsertChildAt(0, value))
            result = this;
        else
            result = 0;
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3prependChild

// @f4 0x142178000
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3prependChild_Scaleform_GFx_AS3_Value {
struct RefCounted_1421768b0;

struct RefCounted_142178000 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void** unk58;
    uint64_t unk60;
};

struct Result {
    uint64_t unk00;
    RefCounted_142178000* unk08;
};

void* Scaleform_GFx_AS3_VM_Error_ctor(void* out, uint32_t id, void* arg);
void Scaleform_GFx_AS3_VM_ThrowTypeError(void* arg, void* value);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted_1421768b0*);
void Scaleform_GFx_AS3_Instances_fl_XML_AS3prependChild(void* arg);

Result* Scaleform_GFx_AS3_Instances_fl_XMLList_AS3prependChild_Scaleform_GFx_AS3_Value(Owner* owner, Result* result)
{
    result->unk00 = 0;

    if (owner->unk60 != 1) {
        void* arg = *(void**)((uint8_t*)owner->unk28 + 0x80);
        uint8_t buffer[0x10];
        void* ret = Scaleform_GFx_AS3_VM_Error_ctor(buffer, 0x43e, arg);
        Scaleform_GFx_AS3_VM_ThrowTypeError(arg, ret);
        RefCounted_142178000* ref = *(RefCounted_142178000**)(buffer + 8);
        if (--ref->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted_1421768b0*)ref);
    } else {
        Scaleform_GFx_AS3_Instances_fl_XML_AS3prependChild(*owner->unk58);
    }

    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3prependChild_Scaleform_GFx_AS3_Value

// @f4 0x142178760
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3propertyIsEnumerable {
namespace Scaleform { namespace GFx { namespace AS3 {

// src: PDB 1.10.155 Scaleform::GFx::AS3::Value
struct ValueExtra
{
    void* pWeakProxy;
};

union Value1
{
    void* VPtr;
    void* VStr;
    bool VBool;
};

union Value2
{
    void* VObj;
};

struct ValueStruct
{
    Value1 _1;
    Value2 _2;
};

union ValueUnion
{
    long double VNumber;
    ValueStruct VS;
};

struct Value
{
    unsigned int Flags;
    ValueExtra Bonus;
    ValueUnion value;
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::CheckResult
struct CheckResult
{
    bool Result;
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::GASRefCountBase
struct GASRefCountBase
{
    void* vftable;
    unsigned char pad0[0x18];
    unsigned int RefCount;
};

template <class T>
struct SPtr
{
    T* pObject;
};

struct Namespace;

// src: PDB 1.10.155 Scaleform::GFx::AS3::Traits
struct Traits
{
    unsigned char pad0[0x80];
    void* pVM;
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::VM
struct VM
{
    unsigned char pad0[0x1a8];
    SPtr<Namespace> PublicNamespace;
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::Multiname
struct Multiname
{
    unsigned int Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
};

namespace Instances { namespace fl {

// src: PDB 1.10.155 Scaleform::GFx::AS3::Instances::fl::XML
struct XML
{
    void* vftable;
    unsigned char pad0[0x18];
    unsigned int RefCount;
    SPtr<Traits> pTraits;

    void AS3propertyIsEnumerable(Value& result, unsigned int argc, const Value* const argv);
};

}} }}}

extern "C" Scaleform::GFx::AS3::Multiname* Scaleform_GFx_AS3_Multiname_ctor_AS3_All(Scaleform::GFx::AS3::Multiname* pName, Scaleform::GFx::AS3::Namespace* pNamespace, const Scaleform::GFx::AS3::Value* value);
extern "C" Scaleform::GFx::AS3::CheckResult* Scaleform_GFx_AS3_GetVectorInd_Scaleform_GFx_AS3_Multiname_u_long(Scaleform::GFx::AS3::CheckResult* result, const Scaleform::GFx::AS3::Multiname* name, unsigned int* index);
extern "C" void Scaleform_GFx_AS3_Value_SetBool(Scaleform::GFx::AS3::Value* result, bool value);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Scaleform::GFx::AS3::GASRefCountBase* pObject);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* value);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* value);

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl;

// Scaleform::GFx::AS3::Instances::fl::XML::AS3propertyIsEnumerable
// src: PC_PDB_2019 0x142178760
void XML::AS3propertyIsEnumerable(Value& result, unsigned int argc, const Value* const argv)
{
    unsigned int check = 0;

    if (argc != 0)
    {
        unsigned int valueType = argv->Flags & 0x1Fu;
        if (valueType != 0 &&
            (valueType - 12 > 3 && valueType != 10 || argv->value.VS._1.VStr != nullptr))
        {
            Multiname propName;
            Traits* ownTraits = (Traits*)this->pTraits.pObject;
            Namespace* publicNamespace = (Namespace*)((VM*)ownTraits->pVM)->PublicNamespace.pObject;
            Scaleform_GFx_AS3_Multiname_ctor_AS3_All(&propName, publicNamespace, argv);

            unsigned int index;
            if (Scaleform_GFx_AS3_GetVectorInd_Scaleform_GFx_AS3_Multiname_u_long((CheckResult*)&check, &propName, &index)->Result && index == 0)
            {
                Scaleform_GFx_AS3_Value_SetBool(&result, true);

                unsigned int nameFlags = propName.Name.Flags;
                if (static_cast<int>(nameFlags & 0x1F) > 9)
                {
                    unsigned char weakRef = static_cast<unsigned char>(nameFlags >> 9);
                    if ((weakRef & 1) != 0)
                        Scaleform_GFx_AS3_Value_ReleaseWeakRef(&propName.Name);
                    else
                        Scaleform_GFx_AS3_Value_ReleaseInternal(&propName.Name);
                }

                GASRefCountBase* pObject = propName.Obj.pObject;
                if (pObject != nullptr && ((unsigned char)(__int64)pObject & 1) == 0)
                {
                    unsigned int refCount = pObject->RefCount;
                    if ((refCount & 0x3FFFFF) != 0)
                    {
                        pObject->RefCount = refCount - 1;
                        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(pObject);
                    }
                }
                return;
            }

            unsigned int nameFlags = propName.Name.Flags;
            if (static_cast<int>(nameFlags & 0x1F) > 9)
            {
                unsigned char weakRef = static_cast<unsigned char>(nameFlags >> 9);
                if ((weakRef & 1) != 0)
                    Scaleform_GFx_AS3_Value_ReleaseWeakRef(&propName.Name);
                else
                    Scaleform_GFx_AS3_Value_ReleaseInternal(&propName.Name);
            }

            GASRefCountBase* pObject = propName.Obj.pObject;
            if (pObject != nullptr && ((unsigned char)(__int64)pObject & 1) == 0)
            {
                unsigned int refCount = pObject->RefCount;
                if ((refCount & 0x3FFFFF) != 0)
                {
                    pObject->RefCount = refCount - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(pObject);
                }
            }
        }
    }

    unsigned int resultFlags = result.Flags;
    if (static_cast<int>(resultFlags & 0x1F) > 9)
    {
        unsigned char weakRef = static_cast<unsigned char>(resultFlags >> 9);
        if ((weakRef & 1) != 0)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&result);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
    }

    result.Flags &= ~0x1Fu;
    result.Flags |= 1u;

    ValueStruct payload;
    payload._1.VBool = false;
    result.value.VS._1 = payload._1;
    Value2* pSecond = &payload._2;
    result.value.VS._2 = *pSecond;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3propertyIsEnumerable

// @f4 0x142178a60
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_AS3push {
namespace Scaleform {

typedef uint32_t UInt32;
typedef size_t UPInt;

namespace GFx {
namespace AS3 {

// A script value: the kind in the low five bits of Flags, bit 9 marks a weak reference.
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kLastPlainKind = 9 };
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };

    union VU {
        VU() {}
        VU(UInt32 v) { VS._1.VUInt = v; }

        struct {
            union {
                UInt32 VUInt;
                void* VObj;
            } _1;
            void* _2;
        } VS;
    };

    KindType GetKind() const { return (KindType)(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kLastPlainKind; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void Release()
    {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    void SetUInt32(UInt32 v)
    {
        Release();
        SetKind(kUInt);
        value = VU(v);
    }

private:
    void ReleaseWeakRef();
    void Scaleform_GFx_AS3_Value_ReleaseInternal();    // releases a strong reference

public:
    unsigned long Flags;
    void* Bonus;
    VU value;
};

namespace Impl {

// The elements of a script array: a dense part and a sparse part.
class SparseArray {
public:
    UPInt GetSize() const { return Length; }
    void Append(unsigned int argc, const Value* argv);

    UPInt Length;
};

}

namespace Instances {
namespace fl {

// The fields of a script object before the class's own.
class Object {
public:
    char base[0x40];
};

// The script Array class.
class Array : public Object {
public:
    void AS3push(Value& result, unsigned int argc, const Value* const argv);

    Impl::SparseArray SA;
};

// Array.push: appends the arguments and returns the new length.  src: PC_PDB_2019 0x142178a60
void Array::AS3push(Value& result, unsigned int argc, const Value* const argv)
{
    SA.Append(argc, argv);
    result.SetUInt32(static_cast<UInt32>(SA.GetSize()));
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_AS3push

// @f4 0x142178ad0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3removeNamespace {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class Value
			{
			public:
				uint32_t Flags;
				void* Bonus;
				uint64_t value[2];
			};

			template <class T>
			class SPtr
			{
			public:
				SPtr& SetPtr(T* p);

				SPtr& operator=(T* p) { return SetPtr(p); }

				T* pObject;
			};

			namespace Instances
			{
				namespace fl
				{
					class XML
					{
					public:
						virtual ~XML();
						virtual void V01();
						virtual void V02();
						virtual void V03();
						virtual void V04();
						virtual void V05();
						virtual void V06();
						virtual void V07();
						virtual void V08();
						virtual void V09();
						virtual void V10();
						virtual void V11();
						virtual void V12();
						virtual void V13();
						virtual void V14();
						virtual void V15();
						virtual void V16();
						virtual void V17();
						virtual void V18();
						virtual void V19();
						virtual void V20();
						virtual void V21();
						virtual void V22();
						virtual void V23();
						virtual void V24();
						virtual void V25();
						virtual void V26();
						virtual void V27();
						virtual void V28();
						virtual void V29();
						virtual void V30();
						virtual void V31();
						virtual void V32();
						virtual void V33();
						virtual void V34();
						virtual void V35();
						virtual void V36();
						virtual void V37();
						virtual void V38();
						virtual void V39();
						virtual void V40();
						virtual void V41();
						virtual void V42();
						virtual void V43();
						virtual void V44();
						virtual void V45();
						virtual void V46();
						virtual void V47();
						virtual void V48();
						virtual void V49();
						virtual XML* RemoveNamespace(const Value& ns);

						void AS3removeNamespace(SPtr<XML>& result, const Value& ns);
					};

					// src: PC_PDB_2019 0x142178ad0
					void XML::AS3removeNamespace(SPtr<XML>& result, const Value& ns)
					{
						result = RemoveNamespace(ns);
					}
				}
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3removeNamespace

// @f4 0x142178b00
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3removeNamespace_Scaleform_GFx_AS3_Value {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3removeNamespace_AS3_Obj_All(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_XMLList_AS3removeNamespace_Scaleform_GFx_AS3_Value(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_XMLList_AS3removeNamespace_AS3_Obj_All(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3removeNamespace_Scaleform_GFx_AS3_Value

// @f4 0x142178b20
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3removeNamespace_AS3_Obj_All {
struct RefCounted_1421768b0;

struct Vtbl {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void* unk190(void* arg);
};

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void** unk58;
    uint64_t unk60;
};

struct Inner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    void* unk80;
};

struct RefCounted_142178b20 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;
};
void* Scaleform_GFx_AS3_VM_Error_ctor(void*,uint32_t,void*);
void Scaleform_GFx_AS3_VM_ThrowTypeError(void* a, void* b);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted_1421768b0*);
void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML_SetPtr(void* a, void* b);

void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3removeNamespace_AS3_Obj_All(Object* object, void* arg, void* arg3)
{
    if (object->unk60 != 1)
    {
        Inner* inner = (Inner*)object->unk28;
        void* innerArg = inner->unk80;

        uint8_t buffer[16];
        void* result = Scaleform_GFx_AS3_VM_Error_ctor(buffer, 0x43e, innerArg);
        Scaleform_GFx_AS3_VM_ThrowTypeError(innerArg, result);

        RefCounted_142178b20* ref = *(RefCounted_142178b20**)&buffer[8];
        if (--ref->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted_1421768b0*)ref);
        return;
    }

    Vtbl* vtbl = *(Vtbl**)object->unk58;
    void* result = vtbl->unk190(arg3);
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML_SetPtr(arg, result);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3removeNamespace_AS3_Obj_All

// @f4 0x142179290
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3replace_Scaleform_GFx_AS3_Value_Scaleform_GFx_AS3_Value {
struct RefCounted_1421768b0;

struct RefCounted_142179290 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void** unk58;
    uint64_t unk60;
};

struct Result {
    uint64_t unk00;
    RefCounted_142179290* unk08;
};

void* Scaleform_GFx_AS3_VM_Error_ctor(void* out, uint32_t id, void* arg);
void Scaleform_GFx_AS3_VM_ThrowTypeError(void* arg, void* value);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted_1421768b0*);
void Scaleform_GFx_AS3_Instances_fl_XML_AS3replace(void* arg);

Result* Scaleform_GFx_AS3_Instances_fl_XMLList_AS3replace_Scaleform_GFx_AS3_Value_Scaleform_GFx_AS3_Value(Owner* owner, Result* result)
{
    result->unk00 = 0;

    if (owner->unk60 != 1) {
        void* arg = *(void**)((uint8_t*)owner->unk28 + 0x80);
        uint8_t buffer[0x10];
        void* ret = Scaleform_GFx_AS3_VM_Error_ctor(buffer, 0x43e, arg);
        Scaleform_GFx_AS3_VM_ThrowTypeError(arg, ret);
        RefCounted_142179290* ref = *(RefCounted_142179290**)(buffer + 8);
        if (--ref->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted_1421768b0*)ref);
    } else {
        Scaleform_GFx_AS3_Instances_fl_XML_AS3replace(*owner->unk58);
    }

    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3replace_Scaleform_GFx_AS3_Value_Scaleform_GFx_AS3_Value

// @f4 0x142179310
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3replace_AS3_Obj_All {
// src: PC_PDB_2019 0x142179310 (Instances::fl::XMLList::AS3<method>, forwarding to the single child's XML method)
// XMLList forwarder: with exactly one child, forward the call to that child; otherwise throw the
// "uninitialized" error. The error's message string is released when the error goes out of scope.
void Scaleform_GFx_AS3_Instances_fl_XML_AS3replace(void *child, void *first, void *second) throw();
namespace Scaleform { namespace GFx {
class ASStringNode {
public:
    void ReleaseNode() throw();
    char header[0x18];
    int RefCount;
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eUninitializedError = 0x43e };
    class Error {
    public:
        Error(ErrorID id, VM &vm) throw();
        ~Error() throw()
        {
            ASStringNode *node = message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        void *header;
        ASStringNode *message;
    };
    void ThrowUninitializedError(const Error &error) throw();
};
} } }
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

struct XMLListHolder { char pad[0x80]; VM *vm; };
struct XMLList {
    char pad0[0x28];
    XMLListHolder *holder;
    char pad1[0x28];
    void **children;
    unsigned long long count;
};

void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3replace_AS3_Obj_All(XMLList *self, void *first, void *second)
{
    if (self->count != 1) {
        VM *vm = self->holder->vm;
        vm->ThrowUninitializedError(VM::Error(VM::eUninitializedError, *vm));
    } else {
        Scaleform_GFx_AS3_Instances_fl_XML_AS3replace(*self->children, first, second);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3replace_AS3_Obj_All

// @f4 0x142179380
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_AS3reverse {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array_SetPtr(void*, void*);
void Scaleform_GFx_AS3_Impl_SparseArray_Reverse(void*, void*);

void Scaleform_GFx_AS3_Instances_fl_Array_AS3reverse(Object* apArg1, void* apArg2)
{
    Scaleform_GFx_AS3_Impl_SparseArray_Reverse(&apArg1->m40, apArg2);
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array_SetPtr(apArg2, apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_AS3reverse

// @f4 0x142179690
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3setChildren {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
template <class T>
class SPtr {
public:
    SPtr& SetPtr(T* p);
    SPtr& operator=(T* p) { return SetPtr(p); }
    T* pObject;
};
namespace Instances { namespace fl {
class XML {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void VUnk018();
    virtual void VUnk019();
    virtual void VUnk020();
    virtual void VUnk021();
    virtual void VUnk022();
    virtual void VUnk023();
    virtual void VUnk024();
    virtual void VUnk025();
    virtual void VUnk026();
    virtual void VUnk027();
    virtual void VUnk028();
    virtual void VUnk029();
    virtual void VUnk030();
    virtual void VUnk031();
    virtual void VUnk032();
    virtual void VUnk033();
    virtual void VUnk034();
    virtual void VUnk035();
    virtual void VUnk036();
    virtual void VUnk037();
    virtual void VUnk038();
    virtual void VUnk039();
    virtual void VUnk040();
    virtual void VUnk041();
    virtual void VUnk042();
    virtual void VUnk043();
    virtual void VUnk044();
    virtual void VUnk045();
    virtual void VUnk046();
    virtual void VUnk047();
    virtual void VUnk048();
    virtual void VUnk049();
    virtual void VUnk050();
    virtual void VUnk051();
    virtual void VUnk052();
    virtual void SetChildren(const Value& value);

    void AS3setChildren(SPtr<XML>& result, const Value& value);
};
}}
}}}

// src: PC_PDB_2019 0x142179690
void Scaleform::GFx::AS3::Instances::fl::XML::AS3setChildren(SPtr<XML>& result, const Value& value) {
    SetChildren(value);
    result = this;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3setChildren

// @f4 0x1421796d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3setChildren_Scaleform_GFx_AS3_Value {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3setChildren_AS3_Obj_All(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_XMLList_AS3setChildren_Scaleform_GFx_AS3_Value(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_XMLList_AS3setChildren_AS3_Obj_All(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3setChildren_Scaleform_GFx_AS3_Value

// @f4 0x1421796f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3setChildren_AS3_Obj_All {
struct RefCounted_1421768b0;

struct RefCounted_1421796f0 {
    uint8_t unk00[0x18];
    long refCount;
};

struct Local {
    uint64_t unk00;
    RefCounted_1421796f0* refTarget;
};

struct Holder {
    uint8_t unk00[0x80];
    void* inner;
};

struct Inner {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8(void* context);
};

struct Object {
    uint8_t unk00[0x28];
    Holder* unk28;
    uint8_t unk30[0x28];
    Inner** unk58;
    uint64_t unk60;
};
void* Scaleform_GFx_AS3_VM_Error_ctor(void*,uint32_t,void*);
void Scaleform_GFx_AS3_VM_ThrowTypeError(void* inner, void* result);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted_1421768b0*);
void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML_SetPtr(void*,void*);

void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3setChildren_AS3_Obj_All(Object* obj, void* target, void* context)
{
    if (obj->unk60 != 1)
    {
        Local local;
        void* inner = obj->unk28->inner;
        void* result = Scaleform_GFx_AS3_VM_Error_ctor((void*)&local, 0x43e, inner);
        Scaleform_GFx_AS3_VM_ThrowTypeError(inner, result);
        RefCounted_1421796f0* refTarget = local.refTarget;
        if (--refTarget->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted_1421768b0*)refTarget);
        return;
    }

    Inner* inner = *obj->unk58;
    inner->unk1a8(context);
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML_SetPtr(target, (void*)inner);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3setChildren_AS3_Obj_All

// @f4 0x142179780
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setDate {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
namespace Instances { namespace fl {
class Date
{
public:
    enum DateEntry
    {
        DateEntryZero = 0,
        DateEntryOne = 1,
        DateEntryTwo = 2
    };
    int GetLocalTZA(void) const;
    void applyDateArgs(Value& result, unsigned int argc, Value const* const argv, DateEntry entry, double offset);
    void AS3setDate(Value& result, unsigned int argc, Value const* const argv);
};
}}}}}

void Scaleform::GFx::AS3::Instances::fl::Date::AS3setDate(Value& result, unsigned int argc, Value const* const argv)
{
    double offset = (double)GetLocalTZA();
    applyDateArgs(result, argc, argv, DateEntryTwo, offset);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setDate

// @f4 0x1421797f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setFullYear {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

namespace Instances { namespace fl {

class Date
{
public:
    uint8_t unknown000[0x40];
    int LocalTZA;
    bool UseDST;
    uint8_t unknown045[0x3];
    double TimeValue;

    enum DateEntry
    {
        FullYear = 0
    };

    int GetLocalTZA(void) const;
    void applyDateArgs(Value& result, unsigned int argc, Value const* const argv, DateEntry entry, double value);
    void AS3setFullYear(Value& result, unsigned int argc, Value const* const argv);
};

} } } } }

void Scaleform::GFx::AS3::Instances::fl::Date::AS3setFullYear(Value& result, unsigned int argc, Value const* const argv)
{
    double offset = static_cast<double>(GetLocalTZA());
    applyDateArgs(result, argc, argv, FullYear, offset);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setFullYear

// @f4 0x142179860
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setHours {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
namespace Instances { namespace fl {
class Object { public: virtual ~Object(); char pad[0x38]; };
class Date : public Object
{
public:
    enum TimeEntry { teHours = 0 };
    int LocalTZA;
    bool UseDST;
    double TimeValue;
    void AS3setHours(Value& result, unsigned int argc, const Value* const argv);
    int GetLocalTZA() const;
    void applyTimeArgs(Value& result, unsigned int argc, const Value* const argv, TimeEntry te, double offset);
};

// src: PC_PDB_2019 0x142179860
void Date::AS3setHours(Value& result, unsigned int argc, const Value* const argv)
{
    applyTimeArgs(result, argc, argv, teHours, GetLocalTZA());
}
}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setHours

// @f4 0x1421798d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3setLocalName {
struct RefCounted_1421768b0;

struct Counted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Counted* counted;
};

struct Source {
    uint8_t flags;
    uint8_t unk01;
    uint16_t unk02;
    uint32_t unk04;
    uint64_t unk08;
    Holder* holder;
};

struct Outer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    void* inner;
};

struct Local {
    uint64_t unk00;
};

struct TempResult {
    uint64_t unk00;
    Counted* counted;
};

struct FlagResult {
    uint8_t flag;
};

class Context {
public:
    virtual void virt00();
    virtual void virt01();
    virtual void virt02();
    virtual void virt03();
    virtual void virt04();
    virtual void virt05();
    virtual void virt06();
    virtual void virt07();
    virtual void virt08();
    virtual void virt09();
    virtual void virt0a();
    virtual void virt0b();
    virtual void virt0c();
    virtual void virt0d();
    virtual void virt0e();
    virtual void virt0f();
    virtual void virt10();
    virtual void virt11();
    virtual void virt12();
    virtual void virt13();
    virtual void virt14();
    virtual void virt15();
    virtual void virt16();
    virtual void virt17();
    virtual void virt18();
    virtual void virt19();
    virtual uint32_t getType();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Outer* outer;
    uint64_t unk30;
    uint64_t unk38;
    Counted* counted;
};

bool Scaleform_GFx_AS3_IsQNameObject(Source* source);
void Scaleform_GFx_AS3_Value_Convert2String_Scaleform_GFx_ASString(Source* source, Local* local, Counted** slot);
FlagResult* Scaleform_GFx_AS3_IsValidName(Local* local, Counted** slot);
void* Scaleform_GFx_AS3_VM_Error_ctor(void*, uint32_t, void*);
void Scaleform_GFx_AS3_VM_ThrowTypeError(void* inner, void* value);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted_1421768b0*);

void Scaleform_GFx_AS3_Instances_fl_XML_AS3setLocalName(Context* context, void* unused, Source* source)
{
    Local local;

    uint32_t kind = context->getType();
    if (kind == 2 || kind == 3)
        return;

    void* inner = context->outer->inner;

    if (Scaleform_GFx_AS3_IsQNameObject(source)) {
        Counted* newCounted = source->holder->counted;
        ++newCounted->refCount;
        Counted* oldCounted = context->counted;
        if (--oldCounted->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_1421768b0*>(oldCounted));
        context->counted = newCounted;
    } else {
        if (source->flags & 0x1f)
            Scaleform_GFx_AS3_Value_Convert2String_Scaleform_GFx_ASString(source, &local, &context->counted);
    }

    if (Scaleform_GFx_AS3_IsValidName(&local, &context->counted)->flag == 0) {
        TempResult temp;
        void* value = Scaleform_GFx_AS3_VM_Error_ctor(&temp, 0x45d, inner);
        Scaleform_GFx_AS3_VM_ThrowTypeError(inner, value);
        Counted* counted = temp.counted;
        if (--counted->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_1421768b0*>(counted));
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3setLocalName

// @f4 0x1421799a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3setLocalName {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode() throw();
    char pad[0x18];
    int RefCount;       // 0x18
};

namespace AS3 {

class Value;

class VM
{
public:
    enum ErrorID { eXMLOnlyWorksWithOneItemLists = 0x43e };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { ASStringNode* node = Message; if (--node->RefCount == 0) node->ReleaseNode(); }
        ErrorID Id;                 // 0x00
        ASStringNode* Message;      // 0x08
    };

    void ThrowUninitializedError(const Error& err) throw();
};

struct VMHolder
{
    char pad[0x80];
    VM* vm;                         // 0x80
};

namespace Instances {
namespace fl {

class XML;

class Object
{
public:
    char pad00[0x28];
    VMHolder* pTraits;              // 0x28
    VM& GetVM() { return *pTraits->vm; }
    char pad30[0x40 - 0x30];
};

class XML : public Object
{
public:
    void AS3setLocalName(const Value& result, const Value& name) throw();
};

struct XMLPtr { XML* pObject; };

class XMLList : public Object
{
public:
    void AS3setLocalName(const Value& result, const Value& name);

    char pad40[0x58 - 0x40];
    XMLPtr* ListData;               // 0x58
    uint64_t ListSize;              // 0x60
};

// src: PC_PDB_2019 0x1421799a0
void XMLList::AS3setLocalName(const Value& result, const Value& name)
{
    if (ListSize != 1) {
        VM& vm = GetVM();
        vm.ThrowUninitializedError(VM::Error(VM::eXMLOnlyWorksWithOneItemLists, vm));
        return;
    }
    ListData[0].pObject->AS3setLocalName(result, name);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3setLocalName

// @f4 0x142179a10
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setMilliseconds {
int Scaleform_GFx_AS3_Instances_fl_Date_GetLocalTZA(void* context, void* item, uint32_t index, void* data);
void Scaleform_GFx_AS3_Instances_fl_Date_applyTimeArgs(void* context, void* item, uint32_t index, void* data, int kind, double value);

void Scaleform_GFx_AS3_Instances_fl_Date_AS3setMilliseconds(void* context, void* item, uint32_t index, void* data)
{
    int result = Scaleform_GFx_AS3_Instances_fl_Date_GetLocalTZA(context, item, index, data);
    Scaleform_GFx_AS3_Instances_fl_Date_applyTimeArgs(context, item, index, data, 3, (double)result);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setMilliseconds

// @f4 0x142179a80
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setMinutes {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

namespace Instances { namespace fl {

class Date
{
public:
    enum TimeEntry
    {
        minute = 1
    };

    int GetLocalTZA(void) const;
    void applyTimeArgs(Value& result, unsigned int count, Value const* const args, TimeEntry entry, double offset);
    void AS3setMinutes(Value& result, unsigned int count, Value const* const args);
};

} } } } }

void Scaleform::GFx::AS3::Instances::fl::Date::AS3setMinutes(Value& result, unsigned int count, Value const* const args)
{
    int localTZA = GetLocalTZA();
    applyTimeArgs(result, count, args, minute, (double)localTZA);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setMinutes

// @f4 0x142179af0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setMonth {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

namespace Instances { namespace fl {

class Object
{
public:
    char pad[0x40];
};

class Date : public Object
{
public:
    enum DateEntry
    {
        deYear,
        deMonth,
        deDate
    };

    void AS3setMonth(Value& result, unsigned int argc, const Value* const argv);
    int GetLocalTZA() const;
    void applyDateArgs(Value& result, unsigned int argc, const Value* const argv, DateEntry de, double tza);

    int LocalTZA;
    bool UseDST;
    double TimeValue;
};

// src: PC_PDB_2019 0x142179af0
void Date::AS3setMonth(Value& result, unsigned int argc, const Value* const argv)
{
    applyDateArgs(result, argc, argv, deMonth, GetLocalTZA());
}

} }

} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setMonth

// @f4 0x142179d20
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3setName_Scaleform_GFx_AS3_Value {
extern uint64_t Scaleform_GFx_AS3_Value_GetUndefined(void);
extern void Scaleform_GFx_AS3_Instances_fl_XML_AS3setName_Scaleform_GFx_AS3_Value_Scaleform_GFx_AS3_Value(uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_Instances_fl_XML_AS3setName_Scaleform_GFx_AS3_Value(uint64_t argument1,uint64_t argument2)
{
  uint64_t value1;

  value1 = Scaleform_GFx_AS3_Value_GetUndefined();
  Scaleform_GFx_AS3_Instances_fl_XML_AS3setName_Scaleform_GFx_AS3_Value_Scaleform_GFx_AS3_Value((uint64_t)(argument1), (uint64_t)(value1), (uint64_t)(argument2));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3setName_Scaleform_GFx_AS3_Value

// @f4 0x142179d50
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3setName {
// src: PC_PDB_2019 0x142179d50 (Instances::fl::XMLList::AS3<method>, forwarding to the single child's XML method)
// XMLList forwarder: with exactly one child, forward the call to that child; otherwise throw the
// "uninitialized" error. The error's message string is released when the error goes out of scope.
void Scaleform_GFx_AS3_Instances_fl_XML_AS3setName_Scaleform_GFx_AS3_Value_Scaleform_GFx_AS3_Value(void *child, void *first, void *second) throw();
namespace Scaleform { namespace GFx {
class ASStringNode {
public:
    void ReleaseNode() throw();
    char header[0x18];
    int RefCount;
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eUninitializedError = 0x43e };
    class Error {
    public:
        Error(ErrorID id, VM &vm) throw();
        ~Error() throw()
        {
            ASStringNode *node = message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        void *header;
        ASStringNode *message;
    };
    void ThrowUninitializedError(const Error &error) throw();
};
} } }
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

struct XMLListHolder { char pad[0x80]; VM *vm; };
struct XMLList {
    char pad0[0x28];
    XMLListHolder *holder;
    char pad1[0x28];
    void **children;
    unsigned long long count;
};

void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3setName(XMLList *self, void *first, void *second)
{
    if (self->count != 1) {
        VM *vm = self->holder->vm;
        vm->ThrowUninitializedError(VM::Error(VM::eUninitializedError, *vm));
    } else {
        Scaleform_GFx_AS3_Instances_fl_XML_AS3setName_Scaleform_GFx_AS3_Value_Scaleform_GFx_AS3_Value(*self->children, first, second);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3setName

// @f4 0x142179eb0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3setNamespace {
// src: PC_PDB_2019 0x142179eb0 (Instances::fl::XMLList::AS3<method>, forwarding to the single child's XML method)
// XMLList forwarder: with exactly one child, forward the call to that child; otherwise throw the
// "uninitialized" error. The error's message string is released when the error goes out of scope.
void Scaleform_GFx_AS3_Instances_fl_XML_AS3setNamespace(void *child, void *first, void *second) throw();
namespace Scaleform { namespace GFx {
class ASStringNode {
public:
    void ReleaseNode() throw();
    char header[0x18];
    int RefCount;
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eUninitializedError = 0x43e };
    class Error {
    public:
        Error(ErrorID id, VM &vm) throw();
        ~Error() throw()
        {
            ASStringNode *node = message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        void *header;
        ASStringNode *message;
    };
    void ThrowUninitializedError(const Error &error) throw();
};
} } }
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

struct XMLListHolder { char pad[0x80]; VM *vm; };
struct XMLList {
    char pad0[0x28];
    XMLListHolder *holder;
    char pad1[0x28];
    void **children;
    unsigned long long count;
};

void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3setNamespace(XMLList *self, void *first, void *second)
{
    if (self->count != 1) {
        VM *vm = self->holder->vm;
        vm->ThrowUninitializedError(VM::Error(VM::eUninitializedError, *vm));
    } else {
        Scaleform_GFx_AS3_Instances_fl_XML_AS3setNamespace(*self->children, first, second);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3setNamespace

// @f4 0x142179f20
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setSeconds {
// src: PC_PDB_2019 0x142179f20
namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

namespace Instances { namespace fl {
class Date
{
public:
    enum TimeEntry { V0, V1, V2 };
    void AS3setSeconds(Value& result, unsigned int argc, const Value* const argv);
    int GetLocalTZA() const;
    void applyTimeArgs(Value& result, unsigned int argc, const Value* const argv, TimeEntry te, double tza);
};

void Date::AS3setSeconds(Value& result, unsigned int argc, const Value* const argv)
{
    applyTimeArgs(result, argc, argv, V2, GetLocalTZA());
}
} }

} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setSeconds

// @f4 0x14217a440
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setTime {
extern "C" double Scaleform_GFx_NumberUtil_NaN();

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class Date {
public:
    char pad0[64];
    int LocalTZA;
    bool UseDST;
    double TimeValue;

    void AS3setTime(double& result, double millisecond);
};

static inline double TimeClip(double t) {
    union {
        double d;
        unsigned __int64 u;
    } u;
    u.d = t;
    if ((u.u & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL || fabs(t) > 8.64e15) {
        return Scaleform_GFx_NumberUtil_NaN();
    }
    return t > 0.0 ? floor(t) : ceil(t);
}

// src: PC_PDB_2019 0x14217a440
void Date::AS3setTime(double& result, double millisecond) {
    TimeValue = TimeClip(millisecond);
    UseDST = false;
    result = TimeValue;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setTime

// @f4 0x14217a4c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setUTCDate {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

class Date {
public:
    enum DateEntry {
        DATE_ENTRY_DATE = 2
    };
    void applyDateArgs(Value& result, unsigned int count, Value const* const args, DateEntry entry, double value);
};

} } } } }

void Scaleform_GFx_AS3_Instances_fl_Date_AS3setUTCDate(Scaleform::GFx::AS3::Instances::fl::Date* object, Scaleform::GFx::AS3::Value& result, unsigned int count, Scaleform::GFx::AS3::Value const* const args)
{
    object->applyDateArgs(result, count, args, Scaleform::GFx::AS3::Instances::fl::Date::DATE_ENTRY_DATE, 0.0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setUTCDate

// @f4 0x14217a4e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setUTCFullYear {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

namespace Instances { namespace fl {

class Date {
public:
    enum DateEntry {
        DateEntryUnknown000 = 0
    };

    void applyDateArgs(Value& value, uint32_t count, Value const* const args, DateEntry entry, double seconds);
};

} } } } }

void Scaleform_GFx_AS3_Instances_fl_Date_AS3setUTCFullYear(Scaleform::GFx::AS3::Instances::fl::Date* object, Scaleform::GFx::AS3::Value& value, uint32_t count, Scaleform::GFx::AS3::Value const* const args)
{
    object->applyDateArgs(value, count, args, Scaleform::GFx::AS3::Instances::fl::Date::DateEntryUnknown000, 0.0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setUTCFullYear

// @f4 0x14217a500
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setUTCHours {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class Value
{
};

// The AS3 Date class; the argument appliers do the work.
class Date
{
public:
    void AS3setUTCHours(Value& result, unsigned int argc, Value const* argv);

private:
    void Scaleform_GFx_AS3_Instances_fl_Date_applyTimeArgs(Value& result, unsigned int argc, Value const* argv, int entry, double value);
};

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14217a500
void Scaleform::GFx::AS3::Instances::fl::Date::AS3setUTCHours(
    Scaleform::GFx::AS3::Instances::fl::Value& result, unsigned int argc, Scaleform::GFx::AS3::Instances::fl::Value const* argv)
{
    Scaleform_GFx_AS3_Instances_fl_Date_applyTimeArgs(result, argc, argv, 0, 0.0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setUTCHours

// @f4 0x14217a520
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setUTCMilliseconds {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class Value
{
};

// The AS3 Date class; the argument appliers do the work.
class Date
{
public:
    void AS3setUTCMilliseconds(Value& result, unsigned int argc, Value const* argv);

private:
    void Scaleform_GFx_AS3_Instances_fl_Date_applyTimeArgs(Value& result, unsigned int argc, Value const* argv, int entry, double value);
};

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14217a520
void Scaleform::GFx::AS3::Instances::fl::Date::AS3setUTCMilliseconds(
    Scaleform::GFx::AS3::Instances::fl::Value& result, unsigned int argc, Scaleform::GFx::AS3::Instances::fl::Value const* argv)
{
    Scaleform_GFx_AS3_Instances_fl_Date_applyTimeArgs(result, argc, argv, 3, 0.0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setUTCMilliseconds

// @f4 0x14217a540
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setUTCMinutes {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
namespace Instances {
namespace fl {
class Date {
public:
    enum TimeEntry {
        unknown1 = 1
    };
    void applyTimeArgs(class Value& value, unsigned int count, class Value const* const source, enum TimeEntry entry, double seconds);
};
}
}
}
}
}

void Scaleform_GFx_AS3_Instances_fl_Date_AS3setUTCMinutes(Scaleform::GFx::AS3::Instances::fl::Date* object, Scaleform::GFx::AS3::Value& value, unsigned int count, Scaleform::GFx::AS3::Value const* const source)
{
    object->applyTimeArgs(value, count, source, Scaleform::GFx::AS3::Instances::fl::Date::unknown1, 0.0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setUTCMinutes

// @f4 0x14217a560
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setUTCMonth {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class Value
{
};

// The AS3 Date class; the argument appliers do the work.
class Date
{
public:
    void AS3setUTCMonth(Value& result, unsigned int argc, Value const* argv);

private:
    void applyDateArgs(Value& result, unsigned int argc, Value const* argv, int entry, double value);
};

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14217a560
void Scaleform::GFx::AS3::Instances::fl::Date::AS3setUTCMonth(
    Scaleform::GFx::AS3::Instances::fl::Value& result, unsigned int argc, Scaleform::GFx::AS3::Instances::fl::Value const* argv)
{
    applyDateArgs(result, argc, argv, 1, 0.0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setUTCMonth

// @f4 0x14217a580
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setUTCSeconds {
// src: PC_PDB_2019 0x14217a580

void Scaleform_GFx_AS3_Instances_fl_Date_applyTimeArgs(void* apThis, void* apResult, unsigned int auiArgCount, const void* apArgs, int aiTimeEntry, double aValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

class Date
{
public:
    void AS3setUTCSeconds(void* apResult, unsigned int auiArgCount, const void* apArgs);
};

void Date::AS3setUTCSeconds(void* apResult, unsigned int auiArgCount, const void* apArgs)
{
    Scaleform_GFx_AS3_Instances_fl_Date_applyTimeArgs(this, apResult, auiArgCount, apArgs, 2, 0.0);
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3setUTCSeconds

// @f4 0x14217a880
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_AS3shift {
// Scaleform GFx AS3 array support. The shared headers do not declare these GFx classes yet, so the
// members this function touches are declared here.

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

// Frees the object kept alive by a strong reference (not bound by a name in the shared symbols).
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

// An AS3 value: the type tag and the value flags share Flags, the payload follows it.
class Value
{
public:
    // The value's type, in the low five bits of Flags.
    enum Type
    {
        T_Undefined = 0,
        T_Class = 9                 // the last type that does not own a reference
    };

    enum
    {
        TypeMask = 0x1f,
        WeakRefShift = 9            // the value holds a weak reference to an object
    };

    // Drops the value it holds and leaves it undefined.
    void SetUndefined()
    {
        Release();
        Flags &= ~TypeMask;
    }

    void Assign(const Value& other);

    Type GetType() const { return (Type)(Flags & TypeMask); }

    // True when the value refers to its object weakly.
    bool IsWeakRef() const { return bool((Flags >> WeakRefShift) & 1); }

    uint32_t Flags;                 // 0x00 the type and the flags
    void*    Bonus;                 // 0x08
    uint64_t value[2];              // 0x10

private:
    // Drops the reference an object type holds.
    void Release()
    {
        if (GetType() > T_Class)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    void ReleaseWeakRef();
};

namespace Impl {

class ValueArray;

// Removes one element of a value array (bound to the original address by its placeholder name).
void Scaleform_ArrayBase_RemoveAt_AS3_Obj_All_3(ValueArray* array, uint64_t index);

// The dense element storage of a sparse array: the heap block, its element count and its capacity.
class ValueArray
{
public:
    uint64_t GetSize() const { return Size; }

    Scaleform::GFx::AS3::Value* pData;  // 0x00
    uint64_t Size;                      // 0x08
    uint64_t Capacity;                  // 0x10
};

// The storage an AS3 array instance keeps its elements in: a count, the hash table for the sparse
// indexes and the array of the values themselves.
class SparseArray
{
public:
    uint64_t GetSize() const { return Size; }
    const Scaleform::GFx::AS3::Value& At(uint64_t index) const;

    void RemoveAt(uint64_t index)
    {
        if (Size != 0)
        {
            if (index < Values.GetSize())
                Scaleform_ArrayBase_RemoveAt_AS3_Obj_All_3(&Values, index);
            CutHash(index, 1, 0);
            Optimize();
            Size--;
        }
    }

private:
    void CutHash(uint64_t index, uint64_t count, SparseArray* pArray);
    void Optimize();

    uint64_t  Size;                     // 0x00 the number of elements
    uint8_t   HashStorage[0x30];        // 0x08 the hash table of the sparse indexes
    ValueArray Values;                  // 0x38 the dense elements
};

} // namespace Impl

namespace Instances {
namespace fl {

// The base of every AS3 object; only its size matters to the array, whose storage follows it.
class Object
{
public:
    uint8_t InstanceStorage[0x40];
};

// An AS3 Array instance and the storage of its elements.
class Array : public Object
{
public:
    void AS3shift(Scaleform::GFx::AS3::Value& result);

private:
    Scaleform::GFx::AS3::Impl::SparseArray SA;   // 0x40
};

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// Removes and returns the first element of the array, or returns undefined when the array is empty.
// src: PC_PDB_2019 0x14217a880
void Scaleform::GFx::AS3::Instances::fl::Array::AS3shift(Scaleform::GFx::AS3::Value& result)
{
    if (SA.GetSize() == 0)
    {
        result.SetUndefined();
        return;
    }

    result.Assign(SA.At(0));
    SA.RemoveAt(0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_AS3shift

// @f4 0x14217c800
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_AS3splice {
// src: PC_PDB_2019 0x14217c800
namespace Scaleform {
namespace GFx {
namespace AS3 {

typedef long SInt32;
typedef unsigned long UInt32;
typedef size_t UPInt;

namespace Alg {
template <class T>
inline T Max(T a, T b) { return (a > b) ? a : b; }
template <class T>
inline T Min(T a, T b) { return (a < b) ? a : b; }
} // namespace Alg

class Object;

class CheckResult {
public:
    CheckResult(bool v) : Result(v) {}
    operator bool() const { return Result; }

    bool Result;
};

class Value {
public:
    CheckResult Convert2Int32(SInt32& result) const;
    CheckResult Convert2UInt32(UInt32& result) const;
    void Pick(Object* v);

    unsigned long Flags;
    void* Bonus;
    void* value[2];
};

class Traits {
public:
    void* Alloc() const;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {};
}

class Object {
public:
    void* vtable;
    uint8_t gcData[0x20];
    InstanceTraits::Traits* pTraits;
    uint8_t objectData[0x10];

    InstanceTraits::Traits& GetInstanceTraits() const { return *pTraits; }
};

namespace Impl {
class SparseArray {
public:
    void CutMultipleAt(UPInt ind, UPInt num, SparseArray* retArr);
    void Insert(UPInt pos, unsigned num, const Value* vals);

    UPInt Length;
};
}

namespace Instances {
namespace fl {

class Array : public Object {
public:
    void AS3splice(Value& result, unsigned argc, const Value* const argv) throw();

protected:
    Array(InstanceTraits::Traits& t);

public:
    Impl::SparseArray SA;
};

// Array.splice(): removes deleteCount elements at startIndex (returned as a new array) and inserts the
// remaining arguments there.
void Array::AS3splice(Value& result, unsigned argc, const Value* const argv) throw()
{
    SInt32 startIndex = 0;
    if (argc != 0) {
        if (!argv[0].Convert2Int32(startIndex))
            return;
        if (startIndex < 0)
            startIndex += static_cast<SInt32>(SA.Length);
    }
    startIndex = Alg::Max<SInt32>(0, startIndex);

    UInt32 deleteCount = static_cast<UInt32>(SA.Length);
    if (argc > 1) {
        if (!argv[1].Convert2UInt32(deleteCount))
            return;
    } else {
        deleteCount -= startIndex;
    }

    InstanceTraits::Traits& itr = GetInstanceTraits();
    Array* deleted = new (itr.Alloc()) Array(itr);
    result.Pick(deleted);
    UPInt num = static_cast<UPInt>(deleteCount);
    UPInt ind = static_cast<UPInt>(startIndex);
    SA.CutMultipleAt(ind, num, deleted ? &deleted->SA : 0);

    if (argc > 2) {
        UPInt size = SA.Length;
        startIndex = Alg::Min<SInt32>(static_cast<SInt32>(size), startIndex);
        SA.Insert(startIndex, argc - 2, argv + 2);
    }
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_AS3splice

// @f4 0x14217d460
namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_AS3test {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0;
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20;
};

void __declspec(noalias) Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void __declspec(noalias) Scaleform_GFx_AS3_Instances_fl_RegExp_AS3exec_AS3_Obj_All(void*, void*);

void Scaleform_GFx_AS3_Instances_fl_RegExp_AS3test(void* apArg1, Object* apArg2)
{
    Object2* pobj = 0;
    Scaleform_GFx_AS3_Instances_fl_RegExp_AS3exec_AS3_Obj_All(apArg1, &pobj);
    apArg2->m0 = (pobj != 0);
    if (pobj == 0)
        return;
    if ((((unsigned __int64)pobj) & 1) != 0)
        return;
    if ((pobj->m20 & 0x3fffff) == 0)
        return;
    pobj->m20 = pobj->m20 - 1;
    return Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(pobj);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_AS3test

// @f4 0x14217d4c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3text_void {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_XML_AS3text_AS3_Obj_All(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_XML_AS3text_void(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_XML_AS3text_AS3_Obj_All(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3text_void

// @f4 0x14217d4e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3text_AS3_Obj_All {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36(Object6*, int, int);
    uint8_t pad8[0x20];
    Object2* m28;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x38];
    Object4* m38;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual Object5* vf12(void*, void*);
};

struct Object5
{
    uint8_t pad0[0xc8];
    void* mc8;
};

struct Object6
{
    void* m0;
    uint8_t pad8[0x38];
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
};

struct Object7
{
    Object8* m0;
};

struct Object8
{
    uint8_t pad0[0x20];
    int m20;
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_XMLList_vftable[];
void Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void*, void*);
void* Scaleform_GFx_AS3_Traits_Alloc(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

void Scaleform_GFx_AS3_Instances_fl_XML_AS3text_AS3_Obj_All(Object* apArg1, Object7* apArg2)
{
    Object5* result = (Object5*)(apArg1->m28->m80->m38->vf12(apArg2, apArg1->m28->m80));
    void* value2 = result->mc8;
    Object6* result2;
    Object6* created = (Object6*)Scaleform_GFx_AS3_Traits_Alloc(value2);
    if (created != 0)
    {
        Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(created, value2);
        created->m0 = Scaleform_GFx_AS3_Instances_fl_XMLList_vftable;
        created->m40 = 0;
        created->m48 = 0;
        created->m50 = 0;
        created->m58 = 0;
        created->m60 = 0;
        created->m68 = 0;
        result2 = created;
    }
    else
    {
        result2 = created;
    }
    if ((void*)result2 != (void*)apArg2->m0)
    {
        if (apArg2->m0 != 0)
        {
            if ((((unsigned __int64)apArg2->m0) & 1) != 0)
            {
                apArg2->m0 = (Object8*)((uint8_t*)apArg2->m0 - 1);
            }
            else
            {
                if ((apArg2->m0->m20 & 0x3fffff) != 0)
                {
                    void* value7 = apArg2->m0;
                    apArg2->m0->m20 = apArg2->m0->m20 - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value7);
                }
            }
        }
        apArg2->m0 = (Object8*)result2;
    }
    apArg1->vf36(result2, 0 + 2, 0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3text_AS3_Obj_All

// @f4 0x14217dc40
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3toLocaleDateString {
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Instances_fl_Date_AS3toDateString();

void Scaleform_GFx_AS3_Instances_fl_Date_AS3toLocaleDateString(void)
{
    Scaleform_GFx_AS3_Instances_fl_Date_AS3toDateString();
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3toLocaleDateString

// @f4 0x14217dcd0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3toLocaleString {
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Instances_fl_Date_AS3toString();

void Scaleform_GFx_AS3_Instances_fl_Date_AS3toLocaleString(void)
{
    Scaleform_GFx_AS3_Instances_fl_Date_AS3toString();
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3toLocaleString

// @f4 0x14217dce0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Number_AS3toLocaleString {
void Scaleform_GFx_AS3_InstanceTraits_fl_Number_AS3toString();

void Scaleform_GFx_AS3_InstanceTraits_fl_Number_AS3toLocaleString(void)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Number_AS3toString();
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Number_AS3toLocaleString

// @f4 0x14217dcf0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3toLocaleTimeString {
void Scaleform_GFx_AS3_Instances_fl_Date_AS3toTimeString();

void Scaleform_GFx_AS3_Instances_fl_Date_AS3toLocaleTimeString(void)
{
    Scaleform_GFx_AS3_Instances_fl_Date_AS3toTimeString();
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3toLocaleTimeString

// @f4 0x14217dd80
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_String_AS3toLowerCase {
namespace Scaleform {
namespace GFx {

struct ASStringNode {

    unsigned char reserved[0x18];
    unsigned int RefCount;
    void ReleaseNode();
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASString {
public:
    ASStringNode* pNode;
};

class ASConstString : public ASString {
public:
    ASStringNode* ToLowerNode() const;
};

class ASStringManager {
public:
    unsigned char reserved[0x40];
    ASStringNode EmptyNode;
};

class StringManager {
public:
    unsigned char reserved[0x208];
    ASStringManager* pManager;
};

namespace AS3 {

class CheckResult {
public:
    unsigned char flag;
    operator bool() const { return flag != 0; }
};

class Value {
public:
    unsigned long Flags;
    unsigned char Bonus[8];
    union {
        void* pObject;
        unsigned char bytes[16];
    } value;
    CheckResult Convert2String(ASString&) const;
    void Assign(const ASString&);
};

class VM {
public:
    unsigned char reserved0[0x10];
    StringManager& StringManagerRef;
    unsigned char reserved1[0x1f0];
};

class ThunkInfo {
public:
    unsigned char reserved[48];
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x14217dd80
void Scaleform_GFx_AS3_InstanceTraits_fl_String_AS3toLowerCase(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                   unsigned int argc, const Value* argv)
{
    ASConstString thisStr;
    thisStr.pNode = &vm.StringManagerRef.pManager->EmptyNode;
    ++thisStr.pNode->RefCount;

    if (_this.Convert2String(thisStr)) {
        ASString lowered;
        lowered.pNode = thisStr.ToLowerNode();
        ++lowered.pNode->RefCount;
        result.Assign(lowered);
        lowered.pNode->Release();
    }
    thisStr.pNode->Release();
    (void)ti;
    (void)argc;
    (void)argv;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_String_AS3toLowerCase

// @f4 0x14217e320
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_AS3toString {
// src: PC_PDB_2019 0x14217e320
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount; // 0x18
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;
namespace Instances { namespace fl {
class Namespace
{
public:
    const ASString& GetUri() const { return Uri; }
    char pad[0x38];
    ASString Uri; // 0x38
};
} }

class Value
{
public:
    enum KindType { kNamespace = 11 };
    KindType GetKind() const { return (KindType)(Flags & 0x1f); }
    Instances::fl::Namespace& AsNamespace() const { return *pNamespace; }
    void Assign(const ASString& v);
    unsigned int Flags;
    unsigned int pad04;
    void* Bonus;
    Instances::fl::Namespace* pNamespace; // 0x10
    void* pad18;
};

class VM
{
public:
    enum ErrorID { eInvalidArgumentError = 1004 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e) throw();
};

namespace InstanceTraits { namespace fl {
class Namespace
{
public:
    static void AS3toString(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
};

void Namespace::AS3toString(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
{
    if (_this.GetKind() != Value::kNamespace)
    {
        vm.ThrowUninitializedError(VM::Error(VM::eInvalidArgumentError, vm));
        return;
    }
    result.Assign(_this.AsNamespace().GetUri());
}
} }

} } }
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_AS3toString

// @f4 0x14217e580
namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_AS3toString {
// src: PC_PDB_2019 0x14217e580

struct Map;
struct Value;

void Scaleform_GFx_ASStringNode_ReleaseNode(Value* value);
Value* Scaleform_GFx_ASStringManager_CreateStringNode_char_u_int64(Map* map, uint32_t* key, uint64_t handle);
void Scaleform_GFx_ASString_Append_char_u_int64(Value** target, const void* tag, uint32_t mode);
void Scaleform_GFx_ASString_Append_Scaleform_GFx_ASString(Value** target, const Value* source);

struct Manager {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void Release(void* object);
};

extern Manager* Scaleform_Memory_pGlobalHeap;

struct TaggedHandle {
    uint64_t handle;
    long refCount;
    uint32_t keyData;
};

static inline TaggedHandle* Untag(uint64_t tagged)
{
    return reinterpret_cast<TaggedHandle*>(tagged & ~3ull);
}

static inline void ReleaseHandle(uint64_t tagged)
{
    TaggedHandle* handle = Untag(tagged);
    if (_InterlockedDecrement(&handle->refCount) == 0)
        Scaleform_Memory_pGlobalHeap->Release(handle);
}

struct Value {
    void* data;
    Map* map;
    uint8_t unk10[8];
    uint32_t refCount;
    uint8_t pad1c[4];
    uint32_t flag;
};

static inline void ReleaseValue(Value* value)
{
    if (--value->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(value);
}

struct Holder {
    uint64_t handle;
};

Holder* Scaleform_String_ctor_char_u_int64(Holder* result, const void* data, uint32_t size);
Holder* Scaleform_String_ctor_char(Holder* result, const void* tag);
void Scaleform_String_operator_add_Scaleform_String(Holder* first, Holder* result, Holder* second);

extern uint8_t string_2483;
extern uint8_t string_1638;

struct ChoiceOwner {
    uint8_t unk00[0x38];
    Value* value;
};

struct Source {
    uint8_t unk00[0x40];
    Value* base;
    ChoiceOwner* choice;
};

void Scaleform_GFx_AS3_Instances_fl_QName_AS3toString(Source* source, Value** out)
{
    ChoiceOwner* choice = source->choice;
    if (choice == 0)
    {
        Value* base = source->base;
        void* baseData = base->data;
        uint32_t baseFlag = base->flag;
        Holder holder58;
        Holder* h58 = Scaleform_String_ctor_char_u_int64(&holder58, baseData, baseFlag);
        Holder holder50;
        Holder* h50 = Scaleform_String_ctor_char(&holder50, &string_2483);
        Holder holder40;
        Scaleform_String_operator_add_Scaleform_String(h50, &holder40, h58);

        ReleaseHandle(holder50.handle);
        ReleaseHandle(holder58.handle);

        TaggedHandle* key = Untag(holder40.handle);
        uint32_t* keyPtr = &key->keyData;
        uint64_t keyHandle = *(uint64_t*)((char*)keyPtr - 0xc) & 0x7fffffffffffffffull;
        Map* targetMap = (*out)->map;
        Value* found = Scaleform_GFx_ASStringManager_CreateStringNode_char_u_int64(targetMap, keyPtr, keyHandle);
        ++found->refCount;
        ReleaseValue(*out);
        *out = found;
        ReleaseHandle(holder40.handle);
        return;
    }

    Value* selected = choice->value;
    if (selected->flag == 0)
    {
        Value* base = source->base;
        ++base->refCount;
        ReleaseValue(*out);
        *out = base;
        return;
    }

    ++selected->refCount;
    ReleaseValue(*out);
    *out = selected;
    Scaleform_GFx_ASString_Append_char_u_int64(out, &string_1638, 2);
    Scaleform_GFx_ASString_Append_Scaleform_GFx_ASString(out, (const Value *)(&source->base));
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_AS3toString

// @f4 0x14217e740
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3toString {
struct RefCounted;

struct LocalData {
    char* first;
    void* second;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct RefObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct Holder {
    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020;
    uint64_t unk028; uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t unk048;
    uint64_t unk050; uint64_t unk058; uint64_t unk060; uint64_t unk068; uint64_t unk070;
    uint64_t unk078; uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0a0; uint64_t unk0a8; uint64_t unk0b0; uint64_t unk0b8; uint64_t unk0c0;
    uint64_t unk0c8; uint64_t unk0d0; uint64_t unk0d8; uint64_t unk0e0; uint64_t unk0e8;
    uint64_t unk0f0; uint64_t unk0f8; uint64_t unk100; uint64_t unk108; uint64_t unk110;
    uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138;
    uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160;
    uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188;
    uint64_t unk190; uint64_t unk198; uint64_t unk1a0; uint64_t unk1a8; uint64_t unk1b0;
    uint64_t unk1b8; uint64_t unk1c0; uint64_t unk1c8; uint64_t unk1d0; uint64_t unk1d8;
    uint64_t unk1e0; uint64_t unk1e8; uint64_t unk1f0; uint64_t unk1f8; uint64_t unk200;
    void* unk208;
};

struct SubObject {
    uint64_t unk00;
    uint64_t unk08;
    Holder* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

struct Intermediate {
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    SubObject* unk80;
};

class Context {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0(LocalData* data, int mode);

    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    Intermediate* field28;
};

extern char string_2[];

void Scaleform_StringBuffer_ctor_Scaleform_MemoryHeap(LocalData* data, void* source);
void Scaleform_StringBuffer_dtor(LocalData* data);
RefObject* Scaleform_GFx_ASStringManager_CreateStringNode_char_u_int64(void* factory, char* name, void* tag);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted*);

static inline void ReleaseRef_14217e740(RefObject* object)
{
    if (--object->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted*)object);
}

void Scaleform_GFx_AS3_Instances_fl_XML_AS3toString(Context* context, RefObject** outSlot)
{
    Intermediate* intermediate = context->field28;
    SubObject* sub = intermediate->unk80;

    LocalData local;
    Scaleform_StringBuffer_ctor_Scaleform_MemoryHeap(&local, sub->unk30);
    context->unkc0(&local, 0);

    char* name = local.first ? local.first : string_2;
    void* tag = local.second;
    void* factory = sub->unk10->unk208;

    RefObject* result = Scaleform_GFx_ASStringManager_CreateStringNode_char_u_int64(factory, name, tag);
    result->refCount += 2;

    ReleaseRef_14217e740(*outSlot);
    *outSlot = result;
    ReleaseRef_14217e740(result);

    Scaleform_StringBuffer_dtor(&local);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3toString

// @f4 0x14217edb0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_String_AS3toUpperCase {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ASStringNode
{
    char  pad[0x18];
    int   RefCount;
    char  tail[0x28];
    void  Scaleform_GFx_ASStringNode_ReleaseNode();
};

struct ASString
{
    ASStringNode* pNode;
};

struct CheckResult
{
    char Status;
};

struct Value
{
    char data[0x20];
};

struct StringManager
{
    char  pad[0x208];
    char* strBase;
};

struct VM
{
    char           pad[0x10];
    StringManager* sm;
    char           tail[0x2d0];
};

union TempSlot
{
    CheckResult   check;
    ASStringNode* node;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx::AS3;

extern "C" {
CheckResult*  Scaleform_GFx_AS3_Value_Convert2String_Scaleform_GFx_ASString(const Value* self, CheckResult* out, ASString* str);
ASStringNode* Scaleform_GFx_ASConstString_ToUpperNode(ASString* str);
void          Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_ASString(Value* self, ASStringNode** str);
}

void Scaleform_GFx_AS3_InstanceTraits_fl_String_AS3toUpperCase(void* ti, VM& vm, const Value& self, Value& result,
                    unsigned int argc, const Value* argv)
{
    TempSlot slot;
    ASString thisStr;

    thisStr.pNode = reinterpret_cast<ASStringNode*>(vm.sm->strBase + 0x40);
    ++thisStr.pNode->RefCount;

    CheckResult* cr = Scaleform_GFx_AS3_Value_Convert2String_Scaleform_GFx_ASString(&self, &slot.check, &thisStr);
    if (cr->Status != 0)
    {
        slot.node = Scaleform_GFx_ASConstString_ToUpperNode(&thisStr);
        ++slot.node->RefCount;
        Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_ASString(&result, &slot.node);
        ASStringNode* upperNode = slot.node;
        if (--upperNode->RefCount == 0)
            upperNode->Scaleform_GFx_ASStringNode_ReleaseNode();
    }
    ASStringNode* lastNode = thisStr.pNode;
    if (--lastNode->RefCount == 0)
        lastNode->Scaleform_GFx_ASStringNode_ReleaseNode();
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_String_AS3toUpperCase

// @f4 0x14217f340
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_AS3unshift {
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    enum KindType {
        Kind_Undefined = 0,
        Kind_Boolean = 1,
        Kind_SInt = 2,
        Kind_UInt = 3
    };

    struct Extra {
        void* p;
    };

    struct VU {
        union {
            unsigned int UI32;
            void* p[2];
        };
        VU(unsigned int v) : UI32(v) {}
    };

    unsigned int Flags;
    Extra Bonus;
    VU value;

private:
    void ReleaseWeakRef();

public:
    bool IsWeakRef() const throw() {
        return (Flags >> 9) & 1;
    }

    void Release() throw() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    void SetUInt32Unsafe(unsigned int v) throw() {
        Flags = (Flags & ~0x1F) | Kind_UInt;
        value = VU(v);
    }

    void SetUInt32(unsigned int v) throw() {
        Release();
        SetUInt32Unsafe(v);
    }
};

namespace Impl {
class SparseArray {
public:
    unsigned __int64 Size;
    char pad[96];

    unsigned __int64 GetSize() const { return Size; }
    void Insert(unsigned __int64 index, unsigned int count, const Value* values);
};
}

namespace Instances {
namespace fl {

class Object {
public:
    char pad[64];
};

class Array : public Object {
public:
    Impl::SparseArray SA;

    // src: PC_PDB_2019 0x14217f340
    void AS3unshift(Value& result, unsigned int argc, const Value* const argv);
};

// src: PC_PDB_2019 0x14217f340
void Array::AS3unshift(Value& result, unsigned int argc, const Value* const argv) {
    SA.Insert(0, argc, argv);
    result.SetUInt32(static_cast<unsigned int>(SA.GetSize()));
}

} // namespace fl
} // namespace Instances

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_AS3unshift

// @f4 0x14217f410
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3valueOf {
struct Record
{
    unsigned char unknown[0x48];
    unsigned __int64 value;
};

void Scaleform_GFx_AS3_Instances_fl_Date_AS3valueOf(const Record* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3valueOf

// @f4 0x14217f480
namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_AS3valueOf {
// Same code as 0x141654f60 (matched). Original name unknown.

void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_QName_SetPtr(void*, void*);

void Scaleform_GFx_AS3_Instances_fl_QName_AS3valueOf(void* apArg1, void* apArg2)
{
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_QName_SetPtr(apArg2, apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_AS3valueOf

// @f4 0x14217f490
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_String_AS3valueOf {
struct RefCounted_1421768b0;

struct ScrapItem
{
    uint32_t flags;
    uint8_t unk04[28];
};

struct RefCounted_14217f490
{
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct Local
{
    uint64_t unk00;
    RefCounted_14217f490* item;
};

void Scaleform_GFx_AS3_VM_ThrowTypeError(void* collection, void* value);
void* Scaleform_GFx_AS3_VM_Error_ctor(void*,uint32_t,void*);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted_1421768b0*);
void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(void*,void*);

void Scaleform_GFx_AS3_InstanceTraits_fl_String_AS3valueOf(void* unused, void* collection, ScrapItem* item, void* owner)
{
    if ((item->flags & 0x1F) != 0x0A)
    {
        Local local;
        void* value = Scaleform_GFx_AS3_VM_Error_ctor((void*)&local, 0x422, collection);
        Scaleform_GFx_AS3_VM_ThrowTypeError(collection, value);

        RefCounted_14217f490* ref = local.item;
        if (--ref->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted_1421768b0*)ref);
        return;
    }
    return Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(owner, (void*)item);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_String_AS3valueOf

// @f4 0x14217f4f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3valueOf {
// Same code as 0x141654f60 (matched). Original name unknown.

void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML_SetPtr(void*, void*);

void Scaleform_GFx_AS3_Instances_fl_XML_AS3valueOf(void* apArg1, void* apArg2)
{
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML_SetPtr(apArg2, apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AS3valueOf

// @f4 0x14217f500
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3valueOf {
// Same code as 0x141654f60 (matched). Original name unknown.

void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XMLList_SetPtr(void*, void*);

void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3valueOf(void* apArg1, void* apArg2)
{
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XMLList_SetPtr(apArg2, apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3valueOf

// @f4 0x14217f510
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_int_AS3valueOf {
struct RefCounted_1421768b0;

struct Counted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t count;
};

struct Scratch
{
    uint32_t type;
    uint32_t unk04;
    Counted* object;
};

struct SourceValue
{
    int32_t bits;
    uint32_t unk04;
    uint64_t unk08;
    uint32_t data;
};

struct Destination
{
    int32_t bits;
    uint32_t unk04;
    uint64_t unk08;
    Scratch payload;
};
void* Scaleform_GFx_AS3_VM_Error_ctor(void*,uint32_t,void*);
extern void Scaleform_GFx_AS3_VM_ThrowTypeError(void* target, void* result);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted_1421768b0*);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(uint32_t*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(uint32_t*);

void Scaleform_GFx_AS3_InstanceTraits_fl_int_AS3valueOf(void* owner, void* target, SourceValue* source, Destination* destination)
{
    Scratch scratch;
    uint32_t kind = (uint32_t)source->bits & 0x1f;

    if (kind == 2 || kind == 3)
    {
        int bits = destination->bits;
        uint32_t data = source->data;
        if ((bits & 0x1f) > 9)
        {
            if ((uint8_t)((uint32_t)bits >> 9) & 1)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef((uint32_t*)destination);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal((uint32_t*)destination);
        }
        destination->bits &= 0xffffffe2u;
        destination->bits |= 2;
        scratch.type = data;
        destination->payload = scratch;
    }
    else
    {
        void* result = Scaleform_GFx_AS3_VM_Error_ctor((void*)&scratch, 0x3ec, target);
        Scaleform_GFx_AS3_VM_ThrowTypeError(target, result);
        Counted* counted = scratch.object;
        if (--counted->count != 0)
            return;
        Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted_1421768b0*)counted);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_int_AS3valueOf

// @f4 0x14217f5c0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_uint_AS3valueOf {
struct RefCounted_1421768b0;

struct RefCounted_14217f5c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct Local
{
    uint32_t value;
    uint32_t unk04;
    RefCounted_14217f5c0* object;
};

struct Source
{
    int32_t bits;
    uint32_t unk04;
    uint64_t unk08;
    uint32_t value;
};

struct Variant
{
    int32_t bits;
    uint32_t unk04;
    uint64_t unk08;
    Local data;
};
void* Scaleform_GFx_AS3_VM_Error_ctor(void*,uint32_t,void*);
void Scaleform_GFx_AS3_VM_ThrowTypeError(void* arg, void* result);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(uint32_t*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(uint32_t*);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted_1421768b0*);

static inline void Release(Variant* variant, int32_t bits)
{
    if ((bits & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bits >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef((uint32_t*)variant);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal((uint32_t*)variant);
    }
}

void Scaleform_GFx_AS3_InstanceTraits_fl_uint_AS3valueOf(void* context, void* arg, Source* source, Variant* variant)
{
    Local local;
    uint32_t type = source->bits & 0x1f;
    if (type == 2 || type == 3) {
        int32_t bits = variant->bits;
        uint32_t value = source->value;
        Release(variant, bits);
        variant->bits = (variant->bits & ~0x1f) | 3;
        local.value = value;
        variant->data = local;
    } else {
        void* result = Scaleform_GFx_AS3_VM_Error_ctor((void*)&local, 0x3ec, arg);
        Scaleform_GFx_AS3_VM_ThrowTypeError(arg, result);
        RefCounted_14217f5c0* object = local.object;
        if (--object->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted_1421768b0*)object);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_uint_AS3valueOf

// @f4 0x14217f680
namespace ns_Scaleform_Hash_Add_AS3_Obj_All {
namespace Scaleform
{
class String
{
public:
    static unsigned __int64 BernsteinHashFunction(const void* pdataIn, unsigned __int64 size,
                                                  unsigned __int64 seed = 5381);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;

namespace Instances
{
namespace fl
{
struct ConstStringKey
{
    const char* pChar;
};

class ConstStringHashFn;
}
}
}
}

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;
    };

    struct NodeHashF;
    struct NodeAltHashF;

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key, size_t hashValue)
    {
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, unsigned __int64 hashValue);

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;

    template <class CRef>
    void Add(const CRef& key, size_t hashValue)
    {
        BaseType::Add(this, key, hashValue);
    }
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    void Add(const C& key, const U& value);

    Container mHash;
};

typedef GFx::AS3::Instances::fl::ConstStringKey AddKey;
typedef const GFx::AS3::ClassInfo* AddValue;
typedef GFx::AS3::Instances::fl::ConstStringHashFn AddHashF;
typedef AllocatorGH<AddKey, 328> AddAllocator;
typedef HashNode<AddKey, AddValue, AddHashF> AddNode;
typedef HashsetCachedNodeEntry<AddNode, AddNode::NodeHashF> AddEntry;
typedef HashSet<AddNode, AddNode::NodeHashF, AddNode::NodeAltHashF, AddAllocator, AddEntry> AddSet;

// src: PC_PDB_2019 0x14217f680
template <>
void Hash<AddKey, AddValue, AddHashF, AddAllocator, AddNode, AddEntry, AddSet>::Add(
    const AddKey& key, const AddValue& value)
{
    const char* chars = key.pChar;
    AddNode::NodeRef e;
    e.pFirst = &key;
    e.pSecond = &value;
    const size_t length = strlen(chars);
    mHash.Add(e, String::BernsteinHashFunction(chars, length));
}
}
}   // namespace ns_Scaleform_Hash_Add_AS3_Obj_All

// @f4 0x14217f6d0
namespace ns_Scaleform_GFx_AS3_NamespaceArray_Add {
// src: PC_PDB_2019 0x14217f6d0
namespace Scaleform {

class ASStringNode;

namespace GFx {

class ASString
{
public:
    bool operator==(const ASString& rhs) const { return pNode == rhs.pNode; }
    ASStringNode* pNode;
};

namespace AS3 {

class GASRefCountBase
{
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
    }
    void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal() const throw(); // RefCountBaseGC<328>::ReleaseInternal
    char pad00[0x20];
    unsigned int RefCount;       // +0x20
    unsigned int pad24;
};

template <class T> class SPtr
{
public:
    SPtr(T* p) : pObject(p) { if (p) p->AddRef(); }
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr()
    {
        if (pObject && ((unsigned __int64)pObject & 1) == 0)
            pObject->Release();
    }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* pObject;
};

namespace Instances { namespace fl {
class Namespace : public GASRefCountBase
{
public:
    __int64 Kind : 4;            // +0x28
    unsigned __int64 IsInterface : 1;
    void* VMRef;                 // +0x30
    ASString Uri;                // +0x38
};
} }

template <class T> class ArrayDH
{
public:
    void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_2(const void* pheapAddr, unsigned __int64 newSize) throw(); // ArrayDataBase<...>::ResizeNoConstruct
    unsigned __int64 GetSize() const { return Size; }
    T& operator[](unsigned __int64 i) { return Data[i]; }
    void PushBack(const T& val)
    {
        Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_2(pHeap, Size + 1);
        T* p = Data + Size - 1;
        if (p)
            new (p) T(val);
    }
    T* Data;                     // +0x00
    unsigned __int64 Size;       // +0x08
    unsigned __int64 Capacity;   // +0x10
    const void* pHeap;           // +0x18
};

class NamespaceArray
{
public:
    void Add(Instances::fl::Namespace& other, bool checkUnique);
    ArrayDH<SPtr<Instances::fl::Namespace> > Namespaces;
};

void NamespaceArray::Add(Instances::fl::Namespace& other, bool checkUnique)
{
    if (checkUnique)
    {
        for (unsigned __int64 i = 0; i < Namespaces.GetSize(); ++i)
        {
            const Instances::fl::Namespace& ns = *Namespaces[i];
            if (ns.Uri == other.Uri && ns.Kind == other.Kind)
                return;
        }
    }
    Namespaces.PushBack(SPtr<Instances::fl::Namespace>(&other));
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_NamespaceArray_Add

// @f4 0x14217f790
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_AddAttr {
namespace Scaleform {

struct ArrayDefaultPolicy { uint64_t Capacity; };
template<class T, int N> struct AllocatorLH {};

class MemoryHeap
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void* Alloc(size_t size, const void* pAllocInfo);
};

namespace GFx {

struct ASStringNode
{
    char pad00[0x18];
    long RefCount;
};

class ASString
{
public:
    ASStringNode* pNode;
};

namespace AS3 {

class VM
{
public:
    char pad00[0x30];
    MemoryHeap* pMemHeap;           // 0x30
};

namespace Instances { namespace fl { class Namespace; class XML; class XMLAttr; } }
namespace InstanceTraits {
class Traits
{
public:
    char pad00[0x80];
    VM* pVM;                        // 0x80
};
}

namespace Instances { namespace fl { class XMLAttr; } }

template <int N>
class RefCountBaseGC
{
public:
    uint32_t RefCount;
private:
    friend class Instances::fl::XMLAttr;
    void ReleaseInternal() const throw();
};

namespace Instances { namespace fl {

class XMLAttr : public RefCountBaseGC<328>
{
public:
    XMLAttr(InstanceTraits::Traits& t, Namespace& ns, const ASString& n, const ASString& v, XML* parent) throw();
    char pad[0x20 - 4];
    uint32_t refCountFlags;         // 0x20

    void AddRef()
    {
        refCountFlags = (refCountFlags + 1) & 0x8fbfffff;
    }
    void Release()
    {
        uint32_t c = refCountFlags;
        if (c & 0x3FFFFF)
        {
            refCountFlags = c - 1;
            ReleaseInternal();
        }
    }
};

} }

template <class T>
class SPtr
{
public:
    explicit SPtr(T* p) throw() : pObject(p) {}
    SPtr(const SPtr& o) throw() : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() throw()
    {
        if (pObject && !((uintptr_t)pObject & 1))
            pObject->Release();
    }
    T* pObject;
};

}}

template<class T, class A, class P>
class ArrayDataBase : public A
{
public:
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize) throw();
    T* Data;
    unsigned __int64 Size;
    P Policy;

    void PushBack(const T& val) throw()
    {
        ResizeNoConstruct(this, Size + 1);
        ::new (Data + Size - 1) T(val);
    }
};

namespace GFx { namespace AS3 { namespace Instances { namespace fl {

class XML
{
public:
    char pad00[0x28];
    InstanceTraits::Traits* pTraits;        // 0x28
    char pad30[0x40];
    ArrayDataBase<SPtr<XMLAttr>, AllocatorLH<SPtr<XMLAttr>, 2>, ArrayDefaultPolicy> Attrs;   // 0x70
};

class XMLElement : public XML
{
public:
    void AddAttr(Namespace& ns, const ASString& n, const ASString& v);
};

// src: PC_PDB_2019 0x14217f790
void XMLElement::AddAttr(Namespace& ns, const ASString& n, const ASString& v)
{
    InstanceTraits::Traits& traits = *pTraits;
    void* mem = traits.pVM->pMemHeap->Alloc(0x60, 0);
    XMLAttr* raw = mem ? new (mem) XMLAttr(traits, ns, n, v, this) : 0;
    SPtr<XMLAttr> attr(raw);
    Attrs.PushBack(attr);
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_AddAttr

// @f4 0x14217fb20
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_AddFixedSlotValuePair {
// src: PC_PDB_2019 0x14217fb20 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member and method names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, member Capacity; the array of the slot records)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (struct template, the local-heap array allocator; its members are not used here)
    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (struct template, members Data, Size and Policy)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        typedef T ValueType;

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (struct template, base, PushBack)
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& val);
    };

    // src: PDB 1.10.155 (class template, member Data, GetSize, operator[], PushBack)
    template <class Storage>
    class ArrayBase
    {
    public:
        typedef typename Storage::ValueType ValueType;

        unsigned __int64 GetSize() const { return Data.Size; }
        const ValueType& operator[](unsigned __int64 index) const { return Data.Data[index]; }

        void PushBack(const ValueType& val) { Data.PushBack(val); }

    protected:
        Storage Data;
    };

    // src: PDB 1.10.155 (class template, base)
    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (class template, member pV, the constructors, the assignment, the accessors)
    template <class T>
    class Pickable
    {
    public:
        Pickable() : pV(0) {}
        explicit Pickable(T* p) : pV(p) {}

        Pickable& operator=(const Pickable& other)
        {
            pV = other.pV;
            return *this;
        }

        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }
        T& operator*() const { return *pV; }

    private:
        T* pV;
    };

    namespace GFx
    {
        struct ASStringNode;

        // src: PDB 1.10.155 (class, base, member pNode)
        class ASString
        {
        public:
            ASStringNode* pNode;
        };

        namespace AS3
        {
            class Class;
            class Value;
            class VMAbcFile;

            namespace Abc
            {
                struct TraitInfo;
            }

            namespace ClassTraits
            {
                class Traits;
            }

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            // src: PDB 1.10.155 (class, base, member RefCount; the gap holds the state word)
            class GASRefCountBase
            {
            public:
                virtual ~GASRefCountBase();

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, the application domain; the library's class registration is called out of line)
            class VMAppDomain
            {
            public:
                void AddClassTrait(const ASString& name, const Instances::fl::Namespace& ns, ClassTraits::Traits* val);
            };

            // src: PDB 1.10.155 (class, member CurrentDomain, GetCurrentAppDomain); the rest is gaps
            class VM
            {
            public:
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

            private:
                unsigned char unknown000[0x1a0];
                SPtr<VMAppDomain> CurrentDomain;
                unsigned char unknown1a8[0x128];
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, operator<, Get, IsValid)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 ind) : Index(ind) {}

                AbsoluteIndex& operator=(const AbsoluteIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                bool operator<(unsigned __int64 other)
                {
                    return Index < 0 ? true : static_cast<unsigned __int64>(Index) < other;
                }
                unsigned long Get() const { return static_cast<unsigned long>(Index); }
                bool IsValid() const { return Index >= 0; }

            protected:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, the bit fields and members, the enumeration of binding types)
            class SlotInfo
            {
            public:
                enum BindingType
                {
                    BT_Unknown = 0,
                    BT_ValueArray = 1
                };

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                SPtr<const Instances::fl::Namespace> pNs;
                SPtr<const ClassTraits::Traits> CTraits;
                SPtr<VMAbcFile> File;
                const Abc::TraitInfo* TI;
            };

            // src: PDB 1.10.155 (class, members FirstOwnSlotNum, Parent, VArray and Set, the nested Pair, GetSlotInfo, GetSlotInfoNum)
            class Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if (ind < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);

                    return VArray[ind.Get() - FirstOwnSlotNum].Value;
                }

                unsigned __int64 GetSlotInfoNum() const { return FirstOwnSlotNum + VArray.GetSize(); }

            private:
                struct Pair
                {
                    SPtr<ASStringNode> Key;
                    __int64 Prev;
                    SlotInfo Value;
                };

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                void* Set;
            };

            // src: PDB 1.10.155 (class, bases, members FirstOwnSlotInd, FixedValueSlotNumber and pVM, GetVM, AddSlotCPP, AddSlotValueCPP); the rest is gaps
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }

                void AddSlotValueCPP(const ASString& name, Pickable<const Instances::fl::Namespace> ns, const ClassTraits::Traits* tr)
                {
                    AddSlotCPP(name, ns, tr, SlotInfo::BT_ValueArray, AbsoluteIndex(FixedValueSlotNumber++), false);
                }

            protected:
                void AddSlotCPP(const ASString& name, Pickable<const Instances::fl::Namespace> ns, const ClassTraits::Traits* tr, SlotInfo::BindingType dt, AbsoluteIndex offset, bool const_);

            private:
                AbsoluteIndex FirstOwnSlotInd;
                unsigned __int64 FixedValueSlotNumber;
                unsigned char unknown068[0x18];
                VM* pVM;
                unsigned char unknown088[0x40];
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetVM); the members after it are gaps
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() { return *pTraits; }
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (class, base)
            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public Instance
                    {
                    };

                    // src: PDB 1.10.155 (class, base)
                    class GlobalObject : public Object
                    {
                    };

                    // src: PDB 1.10.155 (class, base, member Values, AddFixedSlotValuePair); the rest is gaps
                    class GlobalObjectCPP : public GlobalObject
                    {
                    public:
                        const SlotInfo& AddFixedSlotValuePair(const ASString& prop_name, Pickable<const Namespace> ns, const ClassTraits::Traits* ctr, const Value& v, unsigned __int64& index);

                    private:
                        unsigned char unknown040[0x70];
                        ArrayLH<Value, 2, ArrayDefaultPolicy> Values;
                        unsigned char unknown0c8[0x18];
                    };

                    // The value and the slot of one fixed class slot are added together; the class's traits are registered in the current application domain
                    // src: PC_PDB_2019 0x14217fb20 (function name, parameter names)
                    // written after the Scaleform GFx 4.3 source
                    const SlotInfo& GlobalObjectCPP::AddFixedSlotValuePair(const ASString& prop_name, Pickable<const Namespace> ns, const ClassTraits::Traits* ctr, const Value& v, unsigned __int64& index)
                    {
                        Values.PushBack(v);
                        Traits& traits = GetTraits();

                        traits.AddSlotValueCPP(prop_name, ns, ctr);

                        GetVM().GetCurrentAppDomain().AddClassTrait(prop_name, *ns, const_cast<ClassTraits::Traits*>(ctr));

                        index = traits.GetSlotInfoNum() - 1;
                        return traits.GetSlotInfo(AbsoluteIndex(index));
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_AddFixedSlotValuePair

// @f4 0x14217fc00
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AddInScopeNamespace {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_fl_XML_AddInScopeNamespace() {
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AddInScopeNamespace

// @f4 0x142180020
namespace ns_Scaleform_GFx_AS3_NamespaceInstanceFactory_AddNamespace {
extern void Scaleform_HashSetBase_add_void_Scaleform_GFx_AS3_Instances_fl_Namespace_u_int64(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_NamespaceInstanceFactory_AddNamespace(int64_t argument1,int64_t argument2)
{

  Scaleform_HashSetBase_add_void_Scaleform_GFx_AS3_Instances_fl_Namespace_u_int64((uint64_t)(argument1 + 0x10), (uint64_t)(argument1 + 0x10), (uint64_t)(&argument2), (uint64_t)(((*(uint32_t *)(*(int64_t *)(argument2 + 0x38) + 0x1c) & 0xffffff) << 2) ^
                (uint32_t)((*(int64_t *)(argument2 + 0x28) << 0x3c) >> 0x3c)));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_NamespaceInstanceFactory_AddNamespace

// @f4 0x1421801f0
namespace ns_Scaleform_GFx_AS3_Traits_AddSlotValueCPP {
namespace Scaleform {
template <class T> class Pickable { public: T* pV; };
namespace GFx {
class ASString { public: void* pNode; };
namespace AS3 {
namespace Instances { namespace fl { class Namespace; } }
namespace ClassTraits { class Traits; }
class SlotInfo { public: enum BindingType { BT_Unknown, BT_Value }; };
class AbsoluteIndex {
public:
    explicit AbsoluteIndex(size_t ind) : Index(ind) {}
    size_t Index;
};
class Traits {
public:
    void AddSlotValueCPP(const ASString& name, Pickable<const Instances::fl::Namespace> ns, const ClassTraits::Traits* ctr);
protected:
    void AddSlotCPP(const ASString& name, Pickable<const Instances::fl::Namespace> ns, const ClassTraits::Traits* ctr, SlotInfo::BindingType bt, AbsoluteIndex ind, bool isConst);
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    size_t FixedValueSlotNumber;   // 60
};
}}}

using namespace Scaleform;
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1421801f0
void Traits::AddSlotValueCPP(const ASString& name, Pickable<const Instances::fl::Namespace> ns, const ClassTraits::Traits* ctr) {
    AddSlotCPP(name, ns, ctr, SlotInfo::BT_Value, AbsoluteIndex(FixedValueSlotNumber++), false);
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_AddSlotValueCPP

// @f4 0x142180220
namespace ns_Scaleform_GFx_AS3_NamespaceArray_AddUnique {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int N>
struct AllocatorDH {
    void* Heap;
};

template <class T, class Allocator, class Policy>
class ArrayDataBase {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    void ResizeNoConstruct(const void* heap, unsigned __int64 newCount);
};

template <class T, int N, class Policy>
class ArrayDH {
public:
    ArrayDataBase<T, AllocatorDH<T, N>, Policy> Data;
    AllocatorDH<T, N> Alloc;
};

namespace GFx { namespace AS3 {

class NamespaceArray;

template <unsigned HeapId>
class RefCountBaseGC {
    char Reserved[0x20];
    unsigned int RefCount;

    void ReleaseInternal() const;

public:
    void AddRef()
    {
        RefCount = (RefCount + 1) & 0x8fbfffffu;
    }
    void Release()
    {
        if (!((unsigned __int64)this & 1) && (RefCount & 0x3fffffu)) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <class T>
class SPtr {
public:
    T* Ptr;
};

namespace Instances { namespace fl {

class Namespace : public RefCountBaseGC<328> {
public:
    char Pad0[4];
    unsigned char Flags;
    char Pad1[0xf];
    void* URI;
};

}}

class NamespaceArray {
public:
    ArrayDH<SPtr<Instances::fl::Namespace>, 2, ArrayDefaultPolicy> Namespaces;

    // src: PC_PDB_2019 0x142180220
    void AddUnique(const NamespaceArray& other);
};

void NamespaceArray::AddUnique(const NamespaceArray& other)
{
    typedef Instances::fl::Namespace Namespace;
    unsigned __int64 count = other.Namespaces.Data.Size;
    for (unsigned __int64 i = 0; i < count; ++i) {
        Namespace* ns = other.Namespaces.Data.Data[i].Ptr;
        bool duplicate = false;
        for (unsigned __int64 j = 0; j < Namespaces.Data.Size; ++j) {
            Namespace* existing = Namespaces.Data.Data[j].Ptr;
            if (existing->URI == ns->URI && ((existing->Flags ^ ns->Flags) & 0xf) == 0) {
                duplicate = true;
                break;
            }
        }
        if (duplicate)
            continue;

        if (ns)
            ns->AddRef();
        Namespaces.Data.ResizeNoConstruct(Namespaces.Alloc.Heap, Namespaces.Data.Size + 1);
        SPtr<Namespace>* slot = &Namespaces.Data.Data[Namespaces.Data.Size - 1];
        if (slot) {
            slot->Ptr = ns;
            if (ns)
                ns->AddRef();
        }
        if (ns)
            ns->Release();
    }
}

}} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_NamespaceArray_AddUnique

// @f4 0x142180330
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_AdjustValueHLowInd {
struct Variant {
    int32_t bits;
    uint64_t value;
    uint64_t extra;
};

void Scaleform_GFx_AS3_Value_ReleaseWeakRef(uint32_t* flags, uint32_t value);
void Scaleform_GFx_AS3_Value_ReleaseInternal(uint32_t* flags, uint32_t value);

struct Element {
    uint64_t unk00;
    Variant variant;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Element elements[1];
};

struct Owner {
    uint64_t unk00;
    uint64_t index;
    uint64_t limit;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Object* collection;
};

int64_t Scaleform_HashSetBase_findIndexAlt_u_int64(Object** collection, uint64_t* index);
void Scaleform_HashSetBase_RemoveAlt_u_int64(Object** collection, uint64_t* index);
void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(Variant* out, Variant* in);

void Scaleform_GFx_AS3_Impl_SparseArray_AdjustValueHLowInd(Owner* owner)
{
    int bits = 0;
    Variant variant;
    variant.bits = bits;
    variant.value = 0;

    while (owner->index <= owner->limit) {
        int64_t pos = Scaleform_HashSetBase_findIndexAlt_u_int64(&owner->collection, &owner->index);
        if (pos >= 0) {
            Element* element = &owner->collection->elements[pos];
            if (element) {
                Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(&variant, &element->variant);
                bits = variant.bits;
                if (((uint8_t)bits & 0x1f) != 0)
                    break;
                Scaleform_HashSetBase_RemoveAlt_u_int64(&owner->collection, &owner->index);
                bits = variant.bits;
            }
        }
        ++owner->index;
    }

    if ((bits & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bits >> 9) & 1)
            reinterpret_cast<void (*)(Variant*)>(Scaleform_GFx_AS3_Value_ReleaseWeakRef)(&variant);
        else
            reinterpret_cast<void (*)(Variant*)>(Scaleform_GFx_AS3_Value_ReleaseInternal)(&variant);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_AdjustValueHLowInd

// @f4 0x142180470
namespace ns_Scaleform_ArrayBase_Append_AS3_Obj_All {
extern void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray(uint64_t, uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_23(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_Append_AS3_Obj_All(int64_t *argument1,uint64_t *argument2)
{
  int64_t value1;
  uint64_t value2;
  int64_t value3;

  value1 = argument2[1];
  value2 = *argument2;
  if (value1 != 0) {
    value3 = argument1[1];
    Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_23((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(value3 + value1));
    Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray((uint64_t)(value3 * 0x20 + *argument1), (uint64_t)(value1), (uint64_t)(value2));
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_Append_AS3_Obj_All

// @f4 0x1421804d0
namespace ns_Scaleform_ArrayBase_Append_Scaleform_GFx_AS3_Value_u_int64 {
extern void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray(uint64_t, uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_23(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_Append_Scaleform_GFx_AS3_Value_u_int64(int64_t *argument1,uint64_t argument2,int64_t argument3)
{
  int64_t value1;

  if (argument3 != 0) {
    value1 = argument1[1];
    Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_23((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument3 + value1));
    Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray((uint64_t)(value1 * 0x20 + *argument1), (uint64_t)(argument3), (uint64_t)(argument2));
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_Append_Scaleform_GFx_AS3_Value_u_int64

// @f4 0x142180530
namespace ns_Scaleform_ArrayData_Append_AS3_Obj_All {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

struct Container
{
    RefObject** data;
    size_t count;
};
void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_19(void*,void*,uint64_t);

void Scaleform_ArrayData_Append_AS3_Obj_All(Container* container, RefObject** sources, size_t count)
{
    if (count == 0)
        return;

    size_t oldCount = container->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_19((void*)container, (void*)container, count + oldCount);

    RefObject** dest = container->data + oldCount;
    for (size_t i = 0; i < count; ++i)
    {
        if (dest != 0)
        {
            RefObject* obj = *sources;
            *dest = obj;
            if (obj != 0)
                obj->refCount = (obj->refCount + 1) & 0x8fbfffff;
        }
        ++sources;
        ++dest;
    }
}
}   // namespace ns_Scaleform_ArrayData_Append_AS3_Obj_All

// @f4 0x1421805e0
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_Append_Scaleform_GFx_AS3_Impl_SparseArray_u_int64_u_int64 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421805e0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    void PushBack(const ValueType& val);
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    template<class CRef>
    void Set(void* pmemAddr, const CRef& key);
    template<class K>
    const C* GetAlt(const K& key) const
    {
        SPInt   index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
private:
    template<class K>
    SPInt findIndexAlt(const K& key) const;
    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
    void* pHeap;
public:
    typedef HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>     BaseType;
    template<class CRef>
    void Set(const CRef& key)
    {
        BaseType::Set(pHeap, key);
    }
};
template<class C, class U, class HashF>
struct HashNode
{
    C   First;
    U   Second;
    struct NodeRef
    {
        const C*   pFirst;
        const U*   pSecond;
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
    };
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
public:
    inline void    Set(const C& key, const U& value)
    {
        typename HashNode::NodeRef e(key, value);
        mHash.Set(e);
    }
    inline const U* Get(const C& key) const
    {
        const HashNode* p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
    }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashDH
    : public Hash<C, U, HashF, AllocatorDH<C, SID>, HashNode, Entry,
                HashSetDH<HashNode, typename HashNode::NodeHashF,
                    typename HashNode::NodeAltHashF, SID, Entry> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
enum PickType { PickValue };
template <typename T>
class Pickable
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
	AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
	AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
template <typename T>
class SPtr
{
};
namespace ClassTraits
{
    class Traits;
}
namespace Abc
{
    enum NamespaceKind
    {
        NS_Undefined = -1,
        NS_Public,
        NS_Protected,
        NS_StaticProtected,
        NS_Private,
        NS_Explicit,
        NS_PackageInternal
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
struct ThunkInfo
{
};
class Value
{
public:
    typedef Double Number;
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
class SparseArray
{
public:
    void Append(const SparseArray& other, UPInt ind, UPInt num);
    const Value& At(UPInt ind) const;
    UPInt GetSize() const { return Length; }
private:
    UPInt GetValueHLowInd() const
    {
        return ValueHLowInd;
    }
    UPInt GetValueHHighInd() const
    {
        return ValueHHighInd;
    }
private:
    typedef HashDH<UPInt, Value> ValueHashDH;
    UPInt           Length;
    UPInt           ValueHLowInd;
    UPInt           ValueHHighInd;
    const Value     DefaultValue;
    ValueArrayDH    ValueA;
    ValueHashDH     ValueH;
};
}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
void SparseArray::Append(const SparseArray& other, UPInt ind, UPInt num)
{
    const UPInt sizeO = other.GetSize();
    if (Length == ValueA.GetSize())
    {
        for (UPInt i = 0; i < num && (ind + i) < sizeO; ++i)
            ValueA.PushBack(other.At(ind + i));
        Length = ValueA.GetSize();
    } else
    {
        for (UPInt i = 0; i < num && (ind + i) < sizeO; ++i)
        {
            ValueHHighInd = Length;
            ValueH.Set(ValueHHighInd, other.At(ind + i));
            ++Length;
        }
    }
}
// @f4-second-body 0x142181040
const Value& SparseArray::At(UPInt ind) const
{
    if (ind < ValueA.GetSize())
        return ValueA[ind];
    else if (ind < GetValueHLowInd() || ind > GetValueHHighInd())
        return DefaultValue;
    else
    {
        const Value* vp;
        if ((vp = ValueH.Get(ind)) != 0)
            return *vp;
        else
            return DefaultValue;
    }
}
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_Append_Scaleform_GFx_AS3_Impl_SparseArray_u_int64_u_int64

// @f4 0x142180770
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_Append_AS3_Obj_All {
typedef unsigned __int64 UPInt;

struct Value {
    UPInt m[4];
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_23(void* pData, void* heap, UPInt newSize);
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray(Value* dst, UPInt count, const Value* src);

struct NodeRef {
    const UPInt* pFirst;
    const Value* pSecond;
    NodeRef() {}
    NodeRef(const UPInt& f, const Value& s) : pFirst(&f), pSecond(&s) {}
};

void Scaleform_HashSetBase_Set_AS3_Obj_All(void* pHash, void* heap, const NodeRef& key);

struct ArrayDH {
    Value* Data;
    UPInt Size;
    UPInt Policy;
    void* pHeap;

    UPInt GetSize() const { return Size; }
    const Value* GetDataPtr() const { return Data; }
    const Value& operator[](UPInt i) const { return Data[i]; }
    void Append(const Value other[], UPInt size)
    {
        if (size)
        {
            UPInt oldSize = Size;
            Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_23(this, pHeap, Size + size);
            Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray(Data + oldSize, size, other);
        }
    }
};

struct HashDH {
    void* pTable;
    void* pHeap;
    void SetRef(const NodeRef& e) { Scaleform_HashSetBase_Set_AS3_Obj_All(this, pHeap, e); }
    void Set(const UPInt& key, const Value& v)
    {
        NodeRef e(key, v);
        Scaleform_HashSetBase_Set_AS3_Obj_All(this, pHeap, e);
    }
};

struct SparseArray {
    UPInt Length;
    UPInt ValueHLowInd;
    UPInt ValueHHighInd;
    Value DefaultValue;
    ArrayDH ValueA;
    HashDH ValueH;

    bool IsContiguous() const { return Length == ValueA.GetSize(); }
    void PushBackSparse(const Value& v)
    {
        ValueHHighInd = Length;
        ValueH.Set(ValueHHighInd, v);
        ++Length;
    }
    void Append(const ArrayDH& x);
};

// src: PC_PDB_2019 0x142180770
void SparseArray::Append(const ArrayDH& x)
{
    const UPInt size = x.GetSize();
    if (IsContiguous())
    {
        ValueA.Append(x.GetDataPtr(), size);
        Length = ValueA.GetSize();
    }
    else if (size)
    {
        NodeRef e;
        e.pFirst = &ValueHHighInd;
        for (UPInt i = 0; i < size; ++i)
        {
            ValueHHighInd = Length;
            e.pSecond = &x[i];
            ValueH.SetRef(e);
            ++Length;
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_Append_AS3_Obj_All

// @f4 0x142180840
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_Append_AS3_Obj_All_2 {
// src: PC_PDB_2019 0x142180840 (Scaleform::GFx::AS3::Impl::SparseArray::Append, Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp)
// Appends num values of x starting at ind: pushed onto the dense array while the array is dense, otherwise stored in
// the sparse hash at the next index.

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {
};

template <class T, int SID>
struct AllocatorLH {
};

// src: Scaleform SDK (ArrayData)
template <class T, class Allocator, class SizePolicy>
struct ArrayData {
    typedef T ValueType;

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

// src: Scaleform SDK (ArrayDataDH)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH {
    typedef T ValueType;

    void PushBack(const T& val);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
    const void* pHeap;
};

// src: Scaleform SDK (ArrayBase)
template <class ArrayData>
class ArrayBase {
public:
    typedef typename ArrayData::ValueType ValueType;

    UPInt GetSize() const { return Data.Size; }
    void PushBack(const ValueType& val) { Data.PushBack(val); }
    const ValueType& operator[](UPInt index) const { return Data.Data[index]; }

    ArrayData Data;
};

// src: Scaleform SDK (ArrayDH)
template <class T, int SID, class SizePolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
};

// src: Scaleform SDK (ArrayLH)
template <class T, int SID, class SizePolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> > {
};

// src: Scaleform SDK (FixedSizeHash)
template <class C>
class FixedSizeHash {
};

// src: Scaleform SDK (HashNode)
template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef {
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}

        const C* pFirst;
        const U* pSecond;
    };

    struct NodeHashF {
    };

    struct NodeAltHashF {
    };
};

// src: Scaleform SDK (HashsetCachedNodeEntry)
template <class C, class HashF>
class HashsetCachedNodeEntry {
};

// src: Scaleform SDK (HashSetBase)
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    template <class CRef>
    void Set(void* pmemAddr, const CRef& key);

    void* pTable;
};

// src: Scaleform SDK (HashSetDH)
template <class C, class HashF, class AltHashF, int SID, class Entry>
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry> {
public:
    typedef HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry> BaseType;

    template <class CRef>
    void Set(const CRef& key) { BaseType::Set(pHeap, key); }

    void* pHeap;
};

// src: Scaleform SDK (HashDH)
template <class C, class U, class HashF, int SID, class HashNode, class HashEntry>
class HashDH {
public:
    void Set(const C& key, const U& value)
    {
        typename HashNode::NodeRef e(key, value);
        mHash.Set(e);
    }

    HashSetDH<HashNode, typename HashNode::NodeHashF, typename HashNode::NodeAltHashF, SID, HashEntry> mHash;
};

namespace GFx {
namespace AS3 {

// src: Scaleform SDK (AS3 Value, 32 bytes)
class Value {
public:
    unsigned Flags;
    void* Bonus;
    void* value[2];
};

namespace Impl {

class SparseArray {
public:
    typedef HashNode<UPInt, Value, FixedSizeHash<UPInt> > ValueHashNode;

    bool IsDense() const { return Length == ValueA.GetSize(); }
    void Append(const ArrayLH<Value, 2, ArrayDefaultPolicy>& x, UPInt ind, UPInt num);

    UPInt Length;
    UPInt ValueHLowInd;
    UPInt ValueHHighInd;
    const Value DefaultValue;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ValueA;
    HashDH<UPInt, Value, FixedSizeHash<UPInt>, 2, ValueHashNode,
           HashsetCachedNodeEntry<ValueHashNode, ValueHashNode::NodeHashF> > ValueH;
};

void SparseArray::Append(const ArrayLH<Value, 2, ArrayDefaultPolicy>& x, UPInt ind, UPInt num)
{
    const UPInt size = x.GetSize();

    if (IsDense())
    {
        for (UPInt i = 0; i < num && ind + i < size; ++i)
            ValueA.PushBack(x[ind + i]);

        Length = ValueA.GetSize();
    }
    else
    {
        for (UPInt i = 0; i < num && ind + i < size; ++i)
        {
            ValueHHighInd = Length;
            ValueH.Set(ValueHHighInd, x[ind + i]);
            ++Length;
        }
    }
}

}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_Append_AS3_Obj_All_2

// @f4 0x142180a40
namespace ns_Scaleform_GFx_ASString_AppendChar {
extern uint64_t Scaleform_GFx_ASConstString_AppendCharNode(uint64_t, uint64_t);

int64_t * Scaleform_GFx_ASString_AppendChar(uint64_t argument1,int64_t *argument2,uint32_t argument3)
{
  int64_t value1;

  value1 = Scaleform_GFx_ASConstString_AppendCharNode((uint64_t)(argument1), (uint64_t)(argument3));
  *argument2 = value1;
  *(int *)(value1 + 0x18) = *(int *)(value1 + 0x18) + 1;
  return argument2;
}
}   // namespace ns_Scaleform_GFx_ASString_AppendChar

// @f4 0x142180a60
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AppendChild_Scaleform_GFx_AS3_Value {
// Scaleform AS3 XML object: the base node the append entry points work on.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    unsigned long Flags;   // 0x00
};

// Result of a checked operation, returned to the caller through its own buffer.
class CheckResult
{
public:
    CheckResult(bool result = false) : Result(result) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}

    void DoNotCheck() const {}

    bool Result;
};

namespace Instances
{
namespace fl
{
class XML
{
public:
    virtual CheckResult AppendChild(const Value& child);
};
}
}
}
}
}

// src: PC_PDB_2019 0x142180a60
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::Instances::fl::XML::AppendChild(
    const Scaleform::GFx::AS3::Value& child)
{
    (void)child;
    return true;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AppendChild_Scaleform_GFx_AS3_Value

// @f4 0x142180a70
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AppendChild_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_fl_XML_AppendChild() {
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AppendChild_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML

// @f4 0x142180a80
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_AppendChild_Scaleform_GFx_AS3_Value {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39(void*, void*, void*);
    uint8_t pad8[0x88];
    void* m90; // +0x90
};


void* Scaleform_GFx_AS3_Instances_fl_XMLElement_AppendChild_Scaleform_GFx_AS3_Value(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->vf39(apArg2, apArg1->m90, apArg3);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_AppendChild_Scaleform_GFx_AS3_Value

// @f4 0x142180ab0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_AppendChild_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML {
void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_19(void* array, void* arrayBase, uint64_t count);

struct RefCounted
{
    char pad00[0x20];
    uint32_t flags;
};

struct ArrayHolder
{
    RefCounted** data;
    uint64_t size;
    uint64_t capacity;
};

struct Owner
{
    char pad00[0x88];
    ArrayHolder array;
};

void Scaleform_GFx_AS3_Instances_fl_XMLElement_AppendChild_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML(Owner* self, RefCounted** source)
{
    ArrayHolder* array = &self->array;

    uint64_t count = array->size;
    Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_19(array, array, count + 1);

    uint64_t index = array->size;
    RefCounted** slot = &array->data[index - 1];
    if (slot != 0)
    {
        RefCounted* value = *source;
        *slot = value;
        if (value != 0)
        {
            uint32_t flags = value->flags;
            flags = (flags + 1) & 0x8fbfffff;
            value->flags = flags;
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_AppendChild_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML

// @f4 0x142180b10
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AppendIdent {
namespace Scaleform {

class StringBuffer
{
public:
    void AppendString(const char* putf8str, long long lenInBytes = -1);
};

namespace GFx { namespace AS3 { namespace Instances { namespace fl {

class XML
{
public:
    static void AppendIdent(StringBuffer& buf, long ident);
};

}}}}}

extern const char* offsets_AS3_Obj_All[];     // offsets

// src: PC_PDB_2019 0x142180b10
void Scaleform::GFx::AS3::Instances::fl::XML::AppendIdent(Scaleform::StringBuffer& buf, long ident)
{
    while (ident)
    {
        long n = ident < 10 ? ident : 10;
        buf.AppendString(offsets_AS3_Obj_All[n], n);
        ident -= n;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_AppendIdent

// @f4 0x142180b90
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_Apppend_Scaleform_GFx_AS3_Instances_fl_XMLList {
struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;
};

struct RefArray
{
    Object** data;
    uint64_t count;
};

struct Target
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    RefArray array;
};

struct Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Object** data;
    uint64_t count;
};
void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_19(void*,void*,uint64_t);

void Scaleform_GFx_AS3_Instances_fl_XMLList_Apppend_Scaleform_GFx_AS3_Instances_fl_XMLList(Target* target, Source* source)
{
    uint64_t count = source->count;
    for (uint64_t i = 0; i < count; ++i)
    {
        RefArray* array = &target->array;
        Object** slot = &source->data[i];
        Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_19((void*)array, (void*)array, array->count + 1);
        Object** dest = &array->data[array->count - 1];
        if (dest != 0)
        {
            Object* value = *slot;
            *dest = value;
            if (value != 0)
                value->flags = (value->flags + 1) & 0x8fbfffffU;
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_Apppend_Scaleform_GFx_AS3_Instances_fl_XMLList

// @f4 0x142180c40
namespace ns_Scaleform_HashSetBase_Assign_AS3_Obj_All {
// src: PC_PDB_2019 0x142180c40
// Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    struct NodeRef
    {
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
        NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}

        UPInt GetHash() const { return HashF()(*pFirst); }
        operator const C&() const { return *pFirst; }

        const C* pFirst;
        const U* pSecond;
    };

    HashNode() {}
    HashNode(const C& f, const U& s) : First(f), Second(s) {}
    HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src)
    {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    HashsetEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    template <class K>
    HashsetCachedNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    HashsetNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template <class K>
    HashsetNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    struct ConstIterator
    {
        const C& operator*() const { return pHash->E(Index).Value; }

        void operator++()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }

        bool operator==(const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
                return true;
            else
                return (pHash == it.pHash) && (Index == it.Index);
        }
        bool operator!=(const ConstIterator& it) const { return !(*this == it); }

        bool IsEnd() const { return (pHash == 0) || (pHash->pTable == 0) || (Index > (SPInt)pHash->pTable->SizeMask); }

        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const SelfType* h, SPInt index) : pHash(h), Index(index) {}

        const SelfType* pHash;
        SPInt Index;
    };

    void Clear();
    void CheckExpand(void* pheapAddr);

    bool IsEmpty() const { return pTable == 0 || pTable->EntryCount == 0; }
    UPInt GetSize() const { return pTable == 0 ? 0 : (UPInt)pTable->EntryCount; }

    void SetCapacity(void* pheapAddr, UPInt newSize)
    {
        UPInt newRawSize = (newSize * 5) / 4;
        if (newRawSize <= GetSize())
            return;
        setRawCapacity(pheapAddr, newRawSize);
    }

    ConstIterator Begin() const
    {
        if (pTable == 0)
            return ConstIterator(0, 0);

        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            i0++;
        return ConstIterator(this, i0);
    }
    ConstIterator End() const { return ConstIterator(0, 0); }

    void Assign(void* pmemAddr, const SelfType& src);

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }
    const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value;
        }
    }
}

// Value::ReleaseInternal (not in the symbol map).
void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* pValue);

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined,
                    kBoolean,
                    kInt,
                    kUInt,
                    kNumber,
                    kThunk,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
                    kString,
                    kNamespace,
                    kObject,
                    kClass,
                    kFunction,
                    kThunkFunction,
                    kThunkClosure,
                    kVTableIndClosure
                };

                enum
                {
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
                    }
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

            private:
                void ReleaseWeakRef();

            public:
                unsigned int Flags;
                void* Bonus;
                union
                {
                    unsigned __int64 VU64[2];
                    void* VPtr[2];
                } value;
            };
        }
    }
}

typedef Scaleform::HashNode<unsigned __int64, Scaleform::GFx::AS3::Value, Scaleform::FixedSizeHash<unsigned __int64> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorDH<NodeType, 2>,
                               Scaleform::HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
void HashSetType::Assign(void* pmemAddr, const SelfType& src)
{
    Clear();
    if (src.IsEmpty() == false)
    {
        SetCapacity(pmemAddr, src.GetSize());

        ConstIterator it;
        for (it = src.Begin(); it != src.End(); ++it)
        {
            Add(pmemAddr, *it);
        }
    }
}
}   // namespace ns_Scaleform_HashSetBase_Assign_AS3_Obj_All

// @f4 0x142180dd0
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_Assign {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142180dd0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    typedef ArrayBase<ArrayData>                SelfType;
    const SelfType& operator = (const SelfType& a);
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry>    SelfType;
    void Assign(void* pmemAddr, const SelfType& src);
private:
    struct TableType
    {
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
    void* pHeap;
public:
    typedef HashSetDH<C, HashF, AltHashF, SID, Entry>                       SelfType;
    typedef HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>     BaseType;
    void operator = (const SelfType& src)
    {
        BaseType::Assign(src.pHeap, src);
        pHeap = src.pHeap;
    }
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashDH
    : public Hash<C, U, HashF, AllocatorDH<C, SID>, HashNode, Entry,
                HashSetDH<HashNode, typename HashNode::NodeHashF,
                    typename HashNode::NodeAltHashF, SID, Entry> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template <typename T>
class Pickable
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class Value
{
public:
    typedef Double Number;
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
};
class Class : public Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
class SparseArray
{
public:
    void Assign(const SparseArray& other);
private:
    typedef HashDH<UPInt, Value> ValueHashDH;
    UPInt           Length;
    UPInt           ValueHLowInd;
    UPInt           ValueHHighInd;
    const Value     DefaultValue;
    ValueArrayDH    ValueA;
    ValueHashDH     ValueH;
};
}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
void SparseArray::Assign(const SparseArray& other)
{
    if (this != &other)
    {
        Length = other.Length;
        ValueHLowInd = other.ValueHLowInd;
        ValueHHighInd = other.ValueHHighInd;
        ValueH = other.ValueH;
        ValueA = other.ValueA;
    }
}
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_Assign

// @f4 0x142180e50
namespace ns_Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Instances_Function {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { class Function { public: char pad[0x20]; unsigned long RefCount; void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffffu; } }; }

class Value
{
public:
    enum KindType { kNamespace = 9, kFunction = 14 };
    enum { kKindMask = 0x1f };

    union VU
    {
        bool BValue;
        double NValue;
        void* VObj[2];
    };

    KindType GetKind() const { return KindType(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();
    void Assign(Instances::Function* v);

    unsigned long Flags;
    void* Bonus;
    VU value;
private:
    void ReleaseWeakRef() throw();
};

// src: PC_PDB_2019 0x142180e50
void Value::Assign(Instances::Function* v)
{
    if (IsRefCounted())
        Release();
    Flags = (Flags & ~kKindMask) | kFunction;
    VU t;
    t.VObj[0] = v;
    value = t;
    if (v)
        v->AddRef();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Instances_Function

// @f4 0x142180ec0
namespace ns_Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Instances_fl_Namespace {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

class GASRefCountBase
{
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }

private:
    char padding[32];
    unsigned int RefCount;
};

namespace Instances
{
namespace fl
{
class Namespace : public Scaleform::GFx::AS3::GASRefCountBase
{
    char padding[68];
};
}
}

class Value
{
public:
    void Assign(Instances::fl::Namespace* v);

private:
    enum Kind
    {
        kObject = 0xb,
        kLastPrimitive = 9,
        kKindMask = 0x1f
    };

    union Extra
    {
        void* pointer;
        uint64_t bits;
    };

    union VU
    {
        explicit VU(void* p) : pValue(p) {}
        void* pValue;
        double VNumber;
        double words[2];
    };

    void ReleaseWeakRef();

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x142180ec0
void Value::Assign(Instances::fl::Namespace* v)
{
    const unsigned long flags = Flags;
    const Kind kind = static_cast<Kind>(flags & kKindMask);
    if (kind > kLastPrimitive)
    {
        if (static_cast<unsigned char>(flags >> 9) & 1)
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
    Flags = (Flags & ~kKindMask) | kObject;
    const VU number(v);
    value = number;
    if (v)
        v->AddRef();
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Instances_fl_Namespace

// @f4 0x142180f30
namespace ns_Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Instances_ThunkFunction {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

class GASRefCountBase
{
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }

private:
    char padding[32];
    unsigned int RefCount;
};

namespace Instances
{
class FunctionBase : public Scaleform::GFx::AS3::GASRefCountBase
{
    char padding[44];
};

class ThunkFunction : public FunctionBase
{
};
}

class Value
{
public:
    void Assign(Instances::ThunkFunction* v);

private:
    enum Kind
    {
        kThunkFunction = 0xf,
        kLastPrimitive = 9,
        kKindMask = 0x1f
    };

    union Extra
    {
        void* pointer;
        uint64_t bits;
    };

    union VU
    {
        explicit VU(void* p) : pValue(p) {}
        void* pValue;
        double VNumber;
        double words[2];
    };

    void ReleaseWeakRef();

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x142180f30
void Value::Assign(Instances::ThunkFunction* v)
{
    const unsigned long flags = Flags;
    const Kind kind = static_cast<Kind>(flags & kKindMask);
    if (kind > kLastPrimitive)
    {
        if (static_cast<unsigned char>(flags >> 9) & 1)
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
    Flags = (Flags & ~kKindMask) | kThunkFunction;
    const VU number(v);
    value = number;
    if (v)
        v->AddRef();
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Instances_ThunkFunction

// @f4 0x142180fa0
namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Instances_Function {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    uint64_t unk00, unk08, unk10, unk18;
    uint32_t RefCount;   // 20
};
namespace Instances { namespace fl { class Namespace : public RefCountBaseGC<328> {}; } }
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject, kClass, kThunk, kThunkFunction, kNamespace };
    union VU {
        VU() {}
        VU(Instances::fl::Namespace* v) : VNs(v) {}
        Instances::fl::Namespace* VNs;
        struct { void* _1; void* _2; } VS;
    };
    void AssignUnsafe(Instances::fl::Namespace* v);
    void SetKind(KindType k) { Flags = (Flags & ~0x1fu) | k; }
    uint32_t Flags;
    void* Bonus;
    VU value;
};
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142180fa0
void Value::AssignUnsafe(Instances::fl::Namespace* v) {
    SetKind(kNamespace);
    value = VU(v);
    if (v)
        v->AddRef();
}
}   // namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Instances_Function

// @f4 0x142180fd0
namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Instances_fl_Namespace {
// src: PC_PDB_2019 0x142180fd0
namespace Scaleform { namespace GFx { namespace AS3 {

class GASRefCountBase
{
public:
    // Adds one reference, dropping the collector's mark bits.
    void AddRef() { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
protected:
    void*    unk00;
    void*    unk08;
    void*    unk10;
    void*    unk18;
    unsigned RefCount;
    unsigned unk24;
};

namespace Instances { namespace fl {

class Namespace : public GASRefCountBase
{
public:
    __int64          Kind : 4;
    unsigned __int64 IsInterface : 1;
    void*    unk30;
    void*    unk38;
    void*    unk40;
    void*    unk48;
    void*    unk50;
    void*    unk58;
    void*    unk60;
};

}}

class Value
{
public:
    struct Extra
    {
        void* unk00;
    };

    struct VU
    {
        explicit VU(Instances::fl::Namespace* p) : VPtr(p) {}
        void*   VPtr;
        void*   unk08;
    };

    void AssignUnsafe(Instances::fl::Namespace* v);

    unsigned Flags;
    Extra    Bonus;
    VU       value;
};

// Stores a namespace instance into this value without any bookkeeping.
void Value::AssignUnsafe(Instances::fl::Namespace* v)
{
    Flags = (Flags & 0xFFFFFFEB) | 0x0B;
    value = VU(v);
    if (v)
        v->AddRef();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Instances_fl_Namespace

// @f4 0x142181000
namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Instances_ThunkFunction {
// src: PC_PDB_2019 0x142181000

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

namespace Instances
{

// The thunk function object; only its reference count field is touched here.
class ThunkFunction
{
public:
    unsigned char m_unk000[0x20];  // 0x00
    unsigned int m_refCount;       // 0x20
};

}  // namespace Instances

class Value
{
public:
    void AssignUnsafe(Instances::ThunkFunction* v);

    unsigned long Flags;          // 0x00
    unsigned char m_unk008[0x08];  // 0x08

    union VU
    {
        Instances::ThunkFunction* m_pThunkFunction;
        unsigned __int64 m_words[2];
    };

    VU value;  // 0x10
};

void Value::AssignUnsafe(Instances::ThunkFunction* v)
{
    Flags = (Flags & ~0x10ul) | 0xful;

    VU payload;
    payload.m_pThunkFunction = v;
    value = payload;

    if (v)
        v->m_refCount = (v->m_refCount + 1) & 0x8fbfffff;
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Instances_ThunkFunction

// @f4 0x142181040
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_At {
namespace Scaleform {
namespace GFx { namespace AS3 { class Value { public: uint32_t Flags; void* Bonus; void* v[2]; }; } }
template <class T> class FixedSizeHash {};
template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {};
    struct NodeAltHashF {};
};
template <class C, int SID> struct AllocatorDH {};
template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    intptr_t NextInChain;
    size_t HashValue;
    C Value;
};
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType { size_t EntryCount; size_t SizeMask; };
    template <class K> const C* GetAlt(const K& key) const {
        intptr_t index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
private:
    template <class K> intptr_t findIndexAlt(const K& key) const;
    const Entry& E(size_t index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }
    TableType* pTable;
};
}

using namespace Scaleform;
typedef HashNode<unsigned __int64, GFx::AS3::Value, FixedSizeHash<unsigned __int64> > VNode;
typedef HashSetBase<VNode, VNode::NodeHashF, VNode::NodeAltHashF, AllocatorDH<VNode, 2>, HashsetCachedNodeEntry<VNode, VNode::NodeHashF> > VHash;

class VHashWrap {
public:
    const GFx::AS3::Value* Get(const unsigned __int64& key) const {
        const VNode* p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
    }
    VHash mHash;
};
namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {
class SparseArray {
public:
    const Value& At(size_t ind) const;
    size_t Length;          // 00
    size_t ValueLowInd;     // 08
    size_t ValueHighInd;    // 10
    Value DefaultValue;     // 18
    Value* ValueAData;      // 38
    size_t ValueASize;      // 40
    size_t ValueACap;       // 48
    uint64_t unk50;
    VHashWrap ValueH;       // 58
};
}}}}

// src: PC_PDB_2019 0x142181040
const GFx::AS3::Value& GFx::AS3::Impl::SparseArray::At(size_t ind) const {
    if (ind < ValueASize)
        return ValueAData[ind];
    if (ind < ValueLowInd || ind > ValueHighInd)
        return DefaultValue;
    const Value* v = ValueH.Get(ind);
    if (v)
        return *v;
    return DefaultValue;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_At

// @f4 0x142181190
namespace ns_Scaleform_GFx_AS3_Classes_fl_Array_Call {
// src: PC_PDB_2019 0x142181190
// Scaleform::GFx::AS3::Classes::fl::Array::Call
// Forwards the call to the class-object base implementation.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value
{
};

// The shared base of the AS3 class objects; the forwarded call sits after the
// inherited virtuals.
class Class
{
public:
	virtual void s0();
	virtual void s1();
	virtual void s2();
	virtual void s3();
	virtual void s4();
	virtual void s5();
	virtual void s6();
	virtual void s7();
	virtual void s8();
	virtual void s9();
	virtual void s10();
	virtual void s11();
	virtual void CallInternal(Value& result, unsigned int argc, Value const* const argv, bool abFlag = false);   // 0x60
};

namespace Classes
{
namespace fl
{

class Array : public Class
{
private:
	virtual void Call(Value const& value, Value& result, unsigned int argc, Value const* const argv);
};

}   // namespace fl
}   // namespace Classes

void Classes::fl::Array::Call(Value const& value, Value& result, unsigned int argc, Value const* const argv)
{
	CallInternal(result, argc, argv);
}

}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Array_Call

// @f4 0x142181250
namespace ns_Scaleform_GFx_AS3_Instances_fl_AttrGetFirst_Call {
struct Inner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    void** unk70;
};

struct Outer {
    uint64_t unk00;
    Inner* inner;
    void* slot;
};

void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML_SetPtr(void** slot, void* item);

bool Scaleform_GFx_AS3_Instances_fl_AttrGetFirst_Call(Outer* outer, uint64_t index)
{
    if (outer->slot == 0)
    {
        Inner* inner = outer->inner;
        void** slot = &outer->slot;
        void* item = inner->unk70[index];
        Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML_SetPtr(slot, item);
    }
    return true;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_AttrGetFirst_Call

// @f4 0x142181280
namespace ns_Scaleform_GFx_AS3_Classes_fl_Boolean_Call {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

class Class
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void CallVirtual(Value& result, unsigned int argc, const Value* const argv, bool flag);
};

namespace Classes
{
namespace fl
{
class Boolean : public Class
{
public:
    virtual void Call(const Value& thisVal, Value& result, unsigned int argc, const Value* const argv);
};

// src: PC_PDB_2019 0x142181280
void Boolean::Call(const Value& thisVal, Value& result, unsigned int argc, const Value* const argv)
{
    CallVirtual(result, argc, argv, false);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Boolean_Call

// @f4 0x1421812a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_ChildGet_Call {
namespace Scaleform {
template<class T, int Stat> struct AllocatorLH;
struct ArrayDefaultPolicy {
    size_t Capacity;
};

template<class T, class Allocator, class Policy> class ArrayDataBase {
public:
    T* Data;
    size_t Size;
    Policy CapacityPolicy;
    void ResizeNoConstruct(const void* heapAddress, size_t newSize);
};

template<class T, class Allocator, class Policy>
struct ArrayData : ArrayDataBase<T, Allocator, Policy> {
    typedef T ValueType;
    void PushBack(const T& value) {
        this->ResizeNoConstruct(this, this->Size + 1);
        new (this->Data + (this->Size - 1)) T(value);
    }
};
template<class DataType> class ArrayBase {
    DataType Data;
public:
    typedef typename DataType::ValueType ValueType;
    const ValueType& operator[](size_t index) const { return Data.Data[index]; }
    void PushBack(const ValueType& value) { Data.PushBack(value); }
};
template<class T, int Stat = 2, class Policy = ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Stat>, Policy> > {};

namespace GFx {
struct ASStringNode;
class ASString { ASStringNode* pNode; };
namespace AS3 {
template<int Stat> class RefCountCollector;
template<int Stat> class RefCountBaseGC {
    uintptr_t collectorAndGeneration;
    RefCountBaseGC* next;
    RefCountBaseGC* previous;
    mutable unsigned countFlags;
public:
    typedef void (*VisitChild)(RefCountCollector<Stat>*, const RefCountBaseGC**);
    virtual void ForEachChild_GC(RefCountCollector<Stat>*, VisitChild) const;
    virtual ~RefCountBaseGC();
    void AddRef_Unsafe() const { countFlags = (countFlags + 1) & 0x8fbfffffu; }
};
class GASRefCountBase : public RefCountBaseGC<328> {};

template<class T> class SPtr {
    T* pObject;
public:
    SPtr(const SPtr& other) : pObject(other.pObject) {
        if (pObject)
            pObject->AddRef_Unsafe();
    }
    ~SPtr();
};
class Traits;
class Value;
class Object : public GASRefCountBase {
    struct DynAttrsKey;
    struct UserDataHolder;
    struct DynamicPropertyTable;
    SPtr<Traits> pTraits;
    DynamicPropertyTable* dynamicProperties;
    UserDataHolder* pUserData;
};
class Instance : public Object {};
namespace Instances { namespace fl {
class Object : public Instance {};
class Namespace;
class XMLAttr;
class XML : public Object {
    ASString name;
    SPtr<XML> parent;
};
class ChildGet;
class XMLElement : public XML {
    friend class ChildGet;
    SPtr<Namespace> elementNamespace;
    ArrayLH<SPtr<Namespace> > namespaces;
    ArrayLH<SPtr<XMLAttr> > attributes;
    ArrayLH<SPtr<XML> > children;
public:
    class CallBack {
    public:
        virtual ~CallBack();
        virtual bool Call(size_t index) = 0;
    };
};
class XMLList : public Object {
    friend class ChildGet;
    SPtr<Object> targetObject;
    ASStringNode* targetProperty;
    SPtr<Namespace> targetNamespace;
    ArrayLH<SPtr<XML> > list;
};
class ChildGet : public XMLElement::CallBack {
    XMLElement& element;
    XMLList& result;
public:
    virtual bool Call(size_t index);
};

// src: PC_PDB_2019 0x1421812a0
bool ChildGet::Call(size_t index)
{
    result.list.PushBack(element.children[index]);
    return true;
}
}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_ChildGet_Call

// @f4 0x142181310
namespace ns_Scaleform_GFx_AS3_Instances_fl_ChildGetFirst_Call {
struct Inner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    void** table;
};

struct Outer {
    uint64_t unk00;
    Inner* inner;
    void* slot;
};
void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML_SetPtr(void**,void*);

bool Scaleform_GFx_AS3_Instances_fl_ChildGetFirst_Call(Outer* obj, uint64_t index)
{
    if (obj->slot == 0)
    {
        Inner* inner = obj->inner;
        void* item = inner->table[index];
        Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML_SetPtr((void**)&obj->slot, item);
    }
    return true;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_ChildGetFirst_Call

// @f4 0x142181440
namespace ns_Scaleform_GFx_AS3_Instances_fl_EmptyCallBack_Call {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_Instances_fl_EmptyCallBack_Call()
{
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_EmptyCallBack_Call

// @f4 0x142181450
namespace ns_Scaleform_GFx_AS3_Classes_fl_Error_Call {
class Value;

class CallTarget
{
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
    virtual void Forward(Value& result, unsigned int argc, const Value* const argv, bool flag);
};

void Scaleform_GFx_AS3_Classes_fl_Error_Call(void* pThis, const Value& thisVal, Value& result, unsigned int argc, const Value* const argv)
{
    ((CallTarget*)pThis)->Forward(result, argc, argv, false);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Error_Call

// @f4 0x142181470
namespace ns_Scaleform_GFx_AS3_Classes_Function_Call {
class Value;

class CallTarget
{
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
    virtual void Forward(Value& result, unsigned int argc, const Value* const argv, bool flag);
};

void Scaleform_GFx_AS3_Classes_Function_Call(void* pThis, const Value& thisVal, Value& result, unsigned int argc, const Value* const argv)
{
    ((CallTarget*)pThis)->Forward(result, argc, argv, false);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_Function_Call

// @f4 0x142181570
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObject_Call {
struct RefObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
    uint32_t unk1c;
};

struct Local {
    uint64_t unk00;
    RefObj* object;
};

struct Mid {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    void* unk80;
};

struct Outer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Mid* unk28;
};

void* Scaleform_GFx_AS3_VM_Error_ctor(Local* out, int id, void* obj);
void Scaleform_GFx_AS3_VM_ThrowTypeError(void* obj, void* result);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefObj* obj);

void Scaleform_GFx_AS3_Instances_fl_GlobalObject_Call(Outer* self)
{
    Mid* mid = self->unk28;
    void* obj = mid->unk80;

    Local local;
    void* result = Scaleform_GFx_AS3_VM_Error_ctor(&local, 0x3ee, obj);
    Scaleform_GFx_AS3_VM_ThrowTypeError(obj, result);

    RefObj* refObj = local.object;
    if (--refObj->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(refObj);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObject_Call

// @f4 0x142181660
namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_Call {
struct Local;
struct RefObj;

struct Inner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    void* payload;
};

struct Outer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Inner* inner;
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
    uint32_t unk1c;
};

struct Snapshot {
    uint64_t unk00;
    Target* target;
};
void* Scaleform_GFx_AS3_VM_Error_ctor(Local*,int,void*);
void Scaleform_GFx_AS3_VM_ThrowTypeError(void* payload, void* value);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefObj*);

void Scaleform_GFx_AS3_Classes_fl_Math_Call(Outer* self)
{
    void* payload = self->inner->payload;
    Snapshot snapshot;
    void* value = Scaleform_GFx_AS3_VM_Error_ctor((Local*)&snapshot, 0x433, payload);
    Scaleform_GFx_AS3_VM_ThrowTypeError(payload, value);
    Target* target = snapshot.target;
    if (--target->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefObj*)target);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_Call

// @f4 0x1421816b0
namespace ns_Scaleform_GFx_AS3_Classes_fl_Namespace_Call {
class Value;

class CallTarget
{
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
    virtual void Forward(Value& result, unsigned int argc, const Value* const argv, bool flag);
};

void Scaleform_GFx_AS3_Classes_fl_Namespace_Call(void* pThis, const Value& thisVal, Value& result, unsigned int argc, const Value* const argv)
{
    ((CallTarget*)pThis)->Forward(result, argc, argv, false);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Namespace_Call

// @f4 0x1421816d0
namespace ns_Scaleform_GFx_AS3_Classes_fl_Number_Call {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

class Class {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void Call(const Value& __formal, Value& result, unsigned argc, const Value* const argv);
    virtual void CallImpl(Value& result, unsigned argc, const Value* const argv, bool isConstruct);
};

namespace Classes {
namespace fl {

class Number : public Class {
public:
    virtual void Call(const Value& __formal, Value& result, unsigned argc, const Value* const argv);
};

} // namespace fl
} // namespace Classes
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421816d0
void Scaleform::GFx::AS3::Classes::fl::Number::Call(const Scaleform::GFx::AS3::Value& __formal,
                                                   Scaleform::GFx::AS3::Value& result, unsigned argc,
                                                   const Scaleform::GFx::AS3::Value* const argv)
{
    CallImpl(result, argc, argv, false);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Number_Call

// @f4 0x1421816f0
namespace ns_Scaleform_GFx_AS3_Classes_fl_Object_Call {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags; // +0x00
    void* Bonus;         // +0x08
    void* value[2];      // +0x10
};

class Multiname;
class CheckResult {
public:
    CheckResult(bool r) : result(r) {}
    bool result;
};

class Object {
public:
    virtual void ForEachChild_GC(void* prcc, void* op) const;
    virtual ~Object();
    virtual void Finalize_GC();
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    virtual void GetDynamicProperty(unsigned __int64 ind, Value& value);
    virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
    virtual void GetDescendants(void* list, const Multiname& prop_name);
    virtual CheckResult DeleteProperty(const Multiname& prop_name);
    virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
    virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
    virtual void AS3Constructor(unsigned argc, const Value* argv);
    virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall = false);
};

class Class : public Object {
};

namespace Classes {
namespace fl {

class QName : public Class {
private:
    virtual void Call(const Value&, Value& result, unsigned argc, const Value* const argv);
};

// Calling QName as a function constructs a new QName from the arguments.
void QName::Call(const Value&, Value& result, unsigned argc, const Value* const argv)
// src: PC_PDB_2019 0x1421816f0
{
    Construct(result, argc, argv);
}

} // namespace fl
} // namespace Classes
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Object_Call

// @f4 0x142181710
namespace ns_Scaleform_GFx_AS3_Classes_fl_QName_Call {
class Value;

class CallTarget
{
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
    virtual void Forward(Value& result, unsigned int argc, const Value* const argv, bool flag);
};

void Scaleform_GFx_AS3_Classes_fl_QName_Call(void* pThis, const Value& thisVal, Value& result, unsigned int argc, const Value* const argv)
{
    ((CallTarget*)pThis)->Forward(result, argc, argv, false);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_QName_Call

// @f4 0x142181730
namespace ns_Scaleform_GFx_AS3_Classes_fl_RegExp_Call {
struct RefObj;

struct Interface {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* context, int value, void* ptr, bool flag) = 0;
};

struct Context {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

struct Counted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

void* Scaleform_GFx_AS3_Instances_fl_RegExp_ToString(void* source, Counted** out);
void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_ASString(Context* owner, void* result);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefObj*);

static inline void releaseIfZero(Counted* object)
{
    if (--object->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefObj*)object);
}

void Scaleform_GFx_AS3_Classes_fl_RegExp_Call(Interface* self, void* unused, Context* context, int value, void* ptr)
{
    self->unk60(context, value, ptr, false);

    Counted* counted;
    void* result = Scaleform_GFx_AS3_Instances_fl_RegExp_ToString(context->unk10, &counted);
    Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_ASString(context, result);

    releaseIfZero(counted);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_RegExp_Call

// @f4 0x142181780
namespace ns_Scaleform_GFx_AS3_Classes_fl_String_Call {
// src: PC_PDB_2019 0x142181780
// Scaleform::GFx::AS3::Classes::fl::String::Call
// Forwards the call to the class-object base implementation.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value
{
};

// The shared base of the AS3 class objects; the forwarded call sits after the
// inherited virtuals.
class Class
{
public:
	virtual void s0();
	virtual void s1();
	virtual void s2();
	virtual void s3();
	virtual void s4();
	virtual void s5();
	virtual void s6();
	virtual void s7();
	virtual void s8();
	virtual void s9();
	virtual void s10();
	virtual void s11();
	virtual void CallInternal(Value& result, unsigned int argc, Value const* const argv, bool abFlag = false);   // 0x60
};

namespace Classes
{
namespace fl
{

class String : public Class
{
private:
	virtual void Call(Value const& value, Value& result, unsigned int argc, Value const* const argv);
};

}   // namespace fl
}   // namespace Classes

void Classes::fl::String::Call(Value const& value, Value& result, unsigned int argc, Value const* const argv)
{
	CallInternal(result, argc, argv);
}

}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_String_Call

// @f4 0x1421817a0
namespace ns_Scaleform_GFx_AS3_Classes_fl_XML_Call {
struct Variant;

struct Intermediate
{
    uint8_t unk00[0x80];
    void* source;
};

struct Result
{
    uint8_t unk00[0x70];
    uint8_t flags;
    uint8_t unk71[7];
    uint32_t type;
};

struct Object
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* arg, uint32_t count, void* context, bool extra);

    uint8_t unk08data[0x20];
    Intermediate* link;
};

Result* Scaleform_GFx_AS3_VM_GetValueTraits(void* source, void* context);
void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(Variant*,Variant*);

// src: PC_PDB_2019 0x1421817a0
void Scaleform_GFx_AS3_Classes_fl_XML_Call(Object* object, void* unused, void* arg, uint32_t count, void* context)
{
    Intermediate* intermediate = object->link;
    void* source = intermediate->source;

    if (count != 0)
    {
        Result* result = Scaleform_GFx_AS3_VM_GetValueTraits(source, context);
        uint8_t bits = (uint8_t)(result->flags >> 5);
        bits = (uint8_t)~bits;
        if ((bits & 1) != 0 && result->type == 13)
            return Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value((Variant*)arg, (Variant*)context);
    }

    object->unk60(arg, count, context, false);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_XML_Call

// @f4 0x142181830
namespace ns_Scaleform_GFx_AS3_Classes_fl_XMLList_Call {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

class Class {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void Call(const Value& __formal, Value& result, unsigned argc, const Value* const argv);
    virtual void CallImpl(Value& result, unsigned argc, const Value* const argv, bool isConstruct);
};

namespace Classes {
namespace fl {

class int_ : public Class {
public:
    virtual void Call(const Value& __formal, Value& result, unsigned argc, const Value* const argv);
};

} // namespace fl
} // namespace Classes
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142181830
void Scaleform::GFx::AS3::Classes::fl::int_::Call(const Scaleform::GFx::AS3::Value& __formal,
                                                  Scaleform::GFx::AS3::Value& result, unsigned argc,
                                                  const Scaleform::GFx::AS3::Value* const argv)
{
    CallImpl(result, argc, argv, false);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_XMLList_Call

// @f4 0x142181850
namespace ns_Scaleform_GFx_AS3_Classes_fl_int_Call {
class Value;

class CallTarget
{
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
    virtual void Forward(Value& result, unsigned int argc, const Value* const argv, bool flag);
};

void Scaleform_GFx_AS3_Classes_fl_int_Call(void* pThis, const Value& thisVal, Value& result, unsigned int argc, const Value* const argv)
{
    ((CallTarget*)pThis)->Forward(result, argc, argv, false);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_int_Call

// @f4 0x142181870
namespace ns_Scaleform_GFx_AS3_Classes_fl_uint_Call {
// src: PC_PDB_2019 0x142181870
// Scaleform::GFx::AS3::Classes::fl::uint::Call
// Forwards the call to the class-object base implementation.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value
{
};

// The shared base of the AS3 class objects; the forwarded call sits after the
// inherited virtuals.
class Class
{
public:
	virtual void s0();
	virtual void s1();
	virtual void s2();
	virtual void s3();
	virtual void s4();
	virtual void s5();
	virtual void s6();
	virtual void s7();
	virtual void s8();
	virtual void s9();
	virtual void s10();
	virtual void s11();
	virtual void CallInternal(Value& result, unsigned int argc, Value const* const argv, bool abFlag = false);   // 0x60
};

namespace Classes
{
namespace fl
{

class uint : public Class
{
public:
	virtual void Call(Value const& value, Value& result, unsigned int argc, Value const* const argv);
};

}   // namespace fl
}   // namespace Classes

void Classes::fl::uint::Call(Value const& value, Value& result, unsigned int argc, Value const* const argv)
{
	CallInternal(result, argc, argv);
}

}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_uint_Call

// @f4 0x142181bc0
namespace ns_Scaleform_GFx_AS3_XMLParser_CharacterDataExpatCallback {
extern void Scaleform_GFx_AS3_XMLParser_SetNodeKind(uint64_t, uint64_t);
extern void Scaleform_GFx_ASString_Append_char_u_int64(uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_XMLParser_CharacterDataExpatCallback(int64_t argument1,uint64_t argument2,int argument3)
{
  Scaleform_GFx_AS3_XMLParser_SetNodeKind((uint64_t)(argument1), (uint64_t)(2));
  Scaleform_GFx_ASString_Append_char_u_int64((uint64_t)(argument1 + 0x40), (uint64_t)(argument2), (uint64_t)((int64_t)argument3));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_XMLParser_CharacterDataExpatCallback

// @f4 0x142181c50
namespace ns_Scaleform_HashSetBase_CheckExpand_AS3_Obj_All {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_AS3_Obj_All_2(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_AS3_Obj_All(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_AS3_Obj_All_2(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_AS3_Obj_All_2(object, context, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_AS3_Obj_All

// @f4 0x142181ca0
namespace ns_Scaleform_HashSetBase_CheckExpand_AS3_Obj_All_2 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_AS3_Obj_All_3(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_AS3_Obj_All_2(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_AS3_Obj_All_3(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_AS3_Obj_All_3(object, context, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_AS3_Obj_All_2

// @f4 0x142181cf0
namespace ns_Scaleform_HashSetBase_CheckExpand_AS3_Obj_All_3 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_AS3_Obj_All_4(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_AS3_Obj_All_3(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_AS3_Obj_All_4(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_AS3_Obj_All_4(object, context, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_AS3_Obj_All_3

// @f4 0x142181d40
namespace ns_Scaleform_ArrayBase_Clear_AS3_Obj_All {
void Scaleform_ArrayDataBase_Reserve_AS3_Obj_All(void* self, void* arg, uint64_t flags);

struct Container
{
    uint64_t unk00;
    uint64_t count;
    uint64_t unk10;
};

void Scaleform_ArrayBase_Clear_AS3_Obj_All(Container* self)
{
    if (self->count > 0 && (self->unk10 & ~(uint64_t)1) > 0)
        Scaleform_ArrayDataBase_Reserve_AS3_Obj_All(self, self, 0);
    self->count = 0;
}
}   // namespace ns_Scaleform_ArrayBase_Clear_AS3_Obj_All

// @f4 0x142181de0
namespace ns_Scaleform_HashSetBase_Clear_AS3_Obj_All {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_Clear_AS3_Obj_All(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_AS3_Obj_All

// @f4 0x142181e40
namespace ns_Scaleform_HashSetBase_Clear_AS3_Obj_All_2 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <class T, int Stat>
struct AllocatorGH
{
    static void Free(void* address)
    {
        if (address)
            Scaleform_Memory_pGlobalHeap->Free(address);
    }
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
namespace Instances
{
namespace fl
{
struct ConstStringKey
{
    unsigned char m_pad[8];
};
class ConstStringHashFn;
}
}
}
}

template <class Key>
class FixedSizeHash;

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF;
    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetCachedNodeEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef GFx::AS3::Instances::fl::ConstStringKey ConstStringKey;
typedef const GFx::AS3::ClassInfo* ClassInfoPtr;
typedef HashNode<ConstStringKey, ClassInfoPtr, GFx::AS3::Instances::fl::ConstStringHashFn> ConstStringNode;
typedef HashsetCachedNodeEntry<ConstStringNode, ConstStringNode::NodeHashF> ConstStringEntry;

// src: PC_PDB_2019 0x142181e40
template <>
void HashSetBase<ConstStringNode, ConstStringNode::NodeHashF, ConstStringNode::NodeAltHashF,
                 AllocatorGH<ConstStringKey, 328>, ConstStringEntry>::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorGH<ConstStringKey, 328>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_Clear_AS3_Obj_All_2

// @f4 0x142181ea0
namespace ns_Scaleform_HashSetBase_Clear_AS3_Obj_All_3 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace GFx
{
namespace AS3
{
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* value);

class Value
{
public:
    ~Value()
    {
        if ((m_flags & 0x1f) > 9)
        {
            if ((unsigned char)(u_flags >> 9) & 1)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

private:
    void ReleaseWeakRef();

    union { int m_flags; unsigned int u_flags; };
    unsigned char m_pad[0x1c];
};
}
}

template <class T, int Stat>
struct AllocatorDH
{
    static void Free(void* address)
    {
        Scaleform_Memory_pGlobalHeap->Free(address);
    }
};

template <class Key>
class FixedSizeHash;

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF;
    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetCachedNodeEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef GFx::AS3::Value Value;
typedef HashNode<unsigned __int64, Value, FixedSizeHash<unsigned __int64> > ValueNode;
typedef HashsetCachedNodeEntry<ValueNode, ValueNode::NodeHashF> ValueEntry;

// src: PC_PDB_2019 0x142181ea0
template <>
void HashSetBase<ValueNode, ValueNode::NodeHashF, ValueNode::NodeAltHashF,
                 AllocatorDH<ValueNode, 2>, ValueEntry>::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorDH<ValueNode, 2>::Free(pTable);
        pTable = 0;
    }
}

}
}   // namespace ns_Scaleform_HashSetBase_Clear_AS3_Obj_All_3

// @f4 0x142181f40
namespace ns_Scaleform_HashSetBase_Clear_AS3_Obj_All_4 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal();

namespace GFx
{
namespace AS3
{
class Value
{
public:
    ~Value()
    {
        const unsigned int flags = Flags;
        if (static_cast<int>(flags & 0x1f) > 9)
        {
            const unsigned char weak = static_cast<unsigned char>(flags >> 9);
            if (weak & 1)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    struct HashFunctor
    {
        size_t operator()(const Value& value) const { return 0; }
    };

private:
    void ReleaseWeakRef();

    unsigned int Flags;
    char storage[28];
};
}
}

template <class T, int Stat>
struct AllocatorGH
{
    static void Free(void* address)
    {
        if (address)
            Scaleform_Memory_pGlobalHeap->Free(address);
    }
};

template <class Key, class Value, class Hash>
struct HashNode;

template <class Node, class Hash>
class HashsetCachedEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef GFx::AS3::Value ValueNode;
typedef HashsetCachedEntry<ValueNode, ValueNode::HashFunctor> ValueEntry;

// src: PC_PDB_2019 0x142181f40
template <>
void HashSetBase<ValueNode, ValueNode::HashFunctor, ValueNode::HashFunctor,
                 AllocatorGH<ValueNode, 2>, ValueEntry>::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorGH<ValueNode, 2>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_Clear_AS3_Obj_All_4

// @f4 0x142181ff0
namespace ns_Scaleform_HashsetCachedEntry_Clear_AS3_Obj_All {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct HashFunctor
    {
    };

    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};
}
}

template <class T, class HashFunctor>
class HashsetCachedEntry
{
public:
    void Clear();

    __int64 NextInChain;                    // +0x00
    unsigned __int64 HashValue;             // +0x08
    T Value;                                // +0x10
};
}

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x142181ff0
template <class T, class HashFunctor>
void Scaleform::HashsetCachedEntry<T, HashFunctor>::Clear()
{
    if ((Value.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(Value.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&Value);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&Value);
    }
    NextInChain = -2;
}

template class Scaleform::HashsetCachedEntry<Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Value::HashFunctor>;
}   // namespace ns_Scaleform_HashsetCachedEntry_Clear_AS3_Obj_All

// @f4 0x142182050
namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_AS3_Obj_All {
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(uint32_t* flags, uint32_t value);
void Scaleform_GFx_AS3_Value_ReleaseInternal(uint32_t* flags, uint32_t value);

struct TaskState
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t flags;
};

void Scaleform_HashsetCachedNodeEntry_Clear_AS3_Obj_All(TaskState* state)
{
    uint32_t flags = state->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        uint32_t value = flags >> 9;
        if ((value & 1) != 0)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&state->flags, value);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&state->flags, value);
    }
    state->unk00 = 0xfffffffffffffffeULL;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_AS3_Obj_All

// @f4 0x1421820d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Boolean_Coerce {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* v) throw();

class Value
{
public:
    enum { kKindMask = 0x1f, kWeakBit = 0x200, kBoolean = 1 };

    union VU
    {
        bool VBool;
        long long VInt;
        void* VObj;
        long long pad[2];
    };

    int GetKind() const { return Flags & kKindMask; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    bool Convert2Boolean() const throw();

    void Release()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    void Assign(bool b)
    {
        Release();
        Flags = (Flags & ~kKindMask) | kBoolean;
        VU tmp;
        tmp.VBool = b;
        value = tmp;
    }

private:
    void ReleaseWeakRef() throw();
public:
    unsigned long Flags;
    void* Bonus;
    VU value;
};

namespace ClassTraits { namespace fl {

class Object { public: char pad[208]; };

class Boolean : public Object
{
public:
    virtual bool Coerce(const Value& value, Value& result) const;
};

// src: PC_PDB_2019 0x1421820d0
bool Boolean::Coerce(const Value& value, Value& result) const
{
    result.Assign(value.Convert2Boolean());
    return true;
}

}}

}}}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Boolean_Coerce

// @f4 0x142182140
namespace ns_Scaleform_GFx_AS3_ClassTraits_ClassClass_Coerce {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value { public: void Assign(const Value& other); uint32_t Flags; void* Bonus; void* v[2]; };
class Traits { public: virtual ~Traits(); };
namespace ClassTraits {
class ClassClass : public Traits {
public:
    virtual bool Coerce(const Value& value, Value& result) const;
};
}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142182140
bool ClassTraits::ClassClass::Coerce(const Value& value, Value& result) const {
    result.Assign(value);
    return true;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_ClassClass_Coerce

// @f4 0x142182160
namespace ns_Scaleform_GFx_AS3_ClassTraits_Function_Coerce {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class Traits
			{
			public:
				enum TraitsType
				{
					Traits_Function = 9
				};

				// Bit 5 of the flag byte marks traits that are not instance traits.
				bool IsInstanceTraits() const { return ((Flags >> 5) & 1) == 0; }
				TraitsType GetTraitsType() const { return TraitsKind; }

				char pad00[0x70];
				unsigned char Flags;
				char pad71[0x78 - 0x71];
				TraitsType TraitsKind;
			};

			class Object
			{
			public:
				const Traits& GetTraits() const { return *pTraits; }

				char pad00[0x28];
				Traits* pTraits;
			};

			class Value
			{
			public:
				// Kind values from the executable; the names are reasoned from Scaleform 4's AS3 value kinds.
				enum KindType
				{
					kThunk = 5,
					kVTableInd = 7,
					kObject = 12,
					kFunction = 14,
					kThunkFunction = 15,
					kThunkClosure = 16,
					kVTableIndClosure = 17
				};

				KindType GetKind() const { return (KindType)(Flags & 0x1f); }
				Object* GetObject() const { return pObject; }
				void Assign(const Value& other);

				unsigned long Flags;
				void* Bonus;
				Object* pObject;
				void* pExtra;
			};

			namespace ClassTraits
			{
				class Traits
				{
				public:
					virtual ~Traits();
					virtual bool Coerce(const Value& value, Value& result) const;

					bool CoerceValue(const Value& value, Value& result) const;
				};

				class Function : public Traits
				{
				public:
					virtual bool Coerce(const Value& value, Value& result) const;
				};

				// src: PC_PDB_2019 0x142182160
				bool Function::Coerce(const Value& value, Value& result) const
				{
					switch (value.GetKind())
					{
					case Value::kThunk:
					case Value::kVTableInd:
					case Value::kFunction:
					case Value::kThunkFunction:
					case Value::kThunkClosure:
					case Value::kVTableIndClosure:
						result.Assign(value);
						return true;
					case Value::kObject:
						if (value.GetObject())
						{
							const AS3::Traits& tr = value.GetObject()->GetTraits();
							if (tr.GetTraitsType() == AS3::Traits::Traits_Function && tr.IsInstanceTraits())
							{
								result.Assign(value);
								return true;
							}
						}
						break;
					default:
						break;
					}
					return CoerceValue(value, result);
				}
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Function_Coerce

// @f4 0x1421821d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Namespace_Coerce {
struct Target
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint8_t flag;
};

struct Self
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    Target* target;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    void* source;
};

struct VirtualObject
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60(void* arg, int flag, void* arg2, bool enable) = 0;
};

VirtualObject* Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(void* source, void* arg2, void* arg3);

bool Scaleform_GFx_AS3_ClassTraits_fl_Namespace_Coerce(Self* self, void* arg2, void* arg3)
{
    VirtualObject* obj = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(self->source, arg2, arg3);
    obj->unk60(arg3, 1, arg2, false);
    return self->target->flag == 0;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Namespace_Coerce

// @f4 0x142182240
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Number_Coerce {
void Scaleform_GFx_AS3_ClassTraits_fl_Number_CoerceValue();

void Scaleform_GFx_AS3_ClassTraits_fl_Number_Coerce(void)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Number_CoerceValue();
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Number_Coerce

// @f4 0x142182310
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_int_Coerce {
void Scaleform_GFx_AS3_ClassTraits_fl_int_CoerceValue();

void Scaleform_GFx_AS3_ClassTraits_fl_int_Coerce(void)
{
    Scaleform_GFx_AS3_ClassTraits_fl_int_CoerceValue();
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_int_Coerce

// @f4 0x142182320
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_uint_Coerce {
void Scaleform_GFx_AS3_ClassTraits_fl_uint_CoerceValue();

void Scaleform_GFx_AS3_ClassTraits_fl_uint_Coerce(void)
{
    Scaleform_GFx_AS3_ClassTraits_fl_uint_CoerceValue();
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_uint_Coerce

// @f4 0x142182330
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Boolean_CoerceValue {
// src: PC_PDB_2019 0x142182330

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    enum KindType {
        kNotANumber = 0
    };

    union VU {
        bool VBool;
        uint64_t v[2];
        VU() {}
        VU(bool b) : VBool(b) {}
    };

    unsigned long Flags;
    uint32_t pad04;
    uint64_t Bonus;
    VU value;

private:
    void ReleaseWeakRef();

public:
    bool Convert2Boolean() const;

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1f);
    }

    bool IsWeakRef() const {
        return (Flags >> 9) & 1;
    }

    void Release() {
        if (GetKind() > 9) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    void SetBool(bool v) {
        Release();
        Flags = (Flags & 0xffffffe1) | 1;
        value = VU(v);
    }
};

namespace ClassTraits {
namespace fl {

class Boolean {
public:
    bool CoerceValue(const Value& value, Value& result) const;
};

bool Boolean::CoerceValue(const Value& value, Value& result) const
{
    result.SetBool(value.Convert2Boolean());
    return true;
}

} // namespace fl
} // namespace ClassTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Boolean_CoerceValue

// @f4 0x1421823a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_Function_CoerceValue {
namespace Scaleform {
class MemoryHeap;
class ArrayDefaultPolicy { size_t capacity; };
template<class T, int Stat, class Policy> class ArrayLH {
    T* data;
    size_t size;
    Policy policy;
};
template<class T, int Stat, class Policy> class ArrayDH {
    T* data;
    size_t size;
    Policy policy;
    MemoryHeap* heap;
};
template<class T> class AutoPtr { T* pointer; bool owner; };
namespace GFx {
class ASString;
namespace AS3 {
class Value;
class VM;
class VMAbcFile;
class CheckResult;
class Class;
class Object;
class VTable;
namespace Instances { namespace fl { class GlobalObjectScript; } }

template<int Stat> class RefCountCollector;
template<int Stat> class RefCountBaseGC {
    uintptr_t collectorAndGeneration;
    RefCountBaseGC* next;
    RefCountBaseGC* previous;
    mutable unsigned countFlags;
public:
    typedef void (*VisitChild)(RefCountCollector<Stat>*, const RefCountBaseGC**);
    virtual void ForEachChild_GC(RefCountCollector<Stat>*, VisitChild) const;
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();
};
class GASRefCountBase : public RefCountBaseGC<328> {};
template<class T> class SPtr {
    T* pointer;
public:
    T* GetPtr() const { return pointer; }
};

class AbsoluteIndex { intptr_t index; };
class Slots {
    struct Pair;
    struct NameIndexTable;
    size_t inheritedSlotCount;
    const Slots* parent;
    ArrayLH<Pair, 332, ArrayDefaultPolicy> entries;
    NameIndexTable* nameIndex;
};
enum BuiltinTraitsType { traitsFunction = 9 };
class Traits : public GASRefCountBase, public Slots {
    AbsoluteIndex firstOwnSlot;
    AbsoluteIndex nextValueSlot;
    unsigned memSize;
    uintptr_t flags;
    BuiltinTraitsType builtinType;
    VM& vm;
    SPtr<Class> constructor;
protected:
    SPtr<const Traits> parent;
private:
    AutoPtr<VTable> vtable;
    ArrayDH<Value, 2, ArrayDefaultPolicy> storedScope;
public:
    enum QNameFormat : int;
    virtual bool IsGlobal() const;
    virtual ASString GetName() const = 0;
    virtual ASString GetQualifiedName(QNameFormat) const = 0;
    virtual unsigned GetFixedMemSize() const;
    virtual VMAbcFile* GetFilePtr() const;
    virtual CheckResult SetupSlotValues(Object&) const;
    virtual Instances::fl::GlobalObjectScript* GetGlobalObjectScript() const;
    virtual void InitOnDemand() const;
    bool IsClassTraits() const { return (flags >> 5) & 1; }
    bool IsInstanceTraits() const { return !IsClassTraits(); }
    BuiltinTraitsType GetTraitsType() const { return builtinType; }
};
class Object : public GASRefCountBase {
    SPtr<Traits> traits;
public:
    const Traits& GetTraits() const { return *traits.GetPtr(); }
};
class WeakProxy;
struct ThunkInfo;
class Value {
    unsigned flags;
    WeakProxy* weakProxy;
    struct VU {
        union { Object* object; const ThunkInfo* thunk; unsigned index; } first;
        union { Object* receiver; const Traits* traits; } second;
    } value;
public:
    enum KindType {
        kThunk = 5, kVTableInd = 7, kObject = 12, kFunction = 14,
        kThunkFunction, kThunkClosure, kVTableClosure
    };
    KindType GetKind() const { return static_cast<KindType>(flags & 31); }
    Object* GetObject() const { return value.first.object; }
    void Assign(const Value&);
};
namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    bool CoerceValue(const Value&, Value&) const;
};
class Function : public Traits {
public:
    bool CoerceValue(const Value&, Value&) const;
};

// src: PC_PDB_2019 0x1421823a0
bool Function::CoerceValue(const Value& input, Value& result) const
{
    switch (input.GetKind()) {
    case Value::kObject: {
        const Object* object = input.GetObject();
        if (!object || object->GetTraits().GetTraitsType() != traitsFunction ||
            !object->GetTraits().IsInstanceTraits())
            break;
    }
    case Value::kThunk:
    case Value::kVTableInd:
    case Value::kFunction:
    case Value::kThunkFunction:
    case Value::kThunkClosure:
    case Value::kVTableClosure:
        result.Assign(input);
        return true;
    }
    return Traits::CoerceValue(input, result);
}
}}}}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Function_CoerceValue

// @f4 0x142182410
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Number_CoerceValue {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                              // +0x00
};

namespace ClassTraits
{
namespace fl
{
class Number
{
public:
    bool CoerceValue(const Value& value, Value& result) const;
};
}
}
}
}
}

extern "C" void* Scaleform_GFx_AS3_Value_Convert2Number(const void* apValue, void* apCheckResult, double* apDouble);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x142182410
bool Scaleform::GFx::AS3::ClassTraits::fl::Number::CoerceValue(
    const Scaleform::GFx::AS3::Value& value, Scaleform::GFx::AS3::Value& result) const
{
    double dValue;
    CheckResult check;
    if (*reinterpret_cast<unsigned char*>(Scaleform_GFx_AS3_Value_Convert2Number(&value, &check, &dValue)) != 0)
    {
        const double dSaved = dValue;
        if ((result.Flags & 0x1f) > 9)
        {
            const bool bWeak = (static_cast<unsigned int>(result.Flags) >> 9) & 1;
            if (bWeak)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&result);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
        }
        result.Flags &= 0xffffffe4;
        result.Flags |= 4;
        Scaleform::GFx::AS3::Value::VU temp;
        temp.dValue = dSaved;
        result.value = temp;
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Number_CoerceValue

// @f4 0x142182490
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_int_CoerceValue {
struct CheckResult {
    bool success;
    CheckResult(bool ok) : success(ok) {}
    operator bool() const { return success; }
};
struct Payload {
    union { int32_t integer; void* object; } first;
    void* second;
    Payload(int32_t value) { first.integer = value; }
};
struct Value {
    uint32_t flags;
    void* weakProxy;
    Payload payload;
    CheckResult Convert2Int32(int32_t& converted) const;
    void Scaleform_GFx_AS3_Value_ReleaseWeakRef();
    void Scaleform_GFx_AS3_Value_ReleaseInternal();
    enum Kind { Undefined, LastSimple = 9 };
    Kind kind() const { return static_cast<Kind>(flags & 31); }
    void setInt(int32_t number) {
        const uint32_t state = flags;
        if (kind() > LastSimple) {
            if ((static_cast<uint8_t>(state >> 9) & 1) != 0)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
        flags = (flags & ~31u) | 2;
        payload = Payload(number);
    }
};
struct IntTraits { bool Scaleform_GFx_AS3_ClassTraits_fl_int_CoerceValue(const Value&, Value&) const; };

bool IntTraits::Scaleform_GFx_AS3_ClassTraits_fl_int_CoerceValue(const Value& value, Value& result) const {
    int32_t number;
    if (value.Convert2Int32(number)) {
        result.setInt(number);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_int_CoerceValue

// @f4 0x142182510
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_uint_CoerceValue {
// src: PC_PDB_2019 0x142182510

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class CheckResult {
public:
    bool Ok;
    operator bool() const { return Ok; }
};

class Value {
public:
    union VU {
        uint32_t VUInt;
        uint64_t v[2];
        VU() {}
        VU(uint32_t u) : VUInt(u) {}
    };

    unsigned long Flags;
    uint32_t pad04;
    uint64_t Bonus;
    VU value;

private:
    void ReleaseWeakRef();

public:
    CheckResult Convert2UInt32(unsigned long& r) const;

    int GetKind() const { return Flags & 0x1f; }

    bool IsWeakRef() const {
        return (Flags >> 9) & 1;
    }

    void Release() {
        if (GetKind() > 9) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    void SetUInt(uint32_t v) {
        Release();
        Flags = (Flags & 0xffffffe3) | 3;
        value = VU(v);
    }
};

namespace ClassTraits {
namespace fl {

class uint {
public:
    bool CoerceValue(const Value& value, Value& result) const;
};

bool uint::CoerceValue(const Value& value, Value& result) const
{
    unsigned long r;
    if (value.Convert2UInt32(r)) {
        result.SetUInt(r);
        return true;
    }
    return false;
}

} // namespace fl
} // namespace ClassTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_uint_CoerceValue

// @f4 0x142182760
namespace ns_Scaleform_GFx_AS3_Impl_CompareAsString_Compare {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    // src: Scaleform (String)
    class String
    {
    public:
        static int CompareNoCase(const char* a, const char* b);
    };

    namespace GFx
    {
        // src: Scaleform (ASStringNode)
        struct ASStringNode
        {
            const char* pData;      // 00
        };

        // src: Scaleform (ASConstString)
        class ASConstString
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
            unsigned int GetLength() const;
            int LocaleCompare_CaseCheck(const char* pstr, UPInt len, bool caseSensitive) const;
            int LocaleCompare_CaseCheck(const ASConstString& str, bool caseSensitive) const
            {
                return LocaleCompare_CaseCheck(str.ToCStr(), str.GetLength(), caseSensitive);
            }

            ASStringNode* pNode;    // 00
        };

        // src: Scaleform (ASString)
        class ASString : public ASConstString
        {
        };

        namespace AS3
        {
            namespace Impl
            {
                // src: PC_PDB_2019 (CompareAsString)
                class CompareAsString
                {
                public:
                    int Compare(const ASString& a, const ASString& b) const;

                    const bool Desc;                // 00
                    const bool CaseInsensitive;     // 01
                    const bool UseLocale;           // 02
                };

                // src: PC_PDB_2019 0x142182760
                int CompareAsString::Compare(const ASString& a, const ASString& b) const
                {
                    if (UseLocale)
                    {
                        if (Desc)
                            return b.LocaleCompare_CaseCheck(a, !CaseInsensitive);
                        return a.LocaleCompare_CaseCheck(b, !CaseInsensitive);
                    }

                    int result;
                    if (CaseInsensitive)
                        result = String::CompareNoCase(a.ToCStr(), b.ToCStr());
                    else
                        result = strcmp(a.ToCStr(), b.ToCStr());
                    return Desc ? -result : result;
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_CompareAsString_Compare

// @f4 0x142183030
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_String_Compare {
namespace Scaleform {

namespace UTF8Util {

// Returns the next UTF-8 character and advances the buffer past it.
unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);

// Same as DecodeNextChar_Advance0, but leaves the buffer on the terminating
// zero character instead of stepping over it.
inline unsigned long DecodeNextChar(const char** putf8Buffer)
{
    unsigned long ch = DecodeNextChar_Advance0(putf8Buffer);
    if (ch == 0)
        (*putf8Buffer)--;
    return ch;
}

}  // namespace UTF8Util

namespace GFx {

class ASStringNode
{
public:
    const char* pData;
    unsigned    Size;
    unsigned    HashFlags;
    int         RefCount;
};

class ASString;

class ASConstString
{
protected:
    ASStringNode* pNode;

public:
    explicit ASConstString(ASStringNode* pnode) : pNode(pnode) {}

    const char* ToCStr() const { return pNode->pData; }

    bool operator == (const ASConstString& str) const { return pNode == str.pNode; }
    bool operator != (const ASConstString& str) const { return pNode != str.pNode; }
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* pnode) : ASConstString(pnode) {}

    bool operator == (const ASString& str) const { return pNode == str.pNode; }
    bool operator != (const ASString& str) const { return pNode != str.pNode; }
};

namespace AS3 {
namespace InstanceTraits {
namespace fl {

class String
{
public:
    static long Compare(Scaleform::GFx::ASString& l, Scaleform::GFx::ASString& r);
};

// src: PC_PDB_2019 0x142183030
long String::Compare(Scaleform::GFx::ASString& l, Scaleform::GFx::ASString& r)
{
    long result = 0;

    if (l == r)
        return 0;

    const char* l_str = l.ToCStr();
    const char* r_str = r.ToCStr();

    // Character by character, since the difference in character values is
    // part of the result.
    unsigned long l_char = Scaleform::UTF8Util::DecodeNextChar(&l_str);
    unsigned long r_char = Scaleform::UTF8Util::DecodeNextChar(&r_str);

    while (!result && l_char && r_char)
    {
        result = r_char - l_char;

        if (!result)
        {
            l_char = Scaleform::UTF8Util::DecodeNextChar(&l_str);
            r_char = Scaleform::UTF8Util::DecodeNextChar(&r_str);
        }
    }

    if (!result && l_char != r_char)
    {
        // Equal so far, but one of the strings ended here.
        if (r_char == 0)
            result = -1;
        else
            result = 1;
    }

    return result;
}

}  // namespace fl
}  // namespace InstanceTraits
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_String_Compare

// @f4 0x142183180
namespace ns_Scaleform_GFx_AS3_Classes_fl_Boolean_Construct {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142183180
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class StringDataPtr
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template <typename T>
class Pickable
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
namespace Abc
{
    typedef SInt32 SInd;
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
public:
    void SetBool(bool v)
    {
        Release();
        SetKind(kBoolean);
        value = v;
    }
public:
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
public:
    bool Convert2Boolean() const;
public:
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    void ReleaseInternal();
    void ReleaseWeakRef();
    inline
    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
private:
    inline
    void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
    }
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
};
class Class : public Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
public:
    typedef Value ValueType;
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Classes { namespace fl
{
    class Boolean : public Class
    {
    public:
        virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall = false);
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Classes { namespace fl
{
    void Boolean::Construct(Value& result, unsigned argc, const Value* argv, bool )
    {
        if (argc > 0)
            result.SetBool(argv[0].Convert2Boolean());
        else
            result.SetBool(false);
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Boolean_Construct

// @f4 0x142183220
namespace ns_Scaleform_GFx_AS3_Classes_Function_Construct {
namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 0x1421aca00; reference count layout inferred from its callers.
class ASStringNode
{
public:
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    int RefCount;

    void ReleaseNode();
};

// src: reasoned name for the string handle owned by VM::Error.
class ASString
{
public:
    ~ASString()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0) {
            node->ReleaseNode();
        }
    }

private:
    ASStringNode* pNode;
};

namespace AS3 {

class Value;

// src: PC_PDB_2019 0x14205fb80
class VM
{
public:
    // src: reasoned name for rejecting arguments to the Function constructor.
    enum ErrorID {
        FunctionConstructorArgumentsError = 0x42a
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID Id;
        ASString Message;
    };
};

extern "C" void Scaleform_GFx_AS3_VM_ThrowEvalError(VM* vm, const VM::Error& error);

// src: reasoned partial layout through the owning virtual machine.
class Traits
{
public:
    virtual ~Traits();

    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    VM* pVM;
};

// src: PC_PDB_2019 0x1420863e0; traits member inferred from the access to the virtual machine.
class Class
{
public:
    virtual void Construct(Value& _this, unsigned int argc, const Value* argv, bool extCall);

protected:
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    Traits* pTraits;
};

namespace Classes {

class Function : public Class
{
public:
    virtual void Construct(Value& _this, unsigned int argc, const Value* argv, bool extCall);
};

// src: PC_PDB_2019 0x142183220
void Function::Construct(Value& _this, unsigned int argc, const Value* argv, bool extCall)
{
    if (argc > 0) {
        VM& vm = *pTraits->pVM;
        Scaleform_GFx_AS3_VM_ThrowEvalError(&vm, VM::Error(VM::FunctionConstructorArgumentsError, vm));
        return;
    }
    Class::Construct(_this, argc, argv, extCall);
}

}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_Function_Construct

// @f4 0x142183290
namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_Construct {
namespace Scaleform {
template <class T> class Pickable
{
public:
    T* pV;
    Pickable(T* v) : pV(v) {}
    Pickable(const Pickable& s) : pV(s.pV) {}
};
namespace GFx {
namespace AS3 {

class Object;
class Value
{
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    void* value[2];
    void Pick(Object* v);
};

class VM;
class Traits_1
{
public:
    char pad[0x80];
    VM* pVM;
};

class Object
{
public:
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
    virtual void Construct(Value& result, unsigned int argc, const Value* argv, bool);
    virtual void v21(Value& result, unsigned int argc, const Value* argv, bool);
    char pad[0x20];
    Traits_1* pTraits;
};

namespace Instances {
namespace fl {
class Object : public AS3::Object
{
};
}
}

class VM
{
public:
    Pickable<Instances::fl::Object> MakeObject() const;
};

namespace Instances {
class FunctionBase : public fl::Object
{
public:
    virtual void Construct(Value& result, unsigned int argc, const Value* argv, bool);
};

// src: PC_PDB_2019 0x142183290
void FunctionBase::Construct(Value& result, unsigned int argc, const Value* argv, bool)
{
    Traits_1* t = pTraits;
    VM& vm = *t->pVM;
    result.Pick(vm.MakeObject().pV);
    v21(result, argc, argv, true);
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_Construct

// @f4 0x142183310
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObject_Construct {
struct Local;
struct RefObj;

struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct TempResult
{
    void* unk00;
    RefCounted* unk08;
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    void* unk80;
};

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Holder* unk28;
};
void* Scaleform_GFx_AS3_VM_Error_ctor(Local*,int,void*);
void Scaleform_GFx_AS3_VM_ThrowTypeError(void* obj, void* result);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefObj*);

void Scaleform_GFx_AS3_Instances_fl_GlobalObject_Construct(Owner* self)
{
    Holder* holder = self->unk28;
    void* obj = holder->unk80;
    TempResult temp;
    void* result = Scaleform_GFx_AS3_VM_Error_ctor((Local*)&temp, 0x3ef, obj);
    Scaleform_GFx_AS3_VM_ThrowTypeError(obj, result);
    RefCounted* ref = temp.unk08;
    if (--ref->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefObj*)ref);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObject_Construct

// @f4 0x142183360
namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_Construct {
struct Local;
struct RefObj;

struct RefCounted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct ObjectHandle {
    void* unk00;
    RefCounted* refObj;
};

struct Inner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    void* unk80;
};

struct Outer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Inner* inner;
};
void* Scaleform_GFx_AS3_VM_Error_ctor(Local*,int,void*);
void Scaleform_GFx_AS3_VM_ThrowTypeError(void* arg, void* result);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefObj*);

void Scaleform_GFx_AS3_Classes_fl_Math_Construct(Outer* object)
{
    Inner* inner = object->inner;
    void* unk80 = inner->unk80;

    ObjectHandle local;
    void* result = Scaleform_GFx_AS3_VM_Error_ctor((Local*)&local, 0x434, unk80);
    Scaleform_GFx_AS3_VM_ThrowTypeError(unk80, result);

    RefCounted* refObj = local.refObj;
    if (--refObj->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefObj*)refObj);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_Construct

// @f4 0x1421835d0
namespace ns_Scaleform_GFx_AS3_Classes_fl_Number_Construct {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

// src: PDB 1.10.155 - Scaleform::GFx::AS3::Value
struct Value
{
    int Flags;                 // 0x00
    unsigned __int64 Bonus;    // 0x08
    union VU
    {
        VU(double v) { VNumber = v; }
        double VNumber;        // 0x10
        struct
        {
            unsigned __int64 _1; // 0x10
            double _2;           // 0x18
        } VS;
    } value;
};

// src: PDB 1.10.155 - Scaleform::GFx::AS3::CheckResult
struct CheckResult
{
    bool Result;
};

struct ASStringNode
{
    unsigned char pad00[0x18];
    int RefCount;              // 0x18
};

struct VM;

struct Traits
{
    unsigned char pad00[0x80];
    VM* pVM;                   // 0x80
};

namespace Classes
{
namespace fl
{

// src: PC_PDB_2019 0x1421835d0
class Number
{
public:
    virtual void Construct(Value& result, unsigned int argc, const Value* argv, bool formal);

private:
    unsigned char pad08[0x20];
    Traits* pTraits;           // 0x28
};

}
}
}
}
}

extern "C" {
void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* value);                                            // Value::ReleaseInternal
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* value);                                            // Value::ReleaseWeakRef
Scaleform::GFx::AS3::CheckResult* Scaleform_GFx_AS3_Value_Convert2Number(const Scaleform::GFx::AS3::Value* value,
                                                Scaleform::GFx::AS3::CheckResult* result,
                                                double& outNumber);                              // Value::Convert2Number
void Scaleform_GFx_AS3_Value_SetNumber(Scaleform::GFx::AS3::Value* value, double number);                             // Value::SetNumber
void* Scaleform_GFx_AS3_VM_Error_ctor(void* error, unsigned int errorId, void* vm);                                 // VM::Error::Error
void Scaleform_GFx_AS3_VM_ThrowArgumentError(void* vm, void* error);                                                        // VM::ThrowError
void Scaleform_GFx_ASStringNode_ReleaseNode(Scaleform::GFx::AS3::ASStringNode* node);                                      // ASStringNode::ReleaseNode
}

struct VMError
{
    int id;
    int pad;
    Scaleform::GFx::AS3::ASStringNode* pNode;
};


// src: PC_PDB_2019 0x1421835d0
void Scaleform::GFx::AS3::Classes::fl::Number::Construct(
    Scaleform::GFx::AS3::Value& result, unsigned int argc,
    const Scaleform::GFx::AS3::Value* argv, bool)
{
    if (argc == 0)
    {
        int flags = result.Flags;
        if ((flags & 0x1f) > 9)
        {
            unsigned char weakRef = static_cast<unsigned char>(static_cast<unsigned int>(flags) >> 9);
            if ((weakRef & 1) != 0)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&result);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
        }
        result.Flags = (result.Flags & static_cast<int>(0xffffffe4u)) | 4;
        result.value = 0.0;
    }
    else if (argc == 1)
    {
        double v;
        Scaleform::GFx::AS3::CheckResult check;
        if (Scaleform_GFx_AS3_Value_Convert2Number(argv, &check, v)->Result)
            Scaleform_GFx_AS3_Value_SetNumber(&result, v);
    }
    else
    {
        Scaleform::GFx::AS3::VM* vm = this->pTraits->pVM;
        VMError err;
        void* pErr = Scaleform_GFx_AS3_VM_Error_ctor(&err, 0x427, vm);
        Scaleform_GFx_AS3_VM_ThrowArgumentError(vm, pErr);
        Scaleform::GFx::AS3::ASStringNode* node = err.pNode;
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Number_Construct

// @f4 0x1421837b0
namespace ns_Scaleform_GFx_AS3_Classes_fl_QName_Construct {
void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(__int64, __int64);
void Scaleform_GFx_AS3_Class_Construct(__int64, __int64, int, __int64, unsigned char);
__int64 Scaleform_GFx_AS3_VM_GetValueTraits(__int64, __int64);

void Scaleform_GFx_AS3_Classes_fl_QName_Construct(__int64 obj, __int64 value, int value2, __int64 value3, unsigned char flag)
{
    __int64 value4;
    __int64 ptr;
    if (value2 == (unsigned int)1) {
        value4 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x28) + 0x80);
        ptr = Scaleform_GFx_AS3_VM_GetValueTraits(value4, value3);
        if (*(int*)((char*)ptr + 0x78) == 12) {
            if (((unsigned char)(unsigned int)value2 & (unsigned char)~(unsigned char)((unsigned char)(unsigned int)*(unsigned char*)((char*)ptr + 0x70) >> 5)) != 0) {
                Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(value, value3);
                goto done;
            }
        }
    }
    Scaleform_GFx_AS3_Class_Construct(obj, value, (unsigned int)value2, value3, (unsigned char)(unsigned int)flag);
    done:
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_QName_Construct

// @f4 0x142183d30
namespace ns_Scaleform_GFx_AS3_Classes_fl_XMLList_Construct {
void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(__int64, __int64);
void Scaleform_GFx_AS3_Class_Construct(__int64, __int64, int, __int64, unsigned char);
__int64 Scaleform_GFx_AS3_VM_GetValueTraits(__int64, __int64);

void Scaleform_GFx_AS3_Classes_fl_XMLList_Construct(__int64 obj, __int64 value, int value2, __int64 value3, unsigned char flag)
{
    __int64 value4;
    __int64 ptr;
    if (value2 == (unsigned int)1) {
        value4 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x28) + 0x80);
        ptr = Scaleform_GFx_AS3_VM_GetValueTraits(value4, value3);
        if (*(int*)((char*)ptr + 0x78) == 14) {
            if (((unsigned char)(unsigned int)value2 & (unsigned char)~(unsigned char)((unsigned char)(unsigned int)*(unsigned char*)((char*)ptr + 0x70) >> 5)) != 0) {
                Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(value, value3);
                goto done;
            }
        }
    }
    Scaleform_GFx_AS3_Class_Construct(obj, value, (unsigned int)value2, value3, (unsigned char)(unsigned int)flag);
    done:
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_XMLList_Construct

// @f4 0x142183dc0
namespace ns_Scaleform_GFx_AS3_Classes_fl_int_Construct {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        int iValue;
        unsigned int uiValue;
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

namespace Classes
{
namespace fl
{
class int_
{
public:
    virtual void Construct(Value& result, unsigned int argc, const Value* argv, bool);

    unsigned char m_pad_0008[0x20];         // +0x08
};
}
}
}
}
}

extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, int* apiValue);
extern "C" void Scaleform_GFx_AS3_Value_SetSInt32(void* apValue, int aiValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x142183dc0
void Scaleform::GFx::AS3::Classes::fl::int_::Construct(
    Scaleform::GFx::AS3::Value& result, unsigned int argc, const Scaleform::GFx::AS3::Value* argv, bool)
{
    if (argc != 0)
    {
        int iValue;
        CheckResult check;
        if (*reinterpret_cast<unsigned char*>(Scaleform_GFx_AS3_Value_Convert2Int32(&argv[0], &check, &iValue)) == 0)
            return;
        Scaleform_GFx_AS3_Value_SetSInt32(&result, iValue);
        return;
    }
    if ((result.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(result.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&result);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
    }
    result.Flags &= 0xffffffe2;
    result.Flags |= 2;
    Scaleform::GFx::AS3::Value::VU temp;
    temp.iValue = 0;
    result.value = temp;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_int_Construct

// @f4 0x142183e40
namespace ns_Scaleform_GFx_AS3_Classes_fl_uint_Construct {
namespace Scaleform { namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) throw() : Result(r) {}
    bool operator!() const throw() { return !Result; }
    bool Result;
};

class Value;
}}}
void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* v) throw();
namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& v) const;
    void SetUInt32(unsigned long v);

    int GetKind() const { return Flags & 0x1f; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
private:
    void ReleaseWeakRef() throw();
public:

    void ReleaseOld() throw()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    union VU
    {
        unsigned long VUInt;
        void* ptr;
        double d;
        char raw[16];
    };

    unsigned long Flags;
    char pad04[4];
    void* Bonus;
    VU value;
};

namespace Classes { namespace fl {

class uint
{
public:
    virtual void Construct(Value& result, unsigned int argc, const Value* argv, bool);
};

// src: PC_PDB_2019 0x142183e40
void uint::Construct(Value& result, unsigned int argc, const Value* argv, bool)
{
    if (argc)
    {
        unsigned long v;
        if (!argv->Convert2UInt32(v))
            return;
        result.SetUInt32(v);
    }
    else
    {
        result.ReleaseOld();
        result.Flags = (result.Flags & 0xffffffe3) | 3;
        Value::VU vu;
        vu.VUInt = 0;
        result.value = vu;
    }
}

} }

}}}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_uint_Construct

// @f4 0x142184040
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_CreateStringFromCStr {
struct RefCounted {
    uint8_t pad[0x18];
    long refCount;
};

struct Owner {
    uint8_t pad[0x208];
    RefCounted* table;
};

RefCounted* Scaleform_GFx_ASStringManager_CreateStringNode_char_u_int64(RefCounted* table, const char* str, intptr_t length);

RefCounted** Scaleform_GFx_AS3_InstanceTraits_fl_CreateStringFromCStr(RefCounted** out, Owner* owner, const char* str, const char* end)
{
    int length;
    if (end == 0)
        length = (int)strlen(str);
    else
        length = (int)(end - str);
    if (length >= 1)
    {
        RefCounted* result = Scaleform_GFx_ASStringManager_CreateStringNode_char_u_int64(owner->table, str, length);
        *out = result;
        ++result->refCount;
        return out;
    }
    RefCounted* empty = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(owner->table) + 0x40);
    *out = empty;
    ++empty->refCount;
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_CreateStringFromCStr

// @f4 0x1421843a0
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_CutMultipleAt {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    unsigned __int64 m0;
    uint8_t pad8[0x8];
    unsigned __int64 m10;
    uint8_t pad18[0x20];
    unsigned __int64 m38;
    unsigned __int64 m40;
};

struct Object2
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned char m10;
    uint8_t pad11[0x27];
    unsigned char m38;
    uint8_t pad39[0x7];
    void* __restrict m40;
    uint8_t pad48[0x10];
    unsigned char m58;
    uint8_t pad59[0x7];
    void* __restrict m60;
};

struct Object3
{
    void* m0;
};

struct StackObj20
{
    void* m0;
    unsigned __int64 m8;
};

extern "C" void Scaleform_ArrayDataDH_PushBack_Scaleform_GFx_AS3_Value(void*, unsigned __int64);
extern "C" void Scaleform_HashSetBase_Set_AS3_Obj_All(void*, void*, void*);
extern "C" void Scaleform_GFx_AS3_Impl_SparseArray_CutHash(Object*, void*, void*, void*);
extern "C" void Scaleform_ArrayBase_RemoveMultipleAt_AS3_Obj_All(void*, void*, unsigned __int64);

void Scaleform_GFx_AS3_Impl_SparseArray_CutMultipleAt(Object* __restrict apArg1, unsigned __int64 apArg2, unsigned __int64 apArg3, Object2* apArg4)
{
    StackObj20 tmp;
    if (apArg3)
    {
        if (apArg2 < apArg1->m40)
        {
            auto t2 = apArg1->m40;
            auto t1 = apArg1->m40;
            unsigned __int64 value11 = apArg3 < t1 - apArg2 ? apArg3 : t2 - apArg2;
            if (0 != apArg4)
            {
                unsigned __int64 value9;
                value9 = value11;
                unsigned __int64 value10 = value11 + apArg2;
                if (apArg2 < value10)
                {
                    unsigned __int64 value = value11;
                    unsigned __int64 cur = apArg2 << 5;
                    unsigned __int64 value2 = value10 - apArg2;
                    unsigned __int64 cur2 = value2;
                    do
                    {
                        void* old = apArg4->m0;
                        unsigned __int64 item;
                        item = (apArg1->m38) + cur;
                        if (old == apArg4->m40)
                        {
                            Scaleform_ArrayDataDH_PushBack_Scaleform_GFx_AS3_Value(&apArg4->m38, item);
                        }
                        else
                        {
                            Object3* sub = (Object3*)&apArg4->m10;
                            (&sub->m0)[0] = old;
                            tmp.m8 = item;
                            tmp.m0 = sub;
                            Scaleform_HashSetBase_Set_AS3_Obj_All(&apArg4->m58, (apArg4->m60), &tmp);
                        }
                        ++(*(__int64*)&apArg4->m0);
                        cur = cur + 0x20;
                        cur2 = cur2 - 1;
                    } while (0 != cur2);
                    value9 = value;
                }
                value11 = value9;
            }
            Scaleform_ArrayBase_RemoveMultipleAt_AS3_Obj_All(&apArg1->m38, (void *)(apArg2), value11);
        }
        Scaleform_GFx_AS3_Impl_SparseArray_CutHash(apArg1, (void *)(apArg2), (void *)(apArg3), apArg4);
        apArg1->m0 = apArg1->m10 != 0 ? apArg1->m10 + 1 : apArg1->m40;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_CutMultipleAt

// @f4 0x1421844c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_DateFromTime {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class Date
{
public:
    static double YearFromTime(double time);
    static int MonthFromYearDay(int year, int day);
    static int DateFromTime(double time);
    static bool IsLeapYear(int year)
    {
        return (year % 4 == 0) && ((year % 100 != 0) || (year % 400 == 0));
    }
};
}}}}}

// Cumulative day counts at the end of each month, normal year then leap year
// (read-only table in the executable, not bound to a name).
extern const int Scaleform_GFx_AS3_Instances_fl_Date_Months[2][12];

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

// src: PC_PDB_2019 0x1421844c0
int Date::DateFromTime(double time)
{
    double year = YearFromTime(time);
    double day = floor(time / 86400000.0);
    double dayFromYear = 365.0 * (year - 1970.0) + floor((year - 1969.0) * 0.25)
                       - floor((year - 1901.0) / 100.0) + floor((year - 1601.0) / 400.0);
    int dayInYear = (int)(day - dayFromYear);
    int y = (int)year;
    int leap = IsLeapYear(y);
    int month = MonthFromYearDay(y, dayInYear);
    dayInYear++;
    if (month > 0)
        dayInYear -= Scaleform_GFx_AS3_Instances_fl_Date_Months[leap != 0][month - 1];
    return dayInYear;
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_DateFromTime

// @f4 0x142184620
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_DayFromYear {
double Scaleform_GFx_AS3_Instances_fl_Date_DayFromYear(double year)
{
    double a = floor((year - 1969.0) * 0.25);
    double b = (year - 1970.0) * 365.0;
    double c = floor((year - 1901.0) / 100.0);
    double d = floor((year - 1601.0) / 400.0);
    return a + b - c + d;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_DayFromYear

// @f4 0x1421846c0
namespace ns_Scaleform_GFx_AS3_XMLParser_DeclExpatCallback {
namespace Scaleform { namespace GFx { namespace AS3 { class XMLParser { public: enum Kind { Kind4 = 4 }; void SetKind4() { SetNodeKind(Kind4); } private: void SetNodeKind(Kind); }; }}}

void Scaleform_GFx_AS3_XMLParser_DeclExpatCallback(Scaleform::GFx::AS3::XMLParser* parser)
{
    parser->SetKind4();
}
}   // namespace ns_Scaleform_GFx_AS3_XMLParser_DeclExpatCallback

// @f4 0x1421846d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_DeepCopy {
extern void Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstance_AS3_Obj_All(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_GFx_AS3_Instances_fl_XML_DeepCopy(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstance_AS3_Obj_All((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(argument1 + 0x40), (uint64_t)(argument3));
  return argument2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_DeepCopy

// @f4 0x142184700
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_DeepCopy {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
    uint8_t pad41[0xf];
    void* m50; // +0x50
    unsigned char m58; // +0x58
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x30];
    Object4* m30; // +0x30
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(int, int);
};

struct Object5
{
    void* m0; // +0x0
};

void* Scaleform_GFx_AS3_Instances_fl_XMLAttr_ctor(void*, void*, void*, void*, void*, void*);

void* Scaleform_GFx_AS3_Instances_fl_XMLAttr_DeepCopy(Object* apArg1, Object5* apArg2, void* apArg3)
{
    void* value = apArg1->m28;
    void* value2 = apArg1->m50;
    void* result = apArg1->m28->m80->m30->vf10(0 + 0x60, 0);
    if (result != 0)
    {
        void* result2 = Scaleform_GFx_AS3_Instances_fl_XMLAttr_ctor(result, value, value2, &apArg1->m40, &apArg1->m58, apArg3);
        apArg2->m0 = result2;
    }
    else
    {
        apArg2->m0 = 0;
    }
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_DeepCopy

// @f4 0x1421847a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLComment_DeepCopy {
// src: PC_PDB_2019 type names and XML layout, with inferred fields for the allocator and reference counts.
namespace Scaleform
{
struct AllocInfo;
class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;
    struct RootStats;

    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void getUserDebugStats(RootStats* stats) const;
    virtual void releaseCachedMem();
    virtual void ultimateCheck();
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, const AllocInfo* info);
};

template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
};

class ASString
{
public:
    ASString(const ASString& text) : pNode(text.pNode)
    {
        ++pNode->RefCount;
    }

private:
    ASStringNode* pNode;
};

namespace AS3
{
class VM
{
    uintptr_t VMFlags;
    void* File;
    void* Movie;
    void* UI;
    void* StringManager;
    void* Collector;

public:
    MemoryHeap* pHeap;
};

namespace InstanceTraits
{
class Traits
{
    void* VirtualMethods;
    void* GCNext;
    void* GCPrev;
    void* Collector;
    uintptr_t RefCount;
    void* Parent;
    void* Name;
    void* Namespace;
    void* Constructor;
    void* Slots;
    void* VTable;
    void* Interfaces;
    void* TypeInfo;
    uintptr_t Flags;
    uintptr_t FixedMemSize;
    void* Class;

public:
    VM* pVM;
};
}

class Instance
{
public:
    Instance(InstanceTraits::Traits& traits) throw();
    virtual ~Instance();

    void AddRef() const
    {
        const unsigned refCountMask = 0x8FBFFFFF;
        RefCount = (RefCount + 1) & refCountMask;
    }

protected:
    void* GCNext;
    void* GCPrev;
    void* Collector;
    mutable unsigned RefCount;
    InstanceTraits::Traits* pTraits;
    void* Prototype;
    void* DynamicSlots;
};

template <class T>
class SPtr
{
public:
    explicit SPtr(T* value) : pObject(value)
    {
        if (pObject)
            pObject->AddRef();
    }

private:
    T* pObject;
};

namespace Instances
{
namespace fl
{
// src: XML and XMLComment dispatch tables.
extern const void* const Scaleform_GFx_AS3_Instances_fl_XML_vftable[];
extern const void* const Scaleform_GFx_AS3_Instances_fl_XMLComment_vftable[];

class Object : public Instance
{
protected:
    Object(InstanceTraits::Traits& traits) : Instance(traits) {}
};

class XML : public Object
{
public:
    virtual Pickable<XML> DeepCopy(XML* parent);

protected:
    XML(InstanceTraits::Traits& traits, const ASString& text, XML* parent)
        : Object(traits), Text(InitializeText(text)), Parent(parent)
    {
    }

    const ASString& InitializeText(const ASString& text)
    {
        const void* table = Scaleform_GFx_AS3_Instances_fl_XML_vftable;
        memcpy(static_cast<void*>(this), &table, sizeof(table));
        return text;
    }

    ASString Text;
    SPtr<XML> Parent;
};

class XMLComment : public XML
{
public:
    XMLComment(InstanceTraits::Traits& traits, const ASString& text, XML* parent)
        : XML(traits, text, parent)
    {
        const void* table = Scaleform_GFx_AS3_Instances_fl_XMLComment_vftable;
        memcpy(static_cast<void*>(this), &table, sizeof(table));
    }

    virtual Pickable<XML> DeepCopy(XML* parent);

    static void operator delete(void* memory, MemoryHeap* heap);

    static void* operator new(size_t size, MemoryHeap* heap) throw()
    {
        return heap->Alloc(size, nullptr);
    }
};

// src: PC_PDB_2019 0x1421847a0
Pickable<XML> XMLComment::DeepCopy(XML* parent)
{
    InstanceTraits::Traits& traits = *pTraits;
    return Pickable<XML>(new (traits.pVM->pHeap) XMLComment(traits, Text, parent));
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLComment_DeepCopy

// @f4 0x142184860
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_DeepCopy {
namespace Scaleform {

// src: PC_PDB_2019 0x142184860
template <class T>
class Pickable {
public:
    Pickable(T* pointer) : pV(pointer) {}
    T* GetPtr() const { return pV; }

private:
    T* pV;
};

// src: PC_PDB_2019 0x14210ebf0
class RefCountVImpl {
public:
    void AddRef();
    void Release();
};

struct AllocInfo;
struct HeapDesc;
class MemoryHeap {
public:
    // src: reasoned names for heap services and unconfirmed virtual slots
    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&);
    virtual void SetLimit(size_t);
    virtual void SetLimitHandler(void*);
    virtual void AddRef();
    virtual void Release();
    virtual void HeapService6();
    virtual void HeapService7();
    virtual void HeapService8();
    virtual void HeapService9();
    virtual void* Alloc(size_t size, const AllocInfo* info);
};

template <class T, int Stat>
struct AllocatorLH {};

struct ArrayDefaultPolicy {
    size_t Capacity; // src: size policy follows the array's data and size
};

// src: PC_PDB_2019 0x1420cbbf0
template <class T, class Allocator, class SizePolicy>
class ArrayDataBase {
public:
    void ResizeNoConstruct(const void* heapAddress, size_t size);

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

template <class T, int Stat, class SizePolicy>
class ArrayLH {
public:
    size_t GetSize() const { return Storage.Size; }
    const T& operator[](size_t index) const { return Storage.Data[index]; }
    void PushBack(const T& item)
    {
        Storage.ResizeNoConstruct(this, Storage.Size + 1);
        new (&Storage.Data[Storage.Size - 1]) T(item);
    }

private:
    ArrayDataBase<T, AllocatorLH<T, Stat>, SizePolicy> Storage;
};

namespace GFx {

class ASStringManager;

// src: PC_PDB_2019 0x1421aca00, layout inferred from string reference operations
class ASStringNode {
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    void ReleaseNode();

private:
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
    unsigned HashFlags;
};

class ASString {
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    void Release() { pNode->Release(); }

    ASString& operator=(const ASString& other)
    {
        ASStringNode* node = other.pNode;
        node->AddRef();
        pNode->Release();
        pNode = node;
        return *this;
    }

private:
    ASStringNode* pNode;
};

// src: reasoned names for the string manager and its embedded empty node
class ASStringManager {
public:
    ASString CreateEmptyString() { return ASString(&EmptyStringNode); }

private:
    MemoryHeap* pHeap;
    void* pStringSet;
    void* pNodePages;
    void* pTextPages;
    void* pFreeNodes;
    void* pFreeText;
    uintptr_t ReservedManagerState;
    uintptr_t ReservedPageState;
    ASStringNode EmptyStringNode;
};

namespace AS3 {

class VM;
class Class;
namespace Instances {
namespace fl {
class XML;
class XMLAttr;
class Namespace;
}
}

namespace Abc {
enum NamespaceKind { NS_Public };
}

// src: PC_PDB_2019 0x142063980, built-in string count from the constructor specialization
class StringManager {
public:
    ASString CreateEmptyString() const { return pManager->CreateEmptyString(); }

private:
    ASStringNode* Builtins[65];
    ASStringManager* pManager;
};

// src: PC_PDB_2019 0x142080fd0
class Value {
public:
    static const Value& GetUndefined();
    void Assign(const Value& other);

private:
    uint64_t Flags;
    uint64_t Payload;
};

// src: PC_PDB_2019 0x1420b77d0, other member names inferred from use
class VM {
public:
    Pickable<Instances::fl::Namespace> MakeNamespace(Abc::NamespaceKind kind, const ASString& uri, const Value& prefix) const;
    StringManager& GetStringManager() const { return *pStringManager; }
    MemoryHeap* GetHeap() const { return pHeap; }

private:
    uintptr_t ReservedVMState;
    uintptr_t ReservedExecutionState;
    StringManager* pStringManager;
    void* pUI;
    void* pCollector;
    void* pFileLoader;
    MemoryHeap* pHeap;
};

// src: PC_PDB_2019 0x1420c6790, count and tag meanings inferred from reference operations
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() const
    {
        RefCount = (RefCount + 1) & 0x8fbfffff;
    }
    void Release() const
    {
        if ((reinterpret_cast<uintptr_t>(this) & 1) == 0 && (RefCount & 0x3fffff) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

protected:
    virtual ~RefCountBaseGC();
    virtual void ForEachChild_GC() const;
    virtual void Finalize_GC();

private:
    void ReleaseInternal() const;
    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrev;
    void* pCollector;
    mutable unsigned RefCount;
    unsigned RootIndex;
};

template <class T>
class SPtr {
public:
    template <class U>
    SPtr(const Pickable<U>& pointer) : pObject(static_cast<T*>(pointer.GetPtr())) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    void Release()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }

private:
    T* pObject;
};

namespace InstanceTraits {

// src: PC_PDB_2019 0x142168280, VM member inferred from heap access
class Traits {
public:
    VM& GetVM() const { return *pVM; }

private:
    uintptr_t ReservedLifetimeState;
    uintptr_t ReservedCollectorLink;
    uintptr_t ReservedCollectorOwner;
    uintptr_t ReservedRootState;
    uintptr_t ReservedClassState;
    uintptr_t ReservedSlotState;
    uintptr_t ReservedSlotStorage;
    uintptr_t ReservedSlotCapacity;
    uintptr_t ReservedPropertyState;
    uintptr_t ReservedPropertyStorage;
    uintptr_t ReservedPropertyCapacity;
    uintptr_t ReservedNamespaceState;
    uintptr_t ReservedParentState;
    uintptr_t ReservedTypeState;
    uintptr_t ReservedMemberState;
    uintptr_t ReservedTraitState;
    VM* pVM;
};
}

namespace Classes {
namespace fl {

// src: reasoned names based on the XML settings used to filter copied children
class XML {
public:
    uintptr_t ReservedLifetimeState;
    uintptr_t ReservedCollectorLink;
    uintptr_t ReservedCollectorOwner;
    uintptr_t ReservedRootState;
    uintptr_t ReservedClassState;
    uintptr_t ReservedTraitState;
    uintptr_t ReservedSlotState;
    uintptr_t ReservedPrototypeState;
    uintptr_t ReservedConstructorState;
    uintptr_t ReservedMemberState;
    bool IgnoreComments;
    bool IgnoreProcessingInstructions;
};
}
}

namespace Instances {
namespace fl {

// src: PC_PDB_2019 0x14216cb90, names inferred from namespace assignment
class Namespace : public RefCountBaseGC<328> {
public:
    Namespace& operator=(const Namespace& other)
    {
        if (this != &other) {
            Prefix.Assign(other.Prefix);
            Uri = other.Uri;
            Kind = other.Kind;
            if (other.pOwner)
                other.pOwner->AddRef();
            if (pOwner)
                pOwner->Release();
            pOwner = other.pOwner;
        }
        return *this;
    }

private:
    uint64_t Kind : 4;
    uint64_t NamespaceFlags : 60;
    void* pFactory;
    ASString Uri;
    RefCountVImpl* pOwner;
    Value Prefix;
};

// src: PC_PDB_2019 XML hierarchy. Names of unused virtual slots are provisional.
class Object : public RefCountBaseGC<328> {
protected:
    virtual void AS3Constructor();
    virtual void Call();
    virtual void GetNextDynPropIndex();
    virtual void GetNextPropertyName();
    virtual void GetNextPropertyValue();
    virtual void GetDynamicProperty();
    virtual void FindDynamicSlot();
    virtual void AddDynamicSlotValuePair();
    virtual void InitializeOnDemand();
    virtual void HasProperty();
    virtual void GetProperty();
    virtual void SetProperty();
    virtual void DeleteProperty();
    virtual void ExecutePropertyUnsafe();
    virtual void GetDescendants();
    virtual void ObjectService18();
    virtual void ObjectService19();
    virtual void ObjectService20();
    virtual void ObjectService21();
    virtual void ObjectService22();
    virtual void ObjectService23();
    virtual void ObjectService24();
    virtual void ObjectService25();

    InstanceTraits::Traits* pTraits;
    void* pSlots;
    void* pVTable;
};

class XML : public Object {
public:
    enum Kind { kComment = 3, kProcessingInstruction = 4 };

    virtual Kind GetKind() const;
    virtual void GetName();
    virtual void GetNamespace();
    virtual void GetInScopeNamespaces();
    virtual void FindNamespaceByPrefix();
    virtual void FindNamespaceByURI();
    virtual void GetChildIndex();
    virtual void GetAttributes();
    virtual void ToXMLString();
    virtual Pickable<XML> DeepCopy(XML* parent);

protected:
    ASString Text;
    SPtr<XML> Parent;
};

class XMLAttr : public XML {};

class XMLElement : public XML {
public:
    XMLElement(InstanceTraits::Traits& traits, Namespace& ns, const ASString& text, XML* parent);
    virtual Pickable<XML> DeepCopy(XML* parent);

    void* operator new(size_t size, MemoryHeap* heap)
    {
        return heap->Alloc(size, 0);
    }
    void operator delete(void* memory, MemoryHeap* heap);
    void operator delete(void* memory);

private:
    SPtr<Namespace> Ns;
    ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy> Namespaces;
    ArrayLH<SPtr<XMLAttr>, 2, ArrayDefaultPolicy> Attrs;
    ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;
};

}
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {

extern Classes::fl::XML& Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(const InstanceTraits::Traits* traits);

namespace Instances {
namespace fl {

extern XMLElement* Scaleform_GFx_AS3_Instances_fl_XMLElement_ctor(void* memory, InstanceTraits::Traits& traits, Namespace& ns, const ASString& text,
                                 XML* parent);

// src: PC_PDB_2019 0x142184860
Pickable<XML> XMLElement::DeepCopy(XML* parent)
{
    Namespace& ns = *Ns;
    InstanceTraits::Traits& traits = *pTraits;
    void* memory = traits.GetVM().GetHeap()->Alloc(sizeof(XMLElement), 0);
    XMLElement* copy = memory ? Scaleform_GFx_AS3_Instances_fl_XMLElement_ctor(memory, traits, ns, Text, parent) : 0;

    const size_t attrCount = Attrs.GetSize();
    for (size_t i = 0; i < attrCount; ++i) {
        SPtr<XMLAttr> attr = Attrs[i]->DeepCopy(copy);
        copy->Attrs.PushBack(attr);
        attr.Release();
    }

    const size_t childCount = Children.GetSize();
    for (size_t i = 0; i < childCount; ++i) {
        const Classes::fl::XML& settings = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(&traits);
        if (Children[i]->GetKind() == kComment && settings.IgnoreComments)
            continue;
        if (Children[i]->GetKind() == kProcessingInstruction && settings.IgnoreProcessingInstructions)
            continue;

        SPtr<XML> child = Children[i]->DeepCopy(copy);
        copy->Children.PushBack(child);
        child.Release();
    }

    for (size_t i = 0; i < Namespaces.GetSize(); ++i) {
        VM& vm = pTraits->GetVM();
        ASString uri = vm.GetStringManager().CreateEmptyString();
        Pickable<Namespace> ns = vm.MakeNamespace(Abc::NS_Public, uri, Value::GetUndefined());
        uri.Release();
        SPtr<Namespace> entry = ns;
        *entry = *Namespaces[i];
        copy->Namespaces.PushBack(entry);
        entry.Release();
    }

    return Pickable<XML>(copy);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_DeepCopy

// @f4 0x142184cc0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_DeepCopy {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
    uint8_t pad41[0xf];
    unsigned char m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x30];
    Object4* m30; // +0x30
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(int, int);
};

struct Object5
{
    void* m0; // +0x0
};

void* Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_ctor(void*, void*, void*, void*, void*);

void* Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_DeepCopy(Object* apArg1, Object5* apArg2, void* apArg3)
{
    void* value = apArg1->m28;
    void* result = apArg1->m28->m80->m30->vf10(0 + 0x58, 0);
    if (result != 0)
    {
        void* result2 = Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_ctor(result, value, &apArg1->m40, &apArg1->m50, apArg3);
        apArg2->m0 = result2;
    }
    else
    {
        apArg2->m0 = 0;
    }
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_DeepCopy

// @f4 0x142184d40
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLText_DeepCopy {
// src: PC_PDB_2019 type names and XML layout, with inferred fields for the allocator and reference counts.
namespace Scaleform
{
struct AllocInfo;
class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;
    struct RootStats;

    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void getUserDebugStats(RootStats* stats) const;
    virtual void releaseCachedMem();
    virtual void ultimateCheck();
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, const AllocInfo* info);
};

template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
};

class ASString
{
public:
    ASString(const ASString& text) : pNode(text.pNode)
    {
        ++pNode->RefCount;
    }

private:
    ASStringNode* pNode;
};

namespace AS3
{
class VM
{
    uintptr_t VMFlags;
    void* File;
    void* Movie;
    void* UI;
    void* StringManager;
    void* Collector;

public:
    MemoryHeap* pHeap;
};

namespace InstanceTraits
{
class Traits
{
    void* VirtualMethods;
    void* GCNext;
    void* GCPrev;
    void* Collector;
    uintptr_t RefCount;
    void* Parent;
    void* Name;
    void* Namespace;
    void* Constructor;
    void* Slots;
    void* VTable;
    void* Interfaces;
    void* TypeInfo;
    uintptr_t Flags;
    uintptr_t FixedMemSize;
    void* Class;

public:
    VM* pVM;
};
}

class Instance
{
public:
    Instance(InstanceTraits::Traits& traits) throw();
    virtual ~Instance();

    void AddRef() const
    {
        const unsigned refCountMask = 0x8FBFFFFF;
        RefCount = (RefCount + 1) & refCountMask;
    }

protected:
    void* GCNext;
    void* GCPrev;
    void* Collector;
    mutable unsigned RefCount;
    InstanceTraits::Traits* pTraits;
    void* Prototype;
    void* DynamicSlots;
};

template <class T>
class SPtr
{
public:
    explicit SPtr(T* value) : pObject(value)
    {
        if (pObject)
            pObject->AddRef();
    }

private:
    T* pObject;
};

namespace Instances
{
namespace fl
{
// src: XML and XMLText dispatch tables.
extern const void* const Scaleform_GFx_AS3_Instances_fl_XML_vftable[];
extern const void* const Scaleform_GFx_AS3_Instances_fl_XMLText_vftable[];

class Object : public Instance
{
protected:
    Object(InstanceTraits::Traits& traits) : Instance(traits) {}
};

class XML : public Object
{
public:
    virtual Pickable<XML> DeepCopy(XML* parent);

protected:
    XML(InstanceTraits::Traits& traits, const ASString& text, XML* parent)
        : Object(traits), Text(InitializeText(text)), Parent(parent)
    {
    }

    const ASString& InitializeText(const ASString& text)
    {
        const void* table = Scaleform_GFx_AS3_Instances_fl_XML_vftable;
        memcpy(static_cast<void*>(this), &table, sizeof(table));
        return text;
    }

    ASString Text;
    SPtr<XML> Parent;
};

class XMLText : public XML
{
public:
    XMLText(InstanceTraits::Traits& traits, const ASString& text, XML* parent)
        : XML(traits, text, parent)
    {
        const void* table = Scaleform_GFx_AS3_Instances_fl_XMLText_vftable;
        memcpy(static_cast<void*>(this), &table, sizeof(table));
    }

    virtual Pickable<XML> DeepCopy(XML* parent);

    static void operator delete(void* memory, MemoryHeap* heap);

    static void* operator new(size_t size, MemoryHeap* heap) throw()
    {
        return heap->Alloc(size, nullptr);
    }
};

// src: PC_PDB_2019 0x142184d40
Pickable<XML> XMLText::DeepCopy(XML* parent)
{
    InstanceTraits::Traits& traits = *pTraits;
    return Pickable<XML>(new (traits.pVM->pHeap) XMLText(traits, Text, parent));
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLText_DeepCopy

// @f4 0x142184e00
namespace ns_Scaleform_GFx_AS3_XMLParser_DefaultExpatCallback {
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_XMLParser_DefaultExpatCallback()
{
}
}   // namespace ns_Scaleform_GFx_AS3_XMLParser_DefaultExpatCallback

// @f4 0x142184e10
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_DeleteByIndex {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_fl_XML_DeleteByIndex() {
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_DeleteByIndex

// @f4 0x142184e20
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_DeleteByIndex {
namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int Stat>
struct AllocatorLH {};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData {
    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class Data>
class ArrayBase : public Data
{
public:
    void RemoveAt(UPInt index) throw();
};

template <class T, int Stat, class SizePolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Stat>, SizePolicy> >
{
public:
    UPInt GetSize() const { return this->Size; }
    T& operator[](UPInt index) { return this->Data[index]; }
};

namespace GFx { namespace AS3 {

template <int N>
class RefCountBaseGC
{
    template <class T> friend class SPtr;
    void ReleaseInternal() const throw();
    char pad[0x18];
public:
    virtual ~RefCountBaseGC() throw();
    uint32_t RefCount;
};

template <class T>
class SPtr
{
public:
    ~SPtr() throw()
    {
        if (pObject)
            Release();
    }
    void SetNull() throw()
    {
        T* old = pObject;
        if (old)
        {
            if ((uintptr_t)old & 1)
                pObject = (T*)((uintptr_t)old - 1);
            else if (old->RefCount & 0x3FFFFF)
            {
                old->RefCount = old->RefCount - 1;
                old->ReleaseInternal();
            }
            pObject = 0;
        }
    }
    void Release() throw()
    {
        T* p = pObject;
        if ((uintptr_t)p & 1)
            pObject = (T*)((uintptr_t)p - 1);
        else if (p->RefCount & 0x3FFFFF)
        {
            p->RefCount = p->RefCount - 1;
            p->ReleaseInternal();
        }
    }
    T* pObject;
};

namespace Instances { namespace fl {

class XML : public RefCountBaseGC<328>
{
public:
    char pad24[0x48 - 0x28];
    SPtr<XML> pParent;          // 0x48
};

class XMLElement : public XML
{
public:
    virtual void DeleteByIndex(UPInt ind);

    char pad50[0x88 - 0x50];
    ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;     // 0x88
};

// src: PC_PDB_2019 0x142184e20
void XMLElement::DeleteByIndex(UPInt ind)
{
    if (ind < Children.GetSize())
    {
        XML* pChild = Children[ind].pObject;
        if (pChild)
            pChild->pParent.SetNull();
        Children.RemoveAt(ind);
    }
}

} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_DeleteByIndex

// @f4 0x142184ea0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_DeleteChildren {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_fl_XML_DeleteChildren() {
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_DeleteChildren

// @f4 0x142184eb0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_DeleteChildren {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142184eb0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p);
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i=0; i< count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH_POD : AllocatorBaseDH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    typedef Allocator                                   AllocatorType;
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if(newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    void    Clear()                     { Data.Resize(0); }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
    void    RemoveAt(UPInt index);
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template <typename T>
class Pickable
{
};
template<class C>
class Ptr
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
    typedef SPtr<T> SelfType;
public:
    SelfType& operator =(ObjType* p)
    {
        return SetPtr(p);
    }
public:
    SelfType& SetPtr(ObjType* p)
    {
        if (p != pObject)
        {
            if (p)
                p->AddRef();
            Release();
            pObject = p;
        }
        return *this;
    }
public:
    operator ObjType*() const
    {
        return pObject;
    }
private:
    void Release()
    {
        if (pObject)
        {
            if ((Scaleform::UPInt)pObject & 1)
                pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
struct ThunkInfo
{
};
class Value
{
public:
    typedef Double Number;
private:
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
};
template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
    template <typename T> friend class SPtr;
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    enum
    {
        Flag_InRootList     = 0x80000000u,
        Mask_State          = 0x7,
        Shift_State         = 28,
        Flag_DeleteLast     = 0x8000000,
        Flag_HasWeakRef     = 0x4000000,
        Flag_HasFinalize    = 0x2000000,
        Flag_InList         = 0x1000000,
        Flag_DelayedRelease = 0x0800000,
        Flag_ToBeFinalized  = 0x0400000,
        Mask_RefCount       = 0x03FFFFF
    };
    enum States
    {
        State_InUse     = 0,
        State_InCycle   = 1,
        State_Garbage   = 2,
        State_Root      = 3,
        State_Removed   = 4,
        State_TempInUse = 5
    };
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
    unsigned Decrement() const
    {;
        return ((--RefCount) & Mask_RefCount);
    }
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void ReleaseInternal() const;
private:
    void AddRef() const;
private:
    void Release() const;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
template <int Stat>
inline
void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;
    Decrement();
    ReleaseInternal();
}
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
private:
    struct Pair
    {
    };
};
class Traits : public GASRefCountBase, public Slots
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances
{
    namespace fl
    {
        class XMLAttr;
    }
}
namespace Instances { namespace fl
{
    class XML : public Instances::fl::Object
    {
    public:
        typedef ArrayLH<SPtr<Namespace> > NamespaceH;
    public:
        void SetParent(XML* parent) { Parent = parent;}
    protected:
        ASString    Text;
        SPtr<XML>   Parent;
    };
}}
namespace Instances { namespace fl
{
    class XMLElement : public XML
    {
    public:
        virtual void DeleteChildren(XML* child);
    private:
        SPtr<Namespace>         Ns;
        NamespaceH              Namespaces;
        ArrayLH<SPtr<XMLAttr> > Attrs;
        ArrayLH<SPtr<XML> >     Children;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    void XMLElement::DeleteChildren(XML* child)
    {
        const UPInt size = Children.GetSize();
        if (child)
        {
            for (UPInt i = 0; i < size; ++i)
            {
                XML* xml = Children[i];
                if (xml == child)
                {
                    if (xml)
                        xml->SetParent(0);
                    Children.RemoveAt(i);
                    break;
                }
            }
        }
        else
        {
            for (UPInt i = 0; i < size; ++i)
            {
                XML* xml = Children[i];
                if (xml)
                    xml->SetParent(0);
            }
            Children.Clear();
        }
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_DeleteChildren

// @f4 0x142184fe0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_DeleteProperty {
namespace Scaleform { namespace GFx { namespace AS3 {

class Multiname;

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

CheckResult GetArrayInd(const Multiname& prop_name, unsigned long& ind);

namespace Impl {

class SparseArray
{
public:
    enum OP { opInsert, opRemove };
    void RemoveMultipleAt(unsigned long long ind, unsigned long long num, OP op);

    unsigned long long Length;
};

}

class Object
{
public:
    virtual void vfn0();
    virtual CheckResult DeleteProperty(const Multiname& prop_name);
    char pad[0x38];
};

namespace Instances { namespace fl {

class Object : public AS3::Object
{
public:
};

class Array : public Object
{
public:
    virtual CheckResult DeleteProperty(const Multiname& prop_name);

    Impl::SparseArray SA;   // 0x40
};

// src: PC_PDB_2019 0x142184fe0
CheckResult Array::DeleteProperty(const Multiname& prop_name)
{
    unsigned long ind;
    if (GetArrayInd(prop_name, ind).Result)
    {
        if (ind >= SA.Length)
            return false;
        SA.RemoveMultipleAt(ind, 1, Impl::SparseArray::opRemove);
        return true;
    }
    return AS3::Object::DeleteProperty(prop_name);
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_DeleteProperty

// @f4 0x142185080
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_DeleteProperty {
void Scaleform_GFx_AS3_Object_DeleteProperty(void*, void*);

void* Scaleform_GFx_AS3_Instances_fl_XML_DeleteProperty(void* apArg1, void* apArg2)
{
    Scaleform_GFx_AS3_Object_DeleteProperty(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_DeleteProperty

// @f4 0x1421850a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_DeleteProperty {
// src: PC_PDB_2019 0x1421850a0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots, enum values, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], RemoveAt)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data.Data[index]; }

        void RemoveAt(unsigned __int64 index);

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                // src: PDB 1.10.155 (enum value)
                enum MultinameKind
                {
                    MN_QName = 0
                };
            }

            // src: PDB 1.10.155 (member, constructor, destructor)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                bool Result;
            };

            // src: PDB 1.10.155 (member, GetKind, IsAttr)
            class Multiname
            {
            public:
                Abc::MultinameKind GetKind() const { return Kind; }
                // 8: the attribute flag of the kind
                bool IsAttr() const { return (static_cast<unsigned int>(GetKind()) & 0x8) != 0; }

                Abc::MultinameKind Kind;
            };

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, AddRef, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffff; }
                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, operator=, SetPtr, Release, conversion)
            template <class T>
            class SPtr
            {
            public:
                SPtr& operator=(T* p) { return SetPtr(p); }

                SPtr& SetPtr(T* p)
                {
                    if (p != pObject)
                    {
                        if (p)
                        {
                            p->AddRef();
                        }
                        Release();
                        pObject = p;
                    }
                    return *this;
                }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                operator T*() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (base, slots, layout)
            class Object : public GASRefCountBase
            {
            public:
                virtual void unknown018();
                virtual void unknown020();
                virtual void unknownVirtual028();
                virtual void unknown030();
                virtual void unknown038();

            protected:
                virtual CheckResult DeleteProperty(const Multiname& prop_name);

            public:
                uint8_t unknown028[0x18];
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    };

                    // src: PDB 1.10.155 (base, members, SetParent, Matches)
                    class XML : public Object
                    {
                    public:
                        void SetParent(XML* parent) { Parent = parent; }
                        bool Matches(const Multiname& prop_name) const;

                        uint8_t unknown040[0x8];
                        SPtr<XML> Parent;
                    };

                    class XMLAttr : public XML
                    {
                    };

                    // src: PDB 1.10.155 (base, members, GetAttr, DeleteProperty)
                    class XMLElement : public XML
                    {
                    public:
                        XMLAttr* GetAttr(unsigned __int64 index) const { return Attrs[index]; }

                        uint8_t unknown050[0x20];
                        ArrayLH<SPtr<XMLAttr>, 2, ArrayDefaultPolicy> Attrs;
                        ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;

                    protected:
                        virtual CheckResult DeleteProperty(const Multiname& prop_name);
                    };

                    CheckResult XMLElement::DeleteProperty(const Multiname& prop_name)
                    {
                        // an attribute name deletes matching attributes
                        if (prop_name.IsAttr())
                        {
                            // removing one moves the rest down, so the index only advances past a kept one
                            for (unsigned __int64 index = 0; index < Attrs.GetSize();)
                            {
                                XMLAttr* attribute = GetAttr(index);
                                if (attribute->Matches(prop_name))
                                {
                                    attribute->SetParent(0);
                                    Attrs.RemoveAt(index);
                                }
                                else
                                {
                                    ++index;
                                }
                            }
                            return true;
                        }

                        // any other name deletes matching children
                        for (unsigned __int64 index = 0; index < Children.GetSize();)
                        {
                            XML* node = Children[index];
                            if (node->Matches(prop_name))
                            {
                                node->SetParent(0);
                                Children.RemoveAt(index);
                            }
                            else
                            {
                                ++index;
                            }
                        }
                        return true;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_DeleteProperty

// @f4 0x142185460
namespace ns_Scaleform_ConstructorMov_DestructArray_AS3_Obj_All {
namespace Scaleform {

namespace GFx {

struct ASStringNode
{
    void ReleaseNode();

    char pad00[0x18];
    uint32_t RefCount;      // 0x18
};

class ASString
{
public:
    ~ASString()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }

    ASStringNode* pNode;
};

namespace AS3 {

class Value;

namespace Impl {

template <class T1, class T2, class T3>
struct Triple
{
    T1 first;
    T2 second;
    T3 third;
};

}
}
}

template <class T> struct ConstructorMov { static void DestructArray(T* p, size_t count); };

// src: PC_PDB_2019 0x142185460
template <>
void ConstructorMov<GFx::AS3::Impl::Triple<GFx::ASString, const GFx::AS3::Value*, unsigned long> >::DestructArray(
    GFx::AS3::Impl::Triple<GFx::ASString, const GFx::AS3::Value*, unsigned long>* p, size_t count)
{
    p += count - 1;
    for (size_t i = 0; i < count; ++i, --p)
        p->~Triple();
}
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_AS3_Obj_All

// @f4 0x1421854b0
namespace ns_Scaleform_ConstructorMov_DestructArray_AS3_Obj_All_2 {
struct RefCounted_142084670;
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted_142084670*);

struct RefCounted_1421854b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

void Scaleform_ConstructorMov_DestructArray_AS3_Obj_All(uint64_t* slots, uint64_t count)
{
    uint64_t* slot = slots + count - 1;

    if (count == 0)
        return;

    do
    {
        uint64_t value = *slot;
        if (value != 0)
        {
            if ((value & 1) != 0)
            {
                *slot = value - 1;
            }
            else
            {
                RefCounted_1421854b0* object = (RefCounted_1421854b0*)value;
                uint32_t refs = object->refCount;
                if ((refs & 0x3fffff) != 0)
                {
                    object->refCount = refs - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((RefCounted_142084670*)object);
                }
            }
        }
        --slot;
    } while (--count != 0);
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_AS3_Obj_All_2

// @f4 0x1421855f0
namespace ns_Scaleform_GFx_AS3_XMLParser_EndDoctypeDeclExpatCallback {
namespace Scaleform {

struct ArrayDefaultPolicy;
template <class T, int StatId> struct AllocatorDH_POD;

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH
{
    void Resize(uint64_t newSize);

    T* pData;
    uint64_t size;
};

namespace GFx { namespace AS3 {

class XMLParser
{
public:
    enum Kind { Kind_Unknown };
    typedef ArrayDataDH<Kind, AllocatorDH_POD<Kind, 2>, ArrayDefaultPolicy> KindStack;

    void EndDoctypeDecl() { elementKinds.Resize(elementKinds.size - 1); }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40;
    KindStack elementKinds;     // 0x48: what the parser is inside of, innermost last
};

} }

}

// expat calls this at the end of the document type declaration: the parser leaves it again.
void Scaleform_GFx_AS3_XMLParser_EndDoctypeDeclExpatCallback(void* userData)
{
    static_cast<Scaleform::GFx::AS3::XMLParser*>(userData)->EndDoctypeDecl();
}
}   // namespace ns_Scaleform_GFx_AS3_XMLParser_EndDoctypeDeclExpatCallback

// @f4 0x142185600
namespace ns_Scaleform_GFx_AS3_XMLParser_EndElementExpatCallback {
struct RefCounted_142084670;

struct Object2
{
    const char* text;
};

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Object* head;
    uint32_t refCount;
    uint8_t unk24[0x1c];
    Object2* name;
    Object* next;
    uint64_t count;
};

void Scaleform_GFx_AS3_XMLParser_SetNodeKind(Object* object, int value);
void Scaleform_ArrayDataDH_Resize_AS3_Obj_All_2(Object** list, uint64_t index);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted_142084670*);

static inline void IncRef(Object* object)
{
    uint32_t count = object->refCount;
    object->refCount = (count + 1) & 0x8fbfffff;
}

static inline void Release(Object* object)
{
    uint32_t count = object->refCount;
    if ((count & 0x3fffff) == 0)
        return;
    object->refCount = count - 1;
    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((RefCounted_142084670*)object);
}

void Scaleform_GFx_AS3_XMLParser_EndElementExpatCallback(Object* local, const char* name)
{
    Scaleform_GFx_AS3_XMLParser_SetNodeKind(local, 1);
    Scaleform_ArrayDataDH_Resize_AS3_Obj_All_2(&local->next, local->count - 1);

    Object** slot = &local->head;
    while (*slot != 0)
    {
        Object* node = *slot;
        Object* next = node->next;
        if (next == 0)
            break;

        IncRef(next);
        if (&local != slot)
        {
            IncRef(next);
            Object* old = *slot;
            if (old != 0)
            {
                if (((uintptr_t)old & 1) != 0)
                    *slot = (Object*)((uintptr_t)old - 1);
                else
                    Release(old);
            }
            *slot = next;
        }

        if (strcmp(node->name->text, name) == 0)
        {
            if (((uintptr_t)next & 1) == 0)
                Release(next);
            return;
        }
        if (((uintptr_t)next & 1) == 0)
            Release(next);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_XMLParser_EndElementExpatCallback

// @f4 0x142185750
namespace ns_Scaleform_GFx_AS3_Impl_CompareAsString_Equal {
int Scaleform_GFx_AS3_Impl_CompareAsString_Compare();

bool Scaleform_GFx_AS3_Impl_CompareAsString_Equal()
{
    return (Scaleform_GFx_AS3_Impl_CompareAsString_Compare() == 0);
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_CompareAsString_Equal

// @f4 0x142185770
namespace ns_Scaleform_GFx_AS3_Impl_CompareOn_Equal {
namespace Scaleform
{
    template<class T1, class T2>
    struct Pair
    {
        T1 First;
        T2 Second;
    };

    struct ArrayDefaultPolicy;

    template<class T, int SID, class SizePolicy>
    class ArrayDH;

    namespace GFx { namespace AS3
    {
        typedef double Number;

        class Value;
        class VM;

        namespace Impl
        {
            class CompareOn
            {
            public:
                bool Equal(const Pair<const Value*, unsigned long>& a, const Pair<const Value*, unsigned long>& b) const;

            private:
                Number Compare(const Value& a, const Value& b) const;

                VM&                                                Vm;
                const ArrayDH<Value, 2, ArrayDefaultPolicy>&         Fields;
                const ArrayDH<unsigned long, 2, ArrayDefaultPolicy>& Flags;
            };

            // src: PC_PDB_2019 0x142185770
            bool CompareOn::Equal(const Pair<const Value*, unsigned long>& a, const Pair<const Value*, unsigned long>& b) const
            {
                return Compare(*a.First, *b.First) == 0;
            }
        }
    } }
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_CompareOn_Equal

// @f4 0x1421857a0
namespace ns_Scaleform_GFx_AS3_Impl_CompareValuePtr_Equal {
// src: PC_PDB_2019 0x1421857a0
namespace Scaleform
{
	template <class T1, class T2>
	struct Pair
	{
		T1	first;
		T2	second;
	};

	namespace GFx
	{
		namespace AS3
		{
			class Value;
			class VM;

			namespace Impl
			{
				// Orders a pair of values; a result of zero means the two values are equal.
				struct CompareValuePtr
				{
					const bool	Desc;
					VM&			Vm;
					const Value& Func;

					bool	Equal(const Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>& a,
								const Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>& b) const;

				private:
					int		Compare(const Value& a, const Value& b) const;
				};

				bool CompareValuePtr::Equal(const Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>& a,
											const Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>& b) const
				{
					return Compare(*a.first, *b.first) == 0;
				}
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_CompareValuePtr_Equal

// @f4 0x1421859b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_EqualsInternal {
struct Object
{
    virtual int unk00();
    virtual int unk08();
    virtual int unk10();
    virtual int unk18();
    virtual int unk20();
    virtual int unk28();
    virtual int unk30();
    virtual int unk38();
    virtual int unk40();
    virtual int unk48();
    virtual int unk50();
    virtual int unk58();
    virtual int unk60();
    virtual int unk68();
    virtual int unk70();
    virtual int unk78();
    virtual int unk80();
    virtual int unk88();
    virtual int unk90();
    virtual int unk98();
    virtual int unka0();
    virtual int unka8();
    virtual int unkb0();
    virtual int unkb8();
    virtual int unkc0();
    virtual int unkc8();
    virtual int unkd0();

    uint8_t field08[0x38];
    void* field40;
};

int Scaleform_GFx_AS3_Instances_fl_XML_EqualsInternal(Object* a, Object* b)
{
    if (a == b)
        return 1;

    int bKind = b->unkd0();
    int aKind = a->unkd0();
    if (aKind != bKind)
        return 2;

    return a->field40 != b->field40 ? 2 : 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_EqualsInternal

// @f4 0x142185a30
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_EqualsInternal {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            enum Boolean3
            {
                boolean_undefined = 0,
                boolean_true = 1,
                boolean_false = 2
            };

            namespace Instances
            {
                namespace fl
                {
                    class XML
                    {
                    public:
                        virtual Boolean3 EqualsInternal(const XML& other);

                        uint8_t unknown008[0x50];
                        uint64_t unknown058;
                    };

                    class XMLAttr : public XML
                    {
                    };
                }
            }
        }
    }
}

Scaleform::GFx::AS3::Boolean3 Scaleform_GFx_AS3_Instances_fl_XMLAttr_EqualsInternal(
    Scaleform::GFx::AS3::Instances::fl::XMLAttr* object,
    const Scaleform::GFx::AS3::Instances::fl::XML& other)
{
    Scaleform::GFx::AS3::Boolean3 result =
        object->Scaleform::GFx::AS3::Instances::fl::XML::EqualsInternal(other);
    if (result == Scaleform::GFx::AS3::boolean_undefined)
    {
        result = (object->unknown058 == other.unknown058)
            ? Scaleform::GFx::AS3::boolean_true
            : Scaleform::GFx::AS3::boolean_false;
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_EqualsInternal

// @f4 0x142185a70
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLComment_EqualsInternal {
int Scaleform_GFx_AS3_Instances_fl_XML_EqualsInternal();

int Scaleform_GFx_AS3_Instances_fl_XMLComment_EqualsInternal()
{
    int result = Scaleform_GFx_AS3_Instances_fl_XML_EqualsInternal();
    return (result == 0 ? 1 : result);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLComment_EqualsInternal
