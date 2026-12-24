// Functions of Scaleform/gfx/GFx_MovieDef in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <atomic>
#include <intrin.h>
#include <cstdint>
#include <math.h>
#include "BSTArray.h"

// @f4 0x1421ed1e0
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_BindTaskData_ctor {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_BindTaskData_ctor(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_BindTaskData_ctor

// @f4 0x1421ed220
namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_ctor_GFx_MovieDef {
typedef void (*Callback1V)(uint64_t);

int64_t * Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_ctor_GFx_MovieDef(int64_t *argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 8)))((uint64_t)(value1 + 0x10));
  }
  *argument1 = *argument2;
  return argument1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_ctor_GFx_MovieDef

// @f4 0x1421ed270
namespace ns_Scaleform_HashNode_operator_eq_Scaleform_String_NoCaseKey {
// src: PC_PDB_2019 0x1421ed2a0

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef int              SInt32;

class String {
protected:
    struct DataDesc {
        UPInt           Size;
        volatile SInt32 RefCount;
        char            Data[1];
    };

    enum HeapType {
        HT_Global  = 0,
        HT_Local   = 1,
        HT_Dynamic = 2,
        HT_Mask    = 3
    };

    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData        = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }

public:
    const char* ToCStr() const { return GetData()->Data; }

    static int CompareNoCase(const char* a, const char* b);

    struct NoCaseHashFunctor {
    };

    // Case-insensitive key: the string the node is compared against.
    struct NoCaseKey {
        const String* pStr;
        NoCaseKey(const String& str) : pStr(&str) {}
    };
};

// Case-insensitive comparison of a stored string with a lookup key.
inline bool operator==(const String& str, const String::NoCaseKey& strKey)
{
    return (String::CompareNoCase(str.ToCStr(), strKey.pStr->ToCStr()) == 0);
}

// A structure-local version of String.
struct Entry { void* a; void* b; };

class StringLH : public String {
public:
    StringLH();
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U        Second;

    template <class K>
    bool operator==(const K& src) const { return (First == src); }
};

template <>
template <>
bool StringLH_HashNode<Entry, String::NoCaseHashFunctor>::operator==<String::NoCaseKey>(const String::NoCaseKey& src) const
{
    return (First == src);
}

}  // namespace Scaleform
}   // namespace ns_Scaleform_HashNode_operator_eq_Scaleform_String_NoCaseKey

// @f4 0x1421ed2a0
namespace ns_Scaleform_StringLH_HashNode_operator_eq_GFx_MovieDef {
// src: PC_PDB_2019 0x1421ed2a0

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef int              SInt32;

class String {
protected:
    struct DataDesc {
        UPInt           Size;
        volatile SInt32 RefCount;
        char            Data[1];
    };

    enum HeapType {
        HT_Global  = 0,
        HT_Local   = 1,
        HT_Dynamic = 2,
        HT_Mask    = 3
    };

    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData        = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }

public:
    const char* ToCStr() const { return GetData()->Data; }

    static int CompareNoCase(const char* a, const char* b);

    struct NoCaseHashFunctor {
    };

    // Case-insensitive key: the string the node is compared against.
    struct NoCaseKey {
        const String* pStr;
        NoCaseKey(const String& str) : pStr(&str) {}
    };
};

// Case-insensitive comparison of a stored string with a lookup key.
inline bool operator==(const String& str, const String::NoCaseKey& strKey)
{
    return (String::CompareNoCase(str.ToCStr(), strKey.pStr->ToCStr()) == 0);
}

// A structure-local version of String.
class StringLH : public String {
public:
    StringLH();
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U        Second;

    template <class K>
    bool operator==(const K& src) const { return (First == src); }
};

template <>
template <>
bool StringLH_HashNode<unsigned int, String::NoCaseHashFunctor>::operator==<String::NoCaseKey>(const String::NoCaseKey& src) const
{
    return (First == src);
}

}  // namespace Scaleform
}   // namespace ns_Scaleform_StringLH_HashNode_operator_eq_GFx_MovieDef

// @f4 0x1421ed2d0
namespace ns_Scaleform_StringLH_HashNode_operator_eq_GFx_MovieDef_2 {
// src: PC_PDB_2019 0x1421ed2d0

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef int              SInt32;

class String {
protected:
    struct DataDesc {
        UPInt           Size;
        volatile SInt32 RefCount;
        char            Data[1];
    };

    enum HeapType { HT_Global = 0, HT_Local = 1, HT_Dynamic = 2, HT_Mask = 3 };

    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData        = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }

public:
    const char* ToCStr() const { return GetData()->Data; }

    static int CompareNoCase(const char* a, const char* b);

    struct NoCaseHashFunctor {
    };

    // Case-insensitive key: the string the node is compared against.
    struct NoCaseKey {
        const String* pStr;
        NoCaseKey(const String& str) : pStr(&str) {}
    };
};

// Case-insensitive comparison of a stored string with a lookup key.
inline bool operator==(const String& str, const String::NoCaseKey& strKey)
{
    return (String::CompareNoCase(str.ToCStr(), strKey.pStr->ToCStr()) == 0);
}

// A structure-local version of String.
class StringLH : public String {
public:
    StringLH();
};

namespace GFx {

// A reference-counted handle to a resource the movie definition owns.
class ResourceHandle {
public:
    void* pResource;  // +0x00
    void* pManager;   // +0x08
};

}  // namespace GFx

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U        Second;

    template <class K>
    bool operator==(const K& src) const { return (First == src); }
};

template <>
template <>
bool StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor>::operator==<String::NoCaseKey>(const String::NoCaseKey& src) const
{
    return (First == src);
}

}  // namespace Scaleform
}   // namespace ns_Scaleform_StringLH_HashNode_operator_eq_GFx_MovieDef_2

// @f4 0x1421ed6c0
namespace ns_Scaleform_HashSetBase_Add_GFx_MovieDef {
extern uint64_t Scaleform_String_BernsteinHashFunctionCIS(uint64_t, uint64_t, uint64_t);
extern void Scaleform_HashSetBase_add_GFx_MovieDef_5(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_HashSetBase_Add_GFx_MovieDef(uint64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  uint64_t value1;

  value1 = Scaleform_String_BernsteinHashFunctionCIS((uint64_t)((int64_t)(*argument3 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument3 & 0xfffffffffffffffc) & 0x7fffffffffffffff), (uint64_t)(0x1505));
  Scaleform_HashSetBase_add_GFx_MovieDef_5((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_HashSetBase_Add_GFx_MovieDef

// @f4 0x1421ed720
namespace ns_Scaleform_HashSetBase_Add_GFx_MovieDef_2 {
extern uint64_t Scaleform_String_BernsteinHashFunctionCIS(uint64_t, uint64_t, uint64_t);
extern void Scaleform_HashSetBase_add_GFx_MovieDef_6(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_HashSetBase_Add_GFx_MovieDef_2(uint64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  uint64_t value1;

  value1 = Scaleform_String_BernsteinHashFunctionCIS((uint64_t)((int64_t)(*argument3 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument3 & 0xfffffffffffffffc) & 0x7fffffffffffffff), (uint64_t)(0x1505));
  Scaleform_HashSetBase_add_GFx_MovieDef_6((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_HashSetBase_Add_GFx_MovieDef_2

// @f4 0x1421ed780
namespace ns_Scaleform_HashSetBase_Add_GFx_MovieDef_3 {
extern uint64_t Scaleform_String_BernsteinHashFunctionCIS(uint64_t, uint64_t, uint64_t);
extern void Scaleform_HashSetBase_add_GFx_MovieDef_7(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_HashSetBase_Add_GFx_MovieDef_3(uint64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  uint64_t value1;

  value1 = Scaleform_String_BernsteinHashFunctionCIS((uint64_t)((int64_t)(*argument3 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument3 & 0xfffffffffffffffc) & 0x7fffffffffffffff), (uint64_t)(0x1505));
  Scaleform_HashSetBase_add_GFx_MovieDef_7((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_HashSetBase_Add_GFx_MovieDef_3

// @f4 0x1421ed820
namespace ns_Scaleform_HashSet_Add_GFx_MovieDef {
// src: PC_PDB_2019 0x1421ed820 (declaration types; members are read and written at byte offsets)
// Scaleform::HashSet<HashNode<String,bool,String::NoCaseHashFunctor>, ...>::Add<NodeRef>(const NodeRef&) (symbols file)

// Scaleform::String::BernsteinHashFunctionCIS
uint64_t Scaleform_String_BernsteinHashFunctionCIS(const void* pdata, uint64_t size, uint64_t seed);

// Scaleform::String::DataDesc
struct StringData
{
    enum { Flag_LengthIsSizeShift = 63 };
    uint64_t Size;
    int32_t RefCount;
    char Data[1];

    uint64_t GetSize() const { return Size & ~((uint64_t)1 << Flag_LengthIsSizeShift); }
};

// Scaleform::String
struct String1421ed820
{
    enum { HT_Mask = 3 };
    union DataDescUnion
    {
        StringData* pData;
        uint64_t HeapTypeBits;
    };
    union
    {
        StringData* pData;
        uint64_t HeapTypeBits;
    };

    StringData* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(uint64_t)HT_Mask);
        return u.pData;
    }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }
};

// String::NoCaseHashFunctor
struct NoCaseHashFunctor1421ed820
{
    uint64_t operator()(const String1421ed820& data) const
    {
        uint64_t size = data.GetSize();
        const char* pdata = data.ToCStr();
        return Scaleform_String_BernsteinHashFunctionCIS(pdata, size, 5381);
    }
};

// HashNode<String,bool,NoCaseHashFunctor>::NodeRef
struct NodeRef1421ed820
{
    const String1421ed820* pFirst;
    const bool* pSecond;

    uint64_t GetHash() const { return NoCaseHashFunctor1421ed820()(*pFirst); }
};

// HashNode::NodeHashF
struct NodeHashF1421ed820
{
    template<class K>
    uint64_t operator()(const K& data) const { return data.GetHash(); }
};

class HashSet1421ed820
{
public:
    void* pTable;

    // HashSetBase::add
    void Scaleform_HashSetBase_add_GFx_MovieDef_11(void* pmemAddr, const NodeRef1421ed820& key, uint64_t hashValue);

    void Scaleform_HashSet_Add_GFx_MovieDef(const NodeRef1421ed820& key);
};

void HashSet1421ed820::Scaleform_HashSet_Add_GFx_MovieDef(const NodeRef1421ed820& key)
{
    const uint64_t hashValue = NodeHashF1421ed820()(key);
    Scaleform_HashSetBase_add_GFx_MovieDef_11(this, key, hashValue);
}
}   // namespace ns_Scaleform_HashSet_Add_GFx_MovieDef

// @f4 0x1421ed880
namespace ns_Scaleform_HashSetBase_Add_GFx_MovieDef_4 {
namespace Scaleform
{
	typedef size_t UPInt;

	template <class T, int SID> struct AllocatorGH
	{
	};

	// src: Scaleform 4 SDK (SF_String.h)
	class String
	{
	public:
		enum
		{
			HeapTypeMask = 3
		};

		struct DataDesc
		{
			enum
			{
				Size_LengthIsSizeShift = (sizeof(UPInt) * 8 - 1)
			};

			UPInt GetSize() const { return Size & ~((UPInt)1 << Size_LengthIsSizeShift); }

			UPInt Size;
			volatile int RefCount;
			char Data[1];
		};

		union DataDescUnion
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};

		DataDesc* GetData() const
		{
			DataDescUnion u;
			u.pData = pData;
			u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HeapTypeMask);
			return u.pData;
		}
		UPInt GetSize() const { return GetData()->GetSize(); }
		const char* ToCStr() const { return GetData()->Data; }

		static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);

		struct NoCaseHashFunctor
		{
			UPInt operator()(const String& data) const
			{
				UPInt size = data.GetSize();
				const char* chars = data.ToCStr();
				return BernsteinHashFunctionCIS(chars, size);
			}
		};

		union
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};
	};

	// src: Scaleform 4 SDK (SF_Hash.h)
	template <class C, class U, class HashF> struct HashNode
	{
		struct NodeRef
		{
			const C* pFirst;
			const U* pSecond;
		};

		struct NodeHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};

		struct NodeAltHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};
	};

	template <class C, class HashF> class HashsetCachedNodeEntry
	{
	};

	template <class C, class HashF, class AltHashF, class Allocator, class Entry> class HashSetBase
	{
	public:
		struct TableType;

		template <class CRef> void Add(void* pmemAddr, const CRef& key)
		{
			const UPInt hashValue = HashF()(key);
			add(pmemAddr, key, hashValue);
		}

	private:
		template <class CRef> void add(void* pmemAddr, const CRef& key, UPInt hashValue);

		TableType* pTable;
	};

	typedef HashNode<String, bool, String::NoCaseHashFunctor> NodeT;

	// src: PC_PDB_2019 0x1421ed880 (Scaleform 4 GFx_MovieDef.cpp)
	template void HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorGH<bool, 2>,
		HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> >::Add<NodeT::NodeRef>(void* pmemAddr, const NodeT::NodeRef& key);
}
}   // namespace ns_Scaleform_HashSetBase_Add_GFx_MovieDef_4

// @f4 0x1421ed8f0
namespace ns_Scaleform_HashSet_Add_GFx_MovieDef_2 {
// src: PC_PDB_2019 0x1421ed8f0 (declaration types; members are read and written at byte offsets)
// Scaleform::HashSet<StringLH_HashNode<unsigned int,String::NoCaseHashFunctor>, ...>::Add<NodeRef>(const NodeRef&) (symbols file)

// Scaleform::String::BernsteinHashFunctionCIS
uint64_t Scaleform_String_BernsteinHashFunctionCIS(const void* pdata, uint64_t size, uint64_t seed);

// Scaleform::String::DataDesc
struct StringData
{
    enum { Flag_LengthIsSizeShift = 63 };
    uint64_t Size;
    int32_t RefCount;
    char Data[1];

    uint64_t GetSize() const { return Size & ~((uint64_t)1 << Flag_LengthIsSizeShift); }
};

// Scaleform::String
struct String1421ed8f0
{
    enum { HT_Mask = 3 };
    union DataDescUnion
    {
        StringData* pData;
        uint64_t HeapTypeBits;
    };
    union
    {
        StringData* pData;
        uint64_t HeapTypeBits;
    };

    StringData* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(uint64_t)HT_Mask);
        return u.pData;
    }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }
};

// String::NoCaseHashFunctor
struct NoCaseHashFunctor1421ed8f0
{
    uint64_t operator()(const String1421ed8f0& data) const
    {
        uint64_t size = data.GetSize();
        const char* pdata = data.ToCStr();
        return Scaleform_String_BernsteinHashFunctionCIS(pdata, size, 5381);
    }
};

// StringLH_HashNode<unsigned int,NoCaseHashFunctor>::NodeRef
struct NodeRef1421ed8f0
{
    const String1421ed8f0* pFirst;
    const uint32_t* pSecond;

    uint64_t GetHash() const { return NoCaseHashFunctor1421ed8f0()(*pFirst); }
};

// StringLH_HashNode::NodeHashF
struct NodeHashF1421ed8f0
{
    template<class K>
    uint64_t operator()(const K& data) const { return data.GetHash(); }
};

class HashSet1421ed8f0
{
public:
    void* pTable;

    // HashSetBase::add
    void Scaleform_HashSetBase_add_GFx_MovieDef_12(void* pmemAddr, const NodeRef1421ed8f0& key, uint64_t hashValue);

    void Scaleform_HashSet_Add_GFx_MovieDef_2(const NodeRef1421ed8f0& key);
};

void HashSet1421ed8f0::Scaleform_HashSet_Add_GFx_MovieDef_2(const NodeRef1421ed8f0& key)
{
    const uint64_t hashValue = NodeHashF1421ed8f0()(key);
    Scaleform_HashSetBase_add_GFx_MovieDef_12(this, key, hashValue);
}
}   // namespace ns_Scaleform_HashSet_Add_GFx_MovieDef_2

// @f4 0x1421ed950
namespace ns_Scaleform_HashSetBase_Add_GFx_MovieDef_5 {
namespace Scaleform
{
	typedef size_t UPInt;

	template <class T, int SID> struct AllocatorLH
	{
	};

	namespace GFx
	{
		class ResourceHandle;
	}

	// src: Scaleform 4 SDK (SF_String.h)
	class String
	{
	public:
		enum
		{
			HeapTypeMask = 3
		};

		struct DataDesc
		{
			enum
			{
				Size_LengthIsSizeShift = (sizeof(UPInt) * 8 - 1)
			};

			UPInt GetSize() const { return Size & ~((UPInt)1 << Size_LengthIsSizeShift); }

			UPInt Size;
			volatile int RefCount;
			char Data[1];
		};

		union DataDescUnion
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};

		DataDesc* GetData() const
		{
			DataDescUnion u;
			u.pData = pData;
			u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HeapTypeMask);
			return u.pData;
		}
		UPInt GetSize() const { return GetData()->GetSize(); }
		const char* ToCStr() const { return GetData()->Data; }

		static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);

		struct NoCaseHashFunctor
		{
			UPInt operator()(const String& data) const
			{
				UPInt size = data.GetSize();
				const char* chars = data.ToCStr();
				return BernsteinHashFunctionCIS(chars, size);
			}
		};

		union
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};
	};

	// src: Scaleform 4 SDK (SF_StringHash.h)
	template <class U, class HashF> struct StringLH_HashNode
	{
		struct NodeRef
		{
			const String* pFirst;
			const U* pSecond;
		};

		struct NodeHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};

		struct NodeAltHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};
	};

	template <class C, class HashF> class HashsetCachedNodeEntry
	{
	};

	template <class C, class HashF, class AltHashF, class Allocator, class Entry> class HashSetBase
	{
	public:
		struct TableType;

		template <class CRef> void Add(void* pmemAddr, const CRef& key)
		{
			const UPInt hashValue = HashF()(key);
			add(pmemAddr, key, hashValue);
		}

	private:
		template <class CRef> void add(void* pmemAddr, const CRef& key, UPInt hashValue);

		TableType* pTable;
	};

	typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> NodeT;

	// src: PC_PDB_2019 0x1421ed950 (Scaleform 4 GFx_MovieDef.cpp)
	template void HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<unsigned int, 2>,
		HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> >::Add<NodeT::NodeRef>(void* pmemAddr, const NodeT::NodeRef& key);
}
}   // namespace ns_Scaleform_HashSetBase_Add_GFx_MovieDef_5

// @f4 0x1421ed9c0
namespace ns_Scaleform_HashSet_Add_GFx_MovieDef_3 {
// src: PC_PDB_2019 0x1421ed9c0 (declaration types; members are read and written at byte offsets)
// Scaleform::HashSet<StringLH_HashNode<GFx::ResourceHandle,String::NoCaseHashFunctor>, ...>::Add<NodeRef>(const NodeRef&) (symbols file)

// Scaleform::String::BernsteinHashFunctionCIS
uint64_t Scaleform_String_BernsteinHashFunctionCIS(const void* pdata, uint64_t size, uint64_t seed);

// Scaleform::String::DataDesc
struct StringData
{
    enum { Flag_LengthIsSizeShift = 63 };
    uint64_t Size;
    int32_t RefCount;
    char Data[1];

    uint64_t GetSize() const { return Size & ~((uint64_t)1 << Flag_LengthIsSizeShift); }
};

// Scaleform::String
struct String1421ed9c0
{
    enum { HT_Mask = 3 };
    union DataDescUnion
    {
        StringData* pData;
        uint64_t HeapTypeBits;
    };
    union
    {
        StringData* pData;
        uint64_t HeapTypeBits;
    };

    StringData* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(uint64_t)HT_Mask);
        return u.pData;
    }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }
};

// String::NoCaseHashFunctor
struct NoCaseHashFunctor1421ed9c0
{
    uint64_t operator()(const String1421ed9c0& data) const
    {
        uint64_t size = data.GetSize();
        const char* pdata = data.ToCStr();
        return Scaleform_String_BernsteinHashFunctionCIS(pdata, size, 5381);
    }
};

// StringLH_HashNode<ResourceHandle,NoCaseHashFunctor>::NodeRef
struct NodeRef1421ed9c0
{
    const String1421ed9c0* pFirst;
    const void* pSecond;   // const ResourceHandle*

    uint64_t GetHash() const { return NoCaseHashFunctor1421ed9c0()(*pFirst); }
};

// StringLH_HashNode::NodeHashF
struct NodeHashF1421ed9c0
{
    template<class K>
    uint64_t operator()(const K& data) const { return data.GetHash(); }
};

class HashSet1421ed9c0
{
public:
    void* pTable;

    // HashSetBase::add
    void Scaleform_HashSetBase_add_GFx_MovieDef_13(void* pmemAddr, const NodeRef1421ed9c0& key, uint64_t hashValue);

    void Scaleform_HashSet_Add_GFx_MovieDef_3(const NodeRef1421ed9c0& key);
};

void HashSet1421ed9c0::Scaleform_HashSet_Add_GFx_MovieDef_3(const NodeRef1421ed9c0& key)
{
    const uint64_t hashValue = NodeHashF1421ed9c0()(key);
    Scaleform_HashSetBase_add_GFx_MovieDef_13(this, key, hashValue);
}
}   // namespace ns_Scaleform_HashSet_Add_GFx_MovieDef_3

// @f4 0x1421eda20
namespace ns_Scaleform_HashSetBase_Add_GFx_MovieDef_6 {
namespace Scaleform
{
	typedef size_t UPInt;

	template <class T, int SID> struct AllocatorLH
	{
	};

	namespace GFx
	{
		class ResourceHandle;
	}

	// src: Scaleform 4 SDK (SF_String.h)
	class String
	{
	public:
		enum
		{
			HeapTypeMask = 3
		};

		struct DataDesc
		{
			enum
			{
				Size_LengthIsSizeShift = (sizeof(UPInt) * 8 - 1)
			};

			UPInt GetSize() const { return Size & ~((UPInt)1 << Size_LengthIsSizeShift); }

			UPInt Size;
			volatile int RefCount;
			char Data[1];
		};

		union DataDescUnion
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};

		DataDesc* GetData() const
		{
			DataDescUnion u;
			u.pData = pData;
			u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HeapTypeMask);
			return u.pData;
		}
		UPInt GetSize() const { return GetData()->GetSize(); }
		const char* ToCStr() const { return GetData()->Data; }

		static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);

		struct NoCaseHashFunctor
		{
			UPInt operator()(const String& data) const
			{
				UPInt size = data.GetSize();
				const char* chars = data.ToCStr();
				return BernsteinHashFunctionCIS(chars, size);
			}
		};

		union
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};
	};

	// src: Scaleform 4 SDK (SF_StringHash.h)
	template <class U, class HashF> struct StringLH_HashNode
	{
		struct NodeRef
		{
			const String* pFirst;
			const U* pSecond;
		};

		struct NodeHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};

		struct NodeAltHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};
	};

	template <class C, class HashF> class HashsetCachedNodeEntry
	{
	};

	template <class C, class HashF, class AltHashF, class Allocator, class Entry> class HashSetBase
	{
	public:
		struct TableType;

		template <class CRef> void Add(void* pmemAddr, const CRef& key)
		{
			const UPInt hashValue = HashF()(key);
			add(pmemAddr, key, hashValue);
		}

	private:
		template <class CRef> void add(void* pmemAddr, const CRef& key, UPInt hashValue);

		TableType* pTable;
	};

	typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> NodeT;

	// src: PC_PDB_2019 0x1421eda20 (Scaleform 4 GFx_MovieDef.cpp)
	template void HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<GFx::ResourceHandle, 2>,
		HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> >::Add<NodeT::NodeRef>(void* pmemAddr, const NodeT::NodeRef& key);
}
}   // namespace ns_Scaleform_HashSetBase_Add_GFx_MovieDef_6

// @f4 0x1421eda90
namespace ns_Scaleform_HashSetBase_Add_void_Scaleform_String {
extern uint64_t Scaleform_String_BernsteinHashFunctionCIS(uint64_t, uint64_t, uint64_t);
extern void Scaleform_HashSetBase_add_void_Scaleform_String_u_int64(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_HashSetBase_Add_void_Scaleform_String(uint64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  uint64_t value1;

  value1 = Scaleform_String_BernsteinHashFunctionCIS((uint64_t)((int64_t)(*argument3 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument3 & 0xfffffffffffffffc) & 0x7fffffffffffffff), (uint64_t)(0x1505));
  Scaleform_HashSetBase_add_void_Scaleform_String_u_int64((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_HashSetBase_Add_void_Scaleform_String

// @f4 0x1421edc00
namespace ns_Scaleform_Hash_FindAlt {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef(void*, void*, void*);

void* Scaleform_Hash_FindAlt(void* apArg1, Object* apArg2, void* apArg3)
{
    void* result = Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef(apArg1, apArg3, apArg3);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_Hash_FindAlt

// @f4 0x1421edc50
namespace ns_Scaleform_HashSetBase_FindAlt_GFx_MovieDef {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef(void*, void*, void*);

void* Scaleform_HashSetBase_FindAlt_GFx_MovieDef(void* apArg1, Object* apArg2, void* apArg3)
{
    void* result = Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef(apArg1, apArg3, apArg3);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_HashSetBase_FindAlt_GFx_MovieDef

// @f4 0x1421edca0
namespace ns_Scaleform_HashSetBase_FindAlt_GFx_MovieDef_2 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef_2(void*, void*, void*);

void* Scaleform_HashSetBase_FindAlt_GFx_MovieDef_2(void* apArg1, Object* apArg2, void* apArg3)
{
    void* result = Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef_2(apArg1, apArg3, apArg3);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_HashSetBase_FindAlt_GFx_MovieDef_2

// @f4 0x1421edcf0
namespace ns_Scaleform_HashSetBase_FindAlt_GFx_MovieDef_3 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef_3(void*, void*, void*);

void* Scaleform_HashSetBase_FindAlt_GFx_MovieDef_3(void* apArg1, Object* apArg2, void* apArg3)
{
    void* result = Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef_3(apArg1, apArg3, apArg3);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_HashSetBase_FindAlt_GFx_MovieDef_3

// @f4 0x1421edd40
namespace ns_Scaleform_StringHashLH_FindAlt_GFx_MovieDef {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef_2(void*, void*, void*);

void* Scaleform_StringHashLH_FindAlt_GFx_MovieDef(void* apArg1, Object* apArg2, void* apArg3)
{
    void* result = Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef_2(apArg1, apArg3, apArg3);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_StringHashLH_FindAlt_GFx_MovieDef

// @f4 0x1421edd90
namespace ns_Scaleform_StringHashLH_FindAlt_GFx_MovieDef_2 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef_3(void*, void*, void*);

void* Scaleform_StringHashLH_FindAlt_GFx_MovieDef_2(void* apArg1, Object* apArg2, void* apArg3)
{
    void* result = Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef_3(apArg1, apArg3, apArg3);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_StringHashLH_FindAlt_GFx_MovieDef_2

// @f4 0x1421edde0
namespace ns_Scaleform_HashSetBase_FindAlt_GFx_MovieDef_4 {
struct Table
{
    void* unk00;
    uint64_t mask;
};

struct Container
{
    Table* table;
};

struct Result
{
    Container* owner;
    int64_t index;
};

int64_t Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_ResourceId_u_int64(Container* container, uint32_t* key, uint64_t hash);

Result* Scaleform_HashSetBase_FindAlt_GFx_MovieDef_4(Container* container, Result* result, uint32_t* key)
{
    Table* table = container->table;
    if (table != 0)
    {
        uint64_t hash = ((uint64_t)*key >> 8) ^ *key;
        hash &= table->mask;
        int64_t index = Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_ResourceId_u_int64(container, key, hash);
        if (index >= 0)
        {
            result->index = index;
            result->owner = container;
            return result;
        }
    }
    result->owner = 0;
    result->index = 0;
    return result;
}
}   // namespace ns_Scaleform_HashSetBase_FindAlt_GFx_MovieDef_4

// @f4 0x1421ede50
namespace ns_Scaleform_HashSetBase_FindAlt_GFx_MovieDef_5 {
struct Container;

struct Inner {
    uint64_t unk00;
    uint64_t mask;
};

struct Context {
    Inner* inner;
};

struct LookupResult {
    Context* owner;
    intptr_t item;
};
int64_t Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_ResourceId_u_int64(Container*,uint32_t*,uint64_t);

LookupResult* Scaleform_HashSetBase_FindAlt_GFx_MovieDef_5(Context* context, LookupResult* result, uint32_t* value)
{
    Inner* inner = context->inner;
    Context* owner = context;
    intptr_t found = -1;
    if (inner != 0) {
        uint32_t number = *value;
        uint64_t key = ((uint64_t)number >> 8) ^ number;
        key &= inner->mask;
        found = Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_ResourceId_u_int64((Container*)context, value, key);
    }
    if (found < 0) {
        owner = 0;
        found = 0;
    }
    result->owner = owner;
    result->item = found;
    return result;
}
}   // namespace ns_Scaleform_HashSetBase_FindAlt_GFx_MovieDef_5

// @f4 0x1421edeb0
namespace ns_Scaleform_HashSetBase_Get_u_int {
struct Element
{
    uint8_t unknown000[0x18];
};

struct Data
{
    uint8_t unknown000[0x20];
    Element unknown020[1];
};

struct Object
{
    Data* unknown000;
};

int64_t Scaleform_HashSetBase_findIndex_u_int();

void* Scaleform_HashSetBase_Get_u_int(Object* object)
{
    int64_t index = Scaleform_HashSetBase_findIndex_u_int();
    if (index >= 0)
        return &object->unknown000->unknown020[index];
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_Get_u_int

// @f4 0x1421edee0
namespace ns_Scaleform_HashSetBase_GetAlt_Scaleform_Render_ShapeMeshProvider {
struct Element
{
    uint8_t unknown000[0x20];
};

struct Object
{
    Element* unknown000;
};

int64_t Scaleform_HashSetBase_findIndexAlt_Scaleform_Render_ShapeMeshProvider(Object* object);

Element* Scaleform_HashSetBase_GetAlt_Scaleform_Render_ShapeMeshProvider(Object* object)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_Scaleform_Render_ShapeMeshProvider(object);
    if (index >= 0)
        return &object->unknown000[index + 1];
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_Scaleform_Render_ShapeMeshProvider

// @f4 0x1421edf10
namespace ns_Scaleform_HashSetBase_GetAlt_GFx_MovieDef {
struct Element
{
    uint8_t unknown000[0x20];
};

struct Object
{
    Element* unknown000;
};

int64_t Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef_2(Object* object);

Element* Scaleform_HashSetBase_GetAlt_GFx_MovieDef(Object* object)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef_2(object);
    if (index >= 0)
        return &object->unknown000[index + 1];
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_GFx_MovieDef

// @f4 0x1421edf40
namespace ns_Scaleform_HashSetBase_GetAlt_GFx_MovieDef_2 {
struct Container {
    uint8_t* data;
};

int64_t Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef_3(Container* self);

void* Scaleform_HashSetBase_GetAlt_GFx_MovieDef_2(Container* self)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef_3(self);
    if (index >= 0)
        return self->data + (index * 5) * 8 + 0x20;
    return 0;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_GFx_MovieDef_2

// @f4 0x1421edf70
namespace ns_Scaleform_StringHashLH_GetAlt_Scaleform_String_NoCaseKey_u_int {
// The key passed to the alternate-hash lookup: one pointer to a string.
struct NoCaseKey
{
    const void* m_string;  // 00
};

// A hash node, 32 bytes: the value at +8.
struct HashNode
{
    uint64_t m_unk00;       // 00
    unsigned int m_value;   // 08
    unsigned int m_unk0c;   // 0C
    uint64_t m_unk10;       // 10
    uint64_t m_unk18;       // 18
};

// The hash set stores its nodes in an array pointed to by its first field.
struct StringHash
{
    HashNode* m_nodes;  // 00

    bool Scaleform_StringHashLH_GetAlt_Scaleform_String_NoCaseKey_u_int(const NoCaseKey& a_key, unsigned int* a_value) const;
};

// findIndexAlt: returns the node index, or a negative value if not found.
int64_t Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef_2(const void* a_set, const NoCaseKey& a_key);

// src: PC_PDB_2019 0x1421edf70
bool StringHash::Scaleform_StringHashLH_GetAlt_Scaleform_String_NoCaseKey_u_int(const NoCaseKey& a_key, unsigned int* a_value) const
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef_2(this, a_key);
    if (index >= 0) {
        HashNode* node = m_nodes + (index + 1);
        if (node != 0) {
            if (a_value != 0) {
                *a_value = node->m_value;
            }
            return true;
        }
    }
    return false;
}
}   // namespace ns_Scaleform_StringHashLH_GetAlt_Scaleform_String_NoCaseKey_u_int

// @f4 0x1421ee050
namespace ns_Scaleform_HashSetBase_GetAlt_Scaleform_GFx_ResourceId {
struct Element
{
    uint8_t unknown000[0x20];
};

struct Object
{
    Element* unknown000;
};

int64_t Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_ResourceId(Object* object);

Element* Scaleform_HashSetBase_GetAlt_Scaleform_GFx_ResourceId(Object* object)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_ResourceId(object);
    if (index >= 0)
        return &object->unknown000[index + 1];
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_Scaleform_GFx_ResourceId

// @f4 0x1421ee090
namespace ns_Scaleform_HashSetBase_Set_GFx_MovieDef {
struct RefBase {
    virtual void V0();
    virtual void AddRef();
    virtual void Release();
};
struct ShapeMesh {
    uint64_t u00, u08;
    RefBase ref;
};
struct PtrShape { ShapeMesh* pObject; };
struct NodeRef { ShapeMesh* const* pFirst; const PtrShape* pSecond; };
struct HashNode {
    ShapeMesh* first;
    PtrShape second;
    void operator=(const NodeRef& src) {
        first = *src.pFirst;
        const PtrShape* s = src.pSecond;
        if (s->pObject) s->pObject->ref.AddRef();
        if (second.pObject) second.pObject->ref.Release();
        second.pObject = s->pObject;
    }
};
struct Entry {
    int64_t nextInChain;
    uint64_t cachedHash;
    HashNode value;
};
struct Table { uint64_t entryCount; uint64_t sizeMask; Entry entries[1]; };
extern "C" void Scaleform_HashSetBase_add_GFx_MovieDef_8(void* self, void* pmemAddr, const NodeRef& key, uint64_t hash);
static inline uint64_t FixedHash8(const void* data) {
    uint64_t size = 8;
    const uint8_t* p = static_cast<const uint8_t*>(data);
    uint64_t h = 5381;
    while (size) {
        h = h * 65599 + p[--size];
    }
    return h;
}
struct HashSet {
    Table* pTable;
    int64_t FindIndexCore(const NodeRef& key, uint64_t hashValue) const {
        int64_t index = static_cast<int64_t>(hashValue);
        const Entry* e = &pTable->entries[index];
        if (e->nextInChain == -2 || e->cachedHash != hashValue) return -1;
        for (;;) {
            if (e->cachedHash == hashValue && e->value.first == *key.pFirst) return index;
            index = e->nextInChain;
            if (index == -1) break;
            e = &pTable->entries[index];
        }
        return -1;
    }
    void Set(void* pmemAddr, const NodeRef& key);
};
// src: PC_PDB_2019 0x1421ee090
void HashSet::Set(void* pmemAddr, const NodeRef& key) {
    uint64_t hashValue = FixedHash8(key.pFirst);
    int64_t index = -1;
    if (pTable != 0) {
        index = FindIndexCore(key, hashValue & pTable->sizeMask);
    }
    if (index >= 0) {
        pTable->entries[index].value = key;
    } else {
        Scaleform_HashSetBase_add_GFx_MovieDef_8(this, pmemAddr, key, hashValue);
    }
}
}   // namespace ns_Scaleform_HashSetBase_Set_GFx_MovieDef

// @f4 0x1421ee1c0
namespace ns_Scaleform_HashSetBase_Set_GFx_MovieDef_2 {
// src: PC_PDB_2019 0x1421ee1c0
// Scaleform::HashSetBase<HashNode<GFx::ResourceId, StringLH, FixedSizeHash<GFx::ResourceId>>, ...>::Set<NodeRef>
// (Scaleform/GFx/GFx_MovieDef.cpp): stores the value for a resource id, adding a new entry when it is not present.

struct ResourceIdStandIn
{
    uint32_t idValue;
    bool operator==(const ResourceIdStandIn& other) const { return idValue == other.idValue; }
};

struct StringLHStandIn
{
    void* dataDesc;
};

// Scaleform::String::operator=(const String&)
void Scaleform_String_operator_assign_Scaleform_String(StringLHStandIn* destination, const StringLHStandIn* source);

struct ResourceNodeRef
{
    const ResourceIdStandIn* pFirst;
    const StringLHStandIn* pSecond;
};

struct ResourceHashNode
{
    ResourceIdStandIn first;
    StringLHStandIn second;

    ResourceHashNode& operator=(const ResourceNodeRef& src)
    {
        first = *src.pFirst;
        Scaleform_String_operator_assign_Scaleform_String(&second, src.pSecond);
        return *this;
    }
};

struct ResourceHashEntry
{
    int64_t nextInChain;      // -2 empty, -1 end of chain
    uint64_t hashValue;
    ResourceHashNode value;

    bool IsEmpty() const { return nextInChain == -2; }
};

struct ResourceHashTable
{
    uint64_t entryCount;
    uint64_t sizeMask;
    ResourceHashEntry entries[1];
};

inline uint64_t HashResourceIdBytes(const void* data, uint64_t size)
{
    const uint8_t* bytes = (const uint8_t*)data;
    uint64_t hash = 5381;
    do
    {
        size--;
        hash = hash * 65599 + bytes[size];
    } while (size > 0);
    return hash;
}

struct ResourceHashSet
{
    ResourceHashTable* pTable;

    // Scaleform HashSetBase::add<NodeRef>
    void Scaleform_HashSetBase_add_GFx_MovieDef_10(void* pmemAddr, const ResourceNodeRef& key, uint64_t hashValue);

    ResourceHashEntry& E(int64_t index) { return pTable->entries[index]; }

    int64_t FindIndexCore(const ResourceNodeRef& key, uint64_t hashValue)
    {
        int64_t index = (int64_t)hashValue;
        ResourceHashEntry* entry = &E(index);
        if (entry->IsEmpty() || entry->hashValue != hashValue)
            return -1;
        for (;;)
        {
            if (entry->hashValue == hashValue && entry->value.first == *key.pFirst)
                return index;
            index = entry->nextInChain;
            if (index == -1)
                break;
            entry = &E(index);
        }
        return -1;
    }

    void Scaleform_HashSetBase_Set_GFx_MovieDef_2(void* pmemAddr, const ResourceNodeRef& key);
};

void ResourceHashSet::Scaleform_HashSetBase_Set_GFx_MovieDef_2(void* pmemAddr, const ResourceNodeRef& key)
{
    uint64_t hashValue = HashResourceIdBytes(key.pFirst, sizeof(ResourceIdStandIn));
    int64_t index = -1;
    if (pTable != 0)
        index = FindIndexCore(key, hashValue & pTable->sizeMask);
    if (index >= 0)
        E(index).value = key;
    else
        Scaleform_HashSetBase_add_GFx_MovieDef_10(pmemAddr, key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_Set_GFx_MovieDef_2

// @f4 0x1421ee2c0
namespace ns_Scaleform_HashSetBase_Set_void_Scaleform_StringLH {
namespace Scaleform {

struct StringData {
    unsigned __int64 LengthAndFlags;  // length in the low 63 bits
    unsigned int RefCount;
    char Text[1];
};

struct String {
    unsigned __int64 HeapTypeBits;  // StringData pointer with flag bits in the low two bits
};

struct StringLH : String {};

struct HashSetBase {
    struct TableType {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };
    TableType* pTable;
};

}  // namespace Scaleform

extern "C" unsigned __int64 Scaleform_String_BernsteinHashFunctionCIS(const void* text, unsigned __int64 length, unsigned __int64 init);
extern "C" __int64 Scaleform_HashSetBase_findIndexCore_Scaleform_StringLH_u_int64(Scaleform::HashSetBase* self, const Scaleform::StringLH* key, unsigned __int64 hashAndMask);
extern "C" void Scaleform_String_operator_assign_Scaleform_String(Scaleform::String* dest, const Scaleform::StringLH* src);
extern "C" void Scaleform_HashSetBase_add_void_Scaleform_StringLH_u_int64(Scaleform::HashSetBase* self, void* pmemAddr, const Scaleform::StringLH* key, unsigned __int64 hash);

void Scaleform_HashSetBase_Set_void_Scaleform_StringLH(Scaleform::HashSetBase* self, void* pmemAddr, const Scaleform::StringLH* key)
{
    Scaleform::StringData* data = (Scaleform::StringData*)(key->HeapTypeBits & 0xFFFFFFFFFFFFFFFCull);
    unsigned __int64 hash = Scaleform_String_BernsteinHashFunctionCIS(data->Text, data->LengthAndFlags & 0x7FFFFFFFFFFFFFFFull, 0x1505ull);
    Scaleform::HashSetBase::TableType* table = self->pTable;
    if (table != nullptr)
    {
        __int64 index = Scaleform_HashSetBase_findIndexCore_Scaleform_StringLH_u_int64(self, key, hash & table->SizeMask);
        if (index >= 0)
        {
            Scaleform::String* dest = (Scaleform::String*)&table[index + 2].EntryCount + index;
            Scaleform_String_operator_assign_Scaleform_String(dest, key);
            return;
        }
    }
    Scaleform_HashSetBase_add_void_Scaleform_StringLH_u_int64(self, pmemAddr, key, hash);
}
}   // namespace ns_Scaleform_HashSetBase_Set_void_Scaleform_StringLH

// @f4 0x1421ee370
namespace ns_Scaleform_HashSetBase_add_GFx_MovieDef_7 {
extern "C" {
void __fastcall Scaleform_HashSetBase_CheckExpand_GFx_MovieDef(void* self, void* pmemAddr);
void* __fastcall Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_3(void* dst, const void* src);
}

namespace Scaleform {

struct RefBase {
    virtual void Dummy0();
    virtual void AddRef();
    virtual void Release();
};

struct RefObj {
    uint64_t pad[2];
    RefBase base;
};

struct Ptr {
    RefObj* pObject;
    void Construct(const Ptr& src) {
        if (src.pObject) {
            src.pObject->base.AddRef();
        }
        pObject = src.pObject;
    }
    void operator=(const Ptr& src) {
        if (src.pObject) {
            src.pObject->base.AddRef();
        }
        if (pObject) {
            pObject->base.Release();
        }
        pObject = src.pObject;
    }
};

struct HashNode {
    void* First;
    Ptr Second;
    void Construct(const HashNode& src) {
        First = src.First;
        Second.Construct(src.Second);
    }
    void operator=(const HashNode& src) {
        First = src.First;
        Second = src.Second;
    }
};

struct Entry {
    intptr_t NextInChain;
    size_t HashValue;
    HashNode Value;
    Entry(const Entry& o) {
        Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_3(this, &o);
    }
    void SetValue(const HashNode& k) { Value = k; }
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
    Entry Entries[1];
};

struct HashSetBase {
    TableType* pTable;
    Entry& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const HashNode& key, size_t hashValue);
};

// Inserts a cached-hash refcounted object entry into the coalesced hash set.
// src: PC_PDB_2019 0x1421ee370
void HashSetBase::add(void* pmemAddr, const HashNode& key, size_t hashValue) {
    Scaleform_HashSetBase_CheckExpand_GFx_MovieDef(this, pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.Construct(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry* pblank = &E(blankIndex);
        size_t naturalIndex = pe->HashValue;
        if (naturalIndex == hashValue) {
            new (pblank) Entry(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
    pe->HashValue = hashValue;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_GFx_MovieDef_7

// @f4 0x1421ee510
namespace ns_Scaleform_HashSetBase_add_GFx_MovieDef_8 {
extern "C" {
void __fastcall Scaleform_HashSetBase_CheckExpand_GFx_MovieDef_2(void* self, void* pmemAddr);
void __fastcall Scaleform_GFx_Resource_AddRef(void* p);
void __fastcall Scaleform_HashNode_operator_assign_GFx_MovieDef_3(void* dst, const void* src);
}

namespace Scaleform {

struct HashNode {
    uint32_t FirstId;
    uint32_t pad04;
    uint32_t HType;
    uint32_t pad0c;
    void* pResource;
    HashNode(const HashNode& o)
        : FirstId(o.FirstId), HType(o.HType), pResource(o.pResource) {
        if (HType == 0 && pResource) {
            Scaleform_GFx_Resource_AddRef(pResource);
        }
    }
};

struct Entry {
    intptr_t NextInChain;
    HashNode Value;
    Entry(const Entry& o) : NextInChain(o.NextInChain), Value(o.Value) {}
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
    Entry Entries[1];
};

struct HashSetBase {
    TableType* pTable;
    Entry& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const HashNode& key, size_t hashValue);
};

// Inserts a ResourceId-to-ResourceHandle hash node into the coalesced hash set.
// src: PC_PDB_2019 0x1421ee510
void HashSetBase::add(void* pmemAddr, const HashNode& key, size_t hashValue) {
    Scaleform_HashSetBase_CheckExpand_GFx_MovieDef_2(this, pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.FirstId = key.FirstId;
        pe->Value.HType = key.HType;
        pe->Value.pResource = key.pResource;
        if (pe->Value.HType == 0 && pe->Value.pResource) {
            Scaleform_GFx_Resource_AddRef(pe->Value.pResource);
        }
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry* pblank = &E(blankIndex);
        uint32_t id = pe->Value.FirstId;
        size_t naturalIndex = ((id >> 8) ^ id) & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry(*pe);
            Scaleform_HashNode_operator_assign_GFx_MovieDef_3(&pe->Value, &key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            Scaleform_HashNode_operator_assign_GFx_MovieDef_3(&pe->Value, &key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_GFx_MovieDef_8

// @f4 0x1421eec10
namespace ns_Scaleform_HashSetBase_add_GFx_MovieDef_13 {
extern "C" {
void __fastcall Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef(void* self, void* pmemAddr, size_t newSize);
void* __fastcall Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_3(void* dst, const void* src);
}

namespace Scaleform {

struct RefBase {
    virtual void Dummy0();
    virtual void AddRef();
    virtual void Release();
};

struct RefObj {
    uint64_t pad[2];
    RefBase base;
};

struct Ptr {
    RefObj* pObject;
    void Construct(const Ptr& src) {
        if (src.pObject) {
            src.pObject->base.AddRef();
        }
        pObject = src.pObject;
    }
    void operator=(const Ptr& src) {
        if (src.pObject) {
            src.pObject->base.AddRef();
        }
        if (pObject) {
            pObject->base.Release();
        }
        pObject = src.pObject;
    }
};

struct NodeRef {
    void* const* pFirst;
    const Ptr* pSecond;
};
struct HashNode {
    void* First;
    Ptr Second;
    void Construct(const NodeRef& src) {
        First = *src.pFirst;
        Second.Construct(*src.pSecond);
    }
    void operator=(const NodeRef& src) {
        First = *src.pFirst;
        Second = *src.pSecond;
    }
};

struct Entry {
    intptr_t NextInChain;
    size_t HashValue;
    HashNode Value;
    Entry(const Entry& o) {
        Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_3(this, &o);
    }
    void SetValue(const NodeRef& k) { Value = k; }
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
    Entry Entries[1];
};

struct HashSetBase {
    TableType* pTable;
    Entry& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const NodeRef& key, size_t hashValue);
};

// Inserts a cached-hash refcounted object entry into the coalesced hash set.
// src: PC_PDB_2019 0x1421eec10
void HashSetBase::add(void* pmemAddr, const NodeRef& key, size_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.Construct(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry* pblank = &E(blankIndex);
        size_t naturalIndex = pe->HashValue;
        if (naturalIndex == hashValue) {
            new (pblank) Entry(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
    pe->HashValue = hashValue;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_GFx_MovieDef_13

// @f4 0x1421eee00
namespace ns_Scaleform_HashSetBase_add_GFx_MovieDef_14 {
extern "C" {
void __fastcall Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_2(void* self, void* pmemAddr, size_t newSize);
void __fastcall Scaleform_GFx_Resource_AddRef(void* p);
void* __fastcall Scaleform_HashNode_operator_assign_GFx_MovieDef_4(void* dst, const void* src);
}

namespace Scaleform {

struct ResourceHandle_1421eee00 {
    uint32_t HType;
    void* pResource;
    ResourceHandle_1421eee00(const ResourceHandle_1421eee00& o) : HType(o.HType), pResource(o.pResource) {
        if (HType == 0 && pResource) {
            Scaleform_GFx_Resource_AddRef(pResource);
        }
    }
    void Construct(const ResourceHandle_1421eee00& o) {
        HType = o.HType;
        pResource = o.pResource;
        if (HType == 0 && pResource) {
            Scaleform_GFx_Resource_AddRef(pResource);
        }
    }
};

struct NodeRef {
    const uint32_t* pFirst;
    const ResourceHandle_1421eee00* pSecond;
};

struct HashNode {
    uint32_t FirstId;
    ResourceHandle_1421eee00 Second;
    HashNode(const HashNode& o) : FirstId(o.FirstId), Second(o.Second) {}
    void Construct(const NodeRef& o) {
        FirstId = *o.pFirst;
        Second.Construct(*o.pSecond);
    }
};

struct Entry {
    intptr_t NextInChain;
    HashNode Value;
    Entry(const Entry& o) : NextInChain(o.NextInChain), Value(o.Value) {}
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
    Entry Entries[1];
};

struct HashSetBase {
    TableType* pTable;
    Entry& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const NodeRef& key, size_t hashValue);
};

// Inserts a ResourceId-to-ResourceHandle node ref into the coalesced hash set.
// src: PC_PDB_2019 0x1421eee00
void HashSetBase::add(void* pmemAddr, const NodeRef& key, size_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_2(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_2(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.Construct(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry* pblank = &E(blankIndex);
        uint32_t id = pe->Value.FirstId;
        size_t naturalIndex = ((id >> 8) ^ id) & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry(*pe);
            Scaleform_HashNode_operator_assign_GFx_MovieDef_4(&pe->Value, &key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            Scaleform_HashNode_operator_assign_GFx_MovieDef_4(&pe->Value, &key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_GFx_MovieDef_14

// @f4 0x1421ef900
namespace ns_Scaleform_HashSetBase_findIndex_u_int {
// src: PC_PDB_2019 0x1421ef900
// Scaleform HashSetBase<unsigned int>::findIndex: -1 for an empty table, otherwise hashes the key bytes and
// returns the index of the matching entry in its bucket chain, or -1.

namespace Scaleform
{
template <class C>
class FixedSizeHash
{
public:
    unsigned __int64 operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        unsigned __int64 size = sizeof(C);
        unsigned __int64 h = 5381;
        while (size > 0)
        {
            size--;
            h = ((h << 16) + (h << 6) - h) + (unsigned __int64)p[size];
        }
        return h;
    }
};

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return data.GetHash();
        }
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    bool operator==(const C& key) const { return First == key; }
    unsigned __int64 GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashF()(Value) & maskValue; }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashF()(Value) & maskValue; }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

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

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndex(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = HashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const
    {
        unsigned __int64 index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        for (;;)
        {
            if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key))
                return index;
            index = e->NextInChain;
            if (index == (unsigned __int64)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    TableType* pTable;
};

template <>
template <>
__int64 HashSetBase<unsigned int, FixedSizeHash<unsigned int>, FixedSizeHash<unsigned int>, AllocatorLH<unsigned int, 2>,
                    HashsetCachedEntry<unsigned int, FixedSizeHash<unsigned int> > >::findIndex<unsigned int>(const unsigned int& key) const
{
    if (!pTable)
        return -1;
    unsigned __int64 hashValue = FixedSizeHash<unsigned int>()(key) & pTable->SizeMask;
    return findIndexCore(key, hashValue);
}
}
}   // namespace ns_Scaleform_HashSetBase_findIndex_u_int

// @f4 0x1421ef990
namespace ns_Scaleform_HashSetBase_findIndexAlt_Scaleform_Render_ShapeMeshProvider {
namespace Scaleform
{
namespace Render
{
struct ShapeMeshProvider;  // src: PC_PDB_2019 0x1421ef990
} // namespace Render

struct ShapeMeshProviderPtr  // src: PDB 1.10.155
{
    Render::ShapeMeshProvider* pObject;  // 0x00
    Render::ShapeMeshProvider** pPrev;   // 0x08
};

struct HashsetCachedNodeEntry  // src: PDB 1.10.155
{
    unsigned __int64 NextInChain;  // 0x00
    unsigned __int64 HashValue;    // 0x08
    ShapeMeshProviderPtr Value;    // 0x10
};

struct TableType  // src: PDB 1.10.155
{
    unsigned __int64 EntryCount;        // 0x00
    unsigned __int64 SizeMask;          // 0x08
    HashsetCachedNodeEntry Entries[1];  // 0x10
};

struct HashSetBase  // src: PDB 1.10.155
{
    TableType* pTable;  // 0x00
};
} // namespace Scaleform

// HashSetBase<...>::findIndexAlt  // src: PC_PDB_2019 0x1421ef990
unsigned __int64 Scaleform_HashSetBase_findIndexAlt_Scaleform_Render_ShapeMeshProvider(Scaleform::HashSetBase* self,
                               Scaleform::Render::ShapeMeshProvider* const& key)
{
    Scaleform::TableType* pTable = self->pTable;
    if (pTable == nullptr)
        return (unsigned __int64)-1;

    const unsigned __int8* pKeyBytes = (const unsigned __int8*)&key;
    unsigned __int64 remaining = 8;
    unsigned __int64 hash = 5381;
    do
    {
        hash = hash * 65599 + pKeyBytes[--remaining];
    } while (remaining != 0);

    unsigned __int64 hashIndex = hash & pTable->SizeMask;
    unsigned __int64 index = hashIndex;
    Scaleform::HashsetCachedNodeEntry* entry = &pTable->Entries[index];
    if (entry->NextInChain == (unsigned __int64)-2 || entry->HashValue != hashIndex)
    {
        index = (unsigned __int64)-1;
    }
    else
    {
        while (entry->HashValue != hashIndex || entry->Value.pObject != key)
        {
            index = entry->NextInChain;
            if (index == (unsigned __int64)-1)
            {
                index = (unsigned __int64)-1;
                break;
            }
            entry = &pTable->Entries[index];
        }
    }
    return index;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_Scaleform_Render_ShapeMeshProvider

// @f4 0x1421efa20
namespace ns_Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef {
struct SFString
{
    struct DataDesc
    {
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
        uint64_t GetSize() const { return Size & 0x7FFFFFFFFFFFFFFFull; }
    };
    union DataDescUnion
    {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };
    DataDescUnion u;
    DataDesc* GetData() const
    {
        DataDescUnion d;
        d.pData = u.pData;
        d.HeapTypeBits = (d.HeapTypeBits & ~(uint64_t)3);
        return d.pData;
    }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }
};

struct NoCaseKey
{
    const SFString* pStr;
};

uint64_t Scaleform_String_BernsteinHashFunctionCIS(const void* pdata, uint64_t size, uint64_t seed);

struct TableType
{
    uint64_t EntryCount;
    uint64_t SizeMask;
};

struct HashSet
{
    TableType* pTable;
    int64_t Scaleform_HashSetBase_findIndexCore_GFx_MovieDef(const NoCaseKey& key, uint64_t hashValue) const;
    int64_t Scaleform_HashSetBase_findIndexAlt_GFx_FontMap(const NoCaseKey& key) const;
};

inline uint64_t AltHash(const NoCaseKey& key)
{
    return Scaleform_String_BernsteinHashFunctionCIS(key.pStr->ToCStr(), key.pStr->GetSize(), 5381);
}

int64_t HashSet::Scaleform_HashSetBase_findIndexAlt_GFx_FontMap(const NoCaseKey& key) const
{
    if (!pTable)
        return -1;
    uint64_t hashValue = AltHash(key) & pTable->SizeMask;
    return Scaleform_HashSetBase_findIndexCore_GFx_MovieDef(key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef

// @f4 0x1421efa90
namespace ns_Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef_2 {
struct SFString
{
    struct DataDesc
    {
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
        uint64_t GetSize() const { return Size & 0x7FFFFFFFFFFFFFFFull; }
    };
    union DataDescUnion
    {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };
    DataDescUnion u;
    DataDesc* GetData() const
    {
        DataDescUnion d;
        d.pData = u.pData;
        d.HeapTypeBits = (d.HeapTypeBits & ~(uint64_t)3);
        return d.pData;
    }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }
};

struct NoCaseKey
{
    const SFString* pStr;
};

uint64_t Scaleform_String_BernsteinHashFunctionCIS(const void* pdata, uint64_t size, uint64_t seed);

struct TableType
{
    uint64_t EntryCount;
    uint64_t SizeMask;
};

struct HashSet
{
    TableType* pTable;
    int64_t Scaleform_HashSetBase_findIndexCore_GFx_MovieDef_2(const NoCaseKey& key, uint64_t hashValue) const;
    int64_t Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef_2(const NoCaseKey& key) const;
};

inline uint64_t AltHash(const NoCaseKey& key)
{
    return Scaleform_String_BernsteinHashFunctionCIS(key.pStr->ToCStr(), key.pStr->GetSize(), 5381);
}

int64_t HashSet::Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef_2(const NoCaseKey& key) const
{
    if (!pTable)
        return -1;
    uint64_t hashValue = AltHash(key) & pTable->SizeMask;
    return Scaleform_HashSetBase_findIndexCore_GFx_MovieDef_2(key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef_2

// @f4 0x1421efb00
namespace ns_Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef_3 {
struct SFString
{
    struct DataDesc
    {
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
        uint64_t GetSize() const { return Size & 0x7FFFFFFFFFFFFFFFull; }
    };
    union DataDescUnion
    {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };
    DataDescUnion u;
    DataDesc* GetData() const
    {
        DataDescUnion d;
        d.pData = u.pData;
        d.HeapTypeBits = (d.HeapTypeBits & ~(uint64_t)3);
        return d.pData;
    }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }
};

struct NoCaseKey
{
    const SFString* pStr;
};

uint64_t Scaleform_String_BernsteinHashFunctionCIS(const void* pdata, uint64_t size, uint64_t seed);

struct TableType
{
    uint64_t EntryCount;
    uint64_t SizeMask;
};

struct HashSet
{
    TableType* pTable;
    int64_t Scaleform_HashSetBase_findIndexCore_GFx_MovieDef_3(const NoCaseKey& key, uint64_t hashValue) const;
    int64_t Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef_3(const NoCaseKey& key) const;
};

inline uint64_t AltHash(const NoCaseKey& key)
{
    return Scaleform_String_BernsteinHashFunctionCIS(key.pStr->ToCStr(), key.pStr->GetSize(), 5381);
}

int64_t HashSet::Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef_3(const NoCaseKey& key) const
{
    if (!pTable)
        return -1;
    uint64_t hashValue = AltHash(key) & pTable->SizeMask;
    return Scaleform_HashSetBase_findIndexCore_GFx_MovieDef_3(key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_GFx_MovieDef_3

// @f4 0x1421efba0
namespace ns_Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_ResourceId {
namespace Scaleform {

class StringLH {
public:
    void* pData;
};

template <class T>
class FixedSizeHash {
public:
    static size_t SDBM_Hash(const void* dataIn, size_t size, size_t seed = 5381)
    {
        const unsigned char* data = static_cast<const unsigned char*>(dataIn);
        size_t h = seed;
        while (size > 0) {
            --size;
            h = (h << 16) + (h << 6) - h + static_cast<size_t>(data[size]);
        }
        return h;
    }

    size_t operator()(const T& data) const
    {
        return SDBM_Hash(&data, sizeof(T));
    }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    struct NodeHashF {
        template <class K>
        size_t operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    struct NodeAltHashF {
        template <class K>
        size_t operator()(const K& data) const
        {
            return HashF()(data);
        }
    };
};

template <class T, int SID>
struct AllocatorLH {
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    intptr_t NextInChain;
    size_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    size_t GetCachedHash(size_t) const { return HashValue; }
};

namespace GFx {

class ResourceId {
public:
    unsigned long Id;

    bool operator==(const ResourceId& other) const
    {
        return Id == other.Id;
    }
};

}

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
    };

    TableType* pTable;

    const Entry& E(size_t index) const
    {
        return reinterpret_cast<const Entry*>(pTable + 1)[index];
    }

private:
    template <class K>
    __int64 findIndexAlt(const K& key) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class K>
__int64 HashSetBase<C, HashF, AltHashF, Allocator, Entry>::findIndexAlt(const K& key) const
{
    if (pTable == 0)
        return -1;

    size_t hashValue = AltHashF()(key) & pTable->SizeMask;
    __int64 index = static_cast<__int64>(hashValue);
    const Entry* e = &E(static_cast<size_t>(index));
    if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != hashValue)
        return -1;

    for (;;) {
        if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value.First == key)
            return index;

        index = e->NextInChain;
        if (index == -1)
            break;

        e = &E(static_cast<size_t>(index));
    }

    return -1;
}

typedef HashNode<GFx::ResourceId, StringLH, FixedSizeHash<GFx::ResourceId> > ResourceIdNode;
typedef HashSetBase<
    ResourceIdNode,
    ResourceIdNode::NodeHashF,
    ResourceIdNode::NodeAltHashF,
    AllocatorLH<GFx::ResourceId, 2>,
    HashsetCachedNodeEntry<ResourceIdNode, ResourceIdNode::NodeHashF>
> ResourceIdHashSetBase;

// src: PC_PDB_2019 0x1421efba0
template <>
template <>
__int64 ResourceIdHashSetBase::findIndexAlt<GFx::ResourceId>(const GFx::ResourceId& key) const
{
    if (pTable == 0)
        return -1;

    size_t hashValue = ResourceIdNode::NodeAltHashF()(key) & pTable->SizeMask;
    __int64 index = static_cast<__int64>(hashValue);
    const HashsetCachedNodeEntry<ResourceIdNode, ResourceIdNode::NodeHashF>* e = &E(static_cast<size_t>(index));
    if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != hashValue) {
        index = -1;
    } else {
        for (;;) {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value.First == key)
                break;

            index = e->NextInChain;
            if (index == -1) {
                index = -1;
                break;
            }

            e = &E(static_cast<size_t>(index));
        }
    }

    return index;
}

}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_ResourceId

// @f4 0x1421efc30
namespace ns_Scaleform_HashSetBase_findIndexCore_u_int_u_int64 {
struct Node {
    int64_t next;
    uint64_t key;
    uint32_t value;
    uint32_t unk14;
};

int64_t Scaleform_HashSetBase_findIndexCore_u_int_u_int64(void** containerPtr, uint32_t* keyPtr, uint64_t index)
{
    uint64_t* entries = (uint64_t*)*containerPtr;
    int64_t result = index;

    Node* node = (Node*)&entries[(index + 1) * 3 - 1];
    if (node->next != -2 && node->key == index)
    {
        for (;;)
        {
            if (node->key == index && node->value == *keyPtr)
                return result;

            int64_t next = node->next;
            if (next == -1)
                break;

            result = next;
            node = (Node*)&entries[(next + 1) * 3 - 1];
        }
    }

    return -1;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_u_int_u_int64

// @f4 0x1421efc80
namespace ns_Scaleform_HashSetBase_findIndexCore_Scaleform_Render_ShapeMeshProvider_u_int64 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ShapeMeshProvider;

struct HashNode
{
    intptr_t next;
    uintptr_t hash;
    ShapeMeshProvider* value;
    uint8_t unknown018[0x8];
};

struct HashTable
{
    uint8_t unknown000[0x10];
    HashNode entries[1];
};

class HashSetBase
{
public:
    int64_t findIndexCore(ShapeMeshProvider* const& key, uintptr_t hash) const;
    HashTable* table;
};

int64_t HashSetBase::findIndexCore(ShapeMeshProvider* const& key, uintptr_t hash) const
{
    HashTable* table = this->table;
    HashNode* entry = &table->entries[hash];
    uintptr_t index = hash;
    if (entry->next == -2 || entry->hash != hash)
        return -1;
    while (true)
    {
        if (entry->hash == hash && entry->value == key)
            return index;
        index = entry->next;
        if (index == -1)
            return -1;
        entry = &table->entries[index];
    }
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_Scaleform_Render_ShapeMeshProvider_u_int64

// @f4 0x1421efce0
namespace ns_Scaleform_HashSetBase_findIndexCore_GFx_MovieDef {
namespace Scaleform
{
	typedef size_t UPInt;
	typedef __int64 SPInt;

	template <class T, int SID> struct AllocatorGH
	{
	};

	// src: Scaleform 4 SDK (SF_String.h)
	class String
	{
	public:
		enum
		{
			HeapTypeMask = 3
		};

		struct DataDesc
		{
			enum
			{
				Size_LengthIsSizeShift = (sizeof(UPInt) * 8 - 1)
			};

			UPInt GetSize() const { return Size & ~((UPInt)1 << Size_LengthIsSizeShift); }

			UPInt Size;
			volatile int RefCount;
			char Data[1];
		};

		union DataDescUnion
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};

		DataDesc* GetData() const
		{
			DataDescUnion u;
			u.pData = pData;
			u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HeapTypeMask);
			return u.pData;
		}
		UPInt GetSize() const { return GetData()->GetSize(); }
		const char* ToCStr() const { return GetData()->Data; }

		static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);
		static int CompareNoCase(const char* a, const char* b);

		struct NoCaseKey
		{
			const String* pStr;
		};

		bool operator==(const NoCaseKey& strKey) const { return CompareNoCase(ToCStr(), strKey.pStr->ToCStr()) == 0; }

		struct NoCaseHashFunctor
		{
			UPInt operator()(const String& data) const
			{
				UPInt size = data.GetSize();
				const char* chars = data.ToCStr();
				return BernsteinHashFunctionCIS(chars, size);
			}
		};

		union
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};
	};

	// src: Scaleform 4 SDK (SF_Hash.h)
	template <class C, class U, class HashF> struct HashNode
	{
		C First;
		U Second;

		template <class K> bool operator==(const K& data) const { return First == data; }

		struct NodeHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};

		struct NodeAltHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};
	};

	// src: Scaleform 4 SDK (SF_Hash.h)
	template <class C, class HashF> class HashsetCachedNodeEntry
	{
	public:
		bool IsEmpty() const { return NextInChain == -2; }
		UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }

		SPInt NextInChain;
		UPInt HashValue;
		C Value;
	};

	template <class C, class HashF, class AltHashF, class Allocator, class Entry> class HashSetBase
	{
	public:
		struct TableType
		{
			UPInt EntryCount;
			UPInt SizeMask;
		};

		template <class K> SPInt findIndexCore(const K& key, UPInt hashValue) const
		{
			UPInt index = hashValue;
			const Entry* e = &E(index);

			if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
				return -1;

			while (1)
			{
				if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
				{
					return index;
				}

				index = e->NextInChain;
				if (index == (UPInt)-1)
					break;

				e = &E(index);
			}
			return -1;
		}

	private:
		const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

		TableType* pTable;
	};

	typedef HashNode<String, bool, String::NoCaseHashFunctor> NodeT;

	// src: PC_PDB_2019 0x1421efce0 (Scaleform 4 GFx_MovieDef.cpp)
	template SPInt HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorGH<bool, 2>,
		HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> >::findIndexCore<String::NoCaseKey>(const String::NoCaseKey& key, UPInt hashValue) const;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_GFx_MovieDef

// @f4 0x1421efd90
namespace ns_Scaleform_HashSetBase_findIndexCore_GFx_MovieDef_2 {
namespace Scaleform
{
	typedef size_t UPInt;
	typedef __int64 SPInt;

	template <class T, int SID> struct AllocatorLH
	{
	};

	// src: Scaleform 4 SDK (SF_String.h)
	class String
	{
	public:
		enum
		{
			HeapTypeMask = 3
		};

		struct DataDesc
		{
			enum
			{
				Size_LengthIsSizeShift = (sizeof(UPInt) * 8 - 1)
			};

			UPInt GetSize() const { return Size & ~((UPInt)1 << Size_LengthIsSizeShift); }

			UPInt Size;
			volatile int RefCount;
			char Data[1];
		};

		union DataDescUnion
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};

		DataDesc* GetData() const
		{
			DataDescUnion u;
			u.pData = pData;
			u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HeapTypeMask);
			return u.pData;
		}
		UPInt GetSize() const { return GetData()->GetSize(); }
		const char* ToCStr() const { return GetData()->Data; }

		static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);
		static int CompareNoCase(const char* a, const char* b);

		struct NoCaseKey
		{
			const String* pStr;
		};

		struct NoCaseHashFunctor
		{
			UPInt operator()(const String& data) const
			{
				UPInt size = data.GetSize();
				const char* chars = data.ToCStr();
				return BernsteinHashFunctionCIS(chars, size);
			}
		};

		union
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};
	};

	// src: Scaleform 4 SDK (SF_StringHash.h)
	template <class U, class HashF> struct StringLH_HashNode
	{
		String First;
		U Second;

		template <class K> bool operator==(const K& key) const
		{
			return String::CompareNoCase(First.ToCStr(), key.pStr->ToCStr()) == 0;
		}

		struct NodeHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};

		struct NodeAltHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};
	};

	// src: Scaleform 4 SDK (SF_Hash.h)
	template <class C, class HashF> class HashsetCachedNodeEntry
	{
	public:
		bool IsEmpty() const { return NextInChain == -2; }
		UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }

		SPInt NextInChain;
		UPInt HashValue;
		C Value;
	};

	template <class C, class HashF, class AltHashF, class Allocator, class Entry> class HashSetBase
	{
	public:
		struct TableType
		{
			UPInt EntryCount;
			UPInt SizeMask;
		};

		template <class K> SPInt findIndexCore(const K& key, UPInt hashValue) const
		{
			UPInt index = hashValue;
			const Entry* e = &E(index);

			if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
				return -1;

			while (1)
			{
				if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
				{
					return index;
				}

				index = e->NextInChain;
				if (index == (UPInt)-1)
					break;

				e = &E(index);
			}
			return -1;
		}

	private:
		const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

		TableType* pTable;
	};

	typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> NodeT;

	// src: PC_PDB_2019 0x1421efd90 (Scaleform 4 GFx_MovieDef.cpp)
	template SPInt HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<unsigned int, 2>,
		HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> >::findIndexCore<String::NoCaseKey>(const String::NoCaseKey& key, UPInt hashValue) const;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_GFx_MovieDef_2

// @f4 0x1421efe40
namespace ns_Scaleform_HashSetBase_findIndexCore_GFx_MovieDef_3 {
// src: PC_PDB_2019 0x1421efe40 (function name, class names)
// src: PDB 1.10.155 (member, parameter, helper and template names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, DataDesc with its Data member (the bytes before it are not read), NoCaseKey with its pStr member, DataDescUnion, the
    // members pData and HeapTypeBits, CompareNoCase, operator==, ToCStr, GetData): a counted string whose data
    // pointer carries the heap type in its low bits
    class String
    {
    public:
        struct DataDesc
        {
            unsigned char unknown000[0xc];
            char Data[1];
        };

        struct NoCaseKey
        {
            const String* pStr;
        };

        static int CompareNoCase(const char* str1, const char* str2);

        bool operator==(const NoCaseKey& strKey) const
        {
            return CompareNoCase(ToCStr(), strKey.pStr->ToCStr()) == 0;
        }

        // the low two bits carry the heap type and are cleared to reach the data
        DataDesc* GetData() const
        {
            DataDescUnion parts;
            parts.pData = pData;
            parts.HeapTypeBits = (parts.HeapTypeBits & ~static_cast<unsigned __int64>(3));
            return parts.pData;
        }
        const char* ToCStr() const { return GetData()->Data; }

        struct NoCaseHashFunctor
        {
        };

    private:
        union DataDescUnion
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };

        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (class and its base)
    class StringLH : public String
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class and its layout); not read here
        class ResourceHandle
        {
        public:
            unsigned char unknown000[0x10];
        };
    }

    // src: PDB 1.10.155 (struct, members First and Second, the key-equality template, NodeHashF, NodeAltHashF)
    template <class T, class Hashing>
    struct StringLH_HashNode
    {
        template <class Probe>
        bool operator==(const Probe& other) const { return First == other; }

        struct NodeHashF
        {
        };

        struct NodeAltHashF
        {
        };

        StringLH First;
        T Second;
    };

    // src: PDB 1.10.155 (struct)
    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members NextInChain, HashValue and Value, IsEmpty, GetCachedHash)
    template <class Item, class Hashing>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        Item Value;
    };

    // src: PDB 1.10.155 (members pTable, TableType with EntryCount and SizeMask, E, findIndexCore)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        TableType* pTable;

    private:
        // the entries follow the table's header
        const EntryType& E(unsigned __int64 index) const { return reinterpret_cast<const EntryType*>(pTable + 1)[index]; }

        template <class Probe>
        __int64 findIndexCore(const Probe& key, unsigned __int64 hashValue) const;
    };

    typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> ResourceNode;

    template <>
    template <>
    __int64 HashSetBase<ResourceNode, ResourceNode::NodeHashF, ResourceNode::NodeAltHashF,
                        AllocatorLH<GFx::ResourceHandle, 2>,
                        HashsetCachedNodeEntry<ResourceNode, ResourceNode::NodeHashF> >
        ::findIndexCore<String::NoCaseKey>(const String::NoCaseKey& key, unsigned __int64 hashValue) const
    {
        unsigned __int64 index = hashValue;
        const HashsetCachedNodeEntry<ResourceNode, ResourceNode::NodeHashF>* entry = &E(index);

        // an empty slot, or one taken by another chain, means the key is not there
        if (entry->IsEmpty() || entry->GetCachedHash(pTable->SizeMask) != index)
        {
            return -1;
        }

        for (;;)
        {
            if (entry->GetCachedHash(pTable->SizeMask) == hashValue && entry->Value == key)
            {
                return index;
            }

            index = entry->NextInChain;
            if (index == static_cast<unsigned __int64>(-1))
            {
                break;
            }

            entry = &E(index);
        }
        return -1;
    }
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_GFx_MovieDef_3

// @f4 0x1421effb0
namespace ns_Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_ResourceId_u_int64 {
namespace Scaleform
{
namespace GFx
{
class Resource;
class ResourceLib;

class ResourceId
{
public:
    class HashOp
    {
    public:
        size_t operator()(const ResourceId& key) const
        {
            const size_t id = key.Id;
            return (id >> 8) ^ id;
        }
    };

    bool operator==(const ResourceId& key) const { return Id == key.Id; }

private:
    unsigned long Id;
};

class ResourceHandle
{
    Resource* pResource;
    ResourceLib* pLibrary;
};
}

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF
    {
        size_t operator()(const HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class T, int Stat>
struct AllocatorLH;

template <class Node, class Hash>
class HashsetNodeEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    size_t GetCachedHash(size_t mask) const { return Hash()(Value) & mask; }

    intptr_t NextInChain;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
private:
    template <class Key>
    intptr_t findIndexCore(const Key& key, size_t hashValue) const;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef HashNode<GFx::ResourceId, GFx::ResourceHandle, GFx::ResourceId::HashOp> ResourceNode;
typedef HashsetNodeEntry<ResourceNode, ResourceNode::NodeHashF> ResourceEntry;
typedef HashSetBase<ResourceNode, ResourceNode::NodeHashF, ResourceNode::NodeAltHashF,
                    AllocatorLH<GFx::ResourceId, 2>, ResourceEntry> ResourceHashSet;

// src: PC_PDB_2019 0x1421effb0
template <>
template <>
intptr_t ResourceHashSet::findIndexCore<GFx::ResourceId>(const GFx::ResourceId& key, size_t hashValue) const
{
    TableType* table = pTable;
    intptr_t index = hashValue;
    const ResourceEntry* entry = &table->Entries()[index];

    if (entry->NextInChain != ResourceEntry::Empty &&
        entry->GetCachedHash(table->SizeMask) == hashValue)
    {
        for (;;)
        {
            if (entry->GetCachedHash(table->SizeMask) == hashValue && entry->Value.First == key)
                return index;

            index = entry->NextInChain;
            if (index == ResourceEntry::EndOfChain)
                break;
            entry = &table->Entries()[index];
        }
    }

    return ResourceEntry::EndOfChain;
}
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_ResourceId_u_int64

// @f4 0x1421f0090
namespace ns_Scaleform_HashSetBase_findIndexCore_Scaleform_StringLH_u_int64 {
namespace Scaleform
{

class String
{
public:
    struct NoCaseHashFunctor
    {
        size_t operator()(const String& key) const
        {
            return static_cast<size_t>(key.HeapTypeBits);
        }
    };

    struct DataDesc
    {
        size_t Size;
        long RefCount;
        char Data[1];
    };

    const DataDesc* GetData() const
    {
        return reinterpret_cast<const DataDesc*>(HeapTypeBits & ~uintptr_t(3));
    }

    const char* ToCStr() const { return GetData()->Data; }

    bool operator==(const String& other) const
    {
        return strcmp(ToCStr(), other.ToCStr()) == 0;
    }

private:
    uintptr_t HeapTypeBits;
};

class StringLH : public String
{
};

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    intptr_t NextInChain;
    size_t HashValue;
    C Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
private:
    template <class Key>
    intptr_t findIndexCore(const Key& key, size_t hashValue) const;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef HashsetCachedEntry<String, String::NoCaseHashFunctor> StringEntry;
typedef HashSetBase<String, String::NoCaseHashFunctor, String::NoCaseHashFunctor,
                    AllocatorGH<String, 2>, StringEntry> StringHashSet;

// src: PC_PDB_2019 0x1421f0090
template <>
template <>
intptr_t StringHashSet::findIndexCore<StringLH>(const StringLH& key, size_t hashValue) const
{
    TableType* table = pTable;
    intptr_t index = hashValue;
    const StringEntry* entry = &table->Entries()[index];

    if (entry->NextInChain != StringEntry::Empty && entry->HashValue == hashValue)
    {
        for (;;)
        {
            if (entry->HashValue == hashValue && entry->Value == key)
                return index;

            index = entry->NextInChain;
            if (index == StringEntry::EndOfChain)
                break;
            entry = &table->Entries()[index];
        }
    }

    return StringEntry::EndOfChain;
}
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_Scaleform_StringLH_u_int64

// @f4 0x1421f0210
namespace ns_Scaleform_ArrayBase_ctor_GFx_MovieDef {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

void Scaleform_ArrayDataDH_Append_Scaleform_GFx_MovieDataDef_FrameLabelInfo_u_int64(Object*, void*, void*);

void* Scaleform_ArrayBase_ctor_GFx_MovieDef(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = apArg2->m18;
    Scaleform_ArrayDataDH_Append_Scaleform_GFx_MovieDataDef_FrameLabelInfo_u_int64(apArg1, apArg2->m0, apArg2->m8);
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayBase_ctor_GFx_MovieDef

// @f4 0x1421f0270
namespace ns_Scaleform_ArrayDH_ctor_GFx_MovieDef {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

void Scaleform_ArrayDataDH_Append_Scaleform_GFx_MovieDataDef_FrameLabelInfo_u_int64(Object*, void*, void*);

void* Scaleform_ArrayDH_ctor_GFx_MovieDef(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = apArg2->m18;
    Scaleform_ArrayDataDH_Append_Scaleform_GFx_MovieDataDef_FrameLabelInfo_u_int64(apArg1, apArg2->m0, apArg2->m8);
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayDH_ctor_GFx_MovieDef

// @f4 0x1421f0450
namespace ns_Scaleform_ArrayDataDH_ctor_GFx_MovieDef {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

void Scaleform_ArrayDataDH_Append_Scaleform_GFx_MovieDataDef_FrameLabelInfo_u_int64(Object*, void*, void*);

void* Scaleform_ArrayDataDH_ctor_GFx_MovieDef(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = apArg2->m18;
    Scaleform_ArrayDataDH_Append_Scaleform_GFx_MovieDataDef_FrameLabelInfo_u_int64(apArg1, apArg2->m0, apArg2->m8);
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayDataDH_ctor_GFx_MovieDef

// @f4 0x1421f05f0
namespace ns_Scaleform_HashNode_ctor_GFx_MovieDef {
typedef void (*Callback1V)(uint64_t);

uint64_t * Scaleform_HashNode_ctor_GFx_MovieDef(uint64_t *argument1,uint64_t *argument2)
{
  int64_t value1;

  *argument1 = *argument2;
  value1 = argument2[1];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 8)))((uint64_t)(value1 + 0x10));
  }
  argument1[1] = argument2[1];
  return argument1;
}
}   // namespace ns_Scaleform_HashNode_ctor_GFx_MovieDef

// @f4 0x1421f0630
namespace ns_Scaleform_HashNode_ctor_GFx_MovieDef_2 {
typedef void (*Callback1V)(uint64_t);

uint64_t * Scaleform_HashNode_ctor_GFx_MovieDef_2(uint64_t *argument1,uint64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  *argument1 = *(uint64_t *)*argument2;
  value1 = (int64_t *)argument2[1];
  value2 = *value1;
  if (value2 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value2 + 0x10) + 8)))((uint64_t)(value2 + 0x10));
  }
  argument1[1] = *value1;
  return argument1;
}
}   // namespace ns_Scaleform_HashNode_ctor_GFx_MovieDef_2

// @f4 0x1421f0680
namespace ns_Scaleform_HashNode_ctor_GFx_MovieDef_3 {
extern void Scaleform_GFx_Resource_AddRef(void);

uint32_t * Scaleform_HashNode_ctor_GFx_MovieDef_3(uint32_t *argument1,uint32_t *argument2)
{
  int value1;
  int64_t value2;

  *argument1 = *argument2;
  value1 = argument2[2];
  argument1[2] = value1;
  value2 = *(int64_t *)(argument2 + 4);
  *(int64_t *)(argument1 + 4) = value2;
  if ((value1 == 0) && (value2 != 0)) {
    Scaleform_GFx_Resource_AddRef();
  }
  return argument1;
}
}   // namespace ns_Scaleform_HashNode_ctor_GFx_MovieDef_3

// @f4 0x1421f06c0
namespace ns_Scaleform_HashNode_ctor_GFx_MovieDef_4 {
extern void Scaleform_GFx_Resource_AddRef(void);

uint32_t * Scaleform_HashNode_ctor_GFx_MovieDef_4(uint32_t *argument1,uint64_t *argument2)
{
  int value1;
  int *value2;
  int64_t value3;

  *argument1 = *(uint32_t *)*argument2;
  value2 = (int *)argument2[1];
  value1 = *value2;
  argument1[2] = value1;
  value3 = *(int64_t *)(value2 + 2);
  *(int64_t *)(argument1 + 4) = value3;
  if ((value1 == 0) && (value3 != 0)) {
    Scaleform_GFx_Resource_AddRef();
  }
  return argument1;
}
}   // namespace ns_Scaleform_HashNode_ctor_GFx_MovieDef_4

// @f4 0x1421f0700
namespace ns_Scaleform_HashNode_ctor_GFx_MovieDef_5 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

void Scaleform_StringLH_CopyConstructHelper(void*, void*);

void* Scaleform_HashNode_ctor_GFx_MovieDef_5(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    Scaleform_StringLH_CopyConstructHelper(&apArg1->m8, &apArg2->m8);
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_ctor_GFx_MovieDef_5

// @f4 0x1421f0730
namespace ns_Scaleform_HashNode_ctor_GFx_MovieDef_6 {
extern void Scaleform_StringLH_CopyConstructHelper(uint64_t, uint64_t);

uint32_t * Scaleform_HashNode_ctor_GFx_MovieDef_6(uint32_t *argument1,uint64_t *argument2)
{
  *argument1 = *(uint32_t *)*argument2;
  Scaleform_StringLH_CopyConstructHelper((uint64_t)(argument1 + 2), (uint64_t)(argument2[1]));
  return argument1;
}
}   // namespace ns_Scaleform_HashNode_ctor_GFx_MovieDef_6

// @f4 0x1421f0760
namespace ns_Scaleform_HashNode_ctor_GFx_MovieDef_7 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void Scaleform_String_ctor_Scaleform_String(void*, void*);

void* Scaleform_HashNode_ctor_GFx_MovieDef_7(Object2* apArg1, Object* apArg2)
{
    Scaleform_String_ctor_Scaleform_String(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_ctor_GFx_MovieDef_7

// @f4 0x1421f0790
namespace ns_Scaleform_HashNode_ctor_GFx_MovieDef_8 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    unsigned char m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void Scaleform_String_ctor_Scaleform_String(void*, void*);

void* Scaleform_HashNode_ctor_GFx_MovieDef_8(Object3* apArg1, Object* apArg2)
{
    Scaleform_String_ctor_Scaleform_String(apArg1, apArg2->m0);
    apArg1->m8 = apArg2->m8->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_ctor_GFx_MovieDef_8

// @f4 0x1421f08d0
namespace ns_Scaleform_HashsetCachedEntry_ctor_GFx_MovieDef {
// src: PC_PDB_2019 0x1421f08d0
// HashsetCachedEntry<String, NoCaseHashFunctor> copy constructor.
struct EntryStub {
	unsigned long long first;
	unsigned long long second;
	void *text;
};

void *Scaleform_String_ctor_Scaleform_String(void *dst, const void *src);

EntryStub *Scaleform_HashsetCachedEntry_ctor_GFx_MovieDef(EntryStub *self, const EntryStub *e)
{
	self->first = e->first;
	self->second = e->second;
	Scaleform_String_ctor_Scaleform_String(&self->text, &e->text);
	return self;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_ctor_GFx_MovieDef

// @f4 0x1421f0900
namespace ns_Scaleform_HashsetCachedEntry_ctor_Scaleform_String_int64 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

void Scaleform_String_ctor_Scaleform_String(void*, void*, void*);

void* Scaleform_HashsetCachedEntry_ctor_Scaleform_String_int64(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = apArg3;
    Scaleform_String_ctor_Scaleform_String(&apArg1->m10, apArg2, apArg3);
    return apArg1;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_ctor_Scaleform_String_int64

// @f4 0x1421f0920
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef {
typedef void (*Callback1V)(uint64_t);

uint64_t * Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef(uint64_t *argument1,uint64_t *argument2,uint64_t argument3)
{
  int64_t value1;

  *argument1 = argument3;
  argument1[2] = *argument2;
  value1 = argument2[1];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 8)))((uint64_t)(value1 + 0x10));
  }
  argument1[3] = argument2[1];
  return argument1;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef

// @f4 0x1421f0970
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_2 {
typedef void (*Callback1V)(uint64_t);

uint64_t * Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_2(uint64_t *argument1,uint64_t *argument2,uint64_t argument3)
{
  int64_t *value1;
  int64_t value2;

  *argument1 = argument3;
  argument1[2] = *(uint64_t *)*argument2;
  value1 = (int64_t *)argument2[1];
  value2 = *value1;
  if (value2 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value2 + 0x10) + 8)))((uint64_t)(value2 + 0x10));
  }
  argument1[3] = *value1;
  return argument1;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_2

// @f4 0x1421f09c0
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_3 {
typedef void (*Callback1V)(uint64_t);

uint64_t * Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_3(uint64_t *argument1,uint64_t *argument2)
{
  int64_t value1;

  *argument1 = *argument2;
  argument1[1] = argument2[1];
  argument1[2] = argument2[2];
  value1 = argument2[3];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 8)))((uint64_t)(value1 + 0x10));
  }
  argument1[3] = argument2[3];
  return argument1;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_3

// @f4 0x1421f0a10
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_4 {
extern void Scaleform_StringLH_CopyConstructHelper(uint64_t, uint64_t);

uint64_t * Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_4(uint64_t *argument1,uint32_t *argument2,uint64_t argument3)
{
  *argument1 = argument3;
  *(uint32_t *)(argument1 + 2) = *argument2;
  Scaleform_StringLH_CopyConstructHelper((uint64_t)(argument1 + 3), (uint64_t)(argument2 + 2));
  return argument1;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_4

// @f4 0x1421f0a40
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_5 {
extern void Scaleform_StringLH_CopyConstructHelper(uint64_t, uint64_t);

uint64_t * Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_5(uint64_t *argument1,uint64_t *argument2,uint64_t argument3)
{
  *argument1 = argument3;
  *(uint32_t *)(argument1 + 2) = *(uint32_t *)*argument2;
  Scaleform_StringLH_CopyConstructHelper((uint64_t)(argument1 + 3), (uint64_t)(argument2[1]));
  return argument1;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_5

// @f4 0x1421f0a70
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_6 {
// addr: 0x1421f0a70
// src: reasoned struct copy with string helper

namespace Scaleform {
class String final {
    uint8_t pad[0x18];
};

struct Struct;

class StringLH final {
    uint8_t pad[0x18];
    friend struct Struct;
    private:
    void CopyConstructHelper(const String& other);
};

struct Struct {
    uint64_t a;
    uint64_t b;
    uint32_t c;
    uint32_t pad32;
    Scaleform::StringLH str;

    void Copy(const Struct& source) {
        a = source.a;
        b = source.b;
        c = source.c;
        str.CopyConstructHelper(reinterpret_cast<const Scaleform::String&>(source.str));
    }
};
}

extern "C" Scaleform::Struct* Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_6(Scaleform::Struct* self, const Scaleform::Struct* source)
{
    self->Copy(*source);
    return self;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_6

// @f4 0x1421f0ab0
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_7 {
// src: PC_PDB_2019 0x1421f0ab0
// Scaleform hash-set cached entry for a case-insensitive String -> bool node: stores the chain link and copies the
// node (the cached hash value is filled in by the caller).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

    String(const String& src);

private:
    void* pData;
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef HashNode<String, bool, String::NoCaseHashFunctor> StringBoolNoCaseNode;

template <>
HashsetCachedNodeEntry<StringBoolNoCaseNode, StringBoolNoCaseNode::NodeHashF>::HashsetCachedNodeEntry(
    const StringBoolNoCaseNode& key, __int64 next)
    : NextInChain(next), Value(key)
{
}
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_7

// @f4 0x1421f0af0
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_8 {
namespace Scaleform {
class String { public: String(const String& src); uintptr_t HeapTypeBits; struct NoCaseHashFunctor {}; };
template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef { const C* pFirst; const U* pSecond; };
    struct NodeHashF {};
    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    C First;
    U Second;
};
template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    HashsetCachedNodeEntry(const typename C::NodeRef& key, intptr_t next);
    intptr_t NextInChain;
    size_t HashValue;
    C Value;
};
}

using namespace Scaleform;
typedef HashNode<String, bool, String::NoCaseHashFunctor> SBNode;

// src: PC_PDB_2019 0x1421f0af0
template <>
HashsetCachedNodeEntry<SBNode, SBNode::NodeHashF>::HashsetCachedNodeEntry(const SBNode::NodeRef& key, intptr_t next) : NextInChain(next), Value(key) {
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_8

// @f4 0x1421f0b40
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_9 {
// src: PC_PDB_2019 0x1421f0b40
// Scaleform hash-set cached entry for a case-insensitive String -> bool node: copy constructor (chain link, cached
// hash value and node).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

    String(const String& src);

private:
    void* pData;
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef HashNode<String, bool, String::NoCaseHashFunctor> StringBoolNoCaseNode;

template <>
HashsetCachedNodeEntry<StringBoolNoCaseNode, StringBoolNoCaseNode::NodeHashF>::HashsetCachedNodeEntry(
    const HashsetCachedNodeEntry& e)
    : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value)
{
}
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_9

// @f4 0x1421f0b90
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_10 {
namespace Scaleform {

class String
{
public:
    struct NoCaseHashFunctor {};
    uintptr_t pData;
};

class StringLH : public String
{
public:
    StringLH(const StringLH& src) { CopyConstructHelper(src); }
private:
    void CopyConstructHelper(const String& src);
};

template <class C, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF {};
    StringLH First;
    C Second;
    StringLH_HashNode(const StringLH_HashNode& o) : First(o.First), Second(o.Second) {}
};

template <class C, class H>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, int64_t next);
    int64_t NextInChain;
    uint64_t HashValue;
    C Value;
};

// src: PC_PDB_2019 0x1421f0b90
template <class C, class H>
HashsetCachedNodeEntry<C, H>::HashsetCachedNodeEntry(const C& key, int64_t next)
    : NextInChain(next), Value(key)
{
}

typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> Node;
template HashsetCachedNodeEntry<Node, Node::NodeHashF>::HashsetCachedNodeEntry(const Node&, int64_t);

}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_10

// @f4 0x1421f0bd0
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_11 {
// src: PC_PDB_2019 0x1421f0bd0
// Scaleform hash-set cached entry for a case-insensitive StringLH -> uint node, built from a node reference: stores
// the chain link and copies the referenced key and value (the cached hash value is filled in by the caller).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

protected:
    void* pData;
};

class StringLH : public String
{
public:
    StringLH(const String& src) { CopyConstructHelper(src); }
    StringLH(const StringLH& src) { CopyConstructHelper(src); }

private:
    void CopyConstructHelper(const String& src);
};

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> StringLHUIntNode;

template <>
HashsetCachedNodeEntry<StringLHUIntNode, StringLHUIntNode::NodeHashF>::HashsetCachedNodeEntry(
    const StringLHUIntNode::NodeRef& keyRef, __int64 next)
    : NextInChain(next), Value(keyRef)
{
}
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_11

// @f4 0x1421f0c10
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_12 {
// src: PC_PDB_2019 0x1421f0c10
// Scaleform hash-set cached entry for a case-insensitive StringLH -> uint node: copy constructor (chain link, cached
// hash value and node).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

protected:
    void* pData;
};

class StringLH : public String
{
public:
    StringLH(const String& src) { CopyConstructHelper(src); }
    StringLH(const StringLH& src) { CopyConstructHelper(src); }

private:
    void CopyConstructHelper(const String& src);
};

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> StringLHUIntNode;

template <>
HashsetCachedNodeEntry<StringLHUIntNode, StringLHUIntNode::NodeHashF>::HashsetCachedNodeEntry(
    const HashsetCachedNodeEntry& e)
    : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value)
{
}
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_12

// @f4 0x1421f0c60
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_13 {
// src: PC_PDB_2019 0x1421f0c60
// Scaleform hash-set cached entry for a case-insensitive StringLH -> ResourceHandle node: stores the chain link and
// copies the node (a pointer handle adds a reference to its resource; the cached hash value is filled in by the
// caller).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

protected:
    void* pData;
};

class StringLH : public String
{
public:
    StringLH(const String& src) { CopyConstructHelper(src); }
    StringLH(const StringLH& src) { CopyConstructHelper(src); }

private:
    void CopyConstructHelper(const String& src);
};

namespace GFx
{
class Resource
{
public:
    void AddRef();
};

class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };

    ResourceHandle(const ResourceHandle& src)
    {
        HType = src.HType;
        pResource = src.pResource;
        if ((HType == RH_Pointer) && pResource)
            pResource->AddRef();
    }

    HandleType HType;
    Resource* pResource;
};
}

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> StringLHResourceNode;

template <>
HashsetCachedNodeEntry<StringLHResourceNode, StringLHResourceNode::NodeHashF>::HashsetCachedNodeEntry(
    const StringLHResourceNode& key, __int64 next)
    : NextInChain(next), Value(key)
{
}
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_13

// @f4 0x1421f0cb0
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_14 {
// src: PC_PDB_2019 0x1421f0cb0
// Scaleform hash-set cached entry for a case-insensitive StringLH -> ResourceHandle node, built from a node reference: stores
// the chain link and copies the referenced key and value (a pointer handle adds a reference to its resource; the cached hash value is filled in by the
// caller).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

protected:
    void* pData;
};

class StringLH : public String
{
public:
    StringLH(const String& src) { CopyConstructHelper(src); }
    StringLH(const StringLH& src) { CopyConstructHelper(src); }

private:
    void CopyConstructHelper(const String& src);
};

namespace GFx
{
class Resource
{
public:
    void AddRef();
};

class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };

    ResourceHandle(const ResourceHandle& src)
    {
        HType = src.HType;
        pResource = src.pResource;
        if ((HType == RH_Pointer) && pResource)
            pResource->AddRef();
    }

    HandleType HType;
    Resource* pResource;
};
}

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> StringLHResourceNode;

template <>
HashsetCachedNodeEntry<StringLHResourceNode, StringLHResourceNode::NodeHashF>::HashsetCachedNodeEntry(
    const StringLHResourceNode::NodeRef& keyRef, __int64 next)
    : NextInChain(next), Value(keyRef)
{
}
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_14

// @f4 0x1421f0d10
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_15 {
// src: PC_PDB_2019 0x1421f0d10
// Scaleform hash-set cached entry for a case-insensitive StringLH -> ResourceHandle node: copy constructor (chain link, cached
// hash value and node; a pointer handle adds a reference to its resource).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

protected:
    void* pData;
};

class StringLH : public String
{
public:
    StringLH(const String& src) { CopyConstructHelper(src); }
    StringLH(const StringLH& src) { CopyConstructHelper(src); }

private:
    void CopyConstructHelper(const String& src);
};

namespace GFx
{
class Resource
{
public:
    void AddRef();
};

class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };

    ResourceHandle(const ResourceHandle& src)
    {
        HType = src.HType;
        pResource = src.pResource;
        if ((HType == RH_Pointer) && pResource)
            pResource->AddRef();
    }

    HandleType HType;
    Resource* pResource;
};
}

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> StringLHResourceNode;

template <>
HashsetCachedNodeEntry<StringLHResourceNode, StringLHResourceNode::NodeHashF>::HashsetCachedNodeEntry(
    const HashsetCachedNodeEntry& e)
    : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value)
{
}
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_MovieDef_15

// @f4 0x1421f0d70
namespace ns_Scaleform_HashsetNodeEntry_ctor_GFx_MovieDef {
namespace Scaleform {

namespace GFx {

class Resource {
public:
    void AddRef();
};

struct ResourceId {
    struct HashOp {};
    unsigned int id;
};

struct ResourceHandle {
    unsigned int kind;
    Resource* resource;
};

}  // namespace GFx

template <class K, class V, class H>
struct HashNode {
    struct NodeHashF {};
    K First;
    V Second;
};

template <class T, class F>
class HashsetNodeEntry {
public:
    HashsetNodeEntry(const T& key, long long next);

    long long NextInChain;
    T Value;
};

// src: PC_PDB_2019 0x1421f0d70
template <class T, class F>
HashsetNodeEntry<T, F>::HashsetNodeEntry(const T& key, long long next)
{
    NextInChain = next;
    Value.First.id = key.First.id;
    Value.Second.kind = key.Second.kind;
    Value.Second.resource = key.Second.resource;
    if (Value.Second.kind == 0 && Value.Second.resource != nullptr) {
        Value.Second.resource->AddRef();
    }
}

template class HashsetNodeEntry<HashNode<GFx::ResourceId, GFx::ResourceHandle, GFx::ResourceId::HashOp>,
                                HashNode<GFx::ResourceId, GFx::ResourceHandle, GFx::ResourceId::HashOp>::NodeHashF>;

}  // namespace Scaleform
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_GFx_MovieDef

// @f4 0x1421f0db0
namespace ns_Scaleform_HashsetNodeEntry_ctor_GFx_MovieDef_2 {
extern void Scaleform_GFx_Resource_AddRef(void);

uint64_t * Scaleform_HashsetNodeEntry_ctor_GFx_MovieDef(uint64_t *argument1,uint64_t *argument2,uint64_t argument3)
{
  int value1;
  int *value2;
  int64_t value3;

  *argument1 = argument3;
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)*argument2;
  value2 = (int *)argument2[1];
  value1 = *value2;
  *(int *)(argument1 + 2) = value1;
  value3 = *(int64_t *)(value2 + 2);
  argument1[3] = value3;
  if ((value1 == 0) && (value3 != 0)) {
    Scaleform_GFx_Resource_AddRef();
  }
  return argument1;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_GFx_MovieDef_2

// @f4 0x1421f0df0
namespace ns_Scaleform_HashsetNodeEntry_ctor_GFx_MovieDef_3 {
extern void Scaleform_GFx_Resource_AddRef(void);

uint64_t * Scaleform_HashsetNodeEntry_ctor_GFx_MovieDef_2(uint64_t *argument1,uint64_t *argument2)
{
  int value1;
  int64_t value2;

  *argument1 = *argument2;
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  value1 = *(int *)(argument2 + 2);
  *(int *)(argument1 + 2) = value1;
  value2 = argument2[3];
  argument1[3] = value2;
  if ((value1 == 0) && (value2 != 0)) {
    Scaleform_GFx_Resource_AddRef();
  }
  return argument1;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_GFx_MovieDef_3

// @f4 0x1421f0ee0
namespace ns_Scaleform_Ptr_Scaleform_GFx_LoadUpdateSync_ctor {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_LoadUpdateSync_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_LoadUpdateSync_ctor

// @f4 0x1421f0f40
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefBindStates_ctor {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_MovieDefBindStates_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefBindStates_ctor

// @f4 0x1421f0fa0
namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_ctor_Scaleform_Render_ShapeMeshProvider {
struct RefIface
{
    virtual void v0();
    virtual void AddRef();
};

struct ShapeMeshProvider
{
    virtual void v0();
    virtual void v1();
    char unk08[8];
    RefIface ref;
};

struct Ptr
{
    ShapeMeshProvider* pObject;
    Ptr* Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_ctor_Scaleform_Render_ShapeMeshProvider(ShapeMeshProvider* pobj);
};

Ptr* Ptr::Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_ctor_Scaleform_Render_ShapeMeshProvider(ShapeMeshProvider* pobj)
{
    if (pobj)
        pobj->ref.AddRef();
    pObject = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_ctor_Scaleform_Render_ShapeMeshProvider

// @f4 0x1421f10e0
namespace ns_Scaleform_StringLH_HashNode_ctor_GFx_MovieDef {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void Scaleform_StringLH_CopyConstructHelper(void*, void*);

void* Scaleform_StringLH_HashNode_ctor_GFx_MovieDef(Object2* apArg1, Object* apArg2)
{
    Scaleform_StringLH_CopyConstructHelper(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace ns_Scaleform_StringLH_HashNode_ctor_GFx_MovieDef

// @f4 0x1421f1110
namespace ns_Scaleform_StringLH_HashNode_ctor_GFx_MovieDef_2 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void Scaleform_StringLH_CopyConstructHelper(void*, void*);

void* Scaleform_StringLH_HashNode_ctor_GFx_MovieDef_2(Object3* apArg1, Object* apArg2)
{
    Scaleform_StringLH_CopyConstructHelper(apArg1, apArg2->m0);
    apArg1->m8 = apArg2->m8->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_StringLH_HashNode_ctor_GFx_MovieDef_2

// @f4 0x1421f1140
namespace ns_Scaleform_StringLH_HashNode_ctor_GFx_MovieDef_3 {
extern void Scaleform_StringLH_CopyConstructHelper(void);
extern void Scaleform_GFx_Resource_AddRef(void);

int64_t Scaleform_StringLH_HashNode_ctor_GFx_MovieDef_3(int64_t argument1,int64_t argument2)
{
  int value1;
  int64_t value2;

  Scaleform_StringLH_CopyConstructHelper();
  value1 = *(int *)(argument2 + 8);
  *(int *)(argument1 + 8) = value1;
  value2 = *(int64_t *)(argument2 + 0x10);
  *(int64_t *)(argument1 + 0x10) = value2;
  if ((value1 == 0) && (value2 != 0)) {
    Scaleform_GFx_Resource_AddRef();
  }
  return argument1;
}
}   // namespace ns_Scaleform_StringLH_HashNode_ctor_GFx_MovieDef_3

// @f4 0x1421f1180
namespace ns_Scaleform_StringLH_HashNode_ctor_GFx_MovieDef_4 {
extern void Scaleform_StringLH_CopyConstructHelper(uint64_t, uint64_t);
extern void Scaleform_GFx_Resource_AddRef(void);

int64_t Scaleform_StringLH_HashNode_ctor_GFx_MovieDef_4(int64_t argument1,uint64_t *argument2)
{
  int value1;
  int *value2;
  int64_t value3;

  Scaleform_StringLH_CopyConstructHelper((uint64_t)(argument1), (uint64_t)(*argument2));
  value2 = (int *)argument2[1];
  value1 = *value2;
  *(int *)(argument1 + 8) = value1;
  value3 = *(int64_t *)(value2 + 2);
  *(int64_t *)(argument1 + 0x10) = value3;
  if ((value1 == 0) && (value3 != 0)) {
    Scaleform_GFx_Resource_AddRef();
  }
  return argument1;
}
}   // namespace ns_Scaleform_StringLH_HashNode_ctor_GFx_MovieDef_4

// @f4 0x1421f1550
namespace ns_Scaleform_GFx_ConstShapeNoStyles_ctor {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void Scaleform_GFx_ShapeDataBase_ctor(ConstructedObject* object);

extern const char Scaleform_GFx_ConstShapeNoStyles_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* Scaleform_GFx_ConstShapeNoStyles_ctor(ConstructedObject* object)
{
    Scaleform_GFx_ShapeDataBase_ctor(object);
    object->vtable = &Scaleform_GFx_ConstShapeNoStyles_vftable;
    return object;
}
}   // namespace ns_Scaleform_GFx_ConstShapeNoStyles_ctor

// @f4 0x1421f1760
namespace ns_Scaleform_GFx_GFxPlaceObjectUnpacked_ctor {
// src: PC_PDB_2019 0x1421f1760
// Scaleform GFx place-object record: the unpacked placement of one character.

extern const unsigned char Scaleform_GFx_GFxPlaceObjectUnpacked_vftable[];

namespace Scaleform {
namespace Render {

class FilterSet;

// Color transform of an unpacked character (32 bytes).
class Cxform
{
public:
    Cxform();
    ~Cxform();

    float Values[8];
};

// 2x4 component matrix.
struct Matrix2x4
{
    float M[2][4];
};

// Intrusive pointer to a reference-counted object.
template <class T>
class Ptr
{
public:
    T* pObject;
};

}

namespace GFx {

struct ResourceId
{
    unsigned int Id;
};

struct CharPosInfoFlags
{
    unsigned short Flags;
};

// src: PDB 1.10.155
class __declspec(align(16)) CharPosInfo
{
public:
    CharPosInfo()
        : ColorTransform()
    {
        Matrix_1.M[0][0] = 1.0f;
        Matrix_1.M[0][1] = 0.0f;
        Matrix_1.M[0][2] = 0.0f;
        Matrix_1.M[0][3] = 0.0f;
        Matrix_1.M[1][0] = 0.0f;
        Matrix_1.M[1][1] = 1.0f;
        Matrix_1.M[1][2] = 0.0f;
        Matrix_1.M[1][3] = 0.0f;
        pFilters.pObject = 0;
        CharacterId.Id = 0x40000;
    }

    Scaleform::Render::Cxform ColorTransform;                        // 00
    Scaleform::Render::Matrix2x4 Matrix_1;                           // 20
    Scaleform::Render::Ptr<Scaleform::Render::FilterSet> pFilters;   // 40
    float Ratio;                                                     // 48
    int Depth;                                                       // 4c
    ResourceId CharacterId;                                          // 50
    const char* ClassName;                                           // 58
    unsigned short ClipDepth;                                        // 60
    CharPosInfoFlags Flags;                                          // 62
    unsigned char BlendMode;                                         // 64
    unsigned char Visible;                                           // 65
};

// src: PDB 1.10.155
class GFxPlaceObjectBase
{
public:
    GFxPlaceObjectBase(void* apVftable)
        : pVftable(apVftable)
    {
    }

    void* pVftable;   // 00
};

class GFxPlaceObjectUnpacked : public GFxPlaceObjectBase
{
public:
    GFxPlaceObjectUnpacked();

    CharPosInfo Pos;   // 10
};

GFxPlaceObjectUnpacked::GFxPlaceObjectUnpacked()
    : GFxPlaceObjectBase((void*)Scaleform_GFx_GFxPlaceObjectUnpacked_vftable)
    , Pos()
{
    Pos.ClipDepth = 0;
    Pos.Flags.Flags = 0;
    Pos.Ratio = 0.0f;
    Pos.Depth = 0;
    Pos.ClassName = 0;
    Pos.BlendMode = 0;
    Pos.Visible = 1;
}

}
}
}   // namespace ns_Scaleform_GFx_GFxPlaceObjectUnpacked_ctor

// @f4 0x1421f17d0
namespace ns_Scaleform_GFx_ImageCreateExportInfo_ctor {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    uint8_t pad38[0x10];
    unsigned char m48; // +0x48
};

void Scaleform_String_ctor_void(void*, void*, int, int);

void* Scaleform_GFx_ImageCreateExportInfo_ctor(Object* apArg1, void* apArg2, int apArg3, int apArg4)
{
    apArg1->m0 = 2;
    apArg1->m8 = apArg2;
    apArg1->m10 = apArg3;
    apArg1->m14 = apArg4;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    Scaleform_String_ctor_void(&apArg1->m48, apArg2, apArg3, apArg4);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ImageCreateExportInfo_ctor

// @f4 0x1421f1830
namespace ns_Scaleform_GFx_ProgressHandler_Info_ctor {
// src: PC_PDB_2019 0x1421f1830 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace Scaleform {
class String
{
public:
    String(Scaleform::String const&);
    ~String();

    uint8_t data[0x8];
};
}


namespace Scaleform {
namespace GFx {
namespace ProgressHandler {
class Info
{
public:
    Info(Scaleform::String const&, unsigned int, unsigned int, unsigned int, unsigned int);

    Scaleform::String FileUrl;   // 00
    unsigned int BytesLoaded;   // 08
    unsigned int TotalBytes;   // 0C
    unsigned int FrameLoading;   // 10
    unsigned int TotalFrames;   // 14
};
}
}
}


Scaleform::GFx::ProgressHandler::Info::Info(Scaleform::String const& fileUrl, unsigned int bytesLoaded, unsigned int totalBytes, unsigned int frameLoading, unsigned int totalFrames)
    : FileUrl(fileUrl), BytesLoaded((unsigned int)bytesLoaded), TotalBytes((unsigned int)totalBytes), FrameLoading((unsigned int)frameLoading), TotalFrames((unsigned int)totalFrames)
{
}
}   // namespace ns_Scaleform_GFx_ProgressHandler_Info_ctor

// @f4 0x1421f1d70
namespace ns_Scaleform_GFx_LoadUpdateSync_ctor {
struct Object;

struct Object
{
    void* volatile m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    char pad11[0x27];
    unsigned char m38; // +0x38
    uint8_t pad39[0x7];
    unsigned char m40; // +0x40
};

extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern unsigned char Scaleform_GFx_LoadUpdateSync_vftable[];
void Scaleform_Mutex_ctor(void*, unsigned char, int);
void Scaleform_WaitCondition_ctor(void*);

void* Scaleform_GFx_LoadUpdateSync_ctor(Object* apArg1)
{
    apArg1->m0 = Scaleform_RefCountImplCore_vftable;
    (&apArg1->m0)[0] = Scaleform_GFx_LoadUpdateSync_vftable;
    (&apArg1->m8)[0] = 1;
    Scaleform_Mutex_ctor(&apArg1->m10, 1, 0);
    Scaleform_WaitCondition_ctor(&apArg1->m38);
    apArg1->m40 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_LoadUpdateSync_ctor

// @f4 0x1421f1f90
namespace ns_Scaleform_GFx_MovieDataDef_ctor {
namespace Scaleform
{
struct AllocInfo;

class MemoryHeap
{
public:
    // src: CreateHeap parameter type and heap descriptor initialization.
    struct HeapDesc
    {
        unsigned Flags;
        size_t MinAlign;
        size_t Granularity;
        size_t Reserve;
        size_t Threshold;
        size_t Limit;
        size_t HeapId;
        size_t Arena;

        HeapDesc(unsigned flags, size_t minAlign, size_t granularity, size_t reserve,
                 size_t threshold, size_t limit, size_t heapId, size_t arena)
        {
            Flags = flags;
            MinAlign = minAlign;
            Limit = limit;
            Granularity = granularity;
            Reserve = reserve;
            Threshold = threshold;
            HeapId = heapId;
            Arena = arena;
        }
    };

    struct LimitHandler;
    virtual ~MemoryHeap();
    virtual void SetLimitHandler(LimitHandler*);
    virtual void SetLimit(size_t);
    virtual void GetHeapInfo(void*) const;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void AddRef();
    virtual void Release();
    virtual MemoryHeap* GetAllocHeap(const void*);
    virtual size_t GetUsableSize(const void*);
    virtual void* Alloc(size_t size, const AllocInfo* info = 0);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info);
    virtual void Free(void* memory);

    void ReleaseOnFree(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String
{
    // src: tagged string descriptor used by the string lifetime operations.
    struct DataDesc
    {
        size_t Size;
        std::atomic<long> RefCount;
        char Data[1];
    };

    uintptr_t HeapTypeBits;
    DataDesc* GetData() const
    {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~uintptr_t(3));
    }

public:
    String(const char*, const char*, const char*);
    void Release()
    {
        DataDesc* data = GetData();
        if (--data->RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(data);
    }

    const char* ToCStr() const { return GetData()->Data; }
};

const char* GetShortFilename(const char* path);

class RefCountVImpl
{
public:
    void Release();
};

namespace GFx
{
class ResourceLibBase;

extern const void* const Scaleform_GFx_Resource_vftable[];
extern const void* const Scaleform_GFx_MovieDataDef_vftable[];
extern const void* const Scaleform_GFx_MovieDataDef_vftable_2[];

class Resource
{
protected:
    // src: resource dispatch, reference count and library initialized by the constructor.
    const void* const* ResourceVTable;
    struct AtomicValueBase
    {
        volatile long Value;

        AtomicValueBase() {}
    };

    struct AtomicRefCount : AtomicValueBase
    {
        AtomicRefCount() {}
        void SetValue(long count) { Value = count; }
    };

    AtomicRefCount RefCount;
    ResourceLibBase* pLib;

    Resource() : ResourceVTable(Scaleform_GFx_Resource_vftable)
    {
        RefCount.SetValue(1);
        pLib = 0;
    }
};

class TimelineDef : public Resource
{
protected:
    // src: the constructor uses the default internal resource ID.
    unsigned ResourceID;
    TimelineDef() : ResourceID(0x40000) {}
};

class ResourceReport
{
protected:
    const void* const* ReportVTable;

    ResourceReport(const void* const*& primaryTable, const void* const* primary,
                   const void* const* secondary)
    {
        primaryTable = primary;
        ReportVTable = secondary;
    }
};

class ResourceKey
{
    class KeyInterface;
    KeyInterface* pKeyInterface;
    void* hKeyData;

public:
    ResourceKey(const ResourceKey&);
};

template <class T>
class Ptr
{
    T* pObject;

public:
    Ptr() : pObject(0) {}
    void Pick(T* object)
    {
        if (pObject)
            pObject->Release();
        pObject = object;
    }
    T* GetPtr() const { return pObject; }
};

// src: PC_PDB_2019 0x1421f1f90
class MovieDataDef : public TimelineDef, public ResourceReport
{
public:
    enum MovieDataType
    {
        MovieDataType_Default
    };

    MovieDataDef(const ResourceKey& creationKey, MovieDataType mtype, const char* purl,
                 MemoryHeap* pargHeap, bool debugHeap, unsigned __int64 memoryArena);

private:
    // src: nested constructor symbol and allocation size.
    class LoadTaskData : public RefCountVImpl
    {
    public:
        LoadTaskData(MovieDataDef* movie, const char* url, MemoryHeap* heap) throw();
    };

    ResourceKey mResourceKey;
    MovieDataType MovieType;
    Ptr<LoadTaskData> pData;
};

// src: PC_PDB_2019 0x1421f1f90
MovieDataDef::MovieDataDef(const ResourceKey& creationKey, MovieDataType mtype, const char* purl,
                           MemoryHeap* pargHeap, bool debugHeap, unsigned __int64 memoryArena)
    : ResourceReport(ResourceVTable, Scaleform_GFx_MovieDataDef_vftable, Scaleform_GFx_MovieDataDef_vftable_2),
      mResourceKey(creationKey), MovieType(mtype)
{
    MemoryHeap* heap = pargHeap;
    if (!heap)
    {
        String heapName("MovieData \"", GetShortFilename(purl), "\"");
        MemoryHeap::HeapDesc desc(4 | (debugHeap ? 0x1000 : 0), 16, 8192, 0,
                                  size_t(-1), 0, 4, memoryArena);
        heap = Scaleform_Memory_pGlobalHeap->CreateHeap(heapName.ToCStr(), desc);
        heapName.Release();
    }

    void* memory = heap->Alloc(528);
    pData.Pick(memory ? new (memory) LoadTaskData(this, purl, heap) : 0);
    if (!pargHeap)
        heap->ReleaseOnFree(pData.GetPtr());
}
}
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_ctor

// @f4 0x1421f3070
namespace ns_Scaleform_HashSetBase_dtor_GFx_MovieDef_5 {
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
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
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GlobalHeap
{
    static MemoryHeap& get() { return *Scaleform_Memory_pGlobalHeap; }
    static void Free(void* p) { if (p) get().Free(p); }
};

namespace Scaleform {

template <class T, int SID> struct AllocatorGH {};
template <class T, class H> class HashsetCachedNodeEntry {};

class String
{
public:
    struct NoCaseHashFunctor {};
    struct DataDesc
    {
        uint64_t Size;
        volatile long RefCount;     // 0x08
    };

    ~String() throw()
    {
        DataDesc* d = (DataDesc*)(pData & ~(uintptr_t)3);
        if (_InterlockedDecrement(&d->RefCount) == 0)
            GlobalHeap::get().Free(d);
    }

    uintptr_t pData;
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF {};
    struct NodeAltHashF {};
    C First;
    U Second;
};

typedef HashNode<String, bool, String::NoCaseHashFunctor> StringNode;

struct SetEntry
{
    int64_t nextInChain;            // 0x00
    int64_t hashValue;              // 0x08
    StringNode value;     // 0x10
};

struct SetTable
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    SetEntry entries[1];            // 0x10
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    ~HashSetBase();

    SetTable* pTable;
};

// src: PC_PDB_2019 0x1421f3070
template <>
HashSetBase<StringNode, StringNode::NodeHashF, StringNode::NodeAltHashF,
            AllocatorGH<bool, 2>, HashsetCachedNodeEntry<StringNode, StringNode::NodeHashF> >::~HashSetBase()
{
    if (pTable)
    {
        uint64_t mask = pTable->sizeMask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            SetEntry& entry = pTable->entries[i];
            if (entry.nextInChain != -2)
            {
                entry.value.~HashNode();
                entry.nextInChain = -2;
            }
        }
        GlobalHeap::Free(pTable);
        pTable = 0;
    }
}

}
}   // namespace ns_Scaleform_HashSetBase_dtor_GFx_MovieDef_5

// @f4 0x1421f3110
namespace ns_Scaleform_HashSetBase_dtor_GFx_MovieDef_6 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        struct NoCaseHashFunctor
        {
        };

        ~String() { GetData()->Release(); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    template <class C, class HashF>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        C Second;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();
        __forceinline void Clear()
        {
            if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            Allocator::Free(pTable);
            pTable = 0;
        }
        }

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index)
        {
            return *(((Entry*)(pTable + 1)) + index);
        }

        TableType* pTable;
    };

    typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> NodeT;
    typedef HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<unsigned int, 2>, HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> > HashT;

    // src: PC_PDB_2019 0x1421f3110
    template <>
    HashT::~HashSetBase()
    {
        Clear();
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_GFx_MovieDef_6

// @f4 0x1421f31b0
namespace ns_Scaleform_HashSetBase_dtor_GFx_MovieDef_7 {
struct MemoryManager_1421f7e50;

class Manager {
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
    virtual void unk60(void* block);
};

class HandleManager;

extern MemoryManager_1421f7e50* Scaleform_Memory_pGlobalHeap;

struct RefCounted {
    void* vtable;
    long refCount;
};

struct Slot {
    int64_t key;
    uint64_t unk08;
    RefCounted* ref;
    uint32_t flag;
    uint32_t unk1c;
    void* callback;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};

void Scaleform_GFx_Resource_Release(void* object);

void Scaleform_HashSetBase_dtor_GFx_MovieDef_4(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot& slot = (*self)->slots[index];
            if (slot.key == -2)
                continue;

            if (slot.flag == 0 && slot.callback)
                Scaleform_GFx_Resource_Release(slot.callback);

            RefCounted* ref = (RefCounted*)((uintptr_t)slot.ref & ~(uintptr_t)3);
            if (_InterlockedDecrement(&ref->refCount) == 0)
                ((Manager*)(*reinterpret_cast<HandleManager**>(&Scaleform_Memory_pGlobalHeap)))->unk60(ref);

            slot.key = -2;
        }
        ((Manager*)(*reinterpret_cast<HandleManager**>(&Scaleform_Memory_pGlobalHeap)))->unk60(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_GFx_MovieDef_7

// @f4 0x1421f3260
namespace ns_Scaleform_HashSetBase_dtor_GFx_MovieDef_8 {
struct MemoryManager_1421f7e50;

class HandleManager;

class MemoryManager_1421f3260 {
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
    virtual void unk60(void* block);
};

extern MemoryManager_1421f7e50* Scaleform_Memory_pGlobalHeap;

struct RefObject {
    uint64_t unk00;
    long refCount;
};

struct Slot {
    int64_t key;
    uint64_t unk08;
    RefObject* obj;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};

void Scaleform_HashSetBase_dtor_GFx_MovieDef_5(Table** self)
{
    Table* table = *self;
    if (table)
    {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index)
        {
            Slot& slot = (*self)->slots[index];
            if (slot.key != -2)
            {
                RefObject* obj = (RefObject*)((uintptr_t)slot.obj & ~(uintptr_t)3);
                if (_InterlockedDecrement(&obj->refCount) == 0)
                    ((MemoryManager_1421f3260*)(*reinterpret_cast<HandleManager**>(&Scaleform_Memory_pGlobalHeap)))->unk60(obj);
                slot.key = -2;
            }
        }
        if (*self)
            ((MemoryManager_1421f3260*)(*reinterpret_cast<HandleManager**>(&Scaleform_Memory_pGlobalHeap)))->unk60(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_GFx_MovieDef_8

// @f4 0x1421f3300
namespace ns_Scaleform_HashSetLH_dtor_GFx_MovieDef {
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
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
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GlobalHeap
{
    static MemoryHeap& get() { return *Scaleform_Memory_pGlobalHeap; }
};

namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, class H> class HashsetCachedEntry {};

template <class T> class FixedSizeHash {};

struct SetEntry
{
    int64_t nextInChain;            // 0x00
    unsigned int value;
    unsigned int pad;
    int64_t pad2;
};

struct SetTable
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    SetEntry entries[1];            // 0x10
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    ~HashSetBase()
    {
        if (pTable)
        {
            uint64_t mask = pTable->sizeMask;
            for (uint64_t i = 0; i <= mask; ++i)
            {
                SetEntry& entry = pTable->entries[i];
                if (entry.nextInChain != -2)
                    entry.nextInChain = -2;
            }
            GlobalHeap::get().Free(pTable);
            pTable = 0;
        }
    }

    SetTable* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};

template <class C, class HashF, class AltHashF, int SID, class Entry>
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
public:
    ~HashSetLH();
};

// src: PC_PDB_2019 0x1421f3300
template <>
HashSetLH<unsigned int, FixedSizeHash<unsigned int>, FixedSizeHash<unsigned int>, 2,
          HashsetCachedEntry<unsigned int, FixedSizeHash<unsigned int> > >::~HashSetLH()
{
}

}
}   // namespace ns_Scaleform_HashSetLH_dtor_GFx_MovieDef

// @f4 0x1421f34e0
namespace ns_Scaleform_StringLH_HashNode_dtor_GFx_MovieDef {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern "C" long _InterlockedDecrement(long* value);

namespace Scaleform {
namespace GFx {

class Resource
{
public:
    void Release();
};

}
}

struct RefCountNode
{
    uint8_t unknown000[8];
    long refCount;
};

struct HashNode
{
    uint64_t unknown000;
    uint32_t unknown008;
    uint8_t unknown00c[4];
    Scaleform::GFx::Resource* resource;
};

class Allocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_StringLH_HashNode_dtor_GFx_MovieDef(HashNode* object)
{
    if (object->unknown008 == 0)
    {
        Scaleform::GFx::Resource* resource = object->resource;
        if (resource != NULL)
            resource->Release();
    }
    RefCountNode* node = (RefCountNode*)(object->unknown000 & 0xfffffffffffffffcull);
    if (_InterlockedDecrement(&node->refCount) == 0)
        Scaleform_Memory_pGlobalHeap->unknown060(node);
}
}   // namespace ns_Scaleform_StringLH_HashNode_dtor_GFx_MovieDef

// @f4 0x1421f3530
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x10];
    unsigned char m30; // +0x30
    uint8_t pad31[0x4f];
    void* m80; // +0x80
    unsigned __int64 m88; // +0x88
    uint8_t pad90[0x8];
    unsigned char m98; // +0x98
    uint8_t pad99[0x27];
    void* mc0; // +0xc0
    unsigned __int64 mc8; // +0xc8
    uint8_t padd0[0x8];
    unsigned char md8; // +0xd8
    uint8_t padd9[0xf];
    Object2* me8; // +0xe8
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object3
{
    void* m0; // +0x0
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
    virtual void* vf12(void*);
};

struct Object5
{
    void* m0; // +0x0
};

extern Object4* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_MovieDefImpl_BindTaskData_vftable[];
void* Scaleform_Mutex_DoLock(void*);
void* Scaleform_Mutex_Unlock(void*);
void Scaleform_RefCountImplCore_dtor(void*);
void* Scaleform_RefCountImpl_Release(void*);
void* Scaleform_Lock_dtor(void*);
void* Scaleform_GFx_Resource_Release(void*);
void* Scaleform_GFx_ResourceBinding_dtor(void*);
void* Scaleform_GFx_ResourceBinding_Destroy(void*);
void* Scaleform_HashSetBase_dtor_GFx_MovieDef(void*);

void Scaleform_GFx_MovieDefImpl_BindTaskData_dtor(Object* apArg1)
{
    apArg1->m0 = Scaleform_GFx_MovieDefImpl_BindTaskData_vftable;
    if (apArg1->me8 != 0)
    {
        Scaleform_Mutex_DoLock(&apArg1->me8->m10);
    }
    Scaleform_GFx_ResourceBinding_Destroy(&apArg1->m30);
    if (apArg1->me8 != 0)
    {
        Scaleform_Mutex_Unlock(&apArg1->me8->m10);
    }
    if (apArg1->me8 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->me8);
    }
    Scaleform_HashSetBase_dtor_GFx_MovieDef(&apArg1->md8);
    unsigned __int64 value7 = apArg1->mc8;
    void* value8 = (uint8_t*)apArg1->mc0 + (apArg1->mc8 - 1) * 8;
    Object3* cur = (Object3*)value8;
    unsigned __int64 cur2 = value7;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            Scaleform_GFx_Resource_Release(cur->m0);
        }
        cur = (Object3*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->mc0);
    Scaleform_Lock_dtor(&apArg1->m98);
    void* value14 = (uint8_t*)apArg1->m80 + (apArg1->m88 - 1) * 8;
    unsigned __int64 value15 = apArg1->m88;
    Object5* cur3 = (Object5*)value14;
    unsigned __int64 cur4 = value15;
    while ((cur4) != 0)
    {
        if (cur3->m0 != 0)
        {
            Scaleform_GFx_Resource_Release(cur3->m0);
        }
        cur3 = (Object5*)((uint8_t*)cur3 - 0x8);
        cur4 = cur4 - 1;
    }
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m80);
    Scaleform_GFx_ResourceBinding_dtor(&apArg1->m30);
    if (apArg1->m18 != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->m18);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_dtor

// @f4 0x1421f3690
namespace ns_Scaleform_GFx_DataAllocator_dtor {
// src: PC_PDB_2019 0x1421f3690
class MemMgr
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Free(void* p);
};

extern MemMgr* Scaleform_Memory_pGlobalHeap;

struct Holder
{
	char m_pad[0x10];
	void* m_pList;
};

// src: PC_PDB_2019 0x1421f3690
void FreeList(Holder* pC)
{
	while (pC->m_pList != 0)
	{
		void* pNext = *(void**)pC->m_pList;
		MemMgr& mgr = *Scaleform_Memory_pGlobalHeap;
		mgr.Free(pC->m_pList);
		pC->m_pList = pNext;
	}
}
}   // namespace ns_Scaleform_GFx_DataAllocator_dtor

// @f4 0x1421f3860
namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyData_dtor {
struct MemoryManager_1421f7e50;
struct Object;

struct Block
{
    uint64_t unk00;
    long refCount;
};

struct Owner
{
    uint8_t unk00[0x10];
    uint64_t taggedBlock;
    void* unk18;
    uint8_t unk20[0x8];
    void* unk28;
};

struct Allocator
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
    virtual void unk60(void* block);
};

extern MemoryManager_1421f7e50* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImpl_Release(void* ptr);
void Scaleform_RefCountImplCore_dtor(Object*);

void Scaleform_GFx_GFxMovieDataDefFileKeyData_dtor(Owner* owner)
{
    if (owner->unk28 != 0)
        Scaleform_RefCountImpl_Release(owner->unk28);
    if (owner->unk18 != 0)
        Scaleform_RefCountImpl_Release(owner->unk18);

    Block* block = (Block*)(owner->taggedBlock & ~(uint64_t)3);
    if (_InterlockedDecrement(&block->refCount) == 0)
        (*reinterpret_cast<Allocator**>(&Scaleform_Memory_pGlobalHeap))->unk60(block);

    Scaleform_RefCountImplCore_dtor(reinterpret_cast<Object*>(owner));
}
}   // namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyData_dtor

// @f4 0x1421f38c0
namespace ns_Scaleform_GFx_GFxMovieDefImplKey_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};

void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_GFx_Resource_Release(void*);

void Scaleform_GFx_GFxMovieDefImplKey_dtor(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m18);
    }
    if (apArg1->m10 != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->m10);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_GFxMovieDefImplKey_dtor

// @f4 0x1421f3910
namespace ns_Scaleform_GFx_GFxPlaceObjectUnpacked_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    void* m50; // +0x50
};

extern unsigned char Scaleform_GFx_ExecuteTag_vftable[];
extern unsigned char Scaleform_GFx_GFxPlaceObjectUnpacked_vftable[];
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_GFx_GFxPlaceObjectUnpacked_dtor(Object* apArg1)
{
    apArg1->m0 = Scaleform_GFx_GFxPlaceObjectUnpacked_vftable;
    if (apArg1->m50 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m50);
    }
    apArg1->m0 = Scaleform_GFx_ExecuteTag_vftable;
    return Scaleform_GFx_ExecuteTag_vftable;
}
}   // namespace ns_Scaleform_GFx_GFxPlaceObjectUnpacked_dtor

// @f4 0x1421f3980
namespace ns_Scaleform_GFx_ImportData_dtor {
struct Allocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* refCounted);
};

struct Owner
{
    uint8_t unknown000[0x18];
    void* target;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_GFx_TagLoaders(Owner* object);

void Scaleform_GFx_ImportData_dtor(Owner* object)
{
    void* target = object->target;
    uintptr_t alignedBits = (uintptr_t)target & ~(uintptr_t)3;
    if (_InterlockedDecrement((long*)(alignedBits + 8)) == 0)
        Scaleform_Memory_pGlobalHeap->unknown060((void*)alignedBits);
    Scaleform_ArrayDataBase_dtor_GFx_TagLoaders(object);
}
}   // namespace ns_Scaleform_GFx_ImportData_dtor

// @f4 0x1421f3d20
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskDataBase_dtor {
struct MemoryManager_1421f7e50;
struct Object;

struct Node
{
    Node* next;
};

struct Container
{
    uint8_t unk00[0x20];
    Node* head;
};

class Manager
{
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
    virtual void process(Node* node);
};

extern MemoryManager_1421f7e50* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(Object*);

void Scaleform_GFx_MovieDataDef_LoadTaskDataBase_dtor(Container* container)
{
    while (container->head != 0)
    {
        Node* next = container->head->next;
        (*reinterpret_cast<Manager**>(&Scaleform_Memory_pGlobalHeap))->process(container->head);
        container->head = next;
    }
    return Scaleform_RefCountImplCore_dtor(reinterpret_cast<Object*>(container));
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskDataBase_dtor

// @f4 0x1421f3d80
namespace ns_Scaleform_GFx_LoadUpdateSync_dtor {
extern void* Scaleform_GFx_LoadUpdateSync_vftable;

struct Object {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

void Scaleform_WaitCondition_dtor(void* arg);
void Scaleform_Mutex_dtor(void* field);
void Scaleform_RefCountImplCore_dtor(Object* object);

void Scaleform_GFx_LoadUpdateSync_dtor(Object* object)
{
    void* vtable = &Scaleform_GFx_LoadUpdateSync_vftable;
    object->vtable = vtable;
    Scaleform_WaitCondition_dtor((char*)object + 0x38);
    Scaleform_Mutex_dtor(&object->unk10);
    Scaleform_RefCountImplCore_dtor(object);
}
}   // namespace ns_Scaleform_GFx_LoadUpdateSync_dtor

// @f4 0x1421f3f10
namespace ns_Scaleform_GFx_MovieDataDef_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    Object3* m28; // +0x28
    void* m30; // +0x30
    uint8_t pad38[0x8];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0xe4];
    int me4; // +0xe4
    uint8_t pade8[0x4];
    unsigned char mec; // +0xec
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*);
};

extern unsigned char Scaleform_GFx_Resource_vftable[];
extern unsigned char Scaleform_GFx_ResourceReport_vftable[];
extern unsigned char Scaleform_GFx_MovieDataDef_vftable[];
extern unsigned char Scaleform_GFx_MovieDataDef_vftable_2[];
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_GFx_MovieDataDef_dtor(Object* apArg1)
{
    apArg1->m0 = Scaleform_GFx_MovieDataDef_vftable;
    apArg1->m20 = Scaleform_GFx_MovieDataDef_vftable_2;
    if (apArg1->m40->me4 <= 1)
    {
        apArg1->m40->mec = 1;
    }
    if (apArg1->m40 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m40);
    }
    if (apArg1->m28 != 0)
    {
        apArg1->m28->vf2(apArg1->m30);
    }
    apArg1->m20 = Scaleform_GFx_ResourceReport_vftable;
    apArg1->m0 = Scaleform_GFx_Resource_vftable;
    return Scaleform_GFx_Resource_vftable;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_dtor

// @f4 0x1421f3fa0
namespace ns_Scaleform_GFx_MovieDefImpl_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
};

extern unsigned char Scaleform_GFx_StateBag_vftable[];
extern unsigned char Scaleform_GFx_Resource_vftable[];
extern unsigned char Scaleform_GFx_MovieDefImpl_vftable[];
extern unsigned char Scaleform_GFx_MovieDefImpl_vftable_2[];
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_GFx_MovieDefImpl_BindTaskData_OnMovieDefRelease(void*);

void* Scaleform_GFx_MovieDefImpl_dtor(Object* apArg1)
{
    apArg1->m0 = Scaleform_GFx_MovieDefImpl_vftable;
    apArg1->m18 = Scaleform_GFx_MovieDefImpl_vftable_2;
    Scaleform_GFx_MovieDefImpl_BindTaskData_OnMovieDefRelease(apArg1->m38);
    if (apArg1->m38 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m38);
    }
    if (apArg1->m30 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m30);
    }
    if (apArg1->m28 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m28);
    }
    if (apArg1->m20 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m20);
    }
    apArg1->m18 = Scaleform_GFx_StateBag_vftable;
    apArg1->m0 = Scaleform_GFx_Resource_vftable;
    return Scaleform_GFx_Resource_vftable;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_dtor

// @f4 0x1421f4080
namespace ns_Scaleform_GFx_MovieDataDef_SceneInfo_dtor {
struct Allocator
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
    virtual void unk60(void* block);
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

struct Block
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct Owner
{
    uintptr_t tagged;
    uint8_t unk08[0x10];
    uint8_t sub18;
};

void Scaleform_ArrayDataBase_dtor_GFx_MovieDef(void* sub);

void Scaleform_GFx_MovieDataDef_SceneInfo_dtor(Owner* owner)
{
    Scaleform_ArrayDataBase_dtor_GFx_MovieDef(&owner->sub18);

    Block* block = (Block*)(owner->tagged & ~(uintptr_t)3);
    if (_InterlockedDecrement(&block->refCount) == 0)
        Scaleform_Memory_pGlobalHeap->unk60(block);
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_SceneInfo_dtor

// @f4 0x1421f40e0
namespace ns_Scaleform_GFx_TempBindData_dtor {
// src: PC_PDB_2019 0x1421f40e0
// Scaleform HashSet destructor: frees every used entry (NextInChain -2 = empty), then the table through the global heap.
class MemoryHeap
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void Free(void* p); // slot 12
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

struct Entry
{
    __int64 NextInChain;
    char rest[0x18 - 8];
    bool IsEmpty() const { return NextInChain == -2; }
    void Free() { NextInChain = -2; }
};

struct TableType
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
};

struct HashSet_1421f40e0
{
    Entry& E(unsigned __int64 index) { return ((Entry*)(pTable + 1))[index]; }
    ~HashSet_1421f40e0()
    {
        if (pTable)
        {
            for (unsigned __int64 i = 0, n = pTable->SizeMask; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            Scaleform_Memory_pGlobalHeap->Free(pTable);
            pTable = 0;
        }
    }
    TableType* pTable;
};

void Scaleform_GFx_TempBindData_dtor(HashSet_1421f40e0* p)
{
    p->~HashSet_1421f40e0();
}
}   // namespace ns_Scaleform_GFx_TempBindData_dtor

// @f4 0x1421f4260
namespace ns_Scaleform_AutoPtr_operator_assign_GFx_MovieDef {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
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
void Scaleform_ConstructorMov_DestructArray_Scaleform_GFx_MovieDataDef_SceneInfo_u_int64(void*, void*);

Object* Scaleform_AutoPtr_operator_assign_GFx_MovieDef(Object* apArg1, void* apArg2)
{
    void* value4 = apArg1->m0;
    if (apArg1->m0 != apArg2)
    {
        void* value3 = apArg1->m0;
        if (apArg1->m0 != 0)
        {
            void* value2 = apArg1->m0;
            if (apArg1->m8 != 0)
            {
                Object2* value = apArg1->m0;
                apArg1->m8 = 0;
                Scaleform_ConstructorMov_DestructArray_Scaleform_GFx_MovieDataDef_SceneInfo_u_int64(value->m0, value->m8);
                Scaleform_Memory_pGlobalHeap->vf12(value->m0);
                Scaleform_Memory_pGlobalHeap->vf12(value);
                value2 = value;
            }
            value3 = value2;
        }
        apArg1->m0 = (Object2*)apArg2;
        value4 = value3;
    }
    apArg1->m8 = (apArg2 != 0);
    return apArg1;
}
}   // namespace ns_Scaleform_AutoPtr_operator_assign_GFx_MovieDef

// @f4 0x1421f42e0
namespace ns_Scaleform_HashNode_operator_assign_GFx_MovieDef {
typedef void (*Callback1V)(uint64_t);

uint64_t * Scaleform_HashNode_operator_assign_GFx_MovieDef(uint64_t *argument1,uint64_t *argument2)
{
  int64_t value1;

  *argument1 = *argument2;
  value1 = argument2[1];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 8)))((uint64_t)(value1 + 0x10));
  }
  value1 = argument1[1];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x10)))((uint64_t)(value1 + 0x10));
  }
  argument1[1] = argument2[1];
  return argument1;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_MovieDef

// @f4 0x1421f4340
namespace ns_Scaleform_HashNode_operator_assign_GFx_MovieDef_2 {
typedef void (*Callback1V)(uint64_t);

void Scaleform_HashNode_operator_assign_GFx_MovieDef_2(uint64_t *argument1,uint64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  *argument1 = *(uint64_t *)*argument2;
  value1 = (int64_t *)argument2[1];
  value2 = *value1;
  if (value2 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value2 + 0x10) + 8)))((uint64_t)(value2 + 0x10));
  }
  value2 = argument1[1];
  if (value2 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value2 + 0x10) + 0x10)))((uint64_t)(value2 + 0x10));
  }
  argument1[1] = *value1;
  return;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_MovieDef_2

// @f4 0x1421f43a0
namespace ns_Scaleform_HashNode_operator_assign_GFx_MovieDef_3 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

void Scaleform_GFx_Resource_AddRef(void*, Object*);
void Scaleform_GFx_Resource_Release(void*);

void* Scaleform_HashNode_operator_assign_GFx_MovieDef_3(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    if (apArg2->m8 == 0)
    {
        if (apArg2->m10 != 0)
        {
            Scaleform_GFx_Resource_AddRef(apArg2->m10, apArg2);
        }
    }
    if (apArg1->m8 == 0)
    {
        if (apArg1->m10 != 0)
        {
            Scaleform_GFx_Resource_Release(apArg1->m10);
        }
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_MovieDef_3

// @f4 0x1421f4400
namespace ns_Scaleform_HashNode_operator_assign_GFx_MovieDef_4 {
// src: PC_PDB_2019 0x1421f4400
namespace Scaleform {
namespace GFx {

class Resource
{
public:
    void AddRef();
    void Release();
};

class ResourceId
{
public:
    class HashOp;
    ResourceId& operator=(const ResourceId& src) { Id = src.Id; return *this; }
    unsigned int Id;
};

class ResourceHandle
{
public:
    enum HandleType { RH_Pointer, RH_Index };
    ResourceHandle& operator=(const ResourceHandle& src)
    {
        if (src.HType == RH_Pointer && src.pResource)
            src.pResource->AddRef();
        if (HType == RH_Pointer && pResource)
            pResource->Release();
        HType = src.HType;
        pResource = src.pResource;
        return *this;
    }
    HandleType HType;
    union
    {
        Resource* pResource;
        unsigned int BindIndex;
    };
};

}

template <class C, class U, class HashF> struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;
    };
    void operator=(const NodeRef& src)
    {
        First = *src.pFirst;
        Second = *src.pSecond;
    }
    C First;
    U Second;
};

template void HashNode<GFx::ResourceId, GFx::ResourceHandle, GFx::ResourceId::HashOp>::operator=(const NodeRef&);

}
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_MovieDef_4

// @f4 0x1421f4460
namespace ns_Scaleform_HashNode_operator_assign_GFx_MovieDef_5 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

void Scaleform_String_operator_assign_Scaleform_String(void*, void*);

void* Scaleform_HashNode_operator_assign_GFx_MovieDef_5(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    Scaleform_String_operator_assign_Scaleform_String(&apArg1->m8, &apArg2->m8);
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_MovieDef_5

// @f4 0x1421f44b0
namespace ns_Scaleform_HashNode_operator_assign_GFx_MovieDef_6 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void Scaleform_String_operator_assign_Scaleform_String(void*, void*);

void* Scaleform_HashNode_operator_assign_GFx_MovieDef_6(Object2* apArg1, Object* apArg2)
{
    Scaleform_String_operator_assign_Scaleform_String(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_MovieDef_6

// @f4 0x1421f44e0
namespace ns_Scaleform_HashNode_operator_assign_GFx_MovieDef_7 {
extern void Scaleform_String_operator_assign_Scaleform_String(uint64_t, uint64_t);

void Scaleform_HashNode_operator_assign_GFx_MovieDef_7(int64_t argument1,uint64_t *argument2)
{
  Scaleform_String_operator_assign_Scaleform_String((uint64_t)(argument1), (uint64_t)(*argument2));
  *(uint8_t *)(argument1 + 8) = *(uint8_t *)argument2[1];
  return;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_MovieDef_7

// @f4 0x1421f4510
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_BindTaskData_operator_assign_GFx_MovieDef {
// src: PC_PDB_2019 0x1421f4510
namespace Scaleform
{
	namespace GFx
	{
		namespace MovieDefImpl
		{
			class BindTaskData;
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

	template class Ptr<GFx::MovieDefImpl::BindTaskData>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_BindTaskData_operator_assign_GFx_MovieDef

// @f4 0x1421f4550
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_BindTaskData_operator_assign_GFx_MovieDef_2 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_BindTaskData_operator_assign(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_BindTaskData_operator_assign_GFx_MovieDef_2

// @f4 0x1421f4590
namespace ns_Scaleform_Ptr_Scaleform_GFx_FileOpener_operator_assign_GFx_MovieDef {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_FileOpener_operator_assign_Scaleform_GFx_FileOpener(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_FileOpener_operator_assign_GFx_MovieDef

// @f4 0x1421f45d0
namespace ns_Scaleform_Ptr_Scaleform_Render_FilterSet_operator_assign_Scaleform_Ptr_Scaleform_Render_FilterSet {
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

void* Scaleform_Ptr_Scaleform_Render_FilterSet_operator_assign_Scaleform_Ptr_Scaleform_Render_FilterSet(Object2* apArg1, Object* apArg2)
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
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_FilterSet_operator_assign_Scaleform_Ptr_Scaleform_Render_FilterSet

// @f4 0x1421f4610
namespace ns_Scaleform_Ptr_Scaleform_GFx_FontLib_operator_assign_Scaleform_Ptr_Scaleform_GFx_FontLib {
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

void* Scaleform_Ptr_Scaleform_GFx_FontLib_operator_assign_Scaleform_Ptr_Scaleform_GFx_FontLib(Object2* apArg1, Object* apArg2)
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
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_FontLib_operator_assign_Scaleform_Ptr_Scaleform_GFx_FontLib

// @f4 0x1421f4650
namespace ns_Scaleform_Ptr_Scaleform_GFx_ImageCreator_operator_assign_GFx_MovieDef {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_ImageCreator_operator_assign_Scaleform_GFx_ImageCreator(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ImageCreator_operator_assign_GFx_MovieDef

// @f4 0x1421f4690
namespace ns_Scaleform_Ptr_Scaleform_GFx_ImagePacker_operator_assign_GFx_MovieDef {
// src: PC_PDB_2019 0x1421f4690
namespace Scaleform
{
	namespace GFx
	{
		class ImagePacker;
	}
	void Scaleform_RefCountNTSImpl_Release(void* apObject);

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
			Scaleform_RefCountNTSImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::ImagePacker>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ImagePacker_operator_assign_GFx_MovieDef

// @f4 0x1421f46d0
namespace ns_Scaleform_Ptr_Scaleform_GFx_ImagePacker_operator_assign_GFx_MovieDef_2 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_Scaleform_GFx_ImagePacker_operator_assign(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ImagePacker_operator_assign_GFx_MovieDef_2

// @f4 0x1421f4720
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDataDef_LoadTaskData_operator_assign_Scaleform_GFx_MovieDataDef_LoadTaskData {
// src: PC_PDB_2019 0x1421f4720
namespace Scaleform
{
	class Unnamed;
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

	template class Ptr<Unnamed>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDataDef_LoadTaskData_operator_assign_Scaleform_GFx_MovieDataDef_LoadTaskData

// @f4 0x1421f4760
namespace ns_Scaleform_Ptr_Scaleform_GFx_LoadUpdateSync_operator_assign {
// src: PC_PDB_2019 0x1421f4760
namespace Scaleform
{
	class Unnamed;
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

	template class Ptr<Unnamed>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_LoadUpdateSync_operator_assign

// @f4 0x1421f47a0
namespace ns_Scaleform_Ptr_Scaleform_GFx_LoaderImpl_operator_assign_Scaleform_GFx_LoaderImpl {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_LoaderImpl_operator_assign_Scaleform_GFx_LoaderImpl(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_LoaderImpl_operator_assign_Scaleform_GFx_LoaderImpl

// @f4 0x1421f47e0
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefBindStates_operator_assign_GFx_MovieDef {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_MovieDefBindStates_operator_assign_Scaleform_GFx_MovieDefBindStates(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefBindStates_operator_assign_GFx_MovieDef

// @f4 0x1421f4820
namespace ns_Scaleform_Ptr_Scaleform_GFx_Resource_operator_assign_GFx_MovieDef {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_Resource_AddRef(void*, void*);
void Scaleform_GFx_Resource_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_Resource_operator_assign_Scaleform_GFx_Resource(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_GFx_Resource_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_Resource_operator_assign_GFx_MovieDef

// @f4 0x1421f4860
namespace ns_Scaleform_StringLH_HashNode_operator_assign_GFx_MovieDef {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void Scaleform_String_operator_assign_Scaleform_String(void*, void*);

void* Scaleform_StringLH_HashNode_operator_assign_GFx_MovieDef(Object2* apArg1, Object* apArg2)
{
    Scaleform_String_operator_assign_Scaleform_String(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace ns_Scaleform_StringLH_HashNode_operator_assign_GFx_MovieDef

// @f4 0x1421f4890
namespace ns_Scaleform_StringLH_HashNode_operator_assign_GFx_MovieDef_2 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void Scaleform_String_operator_assign_Scaleform_String(void*, void*);

void* Scaleform_StringLH_HashNode_operator_assign_GFx_MovieDef_2(Object3* apArg1, Object* apArg2)
{
    Scaleform_String_operator_assign_Scaleform_String(apArg1, apArg2->m0);
    void* value = apArg2->m8;
    apArg1->m8 = apArg2->m8->m0;
    return value;
}
}   // namespace ns_Scaleform_StringLH_HashNode_operator_assign_GFx_MovieDef_2

// @f4 0x1421f48c0
namespace ns_Scaleform_StringLH_HashNode_operator_assign_GFx_MovieDef_3 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

void Scaleform_String_operator_assign_Scaleform_String(void*, void*);
void Scaleform_GFx_Resource_AddRef(void*);
void Scaleform_GFx_Resource_Release(void*);

void* Scaleform_StringLH_HashNode_operator_assign_GFx_MovieDef_3(Object2* apArg1, Object* apArg2)
{
    Scaleform_String_operator_assign_Scaleform_String(apArg1, apArg2);
    if (apArg2->m8 == 0)
    {
        if (apArg2->m10 != 0)
        {
            Scaleform_GFx_Resource_AddRef(apArg2->m10);
        }
    }
    if (apArg1->m8 == 0)
    {
        if (apArg1->m10 != 0)
        {
            Scaleform_GFx_Resource_Release(apArg1->m10);
        }
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace ns_Scaleform_StringLH_HashNode_operator_assign_GFx_MovieDef_3

// @f4 0x1421f4920
namespace ns_Scaleform_StringLH_HashNode_operator_assign_GFx_MovieDef_4 {
struct Source
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
};

struct Wrapper
{
    void* unk00;
    Source* source;
};

struct Target
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

void Scaleform_String_operator_assign_Scaleform_String(Target* target, void* arg);
void Scaleform_GFx_Resource_AddRef(void* arg);
void Scaleform_GFx_Resource_Release(void* arg);

void Scaleform_StringLH_HashNode_operator_assign_GFx_MovieDef_4(Target* target, Wrapper* wrapper)
{
    Scaleform_String_operator_assign_Scaleform_String(target, wrapper->unk00);

    Source* source = wrapper->source;

    if (source->unk00 == 0 && source->unk08 != 0)
        Scaleform_GFx_Resource_AddRef(source->unk08);

    if (target->unk08 == 0 && target->unk10 != 0)
        Scaleform_GFx_Resource_Release(target->unk10);

    target->unk08 = source->unk00;
    target->unk10 = source->unk08;
}
}   // namespace ns_Scaleform_StringLH_HashNode_operator_assign_GFx_MovieDef_4

// @f4 0x1421f4980
namespace ns_Scaleform_GFx_CharPosInfo_operator_assign {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    void* m40; // +0x40
    int m48; // +0x48
    int m4c; // +0x4c
    int m50; // +0x50
    uint8_t pad54[0x4];
    void* m58; // +0x58
    unsigned short m60; // +0x60
    unsigned short m62; // +0x62
    unsigned char m64; // +0x64
    unsigned char m65; // +0x65
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    void* m40; // +0x40
    int m48; // +0x48
    int m4c; // +0x4c
    int m50; // +0x50
    uint8_t pad54[0x4];
    void* m58; // +0x58
    unsigned short m60; // +0x60
    unsigned short m62; // +0x62
    unsigned char m64; // +0x64
    unsigned char m65; // +0x65
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_GFx_CharPosInfo_operator_assign(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    apArg1->m18 = apArg2->m18;
    apArg1->m20 = apArg2->m20;
    apArg1->m24 = apArg2->m24;
    apArg1->m28 = apArg2->m28;
    apArg1->m2c = apArg2->m2c;
    apArg1->m30 = apArg2->m30;
    apArg1->m34 = apArg2->m34;
    apArg1->m38 = apArg2->m38;
    apArg1->m3c = apArg2->m3c;
    if (apArg2->m40 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2->m40, apArg2);
    }
    if (apArg1->m40 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m40);
    }
    apArg1->m40 = apArg2->m40;
    apArg1->m48 = apArg2->m48;
    apArg1->m4c = apArg2->m4c;
    apArg1->m50 = apArg2->m50;
    apArg1->m58 = apArg2->m58;
    apArg1->m60 = apArg2->m60;
    apArg1->m62 = apArg2->m62;
    apArg1->m64 = apArg2->m64;
    apArg1->m65 = apArg2->m65;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_CharPosInfo_operator_assign

// @f4 0x1421f4a50
namespace ns_Scaleform_GFx_ExporterInfoImpl_operator_assign {
namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned int UInt32;

struct ArrayDefaultPolicy {
    size_t Capacity;
};

template <class T, int SID, class SizePolicy>
class Array {
public:
    T* Data;
    size_t Size;
    SizePolicy Policy;
};

class String {
public:
    void* pData;
};

namespace GFx {

struct FileTypeConstants {
    enum FileFormatType {
        File_Unopened,
        File_Unknown,
        File_SWF,
        File_GFX
    };
};

struct ExporterInfo {
    FileTypeConstants::FileFormatType Format;
    const char* pPrefix;
    const char* pSWFName;
    UInt16 Version;
    UInt32 ExportFlags;
};

class ExporterInfoImpl {
public:
    const ExporterInfoImpl& operator=(const ExporterInfoImpl& src);

    void SetData(UInt16 version, FileTypeConstants::FileFormatType format, const char* pname, const char* pprefix,
                 UInt32 flags, const Array<unsigned long, 2, ArrayDefaultPolicy>* codeOffsets);

    ExporterInfo SI;
    String Prefix;
    String SWFName;
    Array<unsigned long, 2, ArrayDefaultPolicy> CodeOffsets;
};

// src: PC_PDB_2019 0x1421f4a50
const ExporterInfoImpl& ExporterInfoImpl::operator=(const ExporterInfoImpl& src) {
    SetData(src.SI.Version, src.SI.Format, src.SI.pSWFName, src.SI.pPrefix, src.SI.ExportFlags, 0);
    return *this;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_ExporterInfoImpl_operator_assign

// @f4 0x1421f4aa0
namespace ns_Scaleform_GFx_MovieHeaderData_operator_assign {
// src: PC_PDB_2019 0x1421f4aa0 (declaration types; members are read and written at byte offsets)

void Scaleform_GFx_ExporterInfoImpl_SetData(uint8_t*, uint16_t, int32_t, uint8_t*, uint8_t*, uint32_t, uint8_t*);

uint8_t* Scaleform_GFx_MovieHeaderData_operator_assign(uint8_t* self, uint8_t* a1)
{
    float t0;
    float t1;
    float t2;
    *(uint32_t*)(self) = *(uint32_t*)(a1);
    *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x2c) = *(uint32_t*)(a1 + 0x4);
    t0 = *(float*)(a1 + 0x1c);
    t1 = *(float*)(a1 + 0x18);
    t2 = *(float*)(a1 + 0x14);
    *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x20) = *(uint32_t*)(a1 + 0x10);
    *(float*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x1c) = t2;
    *(float*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x18) = t1;
    *(float*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x14) = t0;
    *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x10) = *(uint32_t*)(a1 + 0x20);
    *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0xc) = *(uint32_t*)(a1 + 0x24);
    *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x8) = *(uint32_t*)(a1 + 0x28);
    Scaleform_GFx_ExporterInfoImpl_SetData((uint8_t*)((uint64_t)self + (uint64_t)0x30), (uint16_t)*(uint16_t*)(a1 + 0x48), (int32_t)*(uint32_t*)(a1 + 0x30), (uint8_t*)*(uint64_t*)(a1 + 0x40), (uint8_t*)*(uint64_t*)(a1 + 0x38), *(uint32_t*)(a1 + 0x4c), 0);
    return self;
}
}   // namespace ns_Scaleform_GFx_MovieHeaderData_operator_assign

// @f4 0x1421f4b20
namespace ns_Scaleform_StringLH_operator_assign {
void Scaleform_String_operator_assign_Scaleform_String(void*);

void* Scaleform_StringLH_operator_assign(void* apArg1)
{
    Scaleform_String_operator_assign_Scaleform_String(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_StringLH_operator_assign

// @f4 0x1421f4e70
namespace ns_Scaleform_String_operator_eq {
// src: PC_PDB_2019 0x1421f4e70

// The Scaleform string type is not part of the shared headers, so the pieces this comparison
// needs are declared here.

namespace Scaleform
{

// A reference-counted immutable string. The stored pointer is tagged: its low two bits name
// the heap the characters were allocated from, so the character data is reached by clearing
// them and stepping past the descriptor header.
class String
{
public:
    struct DataDesc
    {
        int RefCount;                     // 0x0
        int Length;                       // 0x4
        int Capacity;                     // 0x8
        char Data[1];                     // 0xc
    };

    // Comparison key that ignores case.
    struct NoCaseKey
    {
        const String* pStr;
    };

    bool operator==(const NoCaseKey& strKey) const;

    // Compares two null-terminated strings without regard to case.
    static int CompareNoCase(const char* a, const char* b);

    const char* GetData() const
    {
        return (const char*)(((unsigned __int64)HeapTypeBits & ~(unsigned __int64)3) + 0xc);
    }

private:
    union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
};

// A string equals a case-insensitive key when the two character sequences compare equal.
bool String::operator==(const NoCaseKey& strKey) const
{
    const String& rhs = *strKey.pStr;
    return CompareNoCase(GetData(), (const char*)(((unsigned __int64)rhs.HeapTypeBits & ~(unsigned __int64)3) + 0xc)) == 0;
}

}  // namespace Scaleform
}   // namespace ns_Scaleform_String_operator_eq

// @f4 0x1421f55a0
namespace ns_Scaleform_FixedSizeHash_unsigned_int_operator_call {
namespace Scaleform {
namespace Render { class ShapeMeshProvider; }
template <class C>
class FixedSizeHash {
public:
    size_t operator()(const C& data) const;
};
}

// src: PC_PDB_2019 0x1421f55a0
template <>
size_t Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider*>::operator()(Scaleform::Render::ShapeMeshProvider* const& data) const {
    const unsigned char* p = reinterpret_cast<const unsigned char*>(&data);
    size_t size = 4;
    size_t h = 5381;
    while (size > 0) {
        size--;
        h = (h * 65599) + p[size];
    }
    return h;
}
}   // namespace ns_Scaleform_FixedSizeHash_unsigned_int_operator_call

// @f4 0x1421f55d0
namespace ns_Scaleform_FixedSizeHash_Scaleform_Render_ShapeMeshProvider_operator_call {
int64_t Scaleform_FixedSizeHash_Scaleform_Render_ShapeMeshProvider_operator_call(uint64_t argument1,int64_t argument2)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 0x1505;
  value3 = 8;
  do {
    value1 = value3 + -1;
    value3 = value3 + -1;
    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + argument2);
  } while (value3 != 0);
  return value2;
}
}   // namespace ns_Scaleform_FixedSizeHash_Scaleform_Render_ShapeMeshProvider_operator_call

// @f4 0x1421f5600
namespace ns_Scaleform_FixedSizeHash_Scaleform_GFx_ResourceId_operator_call {
int64_t Scaleform_FixedSizeHash_Scaleform_GFx_ResourceId_operator_call(uint64_t argument1,int64_t argument2)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 0x1505;
  value3 = 4;
  do {
    value1 = value3 + -1;
    value3 = value3 + -1;
    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + argument2);
  } while (value3 != 0);
  return value2;
}
}   // namespace ns_Scaleform_FixedSizeHash_Scaleform_GFx_ResourceId_operator_call

// @f4 0x1421f5630
namespace ns_Scaleform_GFx_ResourceId_HashOp_operator_call {
uint64_t Scaleform_GFx_ResourceId_HashOp_operator_call(void* unused, uint32_t* value)
{
    uint32_t v = *value;
    return (v >> 8) ^ (uint64_t)v;
}
}   // namespace ns_Scaleform_GFx_ResourceId_HashOp_operator_call

// @f4 0x1421f5640
namespace ns_Scaleform_String_NoCaseHashFunctor_operator_call_Scaleform_String_NoCaseKey {
namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            unsigned __int64 Size;
            int RefCount;
            char Data[1];
        };

        struct NoCaseKey
        {
            const String* pStr;
        };

        struct NoCaseHashFunctor
        {
            unsigned __int64 operator()(const NoCaseKey& data) const;
        };

        DataDesc* GetData() const
        {
            union
            {
                DataDesc* pData;
                unsigned __int64 Bits;
            } u;
            u.Bits = HeapTypeBits & ~static_cast<unsigned __int64>(3);
            return u.pData;
        }
        const char* ToCStr() const { return GetData()->Data; }
        // src: PC_PDB_2019 0x142041380
        unsigned __int64 GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }

        // src: PC_PDB_2019 0x142124630
        static unsigned __int64 BernsteinHashFunctionCIS(const void* pdataIn, unsigned __int64 size, unsigned __int64 seed = 5381);

        unsigned __int64 HeapTypeBits;
    };
}

// src: PC_PDB_2019 0x1421f5640
unsigned __int64 Scaleform::String::NoCaseHashFunctor::operator()(const NoCaseKey& data) const
{
    return BernsteinHashFunctionCIS(data.pStr->ToCStr(), data.pStr->GetSize());
}
}   // namespace ns_Scaleform_String_NoCaseHashFunctor_operator_call_Scaleform_String_NoCaseKey

// @f4 0x1421f5670
namespace ns_Scaleform_String_NoCaseHashFunctor_operator_call_Scaleform_String {
void Scaleform_String_BernsteinHashFunctionCIS(void* data, uint64_t length, uint32_t seed);

void Scaleform_String_NoCaseHashFunctor_operator_call(void* unused, void** source)
{
    uint64_t value = (uint64_t)*source;
    uint64_t* block = (uint64_t*)((value & 0xfffffffffffffffcULL) + 0xc);
    uint64_t length = *(uint64_t*)((char*)block - 0xc) & 0x7fffffffffffffffULL;
    Scaleform_String_BernsteinHashFunctionCIS(block, length, 0x1505);
}
}   // namespace ns_Scaleform_String_NoCaseHashFunctor_operator_call_Scaleform_String

// @f4 0x1421f56c0
namespace ns_Scaleform_ArrayLH_scalar_deleting_dtor_GFx_MovieDef {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_ConstructorMov_DestructArray_Scaleform_GFx_MovieDataDef_SceneInfo_u_int64(uint64_t, uint64_t);

uint64_t * Scaleform_ArrayLH_scalar_deleting_dtor_GFx_MovieDef(uint64_t *argument1,uint32_t argument2)
{
  Scaleform_ConstructorMov_DestructArray_Scaleform_GFx_MovieDataDef_SceneInfo_u_int64((uint64_t)(*argument1), (uint64_t)(argument1[1]));
  ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(*argument1));
  if ((argument2 & 1) != 0) {
    ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace ns_Scaleform_ArrayLH_scalar_deleting_dtor_GFx_MovieDef

// @f4 0x1421f5710
namespace ns_Scaleform_HashNode_scalar_deleting_dtor_GFx_MovieDef {
typedef void (*Callback1V)(uint64_t);
extern void operator_delete_void(uint64_t);

int64_t Scaleform_HashNode_scalar_deleting_dtor_GFx_MovieDef(int64_t argument1,uint32_t argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(argument1 + 8);
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x10)))((uint64_t)(value1 + 0x10));
  }
  if ((argument2 & 1) != 0) {
    operator_delete_void((uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace ns_Scaleform_HashNode_scalar_deleting_dtor_GFx_MovieDef

// @f4 0x1421f5750
namespace ns_Scaleform_HashNode_scalar_deleting_dtor_GFx_MovieDef_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

void operator_delete_void(Object*);
void Scaleform_GFx_Resource_Release(void*, int);

Object* Scaleform_HashNode_scalar_deleting_dtor_GFx_MovieDef_2(Object* apArg1, int apArg2)
{
    if (apArg1->m8 == 0)
    {
        if (apArg1->m10 != 0)
        {
            Scaleform_GFx_Resource_Release(apArg1->m10, apArg2);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_scalar_deleting_dtor_GFx_MovieDef_2

// @f4 0x1421f5790
namespace ns_Scaleform_HashNode_scalar_deleting_dtor_GFx_MovieDef_3 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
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
    virtual void vf12(Object2*);
};


extern Object3* Scaleform_Memory_pGlobalHeap;
void operator_delete_void(Object*);

Object* Scaleform_HashNode_scalar_deleting_dtor_GFx_MovieDef_3(Object* apArg1, int apArg2)
{
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m8) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_scalar_deleting_dtor_GFx_MovieDef_3

// @f4 0x1421f57e0
namespace ns_Scaleform_HashNode_scalar_deleting_dtor_GFx_MovieDef_4 {
// src: reasoned
struct Heap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};
struct DataDesc { uint64_t a; int32_t RefCount; };
extern Heap* Scaleform_Memory_pGlobalHeap;
struct String {
    uint64_t HeapTypeBits;
};
String* Scaleform_HashNode_scalar_deleting_dtor_GFx_MovieDef_4(String* self, unsigned int flags)
{
    DataDesc* d = (DataDesc*)(self->HeapTypeBits & ~(uint64_t)3);
    if (_InterlockedDecrement(reinterpret_cast<long*>(&d->RefCount)) == 0)
        Scaleform_Memory_pGlobalHeap->Free(d);
    if (flags & 1)
        operator delete(self);
    return self;
}
}   // namespace ns_Scaleform_HashNode_scalar_deleting_dtor_GFx_MovieDef_4

// @f4 0x1421f5830
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void operator_delete_void(void*);
void Scaleform_GFx_Resource_Release(void*, int);

void* Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->m0, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_scalar_deleting_dtor

// @f4 0x1421f5870
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_GFx_MovieDef {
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

void* Scaleform_RefCountBase_scalar_deleting_dtor_GFx_MovieDef(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_GFx_MovieDef

// @f4 0x1421f58b0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_GFx_MovieDef_2 {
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

void* Scaleform_RefCountBase_scalar_deleting_dtor_GFx_MovieDef_2(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_GFx_MovieDef_2

// @f4 0x1421f58f0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_GFx_MovieDef_3 {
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

void* Scaleform_RefCountBase_scalar_deleting_dtor_GFx_MovieDef_3(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_GFx_MovieDef_3

// @f4 0x1421f5930
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_GFx_MovieDef_4 {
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

void* Scaleform_RefCountBase_scalar_deleting_dtor_GFx_MovieDef_4(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_GFx_MovieDef_4

// @f4 0x1421f5970
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_GFx_MovieDef_5 {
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

void* Scaleform_RefCountBase_scalar_deleting_dtor_GFx_MovieDef_5(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_GFx_MovieDef_5

// @f4 0x1421f59b0
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_GFx_MovieDef {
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

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_GFx_MovieDef(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_GFx_MovieDef

// @f4 0x1421f59f0
namespace ns_Scaleform_StringLH_HashNode_scalar_deleting_dtor_GFx_MovieDef {
// src: reasoned
struct Heap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};
struct DataDesc { uint64_t a; int32_t RefCount; };
extern Heap* Scaleform_Memory_pGlobalHeap;
struct String {
    uint64_t HeapTypeBits;
};
String* Scaleform_StringLH_HashNode_scalar_deleting_dtor_GFx_MovieDef(String* self, unsigned int flags)
{
    DataDesc* d = (DataDesc*)(self->HeapTypeBits & ~(uint64_t)3);
    if (_InterlockedDecrement(reinterpret_cast<long*>(&d->RefCount)) == 0)
        Scaleform_Memory_pGlobalHeap->Free(d);
    if (flags & 1)
        operator delete(self);
    return self;
}
}   // namespace ns_Scaleform_StringLH_HashNode_scalar_deleting_dtor_GFx_MovieDef

// @f4 0x1421f5a40
namespace ns_Scaleform_StringLH_HashNode_scalar_deleting_dtor_GFx_MovieDef_2 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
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
    virtual void vf12(Object2*);
};


extern Object3* Scaleform_Memory_pGlobalHeap;
void operator_delete_void(Object*);
void Scaleform_GFx_Resource_Release(void*, int);

Object* Scaleform_StringLH_HashNode_scalar_deleting_dtor_GFx_MovieDef_2(Object* apArg1, int apArg2)
{
    if (apArg1->m8 == 0 && apArg1->m10 != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->m10, apArg2);
    }
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m0) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_StringLH_HashNode_scalar_deleting_dtor_GFx_MovieDef_2

// @f4 0x1421f5aa0
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_scalar_deleting_dtor {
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
void Scaleform_GFx_MovieDefImpl_BindTaskData_dtor(void*, int);

void* Scaleform_GFx_MovieDefImpl_BindTaskData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_MovieDefImpl_BindTaskData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_scalar_deleting_dtor

// @f4 0x1421f5ae0
namespace ns_Scaleform_GFx_CharacterDef_scalar_deleting_dtor {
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
extern unsigned char Scaleform_GFx_Resource_vftable[];

void* Scaleform_GFx_CharacterDef_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_Resource_vftable;
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_CharacterDef_scalar_deleting_dtor

// @f4 0x1421f5b20
namespace ns_Scaleform_GFx_ConstShapeNoStyles_scalar_deleting_dtor {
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

void* Scaleform_GFx_ConstShapeNoStyles_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ConstShapeNoStyles_scalar_deleting_dtor

// @f4 0x1421f5b60
namespace ns_Scaleform_GFx_FontDataUseNode_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void operator_delete_void(void*);
void Scaleform_RefCountImpl_Release(void*, int);

void* Scaleform_GFx_FontDataUseNode_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m8, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_FontDataUseNode_scalar_deleting_dtor

// @f4 0x1421f5ba0
namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyData_scalar_deleting_dtor {
struct MemoryManager;
struct Object_1421f3d80;

struct RefCounted
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t refCount;
};

struct Object_1421f5ba0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
    uint64_t unk20;
    void* unk28;
};

struct Allocator
{
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Free(void* ptr);
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImpl_Release(void* ptr);
void Scaleform_RefCountImplCore_dtor(Object_1421f3d80*);

Object_1421f5ba0* Scaleform_GFx_GFxMovieDataDefFileKeyData_scalar_deleting_dtor(Object_1421f5ba0* object, int flags)
{
    if (object->unk28)
        Scaleform_RefCountImpl_Release(object->unk28);
    if (object->unk18)
        Scaleform_RefCountImpl_Release(object->unk18);

    RefCounted* ref = (RefCounted*)(object->unk10 & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&ref->refCount) == 0)
        (*reinterpret_cast<Allocator**>(&Scaleform_Memory_pGlobalHeap))->Free(ref);

    Scaleform_RefCountImplCore_dtor(reinterpret_cast<Object_1421f3d80*>(object));

    if (flags & 1)
        (*reinterpret_cast<Allocator**>(&Scaleform_Memory_pGlobalHeap))->Free(object);

    return object;
}
}   // namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyData_scalar_deleting_dtor

// @f4 0x1421f5c20
namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_scalar_deleting_dtor {
void operator_delete_void(void *object);

extern void *Scaleform_GFx_ResourceKey_KeyInterface_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Scaleform_GFx_GFxMovieDataDefFileKeyInterface_scalar_deleting_dtor(UnkObject *object, unsigned char flags)
{
    object->vftable = &Scaleform_GFx_ResourceKey_KeyInterface_vftable;
    if (flags & 1)
        operator_delete_void(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_scalar_deleting_dtor

// @f4 0x1421f5c50
namespace ns_Scaleform_GFx_GFxMovieDefImplKey_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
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
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*, int);
void Scaleform_GFx_Resource_Release(void*);

void* Scaleform_GFx_GFxMovieDefImplKey_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m18, apArg2);
    }
    if (apArg1->m10 != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->m10);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_GFxMovieDefImplKey_scalar_deleting_dtor

// @f4 0x1421f5cb0
namespace ns_Scaleform_GFx_GFxMovieDefImplKeyInterface_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_ResourceKey_KeyInterface_vftable[];
void operator_delete_void(Object*, unsigned char);

void* Scaleform_GFx_GFxMovieDefImplKeyInterface_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_ResourceKey_KeyInterface_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_GFxMovieDefImplKeyInterface_scalar_deleting_dtor

// @f4 0x1421f5ce0
namespace ns_Scaleform_GFx_GFxPlaceObjectUnpacked_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    void* m50; // +0x50
};

extern unsigned char Scaleform_GFx_ExecuteTag_vftable[];
extern unsigned char Scaleform_GFx_GFxPlaceObjectUnpacked_vftable[];
void operator_delete_void(void*);
void Scaleform_RefCountImpl_Release(void*, int);

void* Scaleform_GFx_GFxPlaceObjectUnpacked_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_GFxPlaceObjectUnpacked_vftable;
    if (apArg1->m50 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m50, apArg2);
    }
    apArg1->m0 = Scaleform_GFx_ExecuteTag_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_GFxPlaceObjectUnpacked_scalar_deleting_dtor

// @f4 0x1421f5d30
namespace ns_Scaleform_GFx_MovieBindProcess_FinishBinding_ImagePackVisitor_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_MovieDef_ResourceVisitor_vftable[];
void operator_delete_void(Object*, unsigned char);

void* Scaleform_GFx_MovieBindProcess_FinishBinding_ImagePackVisitor_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_MovieDef_ResourceVisitor_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieBindProcess_FinishBinding_ImagePackVisitor_scalar_deleting_dtor

// @f4 0x1421f5d60
namespace ns_Scaleform_GFx_ImportData_scalar_deleting_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct ImportData;
struct StringDataDesc;
struct MemoryHeap;

struct ImportData
{
    uint8_t pad0[0x18];
    void* SourceUrl; // StringLH
};

struct StringDataDesc
{
    uint8_t pad0[0x8];
    long RefCount; // +0x8
};

struct MemoryHeap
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
    virtual void* Free(StringDataDesc*);
};


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void* operator_delete_void(ImportData*);
void* Scaleform_ArrayDataBase_dtor_GFx_TagLoaders(ImportData*);

// src: PC_PDB_2019 0x1421f5d60 (Scaleform::GFx::ImportData scalar deleting destructor)
ImportData* ImportData_ScalarDeletingDestructor(ImportData* self, int flags)
{
    StringDataDesc* sub = (StringDataDesc*)(((unsigned __int64)self->SourceUrl) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->RefCount) == 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(sub);
    }
    Scaleform_ArrayDataBase_dtor_GFx_TagLoaders(self);
    if ((flags & 1) != 0)
    {
        operator_delete_void(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_ImportData_scalar_deleting_dtor

// @f4 0x1421f5db0
namespace ns_Scaleform_GFx_ResourceKey_KeyInterface_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_ResourceKey_KeyInterface_vftable[];
void operator_delete_void(Object*, unsigned char);

void* Scaleform_GFx_ResourceKey_KeyInterface_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_ResourceKey_KeyInterface_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceKey_KeyInterface_scalar_deleting_dtor

// @f4 0x1421f5de0
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_scalar_deleting_dtor {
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
void Scaleform_GFx_MovieDataDef_LoadTaskData_dtor(void*, int);

void* Scaleform_GFx_MovieDataDef_LoadTaskData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_MovieDataDef_LoadTaskData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_scalar_deleting_dtor

// @f4 0x1421f5e20
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskDataBase_scalar_deleting_dtor {
// Scaleform::GFx::MovieDataDef::LoadTaskDataBase::`scalar deleting destructor'
// src: PDB 1.10.155

// Scaleform::Memory::pGlobalHeap: the heap the game frees its objects through.
extern void* Scaleform_Memory_pGlobalHeap;

// Scaleform::RefCountImplCore::~RefCountImplCore (PDB 1.10.155)
void Scaleform_RefCountImplCore_dtor(void* object);

// Stand-in for the game's heap interface; the slot this unit calls is 0x60 (Free).
class MemoryHeap {
public:
    virtual void*  Alloc(size_t size, size_t align) = 0;
    virtual void*  Realloc(void* oldPtr, size_t size) = 0;
    virtual size_t GetUsableSize(void* ptr) = 0;
    virtual size_t GetTotalFootprint() = 0;
    virtual size_t GetUsedSpace() = 0;
    virtual size_t GetTotalSize() = 0;
    virtual size_t GetTotalAllocated() = 0;
    virtual void*  GetBase() = 0;
    virtual void   ReportMemory(void* reportType) = 0;
    virtual void   GetHeapStats(void* stats) = 0;
    virtual void   SetHeapLimit(size_t limit) = 0;
    virtual void   WalkHeap(void* visitor) = 0;
    virtual void   Free(void* ptr) = 0;         // +0x60
};

inline MemoryHeap* GetGlobalHeap()
{
    return static_cast<MemoryHeap*>(Scaleform_Memory_pGlobalHeap);
}

// One entry of the task list the destructor tears down.
struct TaskNode {
    TaskNode* pNext;                            // +0x00
};

class LoadTaskDataBase {
public:
    void*     pVTable;                          // +0x00
    int32_t   refCount;                         // +0x08
    uint32_t  loadFlags;                        // +0x0c
    void*     pMovieDataDef;                    // +0x10
    void*     pLoaderImpl;                      // +0x18
    TaskNode* pTaskList;                        // +0x20
};

void* Scaleform_GFx_MovieDataDef_LoadTaskDataBase_scalar_deleting_dtor(LoadTaskDataBase* object, unsigned int flags)
{
    while (object->pTaskList)
    {
        TaskNode* pNext = object->pTaskList->pNext;
        GetGlobalHeap()->Free(object->pTaskList);
        object->pTaskList = pNext;
    }

    Scaleform_RefCountImplCore_dtor(object);

    if (flags & 1)
        GetGlobalHeap()->Free(object);

    return object;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskDataBase_scalar_deleting_dtor

// @f4 0x1421f5ea0
namespace ns_Scaleform_GFx_LoadUpdateSync_scalar_deleting_dtor {
struct MemoryManager;
struct Object_1421f3d80;

extern void* Scaleform_GFx_LoadUpdateSync_vftable;
extern MemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_WaitCondition_dtor(void* object);
void Scaleform_Mutex_dtor(void* object);
void Scaleform_RefCountImplCore_dtor(Object_1421f3d80*);

struct Object_1421f5ea0
{
    void* vtable;
    char unk08[0x08];
    char unk10[0x28];
    char unk38[0x08];
};

Object_1421f5ea0* Scaleform_GFx_LoadUpdateSync_scalar_deleting_dtor(Object_1421f5ea0* self, int flags)
{
    self->vtable = &Scaleform_GFx_LoadUpdateSync_vftable;
    Scaleform_WaitCondition_dtor(&self->unk38);
    Scaleform_Mutex_dtor(&self->unk10);
    Scaleform_RefCountImplCore_dtor((Object_1421f3d80*)self);

    if (flags & 1)
    {
        void* manager = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *(void***)manager;
        ((void(__fastcall*)(void*, Object_1421f5ea0*))vtbl[0x60 / 8])(manager, self);
    }

    return self;
}
}   // namespace ns_Scaleform_GFx_LoadUpdateSync_scalar_deleting_dtor

// @f4 0x1421f5f00
namespace ns_Scaleform_GFx_MovieBindProcess_scalar_deleting_dtor {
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
void Scaleform_GFx_MovieBindProcess_dtor(void*, int);

void* Scaleform_GFx_MovieBindProcess_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_MovieBindProcess_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieBindProcess_scalar_deleting_dtor

// @f4 0x1421f5f40
namespace ns_Scaleform_GFx_MovieDataDef_scalar_deleting_dtor {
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
void Scaleform_GFx_MovieDataDef_dtor(void*, int);

void* Scaleform_GFx_MovieDataDef_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_MovieDataDef_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_scalar_deleting_dtor

// @f4 0x1421f5f80
namespace ns_Scaleform_GFx_MovieDef_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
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
extern unsigned char Scaleform_GFx_StateBag_vftable[];
extern unsigned char Scaleform_GFx_Resource_vftable[];

void* Scaleform_GFx_MovieDef_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m18 = Scaleform_GFx_StateBag_vftable;
    apArg1->m0 = Scaleform_GFx_Resource_vftable;
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieDef_scalar_deleting_dtor

// @f4 0x1421f5fc0
namespace ns_Scaleform_GFx_MovieDefImpl_scalar_deleting_dtor {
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
void Scaleform_GFx_MovieDefImpl_dtor(void*, int);

void* Scaleform_GFx_MovieDefImpl_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_MovieDefImpl_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_scalar_deleting_dtor

// @f4 0x1421f6000
namespace ns_Scaleform_GFx_PathAllocator_scalar_deleting_dtor {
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
void Scaleform_GFx_PathAllocator_dtor(void*, int);

void* Scaleform_GFx_PathAllocator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_PathAllocator_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_PathAllocator_scalar_deleting_dtor

// @f4 0x1421f6040
namespace ns_Scaleform_GFx_ResourceDataNode_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*);
};

void operator_delete_void(void*);

void* Scaleform_GFx_ResourceDataNode_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        apArg1->m0->vf2(apArg1->m8);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceDataNode_scalar_deleting_dtor

// @f4 0x1421f6080
namespace ns_Scaleform_GFx_ResourceReport_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_ResourceReport_vftable[];
void operator_delete_void(Object*, unsigned char);

void* Scaleform_GFx_ResourceReport_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_ResourceReport_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceReport_scalar_deleting_dtor

// @f4 0x1421f60b0
namespace ns_Scaleform_GFx_MovieDef_ResourceVisitor_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_MovieDef_ResourceVisitor_vftable[];
void operator_delete_void(Object*, unsigned char);

void* Scaleform_GFx_MovieDef_ResourceVisitor_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_MovieDef_ResourceVisitor_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieDef_ResourceVisitor_scalar_deleting_dtor

// @f4 0x1421f60e0
namespace ns_Scaleform_GFx_MovieDataDef_SceneInfo_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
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
    virtual void vf12(Object2*);
};


extern Object3* Scaleform_Memory_pGlobalHeap;
void operator_delete_void(void*);
void Scaleform_ArrayDataBase_dtor_GFx_MovieDef(void*, int);

void* Scaleform_GFx_MovieDataDef_SceneInfo_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    Scaleform_ArrayDataBase_dtor_GFx_MovieDef(&apArg1->m18, apArg2);
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m0) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_SceneInfo_scalar_deleting_dtor

// @f4 0x1421f6130
namespace ns_Scaleform_GFx_TempBindData_scalar_deleting_dtor {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void V10() = 0;
    virtual void V11() = 0;
    virtual void Free(void* apMem) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace GFx {

struct TempBindData {
    struct Entry {
        int64_t NextInChain;
        uint64_t First;
        uint64_t Second;
    };

    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
        Entry Entries[1];
    };

    TableType* pTable;

    void ClearTable() {
        if (pTable) {
            uint64_t n = pTable->SizeMask;
            for (uint64_t i = 0; i <= n; ++i) {
                if (pTable->Entries[i].NextInChain != -2) {
                    pTable->Entries[i].NextInChain = -2;
                }
            }
            Scaleform_Memory_pGlobalHeap->Free(pTable);
            pTable = 0;
        }
    }

    void* Scaleform_GFx_TempBindData_scalar_deleting_dtor(unsigned int auiFlags);
};

void* TempBindData::Scaleform_GFx_TempBindData_scalar_deleting_dtor(unsigned int auiFlags) {
    ClearTable();
    if (auiFlags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}

}
}
}   // namespace ns_Scaleform_GFx_TempBindData_scalar_deleting_dtor

// @f4 0x1421f61b0
namespace ns_Scaleform_GFx_TimelineDef_scalar_deleting_dtor {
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
extern unsigned char Scaleform_GFx_Resource_vftable[];

void* Scaleform_GFx_TimelineDef_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_Resource_vftable;
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_TimelineDef_scalar_deleting_dtor

// @f4 0x1421f61f0
namespace ns_Scaleform_Hash_Add_Scaleform_GFx_ResourceId_Scaleform_GFx_ResourceHandle {
// src: PC_PDB_2019 0x1421f61f0

// Inserts one (key, value) reference into the set's bucket storage.
extern "C" void Scaleform_HashSetBase_add_GFx_MovieDef_9(void* pthis, void* powner, void const* pNodeRef, unsigned __int64 hash);

namespace Scaleform
{
    namespace GFx
    {
        class ResourceId
        {
        public:
            // Hash value of a resource identifier.
            class HashOp
            {
            public:
                unsigned __int64 operator()(const ResourceId& key) const
                {
                    return (unsigned __int64)key.Id ^ ((unsigned __int64)key.Id >> 8);
                }
            };

            unsigned long Id;
        };

        class ResourceHandle
        {
        public:
            unsigned long HType;
            unsigned int  BindIndex;
        };
    }

    template <class T, int STAT>
    struct AllocatorLH
    {
    };

    template <class K, class V, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        // Non-owning pair of pointers to the key and the value of one node.
        struct NodeRef
        {
            NodeRef(const K* key, const V* value) : pKey(key), pValue(value) {}

            const K* pKey;
            const V* pValue;
        };
    };

    template <class Node, class NodeHashF>
    class HashsetNodeEntry
    {
    };

    template <class Node, class NodeHashF, class NodeAltHashF, class Allocator, class Entry>
    class HashSet
    {
    };

    template <class K, class V, class HashF, class Alloc, class Node, class Entry, class Set>
    class Hash
    {
    public:
        void Add(const K& key, const V& value)
        {
            typename Node::NodeRef e(&key, &value);
            Scaleform_HashSetBase_add_GFx_MovieDef_9(this, this, &e, HashF()(key));
        }

    private:
        Set mHash;
    };

    typedef GFx::ResourceId     ResourceKey;
    typedef GFx::ResourceHandle ResourceValue;
    typedef AllocatorLH<ResourceKey, 2> ResourceAlloc;
    typedef HashNode<ResourceKey, ResourceValue, ResourceKey::HashOp> ResourceNode;
    typedef HashsetNodeEntry<ResourceNode, ResourceNode::NodeHashF> ResourceEntry;
    typedef HashSet<ResourceNode, ResourceNode::NodeHashF, ResourceNode::NodeAltHashF, ResourceAlloc, ResourceEntry> ResourceSet;
    typedef Hash<ResourceKey, ResourceValue, ResourceKey::HashOp, ResourceAlloc, ResourceNode, ResourceEntry, ResourceSet> ResourceHash;

    template void ResourceHash::Add(ResourceKey const&, ResourceValue const&);
}
}   // namespace ns_Scaleform_Hash_Add_Scaleform_GFx_ResourceId_Scaleform_GFx_ResourceHandle

// @f4 0x1421f6220
namespace ns_Scaleform_Hash_Add_Scaleform_String_bool {
struct Object;
struct Object2;

struct Object
{
    void* m0;
};

struct Object2
{
    unsigned __int64 m0;
    uint8_t pad8[0x4u];
    unsigned char mc;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

void* Scaleform_String_BernsteinHashFunctionCIS(void*, unsigned __int64, int32_t) throw();
void* Scaleform_HashSetBase_add_GFx_MovieDef_11(void*, void*, void*, void*);

void Scaleform_Hash_Add_Scaleform_String_bool(void* apArg1, Object* __restrict apArg2, void* apArg3)
{
    void* __restrict value = apArg2->m0;
    StackObj20 tmp;
    tmp.m0 = apArg2;
    (&tmp.m8)[0] = apArg3;
    Object2* sub = (Object2*)(0xfffffffffffffffc & ((unsigned __int64)value));
    Scaleform_HashSetBase_add_GFx_MovieDef_11(apArg1, apArg1, &tmp, (Scaleform_String_BernsteinHashFunctionCIS(&sub->mc, sub->m0 & 0x7fffffffffffffff, 0x1505)));
}
}   // namespace ns_Scaleform_Hash_Add_Scaleform_String_bool

// @f4 0x1421f6280
namespace ns_Scaleform_StringHashLH_Add_Scaleform_String_u_int {
struct Object;
struct Object2;

struct Object
{
    void* m0;
};

struct Object2
{
    unsigned __int64 m0;
    uint8_t pad8[0x4u];
    unsigned char mc;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

void* Scaleform_String_BernsteinHashFunctionCIS(void*, unsigned __int64, int32_t) throw();
void* Scaleform_HashSetBase_add_GFx_MovieDef_12(void*, void*, void*, void*);

void Scaleform_StringHashLH_Add_Scaleform_String_u_int(void* apArg1, Object* __restrict apArg2, void* apArg3)
{
    void* __restrict value = apArg2->m0;
    StackObj20 tmp;
    tmp.m0 = apArg2;
    (&tmp.m8)[0] = apArg3;
    Object2* sub = (Object2*)(0xfffffffffffffffc & ((unsigned __int64)value));
    Scaleform_HashSetBase_add_GFx_MovieDef_12(apArg1, apArg1, &tmp, (Scaleform_String_BernsteinHashFunctionCIS(&sub->mc, sub->m0 & 0x7fffffffffffffff, 0x1505)));
}
}   // namespace ns_Scaleform_StringHashLH_Add_Scaleform_String_u_int

// @f4 0x1421f62e0
namespace ns_Scaleform_StringHashLH_Add_Scaleform_String_Scaleform_GFx_ResourceHandle {
struct Object;
struct Object2;

struct Object
{
    void* m0;
};

struct Object2
{
    unsigned __int64 m0;
    uint8_t pad8[0x4u];
    unsigned char mc;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

void* Scaleform_String_BernsteinHashFunctionCIS(void*, unsigned __int64, int32_t) throw();
void* Scaleform_HashSetBase_add_GFx_MovieDef_13(void*, void*, void*, void*);

void Scaleform_StringHashLH_Add_Scaleform_String_Scaleform_GFx_ResourceHandle(void* apArg1, Object* __restrict apArg2, void* apArg3)
{
    void* __restrict value = apArg2->m0;
    StackObj20 tmp;
    tmp.m0 = apArg2;
    (&tmp.m8)[0] = apArg3;
    Object2* sub = (Object2*)(0xfffffffffffffffc & ((unsigned __int64)value));
    Scaleform_HashSetBase_add_GFx_MovieDef_13(apArg1, apArg1, &tmp, (Scaleform_String_BernsteinHashFunctionCIS(&sub->mc, sub->m0 & 0x7fffffffffffffff, 0x1505)));
}
}   // namespace ns_Scaleform_StringHashLH_Add_Scaleform_String_Scaleform_GFx_ResourceHandle

// @f4 0x1421f6340
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_AddFrameName {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* criticalSection);

namespace Scaleform {

class String
{
public:
    void* pData;
};

// Windows CRITICAL_SECTION wrapper.
class Lock
{
public:
    uint8_t criticalSection[40];

    void DoLock() { EnterCriticalSection(criticalSection); }
    void Unlock() { LeaveCriticalSection(criticalSection); }

    // Holds a lock for a scope that is released explicitly.
    class Locker
    {
    public:
        Lock* pLock;
        Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
        void Release() { pLock->Unlock(); }
    };
};

// Case-insensitive string to frame index map.
class FrameLabelHash
{
public:
    void* pTable;

    void Scaleform_StringHashLH_SetCaseInsensitive_Scaleform_String_u_int(const String& key, const unsigned int& value);
};

namespace GFx {

class LogState;

class MovieDataDef
{
public:
    class LoadTaskData
    {
    public:
        virtual void AddFrameName(const String& name, LogState* plog);

        uint8_t baseData[0xe0];          // 0x08 LoadTaskDataBase and header fields
        unsigned int LoadingFrame;       // 0xe8
        uint8_t loadData[0xa4];          // 0xec resources, exports, bindings
        Lock FrameLabelsLock;            // 0x190
        uint8_t importData[0x38];        // 0x1b8 imports and font data
        FrameLabelHash FrameLabels;      // 0x1f0
    };
};

// src: PC_PDB_2019 0x1421f6340
void MovieDataDef::LoadTaskData::AddFrameName(const String& name, LogState* plog)
{
    (void)plog;
    Lock::Locker lock(&FrameLabelsLock);
    FrameLabels.Scaleform_StringHashLH_SetCaseInsensitive_Scaleform_String_u_int(name, LoadingFrame);
    lock.Release();
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_AddFrameName

// @f4 0x1421f63a0
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_AddNewResourceHandle {
namespace Scaleform {
class HashSetBase;
struct NodeRef;
}
uint8_t * Scaleform_GFx_MovieDataDef_LoadTaskData_AddNewResourceHandle(uint8_t *self,uint8_t *a1,uint32_t *a3);
namespace Scaleform {
class HashSetBase {
public:
    void add(void *, Scaleform::NodeRef const &, unsigned __int64);
};
}

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(uint8_t *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(uint8_t *);

uint8_t * Scaleform_GFx_MovieDataDef_LoadTaskData_AddNewResourceHandle(uint8_t *self,uint8_t *a1,uint32_t *a3)
{
    uint32_t v1;
    struct { uint8_t *v; } w_v2;
    struct { uint32_t *f0; uint8_t *f1; } m_s18;

    v1 = *(uint32_t *)(self + 0x140);
    *(uint32_t *)a1 = 1;
    *(uint32_t *)(a1 + 8) = v1;
    *(int *)(self + 0x140) = *(int *)(self + 0x140) + 1;
    w_v2.v = (uint8_t *)0x0;
    if (*(int *)(self + 0xe4) < 2) {
        w_v2.v = self;
        EnterCriticalSection((uint8_t *)(self + 0x148));
    }
    m_s18.f0 = a3;
    m_s18.f1 = a1;
    ((Scaleform::HashSetBase *)((uint8_t *)(self + 0x178)))->add((void *)((uint8_t *)(self + 0x178)), *(Scaleform::NodeRef const *)((uint8_t *)&m_s18.f0), (uint64_t)(*a3 >> 8 ^ *a3));
    if (w_v2.v != (uint8_t *)0x0) {
        LeaveCriticalSection((uint8_t *)(w_v2.v + 0x148));
    }
    return a1;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_AddNewResourceHandle

// @f4 0x1421f6450
namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_AddRef {
void Scaleform_RefCountImpl_AddRef(void*, void*);

void Scaleform_GFx_GFxMovieDataDefFileKeyInterface_AddRef(void* apArg1, void* apArg2)
{
    Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
}
}   // namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_AddRef

// @f4 0x1421f6460
namespace ns_Scaleform_GFx_GFxMovieDefImplKeyInterface_AddRef {
void Scaleform_RefCountImpl_AddRef(void*, void*);

void Scaleform_GFx_GFxMovieDefImplKeyInterface_AddRef(void* apArg1, void* apArg2)
{
    Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
}
}   // namespace ns_Scaleform_GFx_GFxMovieDefImplKeyInterface_AddRef

// @f4 0x1421f6470
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_AddResource {
struct Resource;

struct ResourceId
{
    uint32_t mId;
};

struct LoadTaskData
{
    uint8_t pad0[0xe4];
    int32_t LoadState;
    uint8_t pade8[0x60];
    uint8_t ResourceLock;
    uint8_t pad149[0x2f];
    uint8_t Resources;
};

struct NodeRef
{
    ResourceId* m0;
    void* m8;
};

struct ResourceHandleNode
{
    int32_t m0;
    uint8_t pad4[0x4];
    void* m8;
};

extern "C" void (__stdcall *imp_EnterCriticalSection)(void*);
extern "C" void (__stdcall *imp_LeaveCriticalSection)(void*);

void* Scaleform_GFx_Resource_AddRef(void*);
void* Scaleform_GFx_Resource_Release(void*);
void* Scaleform_HashSetBase_add_GFx_MovieDef_9(void*, void*, void*, uint64_t);

void Scaleform_GFx_MovieDataDef_LoadTaskData_AddResource(LoadTaskData* loadTaskData, ResourceId* rid, Resource* pres)
{
    ResourceHandleNode resourceHandle;
    NodeRef nodeRef;
    LoadTaskData* lockedData = 0;

    if (loadTaskData->LoadState < 2)
    {
        lockedData = loadTaskData;
        imp_EnterCriticalSection(&loadTaskData->ResourceLock);
    }

    resourceHandle.m0 = 0;
    resourceHandle.m8 = pres;

    if (pres != 0)
    {
        Scaleform_GFx_Resource_AddRef(pres);
    }

    nodeRef.m8 = &resourceHandle;
    uint32_t hash = rid->mId;
    nodeRef.m0 = rid;

    Scaleform_HashSetBase_add_GFx_MovieDef_9(&loadTaskData->Resources, &loadTaskData->Resources, &nodeRef, (((uint64_t)hash) >> 8) ^ ((uint64_t)hash));

    if (resourceHandle.m0 == 0 && resourceHandle.m8 != 0)
    {
        Scaleform_GFx_Resource_Release(resourceHandle.m8);
    }

    if (lockedData != 0)
    {
        imp_LeaveCriticalSection(&lockedData->ResourceLock);
    }
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_AddResource

// @f4 0x1421f6530
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_AddResourceImportMovie {
extern "C" {
    void Scaleform_GFx_Resource_AddRef(void* resource);
    void Scaleform_GFx_Resource_Release(void* resource);
    void Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_4(void* arrayBase, const void* oldData, uint64_t newSize);
}

namespace Scaleform {
namespace GFx {

struct MovieDefImpl {
    char reserved[64];
};

struct MoviePtr {
    MovieDefImpl* object;

    MoviePtr(MovieDefImpl* p) : object(p) {
        if (object) Scaleform_GFx_Resource_AddRef(object);
    }
    MoviePtr(const MoviePtr& other) {
        if (other.object) Scaleform_GFx_Resource_AddRef(other.object);
        object = other.object;
    }
    ~MoviePtr() {
        if (object) Scaleform_GFx_Resource_Release(object);
    }
};

struct ImportArray {
    MoviePtr* data;
    uint64_t size;

    void PushBack(const MoviePtr& value) {
        Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_4(this, &data, size + 1);
        MoviePtr* slot = &data[size - 1];
        if (slot) new (slot) MoviePtr(value);
    }
};

struct BindTaskData {
    char prefix[192];
    ImportArray ResourceImports;
    char suffix[256 - 192 - sizeof(ImportArray)];
};

} // namespace GFx
} // namespace Scaleform

void Scaleform_GFx_MovieDefImpl_BindTaskData_AddResourceImportMovie(Scaleform::GFx::BindTaskData* self, Scaleform::GFx::MovieDefImpl* pdefImpl) {
    self->ResourceImports.PushBack(pdefImpl);
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_AddResourceImportMovie

// @f4 0x1421f6800
namespace ns_Scaleform_GFx_DataAllocator_AllocIndividual {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);

uint64_t * Scaleform_GFx_DataAllocator_AllocIndividual(int64_t argument1,int64_t argument2)
{
  uint64_t *value1;

  value1 = (uint64_t *)
           ((Callback3R)(*(uint64_t *)(**(int64_t **)(argument1 + 0x18) + 0x50)))((uint64_t)(*(int64_t **)(argument1 + 0x18)), (uint64_t)(argument2 + 8), (uint64_t)(0));
  if (value1 == (uint64_t *)0x0) {
    return (uint64_t *)0x0;
  }
  *value1 = *(uint64_t *)(argument1 + 0x10);
  *(uint64_t **)(argument1 + 0x10) = value1;
  return value1 + 1;
}
}   // namespace ns_Scaleform_GFx_DataAllocator_AllocIndividual

// @f4 0x1421f6b10
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_BeginSWFLoading {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0x97];
    int me8; // +0xe8
};

void Scaleform_GFx_MovieHeaderData_operator_assign(void*);
void Scaleform_GFx_MovieDataDef_LoadTaskData_UpdateLoadState(void*, int, int);

void Scaleform_GFx_MovieDataDef_LoadTaskData_BeginSWFLoading(Object* apArg1)
{
    Scaleform_GFx_MovieHeaderData_operator_assign(&apArg1->m50);
    Scaleform_GFx_MovieDataDef_LoadTaskData_UpdateLoadState(apArg1, apArg1->me8, 1);
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_BeginSWFLoading

// @f4 0x1421f77c0
namespace ns_Scaleform_HashSetBase_CheckExpand_GFx_MovieDef {
// Scaleform::HashSetBase<...>::setRawCapacity
void Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef(void* aSet, void* aMem, unsigned __int64 newCapacity);

struct ExpandTable  // src: PDB 1.10.155
{
    unsigned __int64 EntryCount;  // 0x00
    unsigned __int64 SizeMask;    // 0x08
};

struct ExpandHashSet  // src: PDB 1.10.155
{
    ExpandTable* pTable;  // 0x00
};

// Scaleform::HashSetBase<...>::CheckExpand  // src: PDB 1.10.155
void Scaleform_HashSetBase_CheckExpand_GFx_MovieDef(ExpandHashSet* aSet, void* aMem)
{
    ExpandTable* pTable = aSet->pTable;
    if (pTable == nullptr)
    {
        Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef(aSet, aMem, 8);
        return;
    }
    unsigned __int64 sizeMask = pTable->SizeMask;
    if (5 * pTable->EntryCount > 4 * sizeMask + 4)
        Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef(aSet, aMem, 2 * sizeMask + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_GFx_MovieDef

// @f4 0x1421f7810
namespace ns_Scaleform_HashSetBase_CheckExpand_GFx_MovieDef_2 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_2(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_GFx_MovieDef_2(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_2(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_2(object, context, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_GFx_MovieDef_2

// @f4 0x1421f7860
namespace ns_Scaleform_HashSetBase_CheckExpand_GFx_MovieDef_3 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_3(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_GFx_MovieDef_3(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_3(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_3(object, context, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_GFx_MovieDef_3

// @f4 0x1421f78b0
namespace ns_Scaleform_HashSetBase_CheckExpand_GFx_MovieDef_4 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_4(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_GFx_MovieDef_4(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_4(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_4(object, context, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_GFx_MovieDef_4

// @f4 0x1421f7900
namespace ns_Scaleform_HashSetBase_CheckExpand_GFx_MovieDef_5 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_5(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_GFx_MovieDef_5(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_5(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_5(object, context, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_GFx_MovieDef_5

// @f4 0x1421f7950
namespace ns_Scaleform_HashSetBase_CheckExpand_GFx_MovieDef_6 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_6(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_GFx_MovieDef_6(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_6(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_6(object, context, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_GFx_MovieDef_6

// @f4 0x1421f79a0
namespace ns_Scaleform_HashSetBase_CheckExpand_GFx_MovieDef_7 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_7(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_GFx_MovieDef_7(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_7(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_7(object, context, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_GFx_MovieDef_7

// @f4 0x1421f79f0
namespace ns_Scaleform_HashSetBase_Clear_GFx_MovieDef {
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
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
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GlobalHeap
{
    static MemoryHeap& get() { return *Scaleform_Memory_pGlobalHeap; }
};

namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, class H> class HashsetCachedNodeEntry {};
template <class T> struct FixedSizeHash {};

class RefCountBase
{
public:
    virtual ~RefCountBase();
    virtual void AddRef();
    virtual void Release();
};

namespace Render {

class MeshProviderBase { public: virtual void Slot0(); char pad[8]; };

class ShapeMeshProvider : public MeshProviderBase, public RefCountBase
{
};

}

template <class T>
class Ptr
{
public:
    ~Ptr() throw()
    {
        if (pObject)
            pObject->Release();
    }
    T* pObject;
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF {};
    struct NodeAltHashF {};
    C First;
    U Second;
};

typedef HashNode<Render::ShapeMeshProvider*, Ptr<Render::ShapeMeshProvider>, FixedSizeHash<Render::ShapeMeshProvider*> > ProviderNode;

struct SetEntry
{
    int64_t nextInChain;            // 0x00
    int64_t hashValue;              // 0x08
    ProviderNode value;   // 0x08
};

struct SetTable
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    SetEntry entries[1];            // 0x10
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

    SetTable* pTable;
};

// src: PC_PDB_2019 0x1421f79f0
template <>
void HashSetBase<ProviderNode, ProviderNode::NodeHashF, ProviderNode::NodeAltHashF,
                 AllocatorLH<Render::ShapeMeshProvider*, 2>, HashsetCachedNodeEntry<ProviderNode, ProviderNode::NodeHashF> >::Clear()
{
    if (pTable)
    {
        uint64_t mask = pTable->sizeMask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            SetEntry& entry = pTable->entries[i];
            if (entry.nextInChain != -2)
            {
                entry.value.~HashNode();
                entry.nextInChain = -2;
            }
        }
        GlobalHeap::get().Free(pTable);
        pTable = 0;
    }
}

}
}   // namespace ns_Scaleform_HashSetBase_Clear_GFx_MovieDef

// @f4 0x1421f7a80
namespace ns_Scaleform_HashSetBase_Clear_GFx_MovieDef_2 {
struct MemoryManager_1421f7e50;

class MemoryManager_1421f7a80 {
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
    virtual void unk60(void* block);
};

struct Slot {
    int64_t key;
    uint64_t unk08;
    uint32_t handle;
    uint32_t unk24;
    void* object;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};

class HandleManager;
extern MemoryManager_1421f7e50* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_Resource_Release(void* object);

void Scaleform_HashSetBase_Clear_GFx_MovieDef(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot* slot = &(*self)->slots[index];
            if (slot->key != -2) {
                if (slot->handle == 0 && slot->object) {
                    Scaleform_GFx_Resource_Release(slot->object);
                }
                slot->key = -2;
            }
        }
        ((MemoryManager_1421f7a80*)Scaleform_Memory_pGlobalHeap)->unk60(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_GFx_MovieDef_2

// @f4 0x1421f7b10
namespace ns_Scaleform_HashSetBase_Clear_GFx_MovieDef_3 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        struct NoCaseHashFunctor
        {
        };

        ~String() { GetData()->Release(); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    template <class C, class HashF>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        C Second;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();
        void Clear();

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index)
        {
            return *(((Entry*)(pTable + 1)) + index);
        }

        TableType* pTable;
    };

    namespace GFx
    {
        class ResourceId
        {
        public:
            unsigned Id;
        };
    }

    template <class C>
    class FixedSizeHash
    {
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        C First;
        U Second;
    };

    typedef HashNode<GFx::ResourceId, StringLH, FixedSizeHash<GFx::ResourceId> > NodeT;
    typedef HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<GFx::ResourceId, 2>, HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> > HashT;

    // src: PC_PDB_2019 0x1421f7b10
    template <>
    void HashT::Clear()
    {
        if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF>* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            AllocatorLH<GFx::ResourceId, 2>::Free(pTable);
            pTable = 0;
        }
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_GFx_MovieDef_3

// @f4 0x1421f7bb0
namespace ns_Scaleform_HashSetBase_Clear_GFx_MovieDef_4 {
// src: PC_PDB_2019 0x1421f7bb0

namespace Scaleform
{
    typedef uint64_t UPInt;
    typedef int64_t SPInt;

    class MemoryHeap
    {
    public:
        virtual void VirtualSlot00();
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
        virtual void Free(void* apMemory);
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class Memory
    {
    public:
        static void Free(void* apMemory)
        {
            if (apMemory)
                Scaleform_Memory_pGlobalHeap->Free(apMemory);
        }
    };

    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            volatile long RefCount;

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }
        };

        DataDesc* GetData() const
        {
            return reinterpret_cast<DataDesc*>(HeapTypeData & ~static_cast<UPInt>(3));
        }

        ~String()
        {
            GetData()->Release();
        }

        struct NoCaseHashFunctor
        {
        };

        UPInt HeapTypeData;
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        C First;
        U Second;

        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };
    };

    template <class T, int StatId>
    struct AllocatorGH
    {
        static void Free(void* apMemory)
        {
            Memory::Free(apMemory);
        }
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        SPInt NextInChain;
        UPInt HashValue;
        C Value;

        bool IsEmpty() const
        {
            return NextInChain == -2;
        }

        void Clear()
        {
            Value.~C();
            NextInChain = -2;
        }
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index)
        {
            return reinterpret_cast<Entry*>(pTable + 1)[index];
        }

        void Clear();

        TableType* pTable;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    void HashSetBase<C, HashF, AltHashF, Allocator, Entry>::Clear()
    {
        if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Clear();
            }
            Allocator::Free(pTable);
            pTable = NULL;
        }
    }

    typedef HashNode<String, bool, String::NoCaseHashFunctor> NoCaseBoolNode;
    template class HashSetBase<NoCaseBoolNode, NoCaseBoolNode::NodeHashF, NoCaseBoolNode::NodeAltHashF, AllocatorGH<bool, 2>,
        HashsetCachedNodeEntry<NoCaseBoolNode, NoCaseBoolNode::NodeHashF> >;
}
}   // namespace ns_Scaleform_HashSetBase_Clear_GFx_MovieDef_4

// @f4 0x1421f7c50
namespace ns_Scaleform_HashSetBase_Clear_GFx_MovieDef_5 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        struct NoCaseHashFunctor
        {
        };

        ~String() { GetData()->Release(); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    template <class C, class HashF>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        C Second;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();
        void Clear();

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index)
        {
            return *(((Entry*)(pTable + 1)) + index);
        }

        TableType* pTable;
    };

    typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> NodeT;
    typedef HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<unsigned int, 2>, HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> > HashT;

    // src: PC_PDB_2019 0x1421f7c50
    template <>
    void HashT::Clear()
    {
        if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF>* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            AllocatorLH<unsigned int, 2>::Free(pTable);
            pTable = 0;
        }
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_GFx_MovieDef_5

// @f4 0x1421f7da0
namespace ns_Scaleform_HashSetBase_Clear_GFx_MovieDef_7 {
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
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
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GlobalHeap
{
    static MemoryHeap& get() { return *Scaleform_Memory_pGlobalHeap; }
};

struct StrData
{
    uintptr_t size;
    long refCount;
    void Release()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            GlobalHeap::get().Free(this);
    }
};

struct Str
{
    StrData* GetData() const { return (StrData*)(pData & ~(uintptr_t)3); }
    void Destroy() { GetData()->Release(); }
    uintptr_t pData;
};

struct Entry
{
    bool IsEmpty() const { return nextInChain == (int64_t)-2; }
    void Clear() { value.Destroy(); nextInChain = (int64_t)-2; }
    int64_t nextInChain;
    uint64_t hashValue;
    Str value;
};

struct Table
{
    uint64_t entryCount;
    uint64_t sizeMask;
    Entry entries[1];
};

class Set
{
public:
    void Scaleform_HashSetBase_Clear_GFx_MovieDef_2();
    static void FreeTable(void* p)
    {
        if (p)
            GlobalHeap::get().Free(p);
    }

    Table* pTable;
};

// src: PC_PDB_2019 0x1421f7da0
void Set::Scaleform_HashSetBase_Clear_GFx_MovieDef_2()
{
    if (pTable)
    {
        uint64_t mask = pTable->sizeMask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            Entry& e = pTable->entries[i];
            if (!e.IsEmpty())
                e.Clear();
        }
        FreeTable(pTable);
        pTable = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_GFx_MovieDef_7

// @f4 0x1421f7e50
namespace ns_Scaleform_HashsetCachedEntry_Clear_GFx_MovieDef {
struct MemoryManagerVtbl;

struct MemoryManager_1421f7e50
{
    MemoryManagerVtbl* vtbl;
};

struct MemoryManagerVtbl
{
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
    void (*unk60)(MemoryManager_1421f7e50* self, void* block);
};

struct RefCountedBlock
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SharedHandle
{
    uint64_t unk00;
    uint64_t unk08;
    RefCountedBlock* block;
};

extern MemoryManager_1421f7e50* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetCachedEntry_Clear_GFx_MovieDef(SharedHandle* handle)
{
    RefCountedBlock* block = (RefCountedBlock*)((uintptr_t)handle->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, block);
        handle->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        handle->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace ns_Scaleform_HashsetCachedEntry_Clear_GFx_MovieDef

// @f4 0x1421f7e90
namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_GFx_MovieDef {
typedef void (*Callback1V)(uint64_t);

void Scaleform_HashsetCachedNodeEntry_Clear_GFx_MovieDef(uint64_t *argument1)
{
  int64_t value1;

  value1 = argument1[3];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x10)))((uint64_t)(value1 + 0x10));
  }
  *argument1 = 0xfffffffffffffffe;
  return;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_GFx_MovieDef

// @f4 0x1421f7ec0
namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_GFx_MovieDef_2 {
struct MemoryManagerVtbl;

struct MemoryManager
{
    MemoryManagerVtbl* vtbl;
};

struct MemoryManagerVtbl
{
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
    void (*unk60)(MemoryManager* self, void* block);
};

struct RefCountedBlock
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SharedHandle
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetCachedNodeEntry_Clear_GFx_MovieDef_2(SharedHandle* handle)
{
    RefCountedBlock* block = (RefCountedBlock*)(handle->unk18 & 0xFFFFFFFFFFFFFFFCull);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, block);
        handle->unk00 = 0xFFFFFFFFFFFFFFFEull;
    }
    else
    {
        handle->unk00 = 0xFFFFFFFFFFFFFFFEull;
    }
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_GFx_MovieDef_2

// @f4 0x1421f7f00
namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_GFx_MovieDef_3 {
struct MemoryManager_1421f7e50;

struct MemoryManagerVtbl;

struct MemoryManager_1421f7f00
{
    MemoryManagerVtbl* vtbl;
};

struct MemoryManagerVtbl
{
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
    void (*unk60)(MemoryManager_1421f7f00* self, void* block);
};

struct RefCountedBlock
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SharedHandle
{
    uint64_t unk00;
    uint64_t unk08;
    RefCountedBlock* block;
};

extern MemoryManager_1421f7e50* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetCachedNodeEntry_Clear_GFx_MovieDef_3(SharedHandle* handle)
{
    RefCountedBlock* block = (RefCountedBlock*)((uintptr_t)handle->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        (*reinterpret_cast<MemoryManager_1421f7f00**>(&Scaleform_Memory_pGlobalHeap))->vtbl->unk60((*reinterpret_cast<MemoryManager_1421f7f00**>(&Scaleform_Memory_pGlobalHeap)), block);
        handle->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        handle->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_GFx_MovieDef_3

// @f4 0x1421f7f40
namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_GFx_MovieDef_4 {
struct MemoryManagerVtbl;

struct MemoryManager
{
    MemoryManagerVtbl* vtbl;
};

struct MemoryManagerVtbl
{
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
    void (*unk60)(MemoryManager* self, void* block);
};

struct RefCountedBlock
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SharedHandle
{
    uint64_t unk00;
    uint64_t unk08;
    RefCountedBlock* block;
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetCachedNodeEntry_Clear_GFx_MovieDef_4(SharedHandle* handle)
{
    RefCountedBlock* block = (RefCountedBlock*)((uintptr_t)handle->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, block);
        handle->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        handle->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_GFx_MovieDef_4

// @f4 0x1421f7f80
namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_GFx_MovieDef_5 {
struct MemoryManager_1421f7e50;

struct RefBlock {
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t taggedRef;
    uint32_t unk18;
    uint32_t unk1c;
    void* unk20;
};

extern MemoryManager_1421f7e50* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_Resource_Release(void* p);

void Scaleform_HashsetCachedNodeEntry_Clear_GFx_MovieDef_5(Holder* holder)
{
    if (holder->unk18 == 0 && holder->unk20 != 0)
        Scaleform_GFx_Resource_Release(holder->unk20);

    RefBlock* block = (RefBlock*)(holder->taggedRef & ~(uint64_t)3);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        void* mgr = Scaleform_Memory_pGlobalHeap;
        void** vtable = *(void***)mgr;
        ((void (*)(void*))vtable[12])(mgr);
    }

    holder->unk00 = 0xfffffffffffffffe;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_GFx_MovieDef_5

// @f4 0x1421f7fd0
namespace ns_Scaleform_HashsetNodeEntry_Clear_GFx_MovieDef {
struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
};

void Scaleform_GFx_Resource_Release(void* ptr);

void Scaleform_HashsetNodeEntry_Clear_GFx_MovieDef(RefCounted* object)
{
    if (object->unk10 == 0)
    {
        void* ptr = object->unk18;
        if (ptr != 0)
            Scaleform_GFx_Resource_Release(ptr);
        object->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        object->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace ns_Scaleform_HashsetNodeEntry_Clear_GFx_MovieDef

// @f4 0x1421f8060
namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_MovieDataDef_SceneInfo_Construct {
struct Source
{
    uint64_t unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    uint64_t unk28;
    void* unk30;
};

struct Dest
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};
void Scaleform_StringDH_CopyConstructHelper(void*,void*,void*);
void Scaleform_ArrayDataDH_Append_Scaleform_GFx_MovieDataDef_FrameLabelInfo_u_int64(void* dest, void* src, void* count);

void Scaleform_ConstructorMov_Scaleform_GFx_MovieDataDef_SceneInfo_Construct(Dest* dest, Source* source)
{
    if (dest == 0)
        return;

    Scaleform_StringDH_CopyConstructHelper((void*)dest, (void*)source, source->unk08);
    dest->unk10 = source->unk10;
    dest->unk14 = source->unk14;
    void** slot = &dest->unk18;
    slot[0] = 0;
    slot[1] = 0;
    slot[2] = 0;
    slot[3] = source->unk30;
    Scaleform_ArrayDataDH_Append_Scaleform_GFx_MovieDataDef_FrameLabelInfo_u_int64(slot, source->unk18, source->unk20);
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_MovieDataDef_SceneInfo_Construct

// @f4 0x1421f80c0
namespace ns_Scaleform_ConstructorMov_Construct_void_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl {
void Scaleform_GFx_Resource_AddRef(void* value);

struct ReferenceHolder
{
    void* unknown000;
};

void Scaleform_ConstructorMov_Construct_void_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl(ReferenceHolder* object, ReferenceHolder* source)
{
    if (object == NULL)
        return;
    void* value = source->unknown000;
    if (value != NULL)
        Scaleform_GFx_Resource_AddRef(value);
    object->unknown000 = source->unknown000;
}
}   // namespace ns_Scaleform_ConstructorMov_Construct_void_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl

// @f4 0x1421f8130
namespace ns_Scaleform_ConstructorMov_ConstructArray_void_u_int64_Scaleform_GFx_MovieDataDef_FrameLabelInfo {
void Scaleform_StringDH_CopyConstructHelper(void* dest, void* src, void* extra);

struct Item
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

void Scaleform_ConstructorMov_ConstructArray_void_u_int64_Scaleform_GFx_MovieDataDef_FrameLabelInfo(Item* dest, uint64_t count, Item* src)
{
    for (uint64_t i = 0; i < count; ++i)
    {
        if (dest != 0)
        {
            Scaleform_StringDH_CopyConstructHelper(dest, src, *(void**)((uint8_t*)src + 8));
            dest->unk10 = src->unk10;
        }
        ++dest;
        ++src;
    }
}
}   // namespace ns_Scaleform_ConstructorMov_ConstructArray_void_u_int64_Scaleform_GFx_MovieDataDef_FrameLabelInfo

// @f4 0x1421f8450
namespace ns_Scaleform_GFx_MovieDataDef_CreateMovieFileKey {
struct MemoryManager;

struct Result;
struct Arg1;
struct Arg2;
struct Arg3;
struct Arg4;
struct Allocator;

extern MemoryManager* Scaleform_Memory_pGlobalHeap;
extern const char GFxMovieDataDefFileKeyInterface_Instance[];

void* Scaleform_GFx_GFxMovieDataDefFileKeyData_ctor(void* memory, Arg1* a1, Arg2* a2, Arg3* a3, Arg4* a4);
void Scaleform_GFx_ResourceKey_ctor_Scaleform_GFx_ResourceKey_KeyInterface_void(Result* result, const char* name, void* value);
void Scaleform_RefCountImpl_Release(void* value);

Result* Scaleform_GFx_MovieDataDef_CreateMovieFileKey(Result* result, Arg1* a1, Arg2* a2, Arg3* a3, Arg4* a4)
{
    Allocator* allocator = (*reinterpret_cast<Allocator**>(&Scaleform_Memory_pGlobalHeap));
    void* memory = (*(void* (__fastcall**)(Allocator*, int, int))(*reinterpret_cast<void***>(allocator) + 10))(allocator, 0x30, 0);
    void* value;
    if (memory)
        value = Scaleform_GFx_GFxMovieDataDefFileKeyData_ctor(memory, a1, a2, a3, a4);
    else
        value = 0;

    Scaleform_GFx_ResourceKey_ctor_Scaleform_GFx_ResourceKey_KeyInterface_void(result, GFxMovieDataDefFileKeyInterface_Instance, value);

    if (value)
        Scaleform_RefCountImpl_Release(value);

    return result;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_CreateMovieFileKey

// @f4 0x1421f84f0
namespace ns_Scaleform_GFx_MovieDefImpl_CreateMovieKey {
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
    virtual void* vf10(int, int);
};

extern Object* Scaleform_Memory_pGlobalHeap;
extern unsigned char GFxMovieDefImplKeyInterface_Instance[];
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_GFx_ResourceKey_ctor_Scaleform_GFx_ResourceKey_KeyInterface_void(void*, void*, void*);
void* Scaleform_GFx_GFxMovieDefImplKey_ctor(void*, void*, void*);

void* Scaleform_GFx_MovieDefImpl_CreateMovieKey(void* apArg1, void* apArg2, void* apArg3)
{
    void* result = Scaleform_Memory_pGlobalHeap->vf10(0 + 0x20, 0);
    void* value4;
    if (result != 0)
    {
        void* result2 = Scaleform_GFx_GFxMovieDefImplKey_ctor(result, apArg2, apArg3);
        value4 = result2;
    }
    else
    {
        value4 = 0;
    }
    Scaleform_GFx_ResourceKey_ctor_Scaleform_GFx_ResourceKey_KeyInterface_void(apArg1, GFxMovieDefImplKeyInterface_Instance, value4);
    if (value4 != 0)
    {
        Scaleform_RefCountImpl_Release(value4);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_CreateMovieKey

// @f4 0x1421f8570
namespace ns_Scaleform_GFx_ResourceData_CreateResource {
namespace Scaleform {

class MemoryHeap;

namespace GFx {

struct ResourceBindData;
class LoadStates;

class ResourceData {
public:
    class DataInterface {
    public:
        virtual ~DataInterface();
        virtual void AddRef(void* hdata) = 0;
        virtual void Release(void* hdata) = 0;
        virtual bool CreateResource(void* hdata, ResourceBindData* pbindData, LoadStates* plp, MemoryHeap* pheap) const = 0;
    };

    bool CreateResource(ResourceBindData* pbindData, LoadStates* plp, MemoryHeap* pheap) const;

    DataInterface* pInterface;
    void* hData;
};

// src: PC_PDB_2019 0x1421f8570
bool ResourceData::CreateResource(ResourceBindData* pbindData, LoadStates* plp, MemoryHeap* pheap) const {
    return pInterface ? pInterface->CreateResource(hData, pbindData, plp, pheap) : 0;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_ResourceData_CreateResource

// @f4 0x1421f85b0
namespace ns_Scaleform_GFx_CharacterDef_DefPointTestLocal {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_CharacterDef_DefPointTestLocal()
{
    return false;
}
}   // namespace ns_Scaleform_GFx_CharacterDef_DefPointTestLocal

// @f4 0x1421f85c0
namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_FontResource_Destruct {
// Empty stub: returns immediately without touching any state.
void Scaleform_ConstructorMov_Scaleform_GFx_FontResource_Destruct() {
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_FontResource_Destruct

// @f4 0x1421f85d0
namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_TimelineDef_Frame_Destruct {
// Empty stub: returns immediately without touching any state.
void Scaleform_ConstructorMov_Scaleform_GFx_TimelineDef_Frame_Destruct() {
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_TimelineDef_Frame_Destruct

// @f4 0x1421f85e0
namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_MovieDataDef_SceneInfo_Destruct {
// src: PC_PDB_2019 0x1421f85e0
class MemoryHeap {
public:
  virtual void VS0(); virtual void VS1(); virtual void VS2(); virtual void VS3(); virtual void VS4(); virtual void VS5();
  virtual void VS6(); virtual void VS7(); virtual void VS8(); virtual void VS9(); virtual void VS10(); virtual void VS11();
  virtual void Free(void* p);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ArrayDataBase_dtor_GFx_MovieDef(void* arr);
struct StrData { __int64 Size; long RefCount; };
struct SceneInfo { unsigned __int64 Name; unsigned __int64 Pad8; unsigned int Offset; unsigned int NumFrames; char Labels[16]; };
void Scaleform_ConstructorMov_Scaleform_GFx_MovieDataDef_SceneInfo_Destruct(SceneInfo* self)
{
  Scaleform_ArrayDataBase_dtor_GFx_MovieDef(self->Labels);
  StrData* d = (StrData*)(self->Name & ~3ULL);
  if (_InterlockedDecrement(&d->RefCount) == 0)
    Scaleform_Memory_pGlobalHeap->Free(d);
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_MovieDataDef_SceneInfo_Destruct

// @f4 0x1421f8730
namespace ns_Scaleform_ConstructorMov_DestructArray_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_u_int64 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x1421f8730
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template<class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    namespace GFx
    {
        class Resource
        {
        public:
            virtual ~Resource();
            void Release();
        };
    }

    namespace GFx {
    class MovieDefImpl : public GFx::Resource
    {
    };
    }

    template void ConstructorMov<Ptr<GFx::MovieDefImpl> >::DestructArray(Ptr<GFx::MovieDefImpl>* p, UPInt count);
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_u_int64

// @f4 0x1421f8780
namespace ns_Scaleform_ConstructorMov_Scaleform_String_DestructArray {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void vfn00();
    virtual void vfn08();
    virtual void vfn10();
    virtual void vfn18();
    virtual void vfn20();
    virtual void vfn28();
    virtual void vfn30();
    virtual void vfn38();
    virtual void vfn40();
    virtual void vfn48();
    virtual void vfn50();
    virtual void vfn58();
    virtual void Free(void* ptr);
};

} // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class String {
public:
    struct DataDesc {
        unsigned __int64 Size;
        volatile long RefCount;
        char Data[1];

        void Release() {
            if (_InterlockedDecrement(&RefCount) == 0) {
                Scaleform_Memory_pGlobalHeap->Free(this);
            }
        }
    };

    union {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };

    DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(3));
    }

    ~String() {
        GetData()->Release();
    }
};

template <class T>
class ConstructorMov {
public:
    static void DestructArray(T* p, unsigned __int64 count);
};

// src: PC_PDB_2019 0x1421f8780
template <>
void ConstructorMov<String>::DestructArray(String* p, unsigned __int64 count) {
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p) {
        p->~String();
    }
}

} // namespace Scaleform
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_String_DestructArray

// @f4 0x1421f87d0
namespace ns_Scaleform_GFx_MovieDefImpl_DoesDirectlyImport {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp, MovieDefImpl::DoesDirectlyImport
// src: PC_PDB_2019 0x1421f87d0
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

class Lock {
public:
    CRITICAL_SECTION cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker {
    public:
        Lock* pLock;
        inline Locker(Lock* plock) { pLock = plock; pLock->DoLock(); }
        inline ~Locker() { pLock->Unlock(); }
    };
};

namespace GFx {

class MovieDefImpl;

template<class T> class Ptr
{
public:
    T* pObject;
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template<class T, int Shift, class Policy> class ArrayLH
{
public:
    T*    Data;
    UPInt Size;
    UPInt Policy;
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i) const { return Data[i]; }
};

class ArrayDefaultPolicy {};

class MovieDefImpl
{
public:
    bool DoesDirectlyImport(const MovieDefImpl* import);

    class BindTaskData
    {
    public:
        char          Unused0[128];
        ArrayLH<Ptr<MovieDefImpl>, 264, ArrayDefaultPolicy> ImportSourceMovies;
        Lock          ImportSourceLock;
        char          Unused1[64];
    };
private:
    char                    pad0[56];
    Ptr<BindTaskData>       pBindData;
};

bool MovieDefImpl::DoesDirectlyImport(const MovieDefImpl* import)
{
    Lock::Locker loc(&pBindData->ImportSourceLock);

    for (UPInt i = 0; i < pBindData->ImportSourceMovies.GetSize(); i++)
    {
        MovieDefImpl* pdef = pBindData->ImportSourceMovies[i];
        if (pdef == import)
            return true;
    }
    return false;
}

}

}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_DoesDirectlyImport

// @f4 0x1421f8a50
namespace ns_Scaleform_GFx_GFxInitImportActions_Execute {
extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);
}

struct LockLocker {
    void* pCS;
    LockLocker(void* cs) : pCS(cs) { EnterCriticalSection(pCS); }
    ~LockLocker() { LeaveCriticalSection(pCS); }
};

struct Leaf {
    char pad00[0x1E8];
    int Count1E8; // +0x1E8
};

struct Mid2 {
    char pad00[0x40];
    Leaf* pLeaf; // +0x40
};

struct Mid1 {
    char pad00[0x18];
    Mid2* pMid2; // +0x18
};

struct Target {
    char pad00[0x38];
    Mid1* pMid1; // +0x38
};

struct Mgr {
    char pad00[0x80];
    Target** Data; // +0x80
    unsigned __int64 Size;   // +0x88
    unsigned __int64 pad90;
    char CritSec[0x28];      // +0x98

    Target* GetAt(unsigned int idx) {
        LockLocker lock(CritSec);
        if (idx >= Size) {
            return 0;
        }
        return Data[idx];
    }
};

struct Root {
    char pad00[0x38];
    Mgr* pMgr; // +0x38
};

struct Movie {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98();
    virtual void va0(); virtual void va8(); virtual void vb0(); virtual void vb8();
    virtual void vc0(); virtual void vc8(); virtual void vd0(); virtual void vd8();
    virtual void ve0(); virtual void ve8(); virtual void vf0(); virtual void vf8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
    virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158();
    virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
    virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198();
    virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8();
    virtual void v1c0(); virtual void v1c8(); virtual void v1d0(); virtual void v1d8();
    virtual void v1e0(); virtual void v1e8(); virtual void v1f0(); virtual void v1f8();
    virtual void v200(); virtual void v208();
    virtual Root* GetRoot(); // +0x210
    virtual void v218(); virtual void v220(); virtual void v228(); virtual void v230();
    virtual void v238(); virtual void v240(); virtual void v248(); virtual void v250();
    virtual void v258(); virtual void v260(); virtual void v268(); virtual void v270();
    virtual void v278(); virtual void v280(); virtual void v288(); virtual void v290();
    virtual void v298(); virtual void v2a0(); virtual void v2a8(); virtual void v2b0();
    virtual void v2b8(); virtual void v2c0(); virtual void v2c8(); virtual void v2d0();
    virtual void v2d8(); virtual void v2e0(); virtual void v2e8(); virtual void v2f0();
    virtual void v2f8(); virtual void v300(); virtual void v308(); virtual void v310();
    virtual void v318(); virtual void v320(); virtual void v328(); virtual void v330();
    virtual void v338(); virtual void v340(); virtual void v348(); virtual void v350();
    virtual void v358(); virtual void v360(); virtual void v368(); virtual void v370();
    virtual void v378(); virtual void v380(); virtual void v388(); virtual void v390();
    virtual void v398(); virtual void v3a0(); virtual void v3a8(); virtual void v3b0();
    virtual void OnTarget(Target* t); // +0x3b8
};

struct Action {
    void* pad00;
    unsigned int Idx; // +0x08

    void Execute(Movie* movie);
};

void Action::Execute(Movie* movie) {
    Root* root = movie->GetRoot();
    Target* t = root->pMgr->GetAt(Idx);
    if (t && t->pMid1->pMid2->pLeaf->Count1E8 > 0) {
        movie->OnTarget(t);
    }
}
}   // namespace ns_Scaleform_GFx_GFxInitImportActions_Execute

// @f4 0x1421f8b00
namespace ns_Scaleform_GFx_MovieBindProcess_Execute {
extern uint64_t Scaleform_GFx_MovieBindProcess_BindNextFrame(uint64_t);

void Scaleform_GFx_MovieBindProcess_Execute(uint64_t argument1)
{
  int value1;

  do {
    value1 = (int)Scaleform_GFx_MovieBindProcess_BindNextFrame((uint64_t)(argument1));
  } while (value1 == 1);
  return;
}
}   // namespace ns_Scaleform_GFx_MovieBindProcess_Execute

// @f4 0x1421f8b30
namespace ns_Scaleform_GFx_GFxInitImportActions_ExecuteInContext {
extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);
}

struct LockLocker {
    void* pCS;
    LockLocker(void* cs) : pCS(cs) { EnterCriticalSection(pCS); }
    ~LockLocker() { LeaveCriticalSection(pCS); }
};

struct Leaf {
    char pad00[0x1E8];
    int Count1E8; // +0x1E8
};

struct Mid2 {
    char pad00[0x40];
    Leaf* pLeaf; // +0x40
};

struct Mid1 {
    char pad00[0x18];
    Mid2* pMid2; // +0x18
};

struct Target {
    char pad00[0x38];
    Mid1* pMid1; // +0x38
};

struct Mgr {
    char pad00[0x80];
    Target** Data; // +0x80
    unsigned __int64 Size;   // +0x88
    unsigned __int64 pad90;
    char CritSec[0x28];      // +0x98

    Target* GetAt(unsigned int idx) {
        LockLocker lock(CritSec);
        if (idx >= Size) {
            return 0;
        }
        return Data[idx];
    }
};

struct Root {
    char pad00[0x38];
    Mgr* pMgr; // +0x38
};

struct Movie {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98();
    virtual void va0(); virtual void va8(); virtual void vb0(); virtual void vb8();
    virtual void vc0(); virtual void vc8(); virtual void vd0(); virtual void vd8();
    virtual void ve0(); virtual void ve8(); virtual void vf0(); virtual void vf8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
    virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158();
    virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
    virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198();
    virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8();
    virtual void v1c0(); virtual void v1c8(); virtual void v1d0(); virtual void v1d8();
    virtual void v1e0(); virtual void v1e8(); virtual void v1f0(); virtual void v1f8();
    virtual void v200(); virtual void v208();
    virtual Target* GetRoot(); // +0x210
    virtual void v218(); virtual void v220(); virtual void v228(); virtual void v230();
    virtual void v238(); virtual void v240(); virtual void v248(); virtual void v250();
    virtual void v258(); virtual void v260(); virtual void v268(); virtual void v270();
    virtual void v278(); virtual void v280(); virtual void v288(); virtual void v290();
    virtual void v298(); virtual void v2a0(); virtual void v2a8(); virtual void v2b0();
    virtual void v2b8(); virtual void v2c0(); virtual void v2c8(); virtual void v2d0();
    virtual void v2d8(); virtual void v2e0(); virtual void v2e8(); virtual void v2f0();
    virtual void v2f8(); virtual void v300(); virtual void v308(); virtual void v310();
    virtual void v318(); virtual void v320(); virtual void v328(); virtual void v330();
    virtual void v338(); virtual void v340(); virtual void v348(); virtual void v350();
    virtual void v358(); virtual void v360(); virtual void v368(); virtual void v370();
    virtual void v378(); virtual void v380(); virtual void v388(); virtual void v390();
    virtual void v398(); virtual void v3a0(); virtual void v3a8(); virtual void v3b0();
    virtual void OnTarget(Target* t); // +0x3b8
};

struct Action {
    void* pad00;
    unsigned int Idx; // +0x08

    void Execute(Movie* movie, Root* root, bool skipRoot);
};

void Action::Execute(Movie* movie, Root* root, bool skipRoot) {
    Target* t = root->pMgr->GetAt(Idx);
    if (t && t->pMid1->pMid2->pLeaf->Count1E8 > 0) {
        if (!skipRoot || t != movie->GetRoot()) {
            movie->OnTarget(t);
        }
    }
}
}   // namespace ns_Scaleform_GFx_GFxInitImportActions_ExecuteInContext

// @f4 0x1421f8bf0
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_ExportResource {
namespace Scaleform {
class String;
}
void Scaleform_GFx_MovieDataDef_LoadTaskData_ExportResource(uint8_t *self,uint8_t *a1,uint64_t a3,uint8_t *a4);
namespace Scaleform {
class String {
public:
    static unsigned __int64 BernsteinHashFunctionCIS(void const *, unsigned __int64, unsigned __int64);
};
}

void Scaleform_HashSetBase_Set_GFx_MovieDef_2(uint8_t *, uint8_t *, uint8_t *);
int64_t Scaleform_HashSetBase_findIndexCore_GFx_MovieDef_3(uint8_t *, uint8_t *, uint64_t);
void Scaleform_StringHashLH_SetCaseInsensitive_Scaleform_String_Scaleform_GFx_ResourceHandle(uint8_t *, uint8_t *, uint8_t *);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(uint8_t *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(uint8_t *);

void Scaleform_GFx_MovieDataDef_LoadTaskData_ExportResource(uint8_t *self,uint8_t *a1,uint64_t a3,uint8_t *a4)
{
    uint64_t _Var1;
    int64_t v2;
    struct { uint8_t *v; } w_v3;
    uint8_t *this_00;
    uint8_t *home_8;
    struct { uint64_t f0; int64_t f1; } m_s28;

    w_v3.v = (uint8_t *)0x0;
    if (*(int *)(self + 0xe4) < 2) {
        w_v3.v = self;
        EnterCriticalSection((uint8_t *)(self + 0x148));
    }
    this_00 = (uint8_t *)(self + 0x180);
    Scaleform_StringHashLH_SetCaseInsensitive_Scaleform_String_Scaleform_GFx_ResourceHandle(this_00,a1,a4);
    home_8 = a1;
    if (*(int64_t *)this_00 != 0) {
        _Var1 = Scaleform::String::BernsteinHashFunctionCIS((void const *)((uint8_t *)((int64_t)(*(uint64_t *)a1 & 0xfffffffffffffffc) + 0xc)), *(uint64_t *)(*(uint64_t *)a1 & 0xfffffffffffffffc) & 0x7fffffffffffffff, 0x1505);
        v2 = Scaleform_HashSetBase_findIndexCore_GFx_MovieDef_3 ((uint8_t *)this_00,(uint8_t *)&home_8, *(uint64_t *)(*(int64_t *)this_00 + 8) & _Var1);
        if (v2 >= 0) goto LAB;
    }
    this_00 = (uint8_t *)0x0;
    v2 = 0;
LAB:
    m_s28.f1 = *(int64_t *)this_00 + (v2 * 5 + 4) * 8;
    m_s28.f0 = a3;
    Scaleform_HashSetBase_Set_GFx_MovieDef_2 ((uint8_t *)(self + 0x188), (uint8_t *)(self + 0x188),(uint8_t *)&m_s28.f0);
    if (w_v3.v != (uint8_t *)0x0) {
        LeaveCriticalSection((uint8_t *)(w_v3.v + 0x148));
    }
    return;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_ExportResource

// @f4 0x1421f8cf0
namespace ns_Scaleform_Hash_Find_Scaleform_GFx_ResourceId {
// Scaleform::Hash<GFx::ResourceId, GFx::ResourceHandle, GFx::ResourceId::HashOp, ...>::Find(const ResourceId& key) const
// src: PC_PDB_2019 0x1421f8cf0
struct ResourceId_1421f8cf0
{
    unsigned int Id;
};

// GFx::ResourceId::HashOp
struct HashOp_1421f8cf0
{
    unsigned __int64 operator()(const ResourceId_1421f8cf0& id) const
    {
        unsigned __int64 v = id.Id;
        return (v >> 8) ^ v;
    }
};

struct Table
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
};

struct Hash_1421f8cf0;

struct ConstIterator
{
    const Hash_1421f8cf0* pHash;
    __int64 Index;
    ConstIterator(const Hash_1421f8cf0* h, __int64 i) : pHash(h), Index(i) {}
};

struct Hash_1421f8cf0
{
    Table* pTable;
    __int64 Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_ResourceId_u_int64(const ResourceId_1421f8cf0& key, unsigned __int64 hashValue) const; // HashSetBase::findIndexCore

    __int64 findIndex(const ResourceId_1421f8cf0& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = HashOp_1421f8cf0()(key) & pTable->SizeMask;
        return Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_ResourceId_u_int64(key, hashValue);
    }
    ConstIterator Scaleform_Hash_Find_Scaleform_GFx_ResourceId(const ResourceId_1421f8cf0& key) const;
};

ConstIterator Hash_1421f8cf0::Scaleform_Hash_Find_Scaleform_GFx_ResourceId(const ResourceId_1421f8cf0& key) const
{
    __int64 index;
    const Hash_1421f8cf0* owner = this;
    if (!pTable || (index = Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_ResourceId_u_int64(key, HashOp_1421f8cf0()(key) & pTable->SizeMask)) < 0) {
        owner = 0;
        index = 0;
    }
    return ConstIterator(owner, index);
}
}   // namespace ns_Scaleform_Hash_Find_Scaleform_GFx_ResourceId

// @f4 0x1421f8d50
namespace ns_Scaleform_StringHash_FindCaseInsensitive {
__int64 Scaleform_String_BernsteinHashFunctionCIS(__int64, __int64, int);
__int64 Scaleform_HashSetBase_findIndexCore_GFx_MovieDef(__int64, __int64, __int64);

__int64 Scaleform_StringHash_FindCaseInsensitive(__int64 obj, __int64 obj2, __int64 obj3)
{
    __int64 ptr;
    __int64 value2;
    __int64 value3;
    __int64 value = obj3;
    if (*(__int64*)obj != 0) {
        ptr = (*(__int64*)obj3 & -4) + 12;
        value2 = Scaleform_String_BernsteinHashFunctionCIS(ptr, *(__int64*)((char*)ptr - 0xc) & 9223372036854775807, 5381);
        value3 = Scaleform_HashSetBase_findIndexCore_GFx_MovieDef(obj, (__int64)&value, *(__int64*)((char*)*(__int64*)obj + 8) & value2);
        if (value3 >= 0) {
            *(__int64*)((char*)obj2 + 8) = value3;
            *(__int64*)obj2 = obj;
            return obj2;
        }
    }
    *(__int64*)obj2 = 0;
    *(__int64*)((char*)obj2 + 8) = 0;
    return obj2;
}
}   // namespace ns_Scaleform_StringHash_FindCaseInsensitive

// @f4 0x1421f8de0
namespace ns_Scaleform_StringHashLH_FindCaseInsensitive_GFx_MovieDef {
__int64 Scaleform_String_BernsteinHashFunctionCIS(__int64, __int64, int);
__int64 Scaleform_HashSetBase_findIndexCore_GFx_MovieDef_2(__int64, __int64, __int64);

__int64 Scaleform_StringHashLH_FindCaseInsensitive(__int64 obj, __int64 obj2, __int64 obj3)
{
    __int64 ptr;
    __int64 value2;
    __int64 value3;
    __int64 value = obj3;
    if (*(__int64*)obj != 0) {
        ptr = (*(__int64*)obj3 & -4) + 12;
        value2 = Scaleform_String_BernsteinHashFunctionCIS(ptr, *(__int64*)((char*)ptr - 0xc) & 9223372036854775807, 5381);
        value3 = Scaleform_HashSetBase_findIndexCore_GFx_MovieDef_2(obj, (__int64)&value, *(__int64*)((char*)*(__int64*)obj + 8) & value2);
        if (value3 >= 0) {
            *(__int64*)((char*)obj2 + 8) = value3;
            *(__int64*)obj2 = obj;
            return obj2;
        }
    }
    *(__int64*)obj2 = 0;
    *(__int64*)((char*)obj2 + 8) = 0;
    return obj2;
}
}   // namespace ns_Scaleform_StringHashLH_FindCaseInsensitive_GFx_MovieDef

// @f4 0x1421f8e70
namespace ns_Scaleform_StringHashLH_FindCaseInsensitive_GFx_MovieDef_2 {
// src: PC_PDB_2019 0x1421f8e70
// Scaleform StringHashLH<GFx::ResourceHandle>::FindCaseInsensitive: hashes the key case-insensitively and looks it
// up in the hash set; returns an iterator at the entry, or the end iterator when it is missing.

namespace Scaleform
{
class String
{
public:
    struct DataDesc
    {
        size_t GetSize() const { return Size & 0x7fffffffffffffffULL; }

        size_t Size;
        volatile int RefCount;
        char Data[1];
    };

    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }
    size_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }

    static size_t BernsteinHashFunctionCIS(const void* pdataIn, size_t size, size_t seed = 5381);

    struct NoCaseKey
    {
        NoCaseKey(const String& key) : pStr(&key) {}

        const String* pStr;
    };

    struct NoCaseHashFunctor
    {
    };

    size_t HeapTypeBits;
};

namespace GFx
{
class ResourceHandle
{
public:
    void* pResource;
};
}

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        size_t operator()(const K& data) const
        {
            return String::BernsteinHashFunctionCIS(data.pStr->ToCStr(), data.pStr->GetSize());
        }
    };

    String First;
    C Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;
    };

    struct Iterator
    {
        Iterator(const SelfType* h, intptr_t i) : pHash(h), Index(i) {}

        const SelfType* pHash;
        intptr_t Index;
    };

    template <class K>
    Iterator FindAlt(const K& key)
    {
        intptr_t index = findIndexAlt(key);
        if (index >= 0)
            return Iterator(this, index);
        return Iterator(0, 0);
    }

    template <class K>
    intptr_t findIndexAlt(const K& key) const
    {
        if (pTable == 0)
            return -1;
        size_t hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

private:
    template <class K>
    intptr_t findIndexCore(const K& key, size_t hashValue) const;

    TableType* pTable;
};

template <class U, int SID, class HashF, class HashNode, class Entry>
class StringHashLH
{
public:
    typedef HashSetBase<HashNode, typename HashNode::NodeHashF, typename HashNode::NodeAltHashF, AllocatorLH<U, SID>,
                        Entry>
        Container;

    typename Container::Iterator FindCaseInsensitive(const String& key);

    Container mHash;
};

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> ResourceHashNode;
typedef HashsetCachedNodeEntry<ResourceHashNode, ResourceHashNode::NodeHashF> ResourceHashEntry;
typedef StringHashLH<GFx::ResourceHandle, 2, String::NoCaseHashFunctor, ResourceHashNode,
                     ResourceHashEntry>
    ResourceStringHash;

template <>
ResourceStringHash::Container::Iterator ResourceStringHash::FindCaseInsensitive(const String& key)
{
    String::NoCaseKey ikey(key);
    return mHash.FindAlt(ikey);
}
}
}   // namespace ns_Scaleform_StringHashLH_FindCaseInsensitive_GFx_MovieDef_2

// @f4 0x1421fb050
namespace ns_Scaleform_GFx_MovieDefImpl_GetNameOfExportedResource {
extern "C" {
extern void (__stdcall* imp_EnterCriticalSection)(void* criticalSection);
extern void (__stdcall* imp_LeaveCriticalSection)(void* criticalSection);
}

namespace Scaleform { namespace GFx { struct ResourceId; struct ExportTable; } }
int64_t Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_ResourceId(const Scaleform::GFx::ExportTable* exportsByResourceId, const Scaleform::GFx::ResourceId& rid);

namespace Scaleform {

struct String {
    void* pData;
};

namespace GFx {

struct ResourceId {
    uint32_t Id;

    ResourceId(const ResourceId& other) : Id(other.Id) {}
};

struct ExportEntry {
    int64_t nextInChain;
    String name;
    ResourceId id;
    uint32_t hashValue;
    uint64_t reserved;
};

struct ExportTable {
    ExportEntry* pTable;
};


struct ResourceLock {
    uint8_t criticalSection[0x28];
};

struct LoadTaskData {
    uint8_t unknown00[0xe4];
    int32_t loadState;
    uint8_t unknownE8[0x60];
    ResourceLock resourceLock;     // 0x148
    uint8_t unknown170[0x18];
    ExportTable exportsByResourceId; // 0x188

    const String* GetNameOfExportedResource(const ResourceId& rid) const
    {
        int64_t index = Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_ResourceId(&exportsByResourceId, rid);
        if (index >= 0) {
            ExportEntry* entry = &exportsByResourceId.pTable[index + 1];
            if (entry) {
                return &entry->name;
            }
        }
        return 0;
    }
};

struct ResourceLocker {
    LoadTaskData* pLockedData;

    void Enter(LoadTaskData* data)
    {
        pLockedData = 0;
        if (data->loadState < 2) {
            pLockedData = data;
            imp_EnterCriticalSection(&data->resourceLock);
        }
    }

    void Leave()
    {
        if (pLockedData) {
            imp_LeaveCriticalSection(&pLockedData->resourceLock);
        }
    }
};

struct MovieDataDef {
    uint8_t unknown00[0x40];
    LoadTaskData* pData;
};

struct MovieDefBindStates {
    uint8_t unknown00[0x18];
    MovieDataDef* pDataDef;
};

struct MovieDefImpl {
    uint8_t unknown00[0x38];
    MovieDefBindStates* pBindData;

    const String* GetNameOfExportedResource(ResourceId rid) const;
};

// src: PC_PDB_2019 0x1421fb050
const String* MovieDefImpl::GetNameOfExportedResource(ResourceId rid) const
{
    ResourceLocker locker;
    locker.Enter(pBindData->pDataDef->pData);
    const String* name = pBindData->pDataDef->pData->GetNameOfExportedResource(rid);
    locker.Leave();
    return name;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetNameOfExportedResource

// @f4 0x1421fb120
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetPlaylist {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* criticalSection);

namespace Scaleform {

class Lock
{
public:
    void DoLock() { EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(cs)); }
    void Unlock() { LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(cs)); }

    uint64_t cs[5];

    class Locker
    {
    public:
        Lock* pLock;
        Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
    };
};

namespace GFx {

class ExecuteTag;

namespace TimelineDef {
struct Frame
{
    ExecuteTag** pTagPtrList;
    unsigned int TagCount;

    Frame(const Frame& other) : pTagPtrList(other.pTagPtrList), TagCount(other.TagCount) {}
};
}

namespace MovieDataDef {

enum MovieLoadState
{
    LS_Uninitialized,
    LS_LoadingFrames,
    LS_LoadFinished,
    LS_LoadCanceled,
    LS_LoadError
};

class LoadTaskData
{
public:
    TimelineDef::Frame const GetPlaylist(int frameNumber) const;

    uint8_t baseAndHeader[0xe4];
    MovieLoadState LoadState;
    uint8_t loadingFields[0x190 - 0xe8];
    mutable Lock PlaylistLock;
    TimelineDef::Frame* PlaylistData;
    uint64_t PlaylistSize;
    uint64_t PlaylistPolicy;
};

// src: PC_PDB_2019 0x1421fb120
TimelineDef::Frame const LoadTaskData::GetPlaylist(int frameNumber) const
{
    if (LoadState >= LS_LoadFinished)
        return PlaylistData[frameNumber];
    Lock::Locker guard(&PlaylistLock);
    return PlaylistData[frameNumber];
}

}
}
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetPlaylist

// @f4 0x1421fb1c0
namespace ns_Scaleform_GFx_MovieDataDef_GetPlaylist {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void Scaleform_GFx_MovieDataDef_LoadTaskData_GetPlaylist(void*, void*);

void* Scaleform_GFx_MovieDataDef_GetPlaylist(Object* apArg1, void* apArg2)
{
    Scaleform_GFx_MovieDataDef_LoadTaskData_GetPlaylist(apArg1->m40, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetPlaylist

// @f4 0x1421fb2c0
namespace ns_Scaleform_GFx_CharacterDef_GetRectBoundsLocal {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* Scaleform_GFx_CharacterDef_GetRectBoundsLocal(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_CharacterDef_GetRectBoundsLocal

// @f4 0x1421fb2d0
namespace ns_Scaleform_GFx_LoadStates_GetRelativePath {
namespace Scaleform {

class String {
public:
    void* pData;
};

namespace GFx {

class LoadStates {
public:
    const String& GetRelativePath() const;   // src: PC_PDB_2019 0x1421fb2d0
private:
    char reserved[0x68];
    String RelativePath;
};

const String& LoadStates::GetRelativePath() const {
    return RelativePath;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_LoadStates_GetRelativePath

// @f4 0x1421fb5e0
namespace ns_Scaleform_GFx_MovieDataDef_GetResourceHeap {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};


void* Scaleform_GFx_MovieDataDef_GetResourceHeap(Object* apArg1)
{
    return apArg1->m20->m38;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetResourceHeap

// @f4 0x1421fb5f0
namespace ns_Scaleform_GFx_ResourceReport_GetResourceHeap {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_ResourceReport_GetResourceHeap();
};

int BGSActionData::Scaleform_GFx_ResourceReport_GetResourceHeap() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_ResourceReport_GetResourceHeap

// @f4 0x1421fb600
namespace ns_Scaleform_GFx_MovieDataDef_GetResourceName {
// addr: 0x1421fb600
// src: reasoned from disassembly and shared symbol map

namespace Scaleform {

    const char* GetShortFilename(const char* name);

    union DataDescUnion {
        void* pData;
        unsigned __int64 HeapTypeBits;
    };

    struct DataDesc {
        char pad[0xc];
        char Data[1];
    };

    class String final {
    public:
        String(const char* text);

        inline DataDesc* GetData() const
        {
            DataDescUnion u;
            u.pData = pData;
            u.HeapTypeBits = (u.HeapTypeBits & ~(unsigned __int64)3);
            return (DataDesc*)u.pData;
        }

        const char* ToCStr() const { return GetData()->Data; }

        void* pData;
    };

    namespace GFx {

        struct LoadTaskData {
            const char* GetFileURL() const { return FileURL.ToCStr(); }

            char pad[0x48];
            String FileURL;
        };

        class MovieDataDef {
        public:
            virtual String Scaleform_GFx_MovieDataDef_GetResourceName() const;
            const char* GetFileURL() const { return pData->GetFileURL(); }

            char pad[0x18];
            LoadTaskData* pData;
        };

        String MovieDataDef::Scaleform_GFx_MovieDataDef_GetResourceName() const
        {
            return String(GetShortFilename(GetFileURL()));
        }

    }

}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetResourceName

// @f4 0x1421fb640
namespace ns_Scaleform_GFx_ResourceReport_GetResourceName {
void Scaleform_String_ctor_void(void*, void*);

void* Scaleform_GFx_ResourceReport_GetResourceName(void* apArg1, void* apArg2)
{
    Scaleform_String_ctor_void(apArg2, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_ResourceReport_GetResourceName

// @f4 0x1421fb660
namespace ns_Scaleform_GFx_MovieDataDef_GetResourceReport {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};


void* Scaleform_GFx_MovieDataDef_GetResourceReport(Object* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m20;
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetResourceReport

// @f4 0x1421fb670
namespace ns_Scaleform_GFx_MovieDataDef_GetResourceTypeCode {
namespace Scaleform { namespace GFx {
class MovieDefImpl { public: virtual unsigned int GetResourceTypeCode() const; };
// src: PC_PDB_2019 0x1421fb670
unsigned int MovieDefImpl::GetResourceTypeCode() const { return 0x8000; }
} }
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetResourceTypeCode

// @f4 0x1421fb680
namespace ns_Scaleform_GFx_MovieDefImpl_GetResourceTypeCode {
namespace Scaleform { namespace GFx {
class MovieDefImpl { public: virtual unsigned int GetResourceTypeCode() const; };
// src: PC_PDB_2019 0x1421fb680
unsigned int MovieDefImpl::GetResourceTypeCode() const { return 0x300; }
} }
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetResourceTypeCode

// @f4 0x1421fb690
namespace ns_Scaleform_GFx_Resource_GetResourceUse {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual unsigned char vf2();
};


int Scaleform_GFx_Resource_GetResourceUse(Object* apArg1)
{
    return apArg1->vf2();
}
}   // namespace ns_Scaleform_GFx_Resource_GetResourceUse

// @f4 0x1421fb6b0
namespace ns_Scaleform_GFx_MovieDataDef_GetSWFFlags {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x78];
    int m78; // +0x78
};


int Scaleform_GFx_MovieDataDef_GetSWFFlags(Object* apArg1)
{
    return apArg1->m40->m78;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetSWFFlags

// @f4 0x1421fb6c0
namespace ns_Scaleform_GFx_MovieDefImpl_GetSWFFlags {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
};


void Scaleform_GFx_MovieDefImpl_GetSWFFlags(Object* apArg1)
{
    apArg1->m38->m18->vf17();
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetSWFFlags

// @f4 0x1421fb6e0
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetScene_GFx_MovieDef {
struct Entry
{
    uint8_t unknown000[0x38];
};

struct ArrayData
{
    Entry* entries;
    uint64_t count;
};

struct Object
{
    uint8_t unknown000[0x200];
    ArrayData* data;
};

Entry* Scaleform_GFx_MovieDataDef_LoadTaskData_GetScene_GFx_MovieDef(Object* object, uint64_t index)
{
    ArrayData* data = object->data;
    if (data != NULL && index < data->count)
        return data->entries + index;
    return NULL;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetScene_GFx_MovieDef

// @f4 0x1421fb700
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetScene_GFx_MovieDef_2 {
struct Entry
{
    uint8_t unknown000[0x38];
};

struct ArrayData
{
    Entry* entries;
    uint64_t count;
};

struct Object
{
    uint8_t unknown000[0x200];
    ArrayData* data;
};

Entry* Scaleform_GFx_MovieDataDef_LoadTaskData_GetScene_GFx_MovieDef_2(Object* object, uint64_t index)
{
    ArrayData* data = object->data;
    if (data != NULL && index < data->count)
        return data->entries + index;
    return NULL;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetScene_GFx_MovieDef_2

// @f4 0x1421fb720
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetScenes_GFx_MovieDef {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x200];
    Object2* m200; // +0x200
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
};


void* Scaleform_GFx_MovieDataDef_LoadTaskData_GetScenes_GFx_MovieDef(Object* apArg1, Object3* apArg2)
{
    if (apArg1->m200 != 0)
    {
        apArg2->m0 = apArg1->m200->m8;
        return apArg1->m200->m0;
    }
    apArg2->m0 = 0;
    return 0;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetScenes_GFx_MovieDef

// @f4 0x1421fb750
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetScenes_GFx_MovieDef_2 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x200];
    Object2* m200; // +0x200
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
};


void* Scaleform_GFx_MovieDataDef_LoadTaskData_GetScenes_GFx_MovieDef_2(Object* apArg1, Object3* apArg2)
{
    if (apArg1->m200 != 0)
    {
        apArg2->m0 = apArg1->m200->m8;
        return apArg1->m200->m0;
    }
    apArg2->m0 = 0;
    return 0;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetScenes_GFx_MovieDef_2

// @f4 0x1421fb8f0
namespace ns_Scaleform_GFx_MovieDefImpl_GetStateBagImpl {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

class StateBag
{
public:
    uint8_t unknown000[0x10];
};

class StateBagBase
{
public:
    uint8_t unknown000[0x10];
};

class StateBagImpl : public StateBagBase, public StateBag
{
};

class MovieDef
{
public:
    uint8_t unknown000[8];
};

class MovieDefImpl : public MovieDef
{
public:
    StateBagImpl* pStateBag;
};

}
}

Scaleform::GFx::StateBag* Scaleform_GFx_MovieDefImpl_GetStateBagImpl(const Scaleform::GFx::MovieDefImpl* object)
{
    Scaleform::GFx::StateBagImpl* stateBag = object->pStateBag;
    if (stateBag != NULL)
        return stateBag;
    return NULL;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetStateBagImpl

// @f4 0x1421fb900
namespace ns_Scaleform_GFx_MovieDataDef_GetStats {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_MovieDataDef_GetStats() {
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetStats

// @f4 0x1421fb910
namespace ns_Scaleform_GFx_ResourceReport_GetStats {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_ResourceReport_GetStats() {
}
}   // namespace ns_Scaleform_GFx_ResourceReport_GetStats

// @f4 0x1421fb920
namespace ns_Scaleform_GFx_ConstShapeNoStyles_GetStrokeStyle {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_ConstShapeNoStyles_GetStrokeStyle() {
}
}   // namespace ns_Scaleform_GFx_ConstShapeNoStyles_GetStrokeStyle

// @f4 0x1421fb930
namespace ns_Scaleform_GFx_ConstShapeNoStyles_GetStrokeStyleCount {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_ConstShapeNoStyles_GetStrokeStyleCount();
};

int BGSActionData::Scaleform_GFx_ConstShapeNoStyles_GetStrokeStyleCount() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_ConstShapeNoStyles_GetStrokeStyleCount

// @f4 0x1421fb940
namespace ns_Scaleform_GFx_MovieDataDef_GetType {
int Scaleform_GFx_MovieDataDef_GetType()
{
    return 2;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetType

// @f4 0x1421fb950
namespace ns_Scaleform_GFx_CharacterDef_GetVersion {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_CharacterDef_GetVersion();
};

int BGSActionData::Scaleform_GFx_CharacterDef_GetVersion() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_CharacterDef_GetVersion

// @f4 0x1421fb960
namespace ns_Scaleform_GFx_MovieDataDef_GetVersion {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x54];
    int m54; // +0x54
};


int Scaleform_GFx_MovieDataDef_GetVersion(Object* apArg1)
{
    return apArg1->m40->m54;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetVersion

// @f4 0x1421fb970
namespace ns_Scaleform_GFx_MovieDefImpl_GetVersion {
struct Inner
{
    void** vtable;
};

struct Middle
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Inner* inner;
};

struct Outer
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Middle* middle;
};

void Scaleform_GFx_MovieDefImpl_GetVersion(Outer* outer)
{
    Inner* inner = outer->middle->inner;
    ((void (*)(Inner*))inner->vtable[9])(inner);
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetVersion

// @f4 0x1421fb980
namespace ns_Scaleform_GFx_MovieDataDef_GetWidth {
extern float real_3d4ccccd;

struct Inner
{
    char pad00[0x60];
    float minValue;
    char pad64[4];
    float maxValue;
};

struct Object
{
    char pad00[0x40];
    Inner* inner;
};

float Scaleform_GFx_MovieDataDef_GetWidth(Object* object)
{
    Inner* inner = object->inner;
    return ceilf((inner->maxValue - inner->minValue) * real_3d4ccccd);
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetWidth

// @f4 0x1421fb9a0
namespace ns_Scaleform_GFx_MovieDefImpl_GetWidth {
struct Inner
{
    char pad00[0x60];
    float low;
    char pad64[4];
    float high;
};

struct Mid
{
    char pad00[0x40];
    Inner* inner;
};

struct MidHolder
{
    char pad00[0x18];
    Mid* mid;
};

struct Outer
{
    char pad00[0x38];
    MidHolder* holder;
};

extern float real_3d4ccccd;

float Scaleform_GFx_MovieDefImpl_GetWidth(Outer* outer)
{
    Inner* inner = outer->holder->mid->inner;
    float span = inner->high - inner->low;
    return ceilf(span * real_3d4ccccd);
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetWidth

// @f4 0x1421fb9d0
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_HasInitActions {
struct Object;

struct Object
{
    uint8_t pad0[0x1e8];
    int m1e8; // +0x1e8
};


bool Scaleform_GFx_MovieDataDef_LoadTaskData_HasInitActions(Object* apArg1)
{
    return (apArg1->m1e8 > 0);
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_HasInitActions

// @f4 0x1421fb9e0
namespace ns_Scaleform_GFx_MovieDataDef_HasInitActions {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x1e8];
    int m1e8; // +0x1e8
};


bool Scaleform_GFx_MovieDataDef_HasInitActions(Object* apArg1)
{
    return (apArg1->m40->m1e8 > 0);
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_HasInitActions

// @f4 0x1421fb9f0
namespace ns_Scaleform_GFx_MovieImpl_Init {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
};


void Scaleform_GFx_MovieImpl_Init(Object* apArg1)
{
    apArg1->m18->vf17();
}
}   // namespace ns_Scaleform_GFx_MovieImpl_Init

// @f4 0x1421fba00
namespace ns_Scaleform_GFx_ButtonDef_InitEmptyButtonDef {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_ButtonDef_InitEmptyButtonDef() {
}
}   // namespace ns_Scaleform_GFx_ButtonDef_InitEmptyButtonDef

// @f4 0x1421fba10
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_InitEmptyMovieDef {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void Scaleform_ArrayData_Resize_GFx_MovieDef(uint64_t, uint64_t);
extern void Scaleform_GFx_MovieDataDef_LoadTaskData_UpdateLoadState(uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_MovieDataDef_LoadTaskData_InitEmptyMovieDef(int64_t argument1)
{
  EnterCriticalSection((void *)(argument1 + 400));
  Scaleform_ArrayData_Resize_GFx_MovieDef((uint64_t)(argument1 + 0x1b8), (uint64_t)(*(uint32_t *)(argument1 + 0x74)));
  Scaleform_ArrayData_Resize_GFx_MovieDef((uint64_t)(argument1 + 0x1d0), (uint64_t)(*(uint32_t *)(argument1 + 0x74)));
  *(uint32_t *)(argument1 + 0x1e8) = 0;
  LeaveCriticalSection((void *)(argument1 + 400));
  Scaleform_GFx_MovieDataDef_LoadTaskData_UpdateLoadState((uint64_t)(argument1), (uint64_t)(*(uint32_t *)(argument1 + 0x74)), (uint64_t)(2));
  return;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_InitEmptyMovieDef

// @f4 0x1421fbf40
namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_KeyEquals {
// src: PDB 1.10.155

namespace Scaleform {
namespace GFx {

class GFxResourceKey
{
public:
    void* pKeyInterface;
    void* pKeyData;
};

// A string handle whose payload sits at +0xc behind two tag bits.
class String
{
public:
    const char* ToCStr() const
    {
        return (const char*)(((uintptr_t)pData & ~(uintptr_t)3) + 0xc);
    }

    const void* pData;
};

struct FileKey
{
    void* pUnk00;      // +0x00
    void* pUnk08;      // +0x08
    String Filename;   // +0x10
    uint64_t fileSize; // +0x18
    uint64_t unk20;    // +0x20
    uint64_t modTime;  // +0x28
};

class GFxMovieDataDefFileKeyInterface
{
public:
    bool KeyEquals(const FileKey* pkey, const GFxResourceKey& key) const;
};

bool GFxMovieDataDefFileKeyInterface::KeyEquals(const FileKey* pkey, const GFxResourceKey& key) const
{
    if (this != key.pKeyInterface)
        return false;
    const FileKey* pother = (const FileKey*)key.pKeyData;
    return pkey->fileSize == pother->fileSize &&
           pkey->modTime == pother->modTime &&
           pkey->unk20 == pother->unk20 &&
           strcmp(pkey->Filename.ToCStr(), pother->Filename.ToCStr()) == 0;
}

}
}
}   // namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_KeyEquals

// @f4 0x1421fbfb0
namespace ns_Scaleform_GFx_GFxMovieDefImplKeyInterface_KeyEquals {
struct Node {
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
};

struct Object {
    void* key;
    Node* node;
};

static inline bool InnerEqual(const Node* a, const Node* b)
{
    return a->unk10 == b->unk10
        && a->unk18 == b->unk18
        && a->unk20 == b->unk20
        && a->unk30 == b->unk30
        && a->unk38 == b->unk38
        && a->unk40 == b->unk40
        && a->unk48 == b->unk48;
}

bool Scaleform_GFx_GFxMovieDefImplKeyInterface_KeyEquals(void* key, Node* other, Object* pair)
{
    if (key != pair->key)
        return false;

    Node* node = pair->node;
    return other->unk10 == node->unk10
        && InnerEqual((Node*)other->unk18, (Node*)node->unk18);
}
}   // namespace ns_Scaleform_GFx_GFxMovieDefImplKeyInterface_KeyEquals

// @f4 0x1421fd020
namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_MovieDef_5 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
class MovieDefImpl;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421fd020
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_MovieDef_5

// @f4 0x1421fd0c0
namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_MovieDef_6 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
class MovieDefImpl;
}
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421fd0c0
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, AllocatorLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_MovieDef_6

// @f4 0x1421fd160
namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_MovieDef_7 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { class String { char pad[8]; }; }
namespace Scaleform {

// src: PC_PDB_2019 0x1421fd160
template void ArrayDataBase<String, AllocatorGH<String, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_MovieDef_7

// @f4 0x1421fd200
namespace ns_Scaleform_AutoPtr_Reset_GFx_MovieDef {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_ConstructorMov_DestructArray_Scaleform_GFx_MovieDataDef_SceneInfo_u_int64(uint64_t, uint64_t);

void Scaleform_AutoPtr_Reset_GFx_MovieDef(int64_t *argument1,uint64_t *argument2,char argument3)
{
  uint64_t *value1;

  value1 = (uint64_t *)*argument1;
  if (value1 != argument2) {
    if ((value1 != (uint64_t *)0x0) && ((char)argument1[1] != '\0')) {
      *(uint8_t *)(argument1 + 1) = 0;
      Scaleform_ConstructorMov_DestructArray_Scaleform_GFx_MovieDataDef_SceneInfo_u_int64((uint64_t)(*value1), (uint64_t)(value1[1]));
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(*value1));
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value1));
    }
    *argument1 = (int64_t)argument2;
  }
  if ((argument2 == (uint64_t *)0x0) || (argument3 == '\0')) {
    *(uint8_t *)(argument1 + 1) = 0;
  }
  else {
    *(uint8_t *)(argument1 + 1) = 1;
  }
  return;
}
}   // namespace ns_Scaleform_AutoPtr_Reset_GFx_MovieDef

// @f4 0x1421fd2a0
namespace ns_Scaleform_ArrayData_Resize_GFx_MovieDef {
namespace Scaleform
{
namespace GFx
{
namespace TimelineDef
{
struct Frame
{
    void* pTagPtrList;
    unsigned int TagCount;
};
}
}

template <class T, int N>
struct AllocatorLH
{
};

struct ArrayDefaultPolicy
{
};

template <class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, class A, class P>
struct ArrayData : ArrayDataBase<T, A, P>
{
    void Resize(unsigned __int64 newSize);
};
}

// src: PC_PDB_2019 0x1421fd2a0
void Scaleform::ArrayData<Scaleform::GFx::TimelineDef::Frame, Scaleform::AllocatorLH<Scaleform::GFx::TimelineDef::Frame, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64 newSize)
{
    unsigned __int64 oldSize = this->Size;
    if (newSize < oldSize)
    {
        if (newSize < (this->Capacity >> 1))
        {
            this->Reserve(this, newSize);
        }
    }
    else if (newSize > this->Capacity)
    {
        this->Reserve(this, newSize + (newSize >> 2));
    }
    this->Size = newSize;
    if (newSize > oldSize)
    {
        Scaleform::GFx::TimelineDef::Frame* frame = this->Data + oldSize;
        unsigned __int64 count = newSize - oldSize;
        if (count != 0)
        {
            do
            {
                if (frame)
                {
                    frame->pTagPtrList = 0;
                    frame->TagCount = 0;
                }
                ++frame;
                --count;
            } while (count != 0);
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_GFx_MovieDef

// @f4 0x1421fd330
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void Scaleform_ArrayDataBase_Reserve_GFx_MovieDef(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_GFx_MovieDef(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_GFx_MovieDef(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef

// @f4 0x1421fd390
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_2 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void Scaleform_ArrayDataBase_Reserve_GFx_MovieDef_2(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_GFx_MovieDef_2(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_GFx_MovieDef_2(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_2

// @f4 0x1421fd3f0
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_3 {
namespace Scaleform {

typedef size_t UPInt;

template <class T> class ConstructorMov {
public:
    static void DestructArray(T* p, UPInt count);
};

template <class T, int SID> struct AllocatorLH : ConstructorMov<T> {};

struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity; // +0x00
};

namespace GFx {
class MovieDataDef {
public:
    struct SceneInfo {
        void* Name;        // +0x00
        uint32_t Offset;   // +0x08
        uint32_t NumFrames; // +0x0C
        void* Labels;      // +0x10
        UPInt LabelCount;  // +0x18
        UPInt LabelPolicy; // +0x20
        void* unk28;       // +0x28
        void* unk30;       // +0x30
    };
};
} // namespace GFx

template <class T, class Allocator, class SizePolicy> struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;           // +0x00
    UPInt Size;        // +0x08
    SizePolicy Policy; // +0x10
};

// Changes the element count without constructing new elements: destroys the cut-off tail (shrinking the buffer when it
// drops below half its capacity) or grows the capacity by a quarter beyond the new size.
template <>
void ArrayDataBase<GFx::MovieDataDef::SceneInfo, AllocatorLH<GFx::MovieDataDef::SceneInfo, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(
    const void* pheapAddr, UPInt newSize) // src: PC_PDB_2019 0x1421fd3f0
{
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        AllocatorLH<GFx::MovieDataDef::SceneInfo, 2>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1)) {
            Reserve(pheapAddr, newSize);
        }
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_3

// @f4 0x1421fd490
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_4 {
namespace Scaleform
{
namespace GFx
{
class Resource
{
public:
    __declspec(nothrow) void Release();
};

class MovieDefImpl : public Resource {};
}

template <class T>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

private:
    T* pObject;
};

template <class T, int Stat>
struct AllocatorGH
{
    static void DestructArray(T* first, size_t count)
    {
        uintptr_t last = reinterpret_cast<uintptr_t>(first) + (count - 1) * sizeof(T);
        for (; count; last -= sizeof(T), --count)
            reinterpret_cast<T*>(last)->~T();
    }
};

struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    __declspec(nothrow) void Reserve(const void* pheapAddr, size_t capacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

typedef Ptr<GFx::MovieDefImpl> MovieDefPtr;

// src: PC_PDB_2019 0x1421fd490
template <>
void ArrayDataBase<MovieDefPtr, AllocatorGH<MovieDefPtr, 2>, ArrayDefaultPolicy>::
    ResizeNoConstruct(const void* pheapAddr, size_t newSize)
{
    if (newSize < Size)
    {
        AllocatorGH<MovieDefPtr, 2>::DestructArray(Data + newSize, Size - newSize);
        if (newSize < Policy.Capacity / 2)
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize / 4 + newSize);
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_4

// @f4 0x1421fd540
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_5 {
namespace Scaleform
{
	typedef unsigned __int64 UPInt;

	struct ArrayDefaultPolicy
	{
		UPInt GetCapacity() const { return Capacity; }

		UPInt Capacity;
	};

	template <class T, int SID>
	struct AllocatorGH
	{
		static void DestructArray(T* prange, UPInt count)
		{
			prange += count - 1;
			for (UPInt i = 0; i < count; ++i, --prange)
			{
				prange->~T();
			}
		}
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase
	{
		typedef T ValueType;

		void Reserve(const void* pheapAddr, UPInt newCapacity);

		void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

		ValueType* Data;
		UPInt Size;
		SizePolicy Policy;
	};

	namespace GFx
	{
		class Resource
		{
		public:
			void Release();
		};

		class MovieDefImpl : public Resource
		{
		};
	}

	template <class C>
	class Ptr
	{
	public:
		~Ptr()
		{
			if (pObject)
			{
				pObject->Release();
			}
		}

		C* pObject;
	};
}

// src: PC_PDB_2019 0x1421fd540
template <class T, class Allocator, class SizePolicy>
void Scaleform::ArrayDataBase<T, Allocator, SizePolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
	UPInt oldSize = Size;
	if (newSize < oldSize)
	{
		Allocator::DestructArray(Data + newSize, oldSize - newSize);
		if (newSize < (Policy.GetCapacity() >> 1))
		{
			Reserve(pheapAddr, newSize);
		}
	}
	else if (newSize > Policy.GetCapacity())
	{
		Reserve(pheapAddr, newSize + (newSize >> 2));
	}
	Size = newSize;
}

template void Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_5

// @f4 0x1421fd5f0
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_6 {
namespace Scaleform
{
namespace GFx
{
class Resource
{
public:
    __declspec(nothrow) void Release();
};

class MovieDefImpl : public Resource {};
}

template <class T>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

private:
    T* pObject;
};

template <class T, int Stat>
struct AllocatorLH
{
    static void DestructArray(T* first, size_t count)
    {
        uintptr_t last = reinterpret_cast<uintptr_t>(first) + (count - 1) * sizeof(T);
        for (; count; last -= sizeof(T), --count)
            reinterpret_cast<T*>(last)->~T();
    }
};

struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    __declspec(nothrow) void Reserve(const void* pheapAddr, size_t capacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

typedef Ptr<GFx::MovieDefImpl> MovieDefPtr;

// src: PC_PDB_2019 0x1421fd5f0
template <>
void ArrayDataBase<MovieDefPtr, AllocatorLH<MovieDefPtr, 264>, ArrayDefaultPolicy>::
    ResizeNoConstruct(const void* pheapAddr, size_t newSize)
{
    if (newSize < Size)
    {
        AllocatorLH<MovieDefPtr, 264>::DestructArray(Data + newSize, Size - newSize);
        if (newSize < Policy.Capacity / 2)
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize / 4 + newSize);
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_6

// @f4 0x1421fd6a0
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_7 {
// src: PC_PDB_2019 0x1421fd6a0 (function name, parameter names)
// src: PDB 1.10.155 (class templates, structs, members and layout of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap, the virtual Free slot; the earlier slots are the heap's own)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t id, void* sysAlloc) = 0;
        virtual void DestroyArena(size_t id) = 0;
        virtual bool ArenaIsEmpty(size_t id) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
        virtual void SetLimitHandler(void* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const void* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const void* info) = 0;
        virtual void* Realloc(void* p, size_t newSize) = 0;
        virtual void Free(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (the atomic operation templates, written after the Scaleform GFx 4.3 source)
    struct AtomicOpsRawBase
    {
    };

    struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
    {
        typedef long T;
        static long ExchangeAdd_NoSync(volatile long* p, long val) { return _InterlockedExchangeAdd(p, val); }
    };

    template <class Impl>
    struct AtomicOpsRaw_DefImpl : public Impl
    {
    };

    template <int Width>
    struct AtomicOpsRaw
    {
    };

    template <>
    struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };

    template <class Elem>
    class AtomicOps
    {
        typedef AtomicOpsRaw<sizeof(Elem)> Ops;
        typedef typename Ops::T T;
        typedef volatile typename Ops::T* PT;
        union C2T_union
        {
            Elem c;
            T t;
        };

    public:
        static Elem ExchangeAdd_NoSync(volatile Elem* p, Elem val)
        {
            C2T_union u;
            u.c = val;
            u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
            return u.c;
        }
    };

    // src: PDB 1.10.155 (class String, DataDesc with RefCount, GetData, destructor)
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile long RefCount;
            char Data[1];

            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }
        };

        String(const String& src) : HeapTypeBits(src.HeapTypeBits) { AtomicOps<long>::ExchangeAdd_NoSync(&GetData()->RefCount, 1); }
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }

        size_t HeapTypeBits;
    };

    // src: PDB 1.10.155 (struct, the array policy: the capacity member)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}
        size_t GetMinCapacity() const { return 0; }
        size_t GetGranularity() const { return 4; }
        bool NeverShrinking() const { return 0; }
        size_t GetCapacity() const { return Capacity; }
        void SetCapacity(size_t c) { Capacity = c; }

    private:
        size_t Capacity;
    };

    // src: PDB 1.10.155 (struct, the allocation info passed to the heap: the statistics id)
    struct AllocInfo
    {
        AllocInfo() : StatId(0) {}
        AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId) {}
        AllocInfo(const AllocInfo& src) : StatId(src.StatId) {}

        unsigned StatId;
    };

    // The library's Memory class wraps the global heap; its pointer has no name in the shared map.
    class Memory
    {
    public:
        static void* Alloc(size_t size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
        static void* Realloc(void* p, size_t newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    // src: PDB 1.10.155 (allocator class template, the global-heap array allocator)
    template <int id>
    class AllocatorBaseGH
    {
    public:
        static void* Alloc(const void*, size_t size, const char*, unsigned) { return Memory::Alloc(size, AllocInfo(id, 0, 0)); }
        static void* Realloc(void* p, size_t newSize, const char*, unsigned) { return Memory::Realloc(p, newSize); }
        static void Free(void* p)
        {
            if (p)
                Memory::Free(p);
        }
    };

    template <class Elem, int id>
    struct AllocatorGH : public AllocatorBaseGH<id>
    {
        static void DestructArray(Elem* pdata, size_t count)
        {
            pdata += count - 1;
            for (size_t i = 0; i < count; ++i, --pdata)
                pdata->~Elem();
        }

        static bool IsMovable() { return true; }
        static void Construct(void* p, const Elem& source) { ::new (p) Elem(source); }
        static void Destruct(Elem* p) { p->~Elem(); }
    };

    // src: PDB 1.10.155 (class template, members Data, Size, Policy; GetCapacity, Reserve, ResizeNoConstruct)
    template <class Elem, class Alloc, class Pol>
    class ArrayDataBase
    {
    public:
        size_t GetCapacity() const { return Policy.GetCapacity(); }
        void Reserve(const void* pheapAddr, size_t newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < GetCapacity())
                return;
            if (newCapacity < Policy.GetMinCapacity())
                newCapacity = Policy.GetMinCapacity();

            if (newCapacity == 0)
            {
                if (Data)
                {
                    Alloc::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                size_t gran = Policy.GetGranularity();
                newCapacity = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                {
                    if (Alloc::IsMovable())
                    {
                        Data = (Elem*)Alloc::Realloc(Data, sizeof(Elem) * newCapacity, 0, 0);
                    }
                    else
                    {
                        Elem* newData = (Elem*)Alloc::Alloc(pheapAddr, sizeof(Elem) * newCapacity, 0, 0);
                        size_t i, s;
                        s = (Size < newCapacity) ? Size : newCapacity;
                        for (i = 0; i < s; ++i)
                        {
                            Alloc::Construct(&newData[i], Data[i]);
                            Alloc::Destruct(&Data[i]);
                        }
                        for (i = s; i < Size; ++i)
                            Alloc::Destruct(&Data[i]);
                        Alloc::Free(Data);
                        Data = newData;
                    }
                }
                else
                {
                    Data = (Elem*)Alloc::Alloc(pheapAddr, sizeof(Elem) * newCapacity, 0, 0);
                }
                Policy.SetCapacity(newCapacity);
            }
        }
        void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

        Elem* Data;
        size_t Size;
        Pol Policy;
    };

    // The target is an explicit specialization of the array base's member for this instance.
    template <>
    void ArrayDataBase<String, AllocatorGH<String, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t oldSize = Size;

        if (newSize < oldSize)
        {
            AllocatorGH<String, 2>::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_7

// @f4 0x1421fdda0
namespace ns_Scaleform_Hash_Set_GFx_MovieDef {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void Scaleform_HashSetBase_Set_GFx_MovieDef(void*, void*, void*);

void Scaleform_Hash_Set_GFx_MovieDef(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg3;
    tmp.m0 = apArg2;
    Scaleform_HashSetBase_Set_GFx_MovieDef(apArg1, apArg1, &tmp);
}
}   // namespace ns_Scaleform_Hash_Set_GFx_MovieDef

// @f4 0x1421fddc0
namespace ns_Scaleform_Hash_Set_Scaleform_GFx_ResourceId_Scaleform_StringLH {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void Scaleform_HashSetBase_Set_GFx_MovieDef_2(void*, void*, void*);

void Scaleform_Hash_Set_Scaleform_GFx_ResourceId_Scaleform_StringLH(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg3;
    tmp.m0 = apArg2;
    Scaleform_HashSetBase_Set_GFx_MovieDef_2(apArg1, apArg1, &tmp);
}
}   // namespace ns_Scaleform_Hash_Set_Scaleform_GFx_ResourceId_Scaleform_StringLH

// @f4 0x1421fddf0
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_SetBindState {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
class Mutex
{
public:
    uint8_t unknown000[0x10];
    void DoLock();
    void Unlock();
};

class WaitCondition
{
public:
    void NotifyAll();
};
}

struct TaskSystem
{
    uint8_t unknown000[0x10];
    Scaleform::Mutex mutex;
    uint8_t unknown020[0x18];
    Scaleform::WaitCondition condition;
};

struct BindTaskData
{
    uint8_t unknown000[0xe0];
    uint32_t bindState;
    TaskSystem* taskSystem;
};

void Scaleform_GFx_MovieDefImpl_BindTaskData_SetBindState(BindTaskData* object, unsigned int state)
{
    TaskSystem* taskSystem = object->taskSystem;
    if (taskSystem)
    {
        taskSystem->mutex.DoLock();
        object->bindState = state;
        object->taskSystem->condition.NotifyAll();
        taskSystem->mutex.Unlock();
    }
    else
        object->bindState = state;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_SetBindState

// @f4 0x1421fdee0
namespace ns_Scaleform_StringHash_SetCaseInsensitive {
struct StringData {
    uint64_t header;
    uint32_t unk08;
    char data[1];
};

struct StringRef {
    uintptr_t tagged;
};

struct KeyValue {
    const StringRef* key;
    const uint8_t* value;
};

struct Table {
    uint64_t unk00;
    int64_t indexMask;
    uint8_t unk10[0x18];
    uint8_t entries[1];
};

struct Container {
    Table* table;
};

extern "C" uint64_t Scaleform_String_BernsteinHashFunctionCIS(const void* text, uint64_t length, uint32_t seed);
extern "C" int64_t Scaleform_HashSetBase_findIndexCore_GFx_MovieDef(Container* container, const StringRef* const* key, uint64_t maskedHash);
extern "C" void Scaleform_HashSetBase_add_GFx_MovieDef_11(Container* container, Container* context, const KeyValue* pair, uint64_t hash);

static inline uint64_t Hash(const StringRef* ref)
{
    StringData* data = (StringData*)(ref->tagged & ~3);
    const char* text = data->data;
    uint64_t length = data->header & 0x7fffffffffffffff;
    return Scaleform_String_BernsteinHashFunctionCIS(text, length, 0x1505);
}

void Scaleform_StringHash_SetCaseInsensitive(Container* container, const StringRef* key, const uint8_t* value)
{
    const StringRef* keySlot = key;
    if (container->table != 0) {
        uint64_t hash = Hash(key);
        int64_t index = Scaleform_HashSetBase_findIndexCore_GFx_MovieDef(container, &keySlot, container->table->indexMask & hash);
        if (index >= 0 && container->table != 0 && index <= container->table->indexMask) {
            container->table->entries[index * 0x20] = *value;
            return;
        }
    }
    KeyValue pair;
    pair.key = key;
    pair.value = value;
    StringData* __restrict data = (StringData*)(key->tagged & ~3);
    uint64_t hash = Scaleform_String_BernsteinHashFunctionCIS(data->data, data->header & 0x7fffffffffffffff, 5381);
    Scaleform_HashSetBase_add_GFx_MovieDef_11(container, container, &pair, hash);
}
}   // namespace ns_Scaleform_StringHash_SetCaseInsensitive

// @f4 0x1421fdfc0
namespace ns_Scaleform_StringHashLH_SetCaseInsensitive_Scaleform_String_u_int {
namespace Scaleform {

class String { // src: PC_PDB_2019 0x1421fdfc0
public:
    struct NoCaseHashFunctor {};
    struct NoCaseKey {
        const String& Key;

        explicit NoCaseKey(const String& key) : Key(key) {}
    };

    static size_t BernsteinHashFunctionCIS(const void* data, size_t size, size_t seed);

    const char* ToCStr() const { return GetData()->Data; }
    size_t GetSize() const { return GetData()->Size & INT64_MAX; }

    // src: reasoned from the string size, character data, and heap tag.
    struct DataDesc {
        size_t Size;
        int32_t RefCount;
        char Data[1];
    };

    const DataDesc* GetData() const
    {
        return reinterpret_cast<const DataDesc*>(HeapTypeBits & ~uintptr_t(3));
    }

private:
    union {
        DataDesc* pData;
        uintptr_t HeapTypeBits;
    };
};

// src: PC_PDB_2019 0x1421fdfc0
template <class T, class HashF>
struct StringLH_HashNode {
    struct NodeHashF {};
    struct NodeAltHashF {};

    struct NodeRef {
        const String& Key;
        const T& Value;

        NodeRef(const String& key, const T& value) : Key(key), Value(value) {}
    };

    String Key;
    T Value;
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    ptrdiff_t NextInChain; // src: reasoned from the cached hash entry layout.
    size_t HashValue;
    T Value;
};

template <class T, int SID>
struct AllocatorLH;

template <class T, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    bool SetAlt(const String::NoCaseKey& key, const unsigned int& value)
    {
        if (pTable) {
            size_t hash = String::BernsteinHashFunctionCIS(key.Key.ToCStr(), key.Key.GetSize(), 5381);
            ptrdiff_t index = findIndexCore(key, hash & pTable->SizeMask);
            if (index >= 0 && pTable && index <= static_cast<ptrdiff_t>(pTable->SizeMask)) {
                pTable->Entries[index].Value.Value = value;
                return true;
            }
        }
        return false;
    }

    void Add(void* heap, const typename T::NodeRef& node, size_t hash)
    {
        add(heap, node, hash);
    }

private:
    // src: reasoned from the hash mask and entry layout.
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
        Entry Entries[1];
    };

    TableType* pTable;

    template <class K>
    ptrdiff_t findIndexCore(const K& key, size_t bucket) const;

    template <class Ref>
    void add(void* heap, const Ref& node, size_t hash);
};

template <class T, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<T, HashF, AltHashF, Allocator, Entry> {};

template <class T, int SID, class HashF, class Node, class Entry>
class StringHashLH {
public:
    void SetCaseInsensitive(const String& key, const T& value);

private:
    HashSet<Node, typename Node::NodeHashF, typename Node::NodeAltHashF, AllocatorLH<T, SID>, Entry> mHash;
};

typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> UIntHashNode;

// src: PC_PDB_2019 0x1421fdfc0
template <>
void StringHashLH<unsigned int, 2, String::NoCaseHashFunctor, UIntHashNode,
    HashsetCachedNodeEntry<UIntHashNode, UIntHashNode::NodeHashF> >::
    SetCaseInsensitive(const String& key, const unsigned int& value)
{
    String::NoCaseKey lookupKey(key);
    if (!mHash.SetAlt(lookupKey, value)) {
        const String::DataDesc* data = key.GetData();
        mHash.Add(this, UIntHashNode::NodeRef(key, value),
            String::BernsteinHashFunctionCIS(data->Data, data->Size & INT64_MAX, 5381));
    }
}

} // namespace Scaleform
}   // namespace ns_Scaleform_StringHashLH_SetCaseInsensitive_Scaleform_String_u_int

// @f4 0x1421fe0a0
namespace ns_Scaleform_StringHashLH_SetCaseInsensitive_Scaleform_String_Scaleform_GFx_ResourceHandle {
namespace Scaleform {

class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        unsigned int       Reserved;
        char               Text[1];
    };

    struct NoCaseHashFunctor
    {
    };

    DataDesc* pData;

    static unsigned __int64 BernsteinHashFunctionCIS(const void* text, unsigned __int64 length, unsigned __int64 seed);
};

namespace GFx {

class Resource
{
public:
    void AddRef();
    void Release();
};

struct ResourceHandle
{
    enum HandleType
    {
        RH_Pointer = 0
    };

    HandleType    HType;
    unsigned int  pad4;
    Resource*     pResource;
};

} // namespace GFx

} // namespace Scaleform

struct StringLHHashNodeRef
{
    const Scaleform::String*              pFirst;
    const Scaleform::GFx::ResourceHandle* pSecond;

    StringLHHashNodeRef(const Scaleform::String* first, const Scaleform::GFx::ResourceHandle* second)
        : pFirst(first), pSecond(second)
    {
    }
};

struct StringLHHashTable
{
    void*           p0;
    __int64         SizeMask;
    unsigned char   pad10[0x18];

    struct Node
    {
        unsigned int              HType;
        unsigned int              pad4;
        Scaleform::GFx::Resource* pResource;
        unsigned char             rest[0x18];
    } Nodes[1];
};

struct StringLHHashSet
{
    StringLHHashTable* pTable;
};

__int64 Scaleform_HashSetBase_findIndexCore_GFx_MovieDef_3(void*, const void*, unsigned __int64);
void    Scaleform_HashSetBase_add_GFx_MovieDef_13(void*, void*, const StringLHHashNodeRef&, unsigned __int64);

// src: PC_PDB_2019 0x1421fe0a0
void Scaleform_StringHashLH_SetCaseInsensitive_Scaleform_String_Scaleform_GFx_ResourceHandle(StringLHHashSet* hashSet, const Scaleform::String& key, const Scaleform::GFx::ResourceHandle& value)
{
    const Scaleform::String* hashKey = &key;

    if (hashSet->pTable != nullptr)
    {
        const Scaleform::String::DataDesc* desc =
            (const Scaleform::String::DataDesc*)((unsigned __int64)key.pData & ~(unsigned __int64)3);
        unsigned __int64 hash =
            Scaleform::String::BernsteinHashFunctionCIS(desc->Text, desc->Size & 0x7fffffffffffffff, 0x1505);
        __int64 index = Scaleform_HashSetBase_findIndexCore_GFx_MovieDef_3(hashSet, &hashKey, hash & hashSet->pTable->SizeMask);

        if (index >= 0 && hashSet->pTable != nullptr && index <= hashSet->pTable->SizeMask)
        {
            StringLHHashTable* table = hashSet->pTable;
            StringLHHashTable::Node* node = &table->Nodes[index];

            if (value.HType == Scaleform::GFx::ResourceHandle::RH_Pointer)
            {
                Scaleform::GFx::Resource* resource = value.pResource;
                if (resource != nullptr)
                    resource->AddRef();
            }
            if (node->HType == Scaleform::GFx::ResourceHandle::RH_Pointer)
            {
                Scaleform::GFx::Resource* oldResource = node->pResource;
                if (oldResource != nullptr)
                    oldResource->Release();
            }
            node->HType = value.HType;
            node->pResource = value.pResource;
            return;
        }
    }

    const Scaleform::String::DataDesc* desc =
        (const Scaleform::String::DataDesc*)((unsigned __int64)key.pData & ~(unsigned __int64)3);
    Scaleform_HashSetBase_add_GFx_MovieDef_13(hashSet, hashSet, StringLHHashNodeRef(&key, &value),
                  Scaleform::String::BernsteinHashFunctionCIS(desc->Text, desc->Size & 0x7fffffffffffffff, 0x1505));
}
}   // namespace ns_Scaleform_StringHashLH_SetCaseInsensitive_Scaleform_String_Scaleform_GFx_ResourceHandle

// @f4 0x1421fe360
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_SetMetadata {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_MovieDataDef_LoadTaskData_SetMetadata(int64_t argument1,uint64_t argument2,uint32_t argument3)
{
  int64_t value1;

  value1 = ((Callback3R)(*(uint64_t *)(**(int64_t **)(argument1 + 0x38) + 0x50)))((uint64_t)(*(int64_t **)(argument1 + 0x38)), (uint64_t)(argument3), (uint64_t)(0));
  *(int64_t *)(argument1 + 0xd8) = value1;
  if (value1 != 0) {
    *(uint32_t *)(argument1 + 0xe0) = argument3;
    memcpy((void *)(value1), (const void *)(argument2), (size_t)(argument3));
  }
  return;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_SetMetadata

// @f4 0x1421fe3e0
namespace ns_Scaleform_GFx_ResourceBinding_SetOwnerDefImpl {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

void Scaleform_GFx_ResourceBinding_SetOwnerDefImpl(int64_t argument1,uint64_t argument2)
{
  EnterCriticalSection((void *)(argument1 + 0x18));
  *(uint64_t *)(argument1 + 0x48) = argument2;
                     LeaveCriticalSection((void *)(argument1 + 0x18));
  return;
}
}   // namespace ns_Scaleform_GFx_ResourceBinding_SetOwnerDefImpl

// @f4 0x1421fe420
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_SetResourceBindData_Scaleform_GFx_ResourceDataNode_Scaleform_GFx_Resource {
namespace Scaleform {
namespace GFx {

class Resource
{
public:
    void AddRef();
    void Release();
};

struct ResourceDataNode
{
    char pad0[16];
    unsigned int BindIndex;
    char pad1[8];
};

struct ResourceBinding;

struct ResourceBindData
{
    Resource* pResource;
    ResourceBinding* pBinding;
};

struct ResourceBinding
{
    void SetBindData(unsigned int index, const ResourceBindData& bd);
};

class MovieDefImpl
{
public:
    class BindTaskData
    {
        char pad0[48];
        ResourceBinding mBinding;

    public:
        bool SetResourceBindData(ResourceDataNode* presnode, Resource* pres);
    };
};

// src: PC_PDB_2019 0x1421fe420
bool MovieDefImpl::BindTaskData::SetResourceBindData(ResourceDataNode* presnode, Resource* pres)
{
    ResourceBindData bd;
    bd.pResource = 0;
    bd.pBinding = &mBinding;
    if (pres)
        pres->AddRef();
    Resource* old = bd.pResource;
    if (old)
        old->Release();
    bd.pResource = pres;
    mBinding.SetBindData(presnode->BindIndex, bd);
    if (bd.pResource)
        bd.pResource->Release();
    return true;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_SetResourceBindData_Scaleform_GFx_ResourceDataNode_Scaleform_GFx_Resource

// @f4 0x1421fe670
namespace ns_Scaleform_GFx_MovieDataDef_TranslateNumberToFrameString {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421fe670
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef long                SInt32;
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
template<class T>
class AtomicValueBase
{
};
class Lock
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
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
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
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
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
}}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
public:
    struct NoCaseHashFunctor
    {
    };
};
class StringLH : public String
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
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry>    SelfType;
    struct ConstIterator
    {
        const C*    operator -> () const
        {
            return &pHash->E(Index).Value;
        }
        void    operator ++ ()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask &&
                    pHash->E(Index).IsEmpty())
                {
                    Index++;
                }
            }
        }
        bool    operator == (const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
            {
                return true;
            }
            else
            {
                return (pHash == it.pHash) && (Index == it.Index);
            }
        }
        bool    operator != (const ConstIterator& it) const
        {
            return ! (*this == it);
        }
        bool    IsEnd() const
        {
            return (pHash == 0) ||
                (pHash->pTable == 0) ||
                (Index > (SPInt)pHash->pTable->SizeMask);
        }
    public:
        ConstIterator(const SelfType* h, SPInt index)
            : pHash(h), Index(index)
        { }
    protected:
        const SelfType* pHash;
        SPInt           Index;
    };
    struct Iterator : public ConstIterator
    {
    public:
        Iterator(const SelfType* h, SPInt index)
            : ConstIterator(h, index)
        { }
    };
    Iterator    Begin()
    {
        if (pTable == 0)
            return Iterator(0, 0);
        UPInt  i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
        {
            i0++;
        }
        return Iterator(this, i0);
    }
    Iterator        End()           { return Iterator(0, 0); }
    ConstIterator   Begin() const   { return const_cast<SelfType*>(this)->Begin();     }
    ConstIterator   End() const     { return const_cast<SelfType*>(this)->End();   }
private:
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
template<class C, class U, class HashF>
struct HashNode
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
    bool    IsEmpty() const            { return NextInChain == -2;  }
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
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
class ResourceReport
{
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
};
class TimelineDef : public CharacterDef
{
};
}}
namespace Scaleform {
template<class U, class HashF>
struct StringLH_HashNode
{
    StringLH   First;
    U          Second;
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class U, int SID = Stat_Default_Mem,
         class HashF = String::NoCaseHashFunctor,
         class HashNode = StringLH_HashNode<U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class StringHashLH
{
public:
    typedef AllocatorLH<U, SID>                               Allocator;
    typedef typename HashNode::NodeHashF                      HashNodeF;
    typedef HashSet<HashNode, HashNodeF,
                     typename HashNode::NodeAltHashF,
                     Allocator, Entry >                       Container;
    Container   mHash;
public:
    typedef typename Container::ConstIterator   ConstIterator;
    inline ConstIterator   Begin() const        { return mHash.Begin(); }
    inline ConstIterator   End() const          { return mHash.End();   }
};
}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
}}}
namespace Scaleform {
namespace GFx {
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    static const String* TranslateNumberToFrameString(const  StringHashLH<unsigned> &namedFrames,
        unsigned frameNumber, unsigned* exactFrameNumberForLabel = 0);
};
}}
namespace Scaleform { namespace GFx {
const String* MovieDataDef::TranslateNumberToFrameString(
    const  StringHashLH<unsigned> &namedFrames,
    unsigned frameNumber, unsigned* exactFrameNumberForLabel)
{
    StringHashLH<unsigned>::ConstIterator it = namedFrames.Begin();
    unsigned exctFrame = 0;
    const String* frameName = 0;
    for (; it != namedFrames.End(); ++it)
    {
        if (frameNumber >= it->Second && it->Second >= exctFrame)
        {
            exctFrame = it->Second;
            frameName = &it->First;
        }
    }
    if (exactFrameNumberForLabel)
        *exactFrameNumberForLabel = exctFrame;
    return frameName;
}
}}
}   // namespace ns_Scaleform_GFx_MovieDataDef_TranslateNumberToFrameString

// @f4 0x1421fe760
namespace ns_Scaleform_GFx_GFxPlaceObjectUnpacked_Unpack {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x70];
    void* m70; // +0x70
    void* m78; // +0x78
    int m80; // +0x80
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void Scaleform_GFx_CharPosInfo_operator_assign(void*, void*);

void Scaleform_GFx_GFxPlaceObjectUnpacked_Unpack(Object2* apArg1, Object* apArg2)
{
    apArg2->m78 = 0;
    apArg2->m70 = 0;
    apArg2->m80 = 0;
    Scaleform_GFx_CharPosInfo_operator_assign(apArg2, &apArg1->m10);
}
}   // namespace ns_Scaleform_GFx_GFxPlaceObjectUnpacked_Unpack

// @f4 0x1421fe780
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_UpdateBindingFrame {
struct Object;

struct Object
{
    uint8_t pad0[0xf0];
    int mf0; // +0xf0
    int mf4; // +0xf4
};


void Scaleform_GFx_MovieDefImpl_BindTaskData_UpdateBindingFrame(Object* apArg1, int apArg2, int apArg3)
{
    apArg1->mf4 = apArg3;
    apArg1->mf0 = apArg2;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_UpdateBindingFrame

// @f4 0x1421fe790
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_UpdateLoadState {
// src: PC_PDB_2019 0x1421fe790 (declaration types; members are read and written at byte offsets)

void Scaleform_Mutex_DoLock(uint8_t*);
void Scaleform_WaitCondition_NotifyAll(uint8_t*);
void Scaleform_Mutex_Unlock(uint8_t*);

void Scaleform_GFx_MovieDataDef_LoadTaskData_UpdateLoadState(uint8_t* self, uint32_t a1, int32_t a2)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    t0 = *(uint64_t*)(self + 0xf8);
    if ((t0 != (uint64_t)0)) {
        Scaleform_Mutex_DoLock((uint8_t*)(t0 + (uint64_t)0x10));
        t1 = *(uint64_t*)(self + 0xf8);
        *(uint32_t*)(self + 0xe8) = a1;
        *(uint32_t*)(self + 0xe4) = (uint32_t)a2;
        Scaleform_WaitCondition_NotifyAll((uint8_t*)(t1 + (uint64_t)0x38));
        Scaleform_Mutex_Unlock((uint8_t*)(t0 + (uint64_t)0x10));
        v0 = t0;
    } else {
        *(uint32_t*)(self + 0xe8) = a1;
        *(uint32_t*)(self + 0xe4) = (uint32_t)a2;
        v0 = (uint64_t)0;
    }
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_UpdateLoadState

// @f4 0x1421fe820
namespace ns_Scaleform_GFx_MovieBindProcess_FinishBinding_ImagePackVisitor_Visit {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual __int64 Unk_04(__int64);
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02(__int64, __int64);
};

extern unsigned char string_2498[];
extern unsigned char string_2499[];
__int64 Scaleform_HashSetBase_findIndex_u_int(__int64, __int64);
__int64 strstr_2(__int64, __int64);

void Scaleform_GFx_MovieBindProcess_FinishBinding_ImagePackVisitor_Visit(__int64 obj, __int64 unused, __int64 value, __int64 unused2, __int64 value2)
{
    __int64 value3;
    __int64 ptr;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    unsigned char flag;
    unsigned char flag2;
    value3 = ((VObject*)*(__int64*)((char*)obj + 8))->Unk_04(value);
    ptr = *(__int64*)((char*)obj + 0x10);
    value4 = Scaleform_HashSetBase_findIndex_u_int(ptr, value3 + 16);
    if (value4 >= 0) {
        value5 = value4 + (value4 << 1);
        value4 = *(__int64*)ptr;
        value6 = value4 + ((value5 + 4) << 3);
    } else {
        value6 = 0;
    }
    flag = value6 == 0;
    if (value2 != 0) {
        value4 = strstr_2(value2, (__int64)string_2498);
        if (value4 == 0) {
            value4 = strstr_2(value2, (__int64)string_2499);
            if (value4 == 0) goto done;
        }
        flag2 = 1;
        goto done2;
    }
    done:
    flag2 = 0;
    done2:
    if (flag == 0) {
        if (flag2 == 0) goto done3;
    }
    ((VObject2*)*(__int64*)((char*)obj + 8))->Unk_02(value, value2);
    done3:
    return;
}
}   // namespace ns_Scaleform_GFx_MovieBindProcess_FinishBinding_ImagePackVisitor_Visit

// @f4 0x1421ff110
namespace ns_Scaleform_GFx_MovieDefImpl_WaitForFrame {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void Scaleform_GFx_MovieDataDef_LoadTaskData_WaitForFrame(void*);

void Scaleform_GFx_MovieDefImpl_WaitForFrame(Object* apArg1)
{
    Scaleform_GFx_MovieDataDef_LoadTaskData_WaitForFrame(apArg1->m38->m18->m40);
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_WaitForFrame

// @f4 0x1421ff2d0
namespace ns_Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef {
// src: PC_PDB_2019 0x1421ff2d0

namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int SID>
struct AllocatorLH {};

struct PrimBase {
    virtual void prim0();
    void* primPad;
};
struct RefBase {
    virtual void unk0();
    virtual void unk8();
    virtual void Release();
};

namespace Render {
class ShapeMeshProvider : public PrimBase, public RefBase {};
}

template <class T>
class Ptr {
public:
    T* pObject;
    Ptr() : pObject(0) {}
    Ptr(T* p) : pObject(p) {}
    ~Ptr() { if (pObject) pObject->Release(); }
};

template <class C>
class FixedSizeHash {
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
        const unsigned char* p = (const unsigned char*)&data;
        return SDBM_Hash(p, sizeof(C));
    }
};

template <class C, class U, class H>
struct HashNode {
    C First;
    U Second;

    inline UPInt GetHash() const { return H()(First); }

    struct NodeHashF
    {
        UPInt operator()(const C& data) const { return H()(data); }
    };
    struct NodeAltHashF
    {
        UPInt operator()(const C& data) const { return H()(data); }
    };
};

template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    __int64 NextInChain;
    UPInt HashValue;
    C Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~C(); NextInChain = -2; }
};

namespace Alg {
    unsigned char UpperBit(UPInt);
}

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        UPInt EntryCount;
        UPInt SizeMask;
        // Entry array follows this structure in memory.
    };

    TableType* pTable;

    HashSetBase() {}

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void Clear();

private:
    template <class K>
    void add(void* pheap, const K& value, UPInt hash);

    void setRawCapacity(void* pheapAddr, UPInt newSize);
};

extern "C" void* const Scaleform_Memory_pGlobalHeap;

} // namespace Scaleform

typedef Scaleform::Render::ShapeMeshProvider ShapeMeshProvider;
typedef Scaleform::Ptr<ShapeMeshProvider> PtrSMP;
typedef Scaleform::HashNode<ShapeMeshProvider*, PtrSMP, Scaleform::FixedSizeHash<ShapeMeshProvider*> > Node;
typedef Node::NodeHashF NodeHashF;
typedef Node::NodeAltHashF NodeAltHashF;
typedef Scaleform::HashsetCachedNodeEntry<Node, NodeHashF> Entry;
typedef Scaleform::HashSetBase<Node, NodeHashF, NodeAltHashF,
                               Scaleform::AllocatorLH<ShapeMeshProvider*, 2>, Entry> HashSet;
typedef HashSet::TableType TableType;
typedef Scaleform::UPInt UPInt;

struct AllocInfo { int Id; };

extern "C" void Scaleform_HashSetBase_add_GFx_MovieDef_4(void* pThis, void* pheap, void const* value, UPInt hash);

void HashSet::setRawCapacity(void* pheapAddr, UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = (UPInt)1 << bits;
    }

    HashSet newHash;
    AllocInfo info;
    info.Id = 2;
    newHash.pTable = 0;
    void** vtbl = *(void***)Scaleform::Scaleform_Memory_pGlobalHeap;
    newHash.pTable = (TableType*)
        ((void* (__fastcall*)(void*, void*, UPInt, AllocInfo*))vtbl[0x70 / 8])
            (Scaleform::Scaleform_Memory_pGlobalHeap, pheapAddr,
             sizeof(TableType) + sizeof(Entry) * newSize, &info);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    UPInt i, n;
    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;
    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            Entry* e = &E(i);
            if (e->IsEmpty() == false)
            {
                Scaleform_HashSetBase_add_GFx_MovieDef_4(&newHash, pheapAddr, &e->Value, NodeHashF()(e->Value.First));
                e->Clear();
            }
        }
        void** vt2 = *(void***)Scaleform::Scaleform_Memory_pGlobalHeap;
        ((void (__fastcall*)(void*, void*))vt2[0x60 / 8])(Scaleform::Scaleform_Memory_pGlobalHeap, pTable);
    }
    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef

// @f4 0x1421ff450
namespace ns_Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_2 {
struct AllocInfo {
    uint32_t StatId;
};

class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void v48() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void v68() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

template <class T, int SID>
struct AllocatorDH {};

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }
};

class RefCountNTSImpl {
public:
    void Release() const;
};

namespace GFx {
class Resource {
public:
    void Release();
};
class ResourceHandle {
public:
    uint32_t HType;
    uint32_t unk04;
    Resource* pResource;
    __forceinline ~ResourceHandle() {
        if (HType == 0 && pResource) {
            pResource->Release();
        }
    }
};
class ResourceId {
public:
    uint32_t Id;
    class HashOp {
    public:
        __forceinline uint64_t operator()(const ResourceId& id) const {
            return (id.Id >> 8) ^ id.Id;
        }
    };
};
}

typedef HashNode<GFx::ResourceId, GFx::ResourceHandle, GFx::ResourceId::HashOp> ValT;
typedef HashsetNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<GFx::ResourceId, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ff450
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
    }

    pTable = newHash.pTable;
}
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_2

// @f4 0x1421ff5b0
namespace ns_Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_3 {
// src: PC_PDB_2019 0x1421ff5b0
// Scaleform/GFx/GFx_MovieDef.cpp (template from Scaleform/Kernel/SF_Hash.h)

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
    bool IsEmpty() const { return NextInChain == -2; }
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

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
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

    void Clear();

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

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}


namespace Scaleform
{
    class String
    {
    public:
        enum FlagConstants
        {
            HeapTypeMask = 3
        };

        struct DataDesc
        {
            void Release()
            {
                if (_InterlockedDecrement((long*)&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            volatile int RefCount;
            char Data[1];
        };

        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~UPInt(HeapTypeMask)); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    namespace GFx
    {
        class ResourceId
        {
        public:
            unsigned int Id;
        };
    }
}

typedef Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::StringLH, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ResourceId, 2>,
                               Scaleform::HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
void HashSetType::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_3

// @f4 0x1421ff730
namespace ns_Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_4 {
struct AllocInfo {
    uint32_t StatId;
};

class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void v48() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void v68() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

typedef HashNode<String, bool, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorGH<bool, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ff730
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->Alloc(sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        if (pTable) { Scaleform_Memory_pGlobalHeap->Free(pTable); }
    }

    pTable = newHash.pTable;
}
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_4

// @f4 0x1421ff8c0
namespace ns_Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_5 {
struct AllocInfo {
    uint32_t StatId;
};

class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void v48() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void v68() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

typedef StringLH_HashNode<uint32_t, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<uint32_t, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ff8c0
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
    }

    pTable = newHash.pTable;
}
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_5

// @f4 0x1421ffbf0
namespace ns_Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_7 {
struct AllocInfo {
    uint32_t StatId;
};

class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void v48() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void v68() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

typedef String ValT;
typedef String::NoCaseHashFunctor HashT;
typedef HashsetCachedEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorGH<String, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ffbf0
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->Alloc(sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        if (pTable) { Scaleform_Memory_pGlobalHeap->Free(pTable); }
    }

    pTable = newHash.pTable;
}
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_7

// @f4 0x142b1af90
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_GFx_MovieDef {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_MovieDef()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_GFx_MovieDef

// @f4 0x142b1afd0
namespace ns_init_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_Instance {
void atexit_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_Instance()
{
    atexit_atonexit(atexit_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_Instance);
}
}   // namespace ns_init_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_Instance

// @f4 0x142b1afe0
namespace ns_init_Scaleform_GFx_GFxMovieDefImplKeyInterface_Instance {
void atexit_Scaleform_GFx_GFxMovieDefImplKeyInterface_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_GFx_GFxMovieDefImplKeyInterface_Instance()
{
    atexit_atonexit(atexit_Scaleform_GFx_GFxMovieDefImplKeyInterface_Instance);
}
}   // namespace ns_init_Scaleform_GFx_GFxMovieDefImplKeyInterface_Instance

// @f4 0x142c01700
namespace ns_atexit_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_GFx_ResourceKey_KeyInterface_vftable;
extern void* GFxMovieDataDefFileKeyInterface_Instance;

void atexit_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_Instance()
{
    GFxMovieDataDefFileKeyInterface_Instance = &Scaleform_GFx_ResourceKey_KeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_Instance

// @f4 0x142c01710
namespace ns_atexit_Scaleform_GFx_GFxMovieDefImplKeyInterface_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_GFx_ResourceKey_KeyInterface_vftable;
extern void* GFxMovieDefImplKeyInterface_Instance;

void atexit_Scaleform_GFx_GFxMovieDefImplKeyInterface_Instance()
{
    GFxMovieDefImplKeyInterface_Instance = &Scaleform_GFx_ResourceKey_KeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_GFx_GFxMovieDefImplKeyInterface_Instance
