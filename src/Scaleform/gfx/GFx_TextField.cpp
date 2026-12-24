// Functions of Scaleform/gfx/GFx_TextField in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#include <stddef.h>
#include <new>

// @f4 0x14228e6b0
namespace ns_Scaleform_Ptr_Scaleform_GFx_Text_EditorKit_ctor_Scaleform_Ptr_Scaleform_GFx_Text_EditorKit {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_Text_EditorKit_ctor_Scaleform_Ptr_Scaleform_GFx_Text_EditorKit(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_Text_EditorKit_ctor_Scaleform_Ptr_Scaleform_GFx_Text_EditorKit

// @f4 0x14228e6f0
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDef_ctor_GFx_TextField {
void Scaleform_GFx_Resource_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_MovieDef_ctor_GFx_TextField(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_GFx_Resource_AddRef(object);
    destination->object = source->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDef_ctor_GFx_TextField

// @f4 0x14228e860
namespace ns_Scaleform_HashSetBase_Add_GFx_TextField {
extern uint64_t Scaleform_String_BernsteinHashFunctionCIS(uint64_t, uint64_t, uint64_t);
extern void Scaleform_HashSetBase_add_GFx_TextField_2(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_HashSetBase_Add_GFx_TextField(uint64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  uint64_t value1;

  value1 = Scaleform_String_BernsteinHashFunctionCIS((uint64_t)((int64_t)(*argument3 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument3 & 0xfffffffffffffffc) & 0x7fffffffffffffff), (uint64_t)(0x1505));
  Scaleform_HashSetBase_add_GFx_TextField_2((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_HashSetBase_Add_GFx_TextField

// @f4 0x14228e900
namespace ns_Scaleform_Render_ContextImpl_Context_CreateEntry_GFx_TextField {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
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
    virtual void* vf10(int, int);
};

void Scaleform_Render_ContextImpl_Context_createEntryHelper(void*, void*);
void Scaleform_Render_TreeText_NodeData_ctor_void(void*);

void Scaleform_Render_ContextImpl_Context_CreateEntry_GFx_TextField(Object* apArg1)
{
    void* result = apArg1->m0->vf10(0xb0, 0);
    if (result != 0)
    {
        Scaleform_Render_TreeText_NodeData_ctor_void(result);
    }
    Scaleform_Render_ContextImpl_Context_createEntryHelper(apArg1, result);
}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_CreateEntry_GFx_TextField

// @f4 0x14228e950
namespace ns_Scaleform_GFx_InteractiveObject_ModifyOptimizedPlayListLocal_GFx_TextField {
namespace Scaleform { namespace GFx {

class TextField;

class DisplayObject
{
public:
    virtual void v00();
    char pad[0x90 - 8];
};

class InteractiveObject : public DisplayObject
{
public:
    template <class T> void ModifyOptimizedPlayListLocal();
    void AddToOptimizedPlayList();

    bool IsAdvanceDisabled() const { return (Flags >> 22) & 1; }
    bool IsOptAdvanceListFlagSet() const { return (Flags >> 21) & 1; }

    char pad90[0xb8 - 0x90];
    unsigned long Flags;        // 0xb8
};

class TextField : public InteractiveObject
{
public:
    virtual int CheckAdvanceStatus(bool abPlaylistContainsMe);
};

// src: PC_PDB_2019 0x14228e950
template <>
void InteractiveObject::ModifyOptimizedPlayListLocal<TextField>()
{
    TextField* pThis = static_cast<TextField*>(this);
    int status = pThis->TextField::CheckAdvanceStatus(IsOptAdvanceListFlagSet() && !IsAdvanceDisabled());
    switch (status)
    {
    case -1:
        Flags |= 0x400000;
        break;
    case 1:
        AddToOptimizedPlayList();
        break;
    }
}

}}
}   // namespace ns_Scaleform_GFx_InteractiveObject_ModifyOptimizedPlayListLocal_GFx_TextField

// @f4 0x14228eb00
namespace ns_Scaleform_HashSetBase_Set_GFx_TextField {
// src: PC_PDB_2019 0x14228eb00 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; names of the library's hash table templates)
namespace Scaleform
{
    typedef size_t UPInt;
    typedef ptrdiff_t SPInt;

    // src: PDB 1.10.155 (struct template, the allocator argument)
    template <class ValT, int StatTag>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (class RefCountNTSImplCore / RefCountNTSImpl: the non-thread-safe count at 0x8; Release is out of line)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int RefCount;
    };

    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImpl();

        void AddRef() const { const_cast<RefCountNTSImpl*>(this)->RefCount++; }
        void Release() const;
    };

    template <class ParentT, int StatTag>
    class RefCountBaseStatImpl : public ParentT
    {
    public:
        virtual ~RefCountBaseStatImpl();
    };

    template <class OwnerT, int StatTag>
    class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, StatTag>
    {
    public:
        virtual ~RefCountBaseNTS();
    };

    // src: PDB 1.10.155 (class template Ptr: the reference counted pointer and its assignments)
    template <class Obj>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(const Ptr<Obj>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        const Ptr<Obj>& operator=(Obj* psrc)
        {
            if (psrc)
                psrc->AddRef();
            if (pObject)
                pObject->Release();
            pObject = psrc;
            return *this;
        }
        const Ptr<Obj>& operator=(const Ptr<Obj>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = src.pObject;
            return *this;
        }

        Obj* pObject;
    };

    namespace Render
    {
    namespace Text
    {
        // src: PDB 1.10.155 (struct ImageDesc: the reference counted base; the members this unit's function does not touch are left out)
        struct ImageDesc : public RefCountBaseNTS<ImageDesc, 74>
        {
        };
    }
    }

    // src: PDB 1.10.155 (class String: the data word, the string data header, the size, the hash function)
    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            int RefCount;
            char Data[1];

            static UPInt GetLengthFlagBit() { return UPInt(1) << 63; }
            UPInt GetSize() const { return Size & ~GetLengthFlagBit(); }
        };

        // the data pointer's low bits hold the heap type
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        typedef union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        } DataDescUnion;

        DataDesc* GetData() const
        {
            DataDescUnion u;
            u.pData = pData;
            u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
            return u.pData;
        }
        UPInt GetSize() const { return GetData()->GetSize(); }
        operator const char*() const { return GetData()->Data; }

        void operator=(const String& src);
        bool operator==(const String& other) const { return strcmp(GetData()->Data, other.GetData()->Data) == 0; }

        static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);

        // src: PDB 1.10.155 (struct, the case-insensitive hash functor)
        struct NoCaseHashFunctor
        {
            UPInt operator()(const String& data) const
            {
                UPInt size = data.GetSize();
                return String::BernsteinHashFunctionCIS((const char*)data, size);
            }
        };

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (class StringLH: assignment forwards to the base)
    class StringLH : public String
    {
    public:
        void operator=(const String& src) { String::operator=(src); }
    };

    // src: PDB 1.10.155 (struct template of the library's string hash node, its nested reference and functors)
    template <class ValT, class HashT>
    struct StringLH_HashNode
    {
        StringLH First;
        ValT Second;

        struct NodeRef
        {
            const String* pFirst;
            const ValT* pSecond;

            NodeRef(const String& f, const ValT& s) : pFirst(&f), pSecond(&s) {}

            UPInt GetHash() const { return HashT()(*pFirst); }
            operator const String&() const { return *pFirst; }
        };

        template <class QueryT>
        bool operator==(const QueryT& src) const { return First == src; }

        void operator=(const NodeRef& src)
        {
            First = *src.pFirst;
            Second = *src.pSecond;
        }

        template <class QueryT>
        static UPInt CalcHash(const QueryT& data) { return HashT()(data); }
        UPInt GetHash() const { return HashT()(First); }

        struct NodeHashF
        {
            template <class QueryT>
            UPInt operator()(const QueryT& data) const { return data.GetHash(); }
        };
        struct NodeAltHashF
        {
            template <class QueryT>
            UPInt operator()(const QueryT& data) const { return StringLH_HashNode<ValT, HashT>::CalcHash(data); }
        };
    };

    // src: PDB 1.10.155 (class template, the chained table entry that caches the hash)
    template <class ValT, class HashT>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }

        SPInt NextInChain;
        UPInt HashValue;
        ValT Value;
    };

    // src: PDB 1.10.155 (class template, members pTable, Set, findIndexCore, add)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        EntryT& E(UPInt index) const
        {
            return *(((EntryT*)(pTable + 1)) + index);
        }

    private:
        template <class QueryT>
        SPInt findIndexCore(const QueryT& key, UPInt hashValue) const
        {
            UPInt index = hashValue;
            const EntryT* e = &E(index);

            if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
                return -1;

            while (1)
            {
                if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                    return index;

                index = e->NextInChain;
                if (index == (UPInt)-1)
                    break;

                e = &E(index);
            }
            return -1;
        }

        template <class QueryT>
        void add(void* pmemAddr, const QueryT& key, UPInt hashValue);

    public:
        template <class RefT>
        void Set(void* pmemAddr, const RefT& key)
        {
            UPInt hashValue = HashT()(key);
            SPInt index = (SPInt)-1;

            if (pTable != 0)
                index = findIndexCore(key, hashValue & pTable->SizeMask);

            if (index >= 0)
            {
                E(index).Value = key;
            }
            else
            {
                add(pmemAddr, key, hashValue);
            }
        }

        TableType* pTable;
    };

    typedef StringLH_HashNode<Ptr<Render::Text::ImageDesc>, String::NoCaseHashFunctor> NoCaseNode;
    typedef HashSetBase<NoCaseNode, NoCaseNode::NodeHashF, NoCaseNode::NodeAltHashF,
        AllocatorLH<Ptr<Render::Text::ImageDesc>, 2>, HashsetCachedNodeEntry<NoCaseNode, NoCaseNode::NodeHashF> > NoCaseSetBase;

    template void NoCaseSetBase::Set<NoCaseNode::NodeRef>(void*, const NoCaseNode::NodeRef&);
}
}   // namespace ns_Scaleform_HashSetBase_Set_GFx_TextField

// @f4 0x14228ef40
namespace ns_Scaleform_HashSetBase_findIndexCore_GFx_TextField {
namespace Scaleform {
class String {
public:
    struct NoCaseHashFunctor {};
    const char* ToCStr() const { return reinterpret_cast<const char*>((HeapTypeBits & ~static_cast<uintptr_t>(3)) + 0xc); }
    bool operator==(const String& o) const { return strcmp(ToCStr(), o.ToCStr()) == 0; }
    uintptr_t HeapTypeBits;
};
template <class C> class Ptr { public: C* pObject; };
namespace Render { namespace Text { struct ImageDesc; } }
template <class T, int SID> struct AllocatorLH {};
template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };
    struct NodeHashF {};
    struct NodeAltHashF {};
    bool operator==(const NodeRef& r) const { return First == *r.pFirst; }
    String First;
    U Second;
};
template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    bool IsEmpty() const { return NextInChain == -2; }
    uintptr_t GetCachedHash(uintptr_t) const { return HashValue; }
    intptr_t NextInChain;
    uintptr_t HashValue;
    C Value;
};
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uintptr_t EntryCount;
        uintptr_t SizeMask;
    };
    const Entry& E(uintptr_t index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }
private:
    template <class K> intptr_t findIndexCore(const K& key, uintptr_t hashValue) const;
public:
    TableType* pTable;
};
}

using namespace Scaleform;
typedef Ptr<Render::Text::ImageDesc> ImagePtr;
typedef StringLH_HashNode<ImagePtr, String::NoCaseHashFunctor> ImageNode;
typedef HashsetCachedNodeEntry<ImageNode, ImageNode::NodeHashF> ImageEntry;
typedef HashSetBase<ImageNode, ImageNode::NodeHashF, ImageNode::NodeAltHashF, AllocatorLH<ImagePtr, 2>, ImageEntry> ImageSet;

// src: PC_PDB_2019 0x14228ef40
template <>
template <>
intptr_t ImageSet::findIndexCore<ImageNode::NodeRef>(const ImageNode::NodeRef& key, uintptr_t hashValue) const {
    uintptr_t index = hashValue;
    const ImageEntry* e = &E(index);
    if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
        return -1;
    while (1) {
        if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            return index;
        index = e->NextInChain;
        if (index == static_cast<uintptr_t>(-1))
            break;
        e = &E(index);
    }
    return -1;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_GFx_TextField

// @f4 0x14228f110
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_TextField {
// src: PC_PDB_2019 0x14228f110
// Scaleform hash-set cached entry for a case-insensitive StringLH -> image-descriptor pointer node: stores the chain
// link and copies the node (adding a reference to the image; the cached hash value is filled in by the caller).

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

namespace Render
{
namespace Text
{
class ImageDesc
{
public:
    void AddRef() { ++RefCount; }

    void* pVTable;
    int RefCount;
};
}
}

template <class C>
class Ptr
{
public:
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }

    C* pObject;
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

typedef StringLH_HashNode<Ptr<Render::Text::ImageDesc>, String::NoCaseHashFunctor> StringLHImageNode;

template <>
HashsetCachedNodeEntry<StringLHImageNode, StringLHImageNode::NodeHashF>::HashsetCachedNodeEntry(
    const StringLHImageNode& key, __int64 next)
    : NextInChain(next), Value(key)
{
}
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_TextField

// @f4 0x14228f160
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_TextField_2 {
// src: PC_PDB_2019 0x14228f160
// Scaleform hash-set cached entry for a case-insensitive StringLH -> image-descriptor pointer node, built from a node reference:
// stores the chain link and copies the referenced key and value (adding a reference to the image; the cached hash value is filled in by the caller).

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

namespace Render
{
namespace Text
{
class ImageDesc
{
public:
    void AddRef() { ++RefCount; }

    void* pVTable;
    int RefCount;
};
}
}

template <class C>
class Ptr
{
public:
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }

    C* pObject;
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

typedef StringLH_HashNode<Ptr<Render::Text::ImageDesc>, String::NoCaseHashFunctor> StringLHImageNode;

template <>
HashsetCachedNodeEntry<StringLHImageNode, StringLHImageNode::NodeHashF>::HashsetCachedNodeEntry(
    const StringLHImageNode::NodeRef& keyRef, __int64 next)
    : NextInChain(next), Value(keyRef)
{
}
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_TextField_2

// @f4 0x14228f1b0
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_TextField_3 {
// src: PC_PDB_2019 0x14228f1b0
// Scaleform hash-set cached entry for a case-insensitive StringLH -> image-descriptor pointer node: copy constructor (chain
// link, cached hash value and node, adding a reference to the image).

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

namespace Render
{
namespace Text
{
class ImageDesc
{
public:
    void AddRef() { ++RefCount; }

    void* pVTable;
    int RefCount;
};
}
}

template <class C>
class Ptr
{
public:
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }

    C* pObject;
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

typedef StringLH_HashNode<Ptr<Render::Text::ImageDesc>, String::NoCaseHashFunctor> StringLHImageNode;

template <>
HashsetCachedNodeEntry<StringLHImageNode, StringLHImageNode::NodeHashF>::HashsetCachedNodeEntry(
    const HashsetCachedNodeEntry& e)
    : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value)
{
}
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_TextField_3

// @f4 0x14228f220
namespace ns_Scaleform_Ptr_Scaleform_GFx_TextFieldDef_ctor {
void Scaleform_GFx_Resource_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_TextFieldDef_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_GFx_Resource_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_TextFieldDef_ctor

// @f4 0x14228f260
namespace ns_Scaleform_Ptr_Scaleform_GFx_Text_CompositionString_ctor_Scaleform_GFx_Text_CompositionString {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_Text_CompositionString_ctor_Scaleform_GFx_Text_CompositionString(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_Text_CompositionString_ctor_Scaleform_GFx_Text_CompositionString

// @f4 0x14228f2b0
namespace ns_Scaleform_Ptr_Scaleform_GFx_Text_EditorKit_ctor_Scaleform_GFx_Text_EditorKit {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*);

void* Scaleform_Ptr_Scaleform_GFx_Text_EditorKit_ctor_Scaleform_GFx_Text_EditorKit(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_Text_EditorKit_ctor_Scaleform_GFx_Text_EditorKit

// @f4 0x14228f440
namespace ns_Scaleform_StringLH_HashNode_ctor_GFx_TextField {
extern void Scaleform_StringLH_CopyConstructHelper(void);

int64_t Scaleform_StringLH_HashNode_ctor_GFx_TextField(int64_t argument1,int64_t argument2)
{
  int *value1;

  Scaleform_StringLH_CopyConstructHelper();
  if (*(int64_t *)(argument2 + 8) != 0) {
    value1 = (int *)(*(int64_t *)(argument2 + 8) + 8);
    *value1 = *value1 + 1;
  }
  *(uint64_t *)(argument1 + 8) = *(uint64_t *)(argument2 + 8);
  return argument1;
}
}   // namespace ns_Scaleform_StringLH_HashNode_ctor_GFx_TextField

// @f4 0x14228f480
namespace ns_Scaleform_StringLH_HashNode_ctor_GFx_TextField_2 {
extern void Scaleform_StringLH_CopyConstructHelper(uint64_t, uint64_t);

int64_t Scaleform_StringLH_HashNode_ctor_GFx_TextField_2(int64_t argument1,uint64_t *argument2)
{
  int *value1;
  int64_t *value2;
  int64_t value3;

  Scaleform_StringLH_CopyConstructHelper((uint64_t)(argument1), (uint64_t)(*argument2));
  value2 = (int64_t *)argument2[1];
  value3 = *value2;
  if (value3 != 0) {
    value1 = (int *)(value3 + 8);
    *value1 = *value1 + 1;
  }
  *(int64_t *)(argument1 + 8) = *value2;
  return argument1;
}
}   // namespace ns_Scaleform_StringLH_HashNode_ctor_GFx_TextField_2

// @f4 0x14228f610
namespace ns_Scaleform_Render_TreeText_Filter_ctor {
struct Object;

struct Object
{
    int m0; // +0x0
};

void Scaleform_Render_TreeText_Filter_InitByDefaultValues(Object*);

void* Scaleform_Render_TreeText_Filter_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    Scaleform_Render_TreeText_Filter_InitByDefaultValues(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_Render_TreeText_Filter_ctor

// @f4 0x14228f630
namespace ns_Scaleform_Render_GlowFilter_ctor {
// Scaleform::RefCountImplCore vftable
extern const void* const Scaleform_RefCountImplCore_vftable[];
// Scaleform::Render::GlowFilter vftable
extern const void* const Scaleform_Render_GlowFilter_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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
        virtual void* Alloc(UPInt size, unsigned flags);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile  int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void Release();
    };

    template <class C, int Stat>
    class RefCountBaseV : public RefCountVImpl
    {
    public:
        RefCountBaseV() {}
        void* operator new(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        void operator delete(void* p);
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr& operator=(C* p)
        {
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point() : x(0), y(0) {}
            Point(T x_, T y_) : x(x_), y(y_) {}
            Point& operator=(const Point& o)
            {
                x = o.x;
                y = o.y;
                return *this;
            }

            T x;
            T y;
        };

        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            Color() {}
            void SetRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
            {
                Channels.Red = r;
                Channels.Green = g;
                Channels.Blue = b;
                Channels.Alpha = a;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        enum FilterType
        {
            Filter_Blur,
            Filter_Shadow,
            Filter_Glow,
            Filter_Bevel
        };

        enum
        {
            BlurFilterParams_FilterTypeMask = 7,
            BlurFilterParams_Inner = 0x20,
            BlurFilterParams_Highlight = 0x80
        };

        struct BlurFilterParams
        {
            BlurFilterParams(unsigned mode = Filter_Blur, unsigned passes = 1, float blurx = 100, float blury = 100, float strength = 1.0f)
                : Mode(mode), Passes(passes), BlurX(blurx), BlurY(blury), Strength(strength)
            {
                Colors[0].SetRGBA(0, 0, 0, 255);
                Colors[1].SetRGBA(0, 0, 0, 0);
            }

            unsigned int Mode;
            unsigned int Passes;
            float BlurX;
            float BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];
        };

        class Filter : public RefCountBaseV<Filter, 2>
        {
        public:
            Filter(FilterType type) : Type(type), Frozen(false) {}

            FilterType Type;
            bool Frozen;
        };

        class BlurFilterImpl : public Filter
        {
        public:
            BlurFilterImpl(FilterType type) : Filter(type), Params(), Distance(0), Angle(0)
            {
                Params.Mode = (Params.Mode & ~BlurFilterParams_FilterTypeMask) | type;
            }

            void SetAngleDistance(float angle, float distance)
            {
                Angle = angle;
                Distance = distance;
                Params.Offset = Point<float>(cosf(angle) * distance, sinf(angle) * distance);
            }

            BlurFilterParams Params;
            float Distance;
            float Angle;
        };

        // The game's Render::GlowFilter vftable (Scaleform_Render_GlowFilter_vftable) has no symbol-map name,
        // so the ctor stores it by hand instead of letting the compiler bind ??_7GlowFilter.
        class __declspec(novtable) GlowFilter : public BlurFilterImpl
        {
        public:
            GlowFilter(float blurx = 6.0f, float blury = 6.0f, unsigned passes = 1);
        };
    }
}

namespace Scaleform
{
    namespace Render
    {
        // src: PC_PDB_2019 0x14228f630
        GlowFilter::GlowFilter(float blurx, float blury, unsigned passes) : BlurFilterImpl(Filter_Glow)
        {
            *reinterpret_cast<const void* const**>(this) = Scaleform_Render_GlowFilter_vftable;
            Params.BlurX = blurx * 20.0f;
            Params.BlurY = blury * 20.0f;
            Params.Passes = passes;
            Params.Offset = Point<float>(0, 0);
            Params.Colors[0].SetRGBA(0xFF, 0, 0, 0xFF);
            Params.Strength = 2.0f;
        }
    }
}
}   // namespace ns_Scaleform_Render_GlowFilter_ctor

// @f4 0x14228f6d0
namespace ns_Scaleform_RangeDataArray_Iterator_ctor_GFx_TextField {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* Scaleform_RangeDataArray_Iterator_ctor_GFx_TextField(Object* apArg1, void* apArg2)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_RangeDataArray_Iterator_ctor_GFx_TextField

// @f4 0x14228f6e0
namespace ns_Scaleform_RangeDataArray_Iterator_ctor_GFx_TextField_2 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object2* Scaleform_RangeDataArray_Iterator_ctor_GFx_TextField_2(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace ns_Scaleform_RangeDataArray_Iterator_ctor_GFx_TextField_2

// @f4 0x14228f700
namespace ns_Scaleform_RangeDataArray_Iterator_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    __int64 m8; // +0x8
};


Object* Scaleform_RangeDataArray_Iterator_ctor_void(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = -1;
    return apArg1;
}
}   // namespace ns_Scaleform_RangeDataArray_Iterator_ctor_void

// @f4 0x14228f720
namespace ns_Scaleform_StringLH_HashNode_NodeRef_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* Scaleform_StringLH_HashNode_NodeRef_ctor(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3;
    return apArg1;
}
}   // namespace ns_Scaleform_StringLH_HashNode_NodeRef_ctor

// @f4 0x14228f730
namespace ns_Scaleform_WStringBuffer_ReserveHeader_ctor_Scaleform_WStringBuffer_ReserveHeader {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object2* Scaleform_WStringBuffer_ReserveHeader_ctor_Scaleform_WStringBuffer_ReserveHeader(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace ns_Scaleform_WStringBuffer_ReserveHeader_ctor_Scaleform_WStringBuffer_ReserveHeader

// @f4 0x14228f750
namespace ns_Scaleform_WStringBuffer_ReserveHeader_ctor_wchar_t_u_int64 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* Scaleform_WStringBuffer_ReserveHeader_ctor_wchar_t_u_int64(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3;
    return apArg1;
}
}   // namespace ns_Scaleform_WStringBuffer_ReserveHeader_ctor_wchar_t_u_int64

// @f4 0x14228f760
namespace ns_Scaleform_Render_ShadowFilter_ctor_float_float_float_float_u_int {
// Scaleform::RefCountImplCore vftable
extern const void* const Scaleform_RefCountImplCore_vftable[];
// Scaleform::Render::ShadowFilter vftable
extern const void* const Scaleform_Render_ShadowFilter_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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
        virtual void* Alloc(UPInt size, unsigned flags);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile  int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void Release();
    };

    template <class C, int Stat>
    class RefCountBaseV : public RefCountVImpl
    {
    public:
        RefCountBaseV() {}
        void* operator new(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        void operator delete(void* p);
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr& operator=(C* p)
        {
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point() : x(0), y(0) {}
            Point(T x_, T y_) : x(x_), y(y_) {}
            Point& operator=(const Point& o)
            {
                x = o.x;
                y = o.y;
                return *this;
            }

            T x;
            T y;
        };

        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            Color() {}
            void SetRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
            {
                Channels.Red = r;
                Channels.Green = g;
                Channels.Blue = b;
                Channels.Alpha = a;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        enum FilterType
        {
            Filter_Blur,
            Filter_Shadow,
            Filter_Glow,
            Filter_Bevel
        };

        enum
        {
            BlurFilterParams_FilterTypeMask = 7,
            BlurFilterParams_Inner = 0x20,
            BlurFilterParams_Highlight = 0x80
        };

        struct BlurFilterParams
        {
            BlurFilterParams(unsigned mode = Filter_Blur, unsigned passes = 1, float blurx = 100, float blury = 100, float strength = 1.0f)
                : Mode(mode), Passes(passes), BlurX(blurx), BlurY(blury), Strength(strength)
            {
                Colors[0].SetRGBA(0, 0, 0, 255);
                Colors[1].SetRGBA(0, 0, 0, 0);
            }

            unsigned int Mode;
            unsigned int Passes;
            float BlurX;
            float BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];
        };

        class Filter : public RefCountBaseV<Filter, 2>
        {
        public:
            Filter(FilterType type) : Type(type), Frozen(false) {}

            FilterType Type;
            bool Frozen;
        };

        class BlurFilterImpl : public Filter
        {
        public:
            BlurFilterImpl(FilterType type) : Filter(type), Params(), Distance(0), Angle(0)
            {
                Params.Mode = (Params.Mode & ~BlurFilterParams_FilterTypeMask) | type;
            }

            void SetAngleDistance(float angle, float distance)
            {
                Angle = angle;
                Distance = distance;
                Params.Offset = Point<float>(cosf(angle) * distance, sinf(angle) * distance);
            }

            BlurFilterParams Params;
            float Distance;
            float Angle;
        };

        // The game's Render::ShadowFilter vftable (Scaleform_Render_ShadowFilter_vftable) has no symbol-map name,
        // so the ctor stores it by hand instead of letting the compiler bind ??_7ShadowFilter.
        class __declspec(novtable) ShadowFilter : public BlurFilterImpl
        {
        public:
            ShadowFilter(float angle, float dist, float blurx, float blury, unsigned passes);
        };
    }
}

namespace Scaleform
{
    namespace Render
    {
        // src: PC_PDB_2019 0x14228f760
        ShadowFilter::ShadowFilter(float angle, float dist, float blurx, float blury, unsigned passes) : BlurFilterImpl(Filter_Shadow)
        {
            *reinterpret_cast<const void* const**>(this) = Scaleform_Render_ShadowFilter_vftable;
            Params.BlurX = blurx * 20.0f;
            Params.BlurY = blury * 20.0f;
            Params.Passes = passes;
            SetAngleDistance(angle, dist * 20.0f);
            Params.Colors[0].SetRGBA(0, 0, 0, 0xFF);
        }
    }
}
}   // namespace ns_Scaleform_Render_ShadowFilter_ctor_float_float_float_float_u_int

// @f4 0x14228fed0
namespace ns_Scaleform_ArrayBase_dtor_GFx_TextField {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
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
void Scaleform_ConstructorMov_DestructArray_Scaleform_Render_Text_StyledText_HTMLImageTagInfo_u_int64(void*, void*);

void Scaleform_ArrayBase_dtor_GFx_TextField(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray_Scaleform_Render_Text_StyledText_HTMLImageTagInfo_u_int64(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_GFx_TextField

// @f4 0x14228ff00
namespace ns_Scaleform_ArrayDH_dtor_GFx_TextField {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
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
void Scaleform_ConstructorMov_DestructArray_Scaleform_Render_Text_StyledText_HTMLImageTagInfo_u_int64(void*, void*);

void Scaleform_ArrayDH_dtor_GFx_TextField(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray_Scaleform_Render_Text_StyledText_HTMLImageTagInfo_u_int64(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayDH_dtor_GFx_TextField

// @f4 0x14228ff50
namespace ns_Scaleform_ArrayDataBase_dtor_GFx_TextField {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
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
void Scaleform_ConstructorMov_DestructArray_Scaleform_Render_Text_StyledText_HTMLImageTagInfo_u_int64(void*, void*);

void Scaleform_ArrayDataBase_dtor_GFx_TextField(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray_Scaleform_Render_Text_StyledText_HTMLImageTagInfo_u_int64(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_GFx_TextField

// @f4 0x14228ffa0
namespace ns_Scaleform_ArrayDataDH_dtor_GFx_TextField {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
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
void Scaleform_ConstructorMov_DestructArray_Scaleform_Render_Text_StyledText_HTMLImageTagInfo_u_int64(void*, void*);

void Scaleform_ArrayDataDH_dtor_GFx_TextField(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray_Scaleform_Render_Text_StyledText_HTMLImageTagInfo_u_int64(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayDataDH_dtor_GFx_TextField

// @f4 0x14228fff0
namespace ns_Scaleform_AutoPtr_Scaleform_GFx_TextField_CSSHolderBase_dtor {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object2
{
    virtual void vf0(int);
};


void Scaleform_AutoPtr_Scaleform_GFx_TextField_CSSHolderBase_dtor(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        if (apArg1->m8 != 0)
        {
            Object2* value = apArg1->m0;
            apArg1->m8 = 0;
            value->vf0(1);
        }
        apArg1->m0 = 0;
    }
    apArg1->m8 = 0;
}
}   // namespace ns_Scaleform_AutoPtr_Scaleform_GFx_TextField_CSSHolderBase_dtor

// @f4 0x142290040
namespace ns_Scaleform_HashSetBase_dtor_GFx_TextField {
struct Heap {
    void (**vtbl)(...);
    void Free(void* p) {
        reinterpret_cast<void (*)(Heap*, void*)>(vtbl[0x60 / 8])(this, p);
    }
};

extern "C" {
extern Heap* Scaleform_Memory_pGlobalHeap;
}
extern "C" void Scaleform_RefCountNTSImpl_Release(void* p);

struct StrData {
    uint64_t pad00;
    volatile long uiRefCount;
};

struct Entry {
    int64_t iNext;
    uint64_t pad08;
    uintptr_t uStrPtr;
    void* pVal;
};

struct Table {
    uint64_t uiEntryCount;
    uint64_t uiSizeMask;
    Entry aEntries[1];
};

struct HashSetBase {
    Table* pTable;

    ~HashSetBase();
};

// Destroys all occupied entries in the hash set and frees its backing table.
// src: PC_PDB_2019 0x142290040
HashSetBase::~HashSetBase() {
    if (pTable) {
        for (uint64_t i = 0, n = pTable->uiSizeMask; i <= n; ++i) {
            Entry* e = &pTable->aEntries[i];
            if (e->iNext != -2) {
                if (e->pVal) {
                    Scaleform_RefCountNTSImpl_Release(e->pVal);
                }
                StrData* sd = reinterpret_cast<StrData*>(e->uStrPtr & ~uintptr_t(3));
                if (_InterlockedDecrement(&sd->uiRefCount) == 0) {
                    Scaleform_Memory_pGlobalHeap->Free(sd);
                }
                e->iNext = -2;
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
        pTable = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_GFx_TextField

// @f4 0x142290190
namespace ns_Scaleform_StringLH_HashNode_dtor_GFx_TextField {
// src: PC_PDB_2019 0x142290190
class MemoryHeap {
public:
  virtual void VS0(); virtual void VS1(); virtual void VS2(); virtual void VS3(); virtual void VS4(); virtual void VS5();
  virtual void VS6(); virtual void VS7(); virtual void VS8(); virtual void VS9(); virtual void VS10(); virtual void VS11();
  virtual void Free(void* p);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
namespace Scaleform { struct RefCountNTSImpl { void Release() const; }; }
using Scaleform::RefCountNTSImpl;
struct StrData { __int64 Size; long RefCount; };
struct HashNode { unsigned __int64 First; RefCountNTSImpl* Second; };
void Scaleform_StringLH_HashNode_dtor_GFx_TextField(HashNode* self)
{
  if (self->Second) self->Second->Release();
  StrData* d = (StrData*)(self->First & ~3ULL);
  if (_InterlockedDecrement(&d->RefCount) == 0)
    Scaleform_Memory_pGlobalHeap->Free(d);
}
}   // namespace ns_Scaleform_StringLH_HashNode_dtor_GFx_TextField

// @f4 0x142290220
namespace ns_Scaleform_Render_Text_StyledText_HTMLImageTagInfo_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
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
    virtual void vf12(void*);
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImpl_Release(void*);

void Scaleform_Render_Text_StyledText_HTMLImageTagInfo_dtor(Object* apArg1)
{
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m18) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    Object4* sub2 = (Object4*)(((unsigned __int64)apArg1->m8) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub2->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->m0);
    }
}
}   // namespace ns_Scaleform_Render_Text_StyledText_HTMLImageTagInfo_dtor

// @f4 0x142290290
namespace ns_Scaleform_GFx_TextField_ShadowParams_dtor {
struct RefCounted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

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
    virtual void unk60(void* arg);
};

struct State {
    void* unk00;
    RefCounted* refObj;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted* obj);

void Scaleform_GFx_TextField_ShadowParams_dtor(State* state)
{
    Scaleform_Memory_pGlobalHeap->unk60(state->unk28);
    Scaleform_Memory_pGlobalHeap->unk60(state->unk10);

    RefCounted* obj = state->refObj;
    if (--obj->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(obj);
}
}   // namespace ns_Scaleform_GFx_TextField_ShadowParams_dtor

// @f4 0x1422902f0
namespace ns_Scaleform_GFx_TextField_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0;
    uint8_t pad8[0x10];
    void* m18;
    uint8_t pad20[0xb8];
    void* md8;
    void* me0;
    uint8_t pade8[0x8];
    void* mf0;
    uint8_t padf8[0x8];
    void* m100;
    Object5* m108;
    unsigned char m110;
    uint8_t pad111[0x7];
    Object3* m118;
    void* m120;
    uint8_t pad128[0x8];
    unsigned char m130;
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
    virtual void* vf12(void*);
};

struct Object3
{
    uint8_t pad0[0x8];
    Object4* m8;
    void* m10;
    uint8_t pad18[0x10];
    void* m28;
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object5
{
    virtual void* vf0(int);
};

struct Object6
{
    uint8_t pad0[0x8];
    int m8;
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_TextField_vftable[];
extern unsigned char Scaleform_GFx_TextField_vftable_2[];
void Scaleform_RefCountNTSImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_GFx_Resource_Release(void*);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);
void Scaleform_GFx_InteractiveObject_dtor(Object*);
void Scaleform_Render_Text_DocView_Close(void*);
void Scaleform_HashSetBase_dtor_GFx_TextField(void*);

void Scaleform_GFx_TextField_dtor(Object* apArg1)
{
    void* value = apArg1->m120;
    (&apArg1->m0)[0] = Scaleform_GFx_TextField_vftable;
    (&apArg1->m18)[0] = Scaleform_GFx_TextField_vftable_2;
    if (value != 0)
    {
        Scaleform_HashSetBase_dtor_GFx_TextField(value);
        Scaleform_Memory_pGlobalHeap->vf12(value);
    }
    void* value4 = apArg1->me0;
    (&apArg1->m120)[0] = 0;
    Scaleform_Render_Text_DocView_Close(value4);
    void* value12 = apArg1->m118;
    if (apArg1->m118 != 0)
    {
        Object3* value6 = apArg1->m118;
        Scaleform_Memory_pGlobalHeap->vf12(apArg1->m118->m28);
        Scaleform_Memory_pGlobalHeap->vf12(value6->m10);
        void* value9 = value6->m8;
        if (--value6->m8->m18 == 0)
        {
            Scaleform_GFx_ASStringNode_ReleaseNode(value9);
        }
        Scaleform_Memory_pGlobalHeap->vf12(value6);
        value12 = value6;
    }
    Scaleform_RefCountNTSImplCore_dtor(&apArg1->m130);
    if (apArg1->m108 != 0)
    {
        if (apArg1->m110 != 0)
        {
            Object5* value14 = apArg1->m108;
            (&apArg1->m110)[0] = 0;
            value14->vf0(1);
        }
        (&apArg1->m108)[0] = 0;
    }
    (&apArg1->m110)[0] = 0;
    Object6* sub = (Object6*)(((unsigned __int64)apArg1->m100) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    if (apArg1->mf0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->mf0);
    }
    if (apArg1->me0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->me0);
    }
    if (apArg1->md8 != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->md8);
    }
    Scaleform_GFx_InteractiveObject_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_TextField_dtor

// @f4 0x142290440
namespace ns_Scaleform_GFx_TextField_SetTextValue_TranslateInfo_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x840];
    unsigned char m840; // +0x840
    uint8_t pad841[0x1f];
    unsigned char m860; // +0x860
};

void Scaleform_WStringBuffer_dtor(void*);

void Scaleform_GFx_TextField_SetTextValue_TranslateInfo_dtor(Object* apArg1)
{
    Scaleform_WStringBuffer_dtor(&apArg1->m860);
    Scaleform_WStringBuffer_dtor(&apArg1->m840);
}
}   // namespace ns_Scaleform_GFx_TextField_SetTextValue_TranslateInfo_dtor

// @f4 0x142290480
namespace ns_Scaleform_NewOverrideBase_323_operator_new {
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

void Scaleform_NewOverrideBase_323_operator_new(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 0x143;
    Scaleform_Memory_pGlobalHeap->vf14(apArg2, apArg1, &tmp);
}
}   // namespace ns_Scaleform_NewOverrideBase_323_operator_new

// @f4 0x1422904d0
namespace ns_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_74_operator_new {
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

void Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_74_operator_new(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 0x4a;
    Scaleform_Memory_pGlobalHeap->vf14(apArg2, apArg1, &tmp);
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_74_operator_new

// @f4 0x142290500
namespace ns_Scaleform_StringHashLH_operator_new {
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

void Scaleform_StringHashLH_operator_new(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 2;
    Scaleform_Memory_pGlobalHeap->vf14(apArg2, apArg1, &tmp);
}
}   // namespace ns_Scaleform_StringHashLH_operator_new

// @f4 0x142290550
namespace ns_Scaleform_AutoPtr_Scaleform_GFx_TextField_CSSHolderBase_operator_assign {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object2
{
    virtual void vf0(int);
};


void* Scaleform_AutoPtr_Scaleform_GFx_TextField_CSSHolderBase_operator_assign(Object* apArg1, void* apArg2)
{
    if (apArg1->m0 != apArg2)
    {
        if (apArg1->m0 != 0)
        {
            if (apArg1->m8 != 0)
            {
                Object2* value = apArg1->m0;
                apArg1->m8 = 0;
                value->vf0(1);
            }
        }
        apArg1->m0 = (Object2*)apArg2;
    }
    apArg1->m8 = (apArg2 != 0);
    return apArg1;
}
}   // namespace ns_Scaleform_AutoPtr_Scaleform_GFx_TextField_CSSHolderBase_operator_assign

// @f4 0x1422905a0
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_ImageDesc_operator_assign_Scaleform_Ptr_Scaleform_Render_Text_ImageDesc {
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

Holder* Scaleform_Ptr_Scaleform_Render_Text_ImageDesc_operator_assign_Scaleform_Ptr_Scaleform_Render_Text_ImageDesc(Holder* destination, Holder* source)
{
    RefCounted* replacement = source->object;
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = destination->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    destination->object = source->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_ImageDesc_operator_assign_Scaleform_Ptr_Scaleform_Render_Text_ImageDesc

// @f4 0x1422905e0
namespace ns_Scaleform_Ptr_Scaleform_GFx_Clipboard_operator_assign {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_Clipboard_operator_assign(Object* apArg1, void* apArg2)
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
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_Clipboard_operator_assign

// @f4 0x142290620
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_DocView_operator_assign_GFx_TextField {
// src: PC_PDB_2019 0x142290620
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
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_DocView_operator_assign_GFx_TextField

// @f4 0x142290660
namespace ns_Scaleform_Ptr_Scaleform_GFx_Text_EditorKit_operator_assign_Scaleform_GFx_Text_EditorKit {
class ScaleformEditorKit;

class ScaleformPtr
{
public:
    ScaleformEditorKit* m_pObject; // 0x00
};

void Scaleform_RefCountImpl_Release(void* apObject);

// src: PC_PDB_2019 0x142290660
ScaleformPtr* Scaleform_Ptr_Scaleform_GFx_Text_EditorKit_operator_assign_Scaleform_GFx_Text_EditorKit(ScaleformPtr* apThis, ScaleformEditorKit& arSrc)
{
    if (apThis->m_pObject != 0)
        Scaleform_RefCountImpl_Release(apThis->m_pObject);
    apThis->m_pObject = &arSrc;
    return apThis;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_Text_EditorKit_operator_assign_Scaleform_GFx_Text_EditorKit

// @f4 0x1422906a0
namespace ns_Scaleform_Ptr_Scaleform_GFx_Text_EditorKit_operator_assign_Scaleform_Ptr_Scaleform_GFx_Text_EditorKit {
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

void* Scaleform_Ptr_Scaleform_GFx_Text_EditorKit_operator_assign_Scaleform_Ptr_Scaleform_GFx_Text_EditorKit(Object2* apArg1, Object* apArg2)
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
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_Text_EditorKit_operator_assign_Scaleform_Ptr_Scaleform_GFx_Text_EditorKit

// @f4 0x1422906e0
namespace ns_Scaleform_Ptr_Scaleform_Render_FilterSet_operator_assign_GFx_TextField {
// src: PC_PDB_2019 0x1422906e0
namespace Scaleform
{
	namespace Render
	{
		class FilterSet;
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

	template class Ptr<Render::FilterSet>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_FilterSet_operator_assign_GFx_TextField

// @f4 0x142290720
namespace ns_Scaleform_Ptr_Scaleform_Render_FilterSet_operator_assign_GFx_TextField_2 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_Render_FilterSet_operator_assign_Scaleform_Render_FilterSet(Object* apArg1, void* apArg2)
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
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_FilterSet_operator_assign_GFx_TextField_2

// @f4 0x142290760
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_StyledText_operator_assign_Scaleform_Render_Text_StyledText {
// src: PC_PDB_2019 0x142290760
namespace Scaleform
{
	namespace Render
	{
		namespace Text
		{
			class StyledText;
		}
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

	template class Ptr<Render::Text::StyledText>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_StyledText_operator_assign_Scaleform_Render_Text_StyledText

// @f4 0x1422907a0
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_StyledText_operator_assign_Scaleform_Ptr_Scaleform_Render_Text_StyledText {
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

Holder* Scaleform_Ptr_Scaleform_Render_Text_StyledText_operator_assign(Holder* destination, Holder* source)
{
    RefCounted* replacement = source->object;
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = destination->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    destination->object = source->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_StyledText_operator_assign_Scaleform_Ptr_Scaleform_Render_Text_StyledText

// @f4 0x1422907e0
namespace ns_Scaleform_Ptr_Scaleform_GFx_TextKeyMap_operator_assign {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_TextKeyMap_operator_assign(Object* apArg1, void* apArg2)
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
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_TextKeyMap_operator_assign

// @f4 0x142290820
namespace ns_Scaleform_RangeData_operator_assign_GFx_TextField {
void Scaleform_RefCountNTSImpl_Release(void* ptr);

struct RefCounted
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t refCount;
};

struct CopyTarget
{
    void* unk00;
    void* unk08;
    RefCounted* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

CopyTarget* Scaleform_RangeData_operator_assign(CopyTarget* self, const CopyTarget* rhs)
{
    self->unk00 = rhs->unk00;
    self->unk08 = rhs->unk08;

    RefCounted* incoming = rhs->unk10;
    if (incoming != nullptr)
        ++incoming->refCount;

    if (self->unk10 != nullptr)
        Scaleform_RefCountNTSImpl_Release(self->unk10);

    self->unk10 = rhs->unk10;
    self->unk18 = rhs->unk18;
    self->unk1c = rhs->unk1c;

    return self;
}
}   // namespace ns_Scaleform_RangeData_operator_assign_GFx_TextField

// @f4 0x1422908a0
namespace ns_Scaleform_StringLH_HashNode_operator_assign_GFx_TextField {
struct HandleObject
{
    uint64_t unk00;
    long refCount;
};

struct HandleSlot
{
    uint64_t unk00;
    HandleObject* object;
};

void Scaleform_String_operator_assign_Scaleform_String();
void Scaleform_RefCountNTSImpl_Release(void*);

HandleSlot* Scaleform_StringLH_HashNode_operator_assign_GFx_TextField(HandleSlot* self, const HandleSlot* source)
{
    Scaleform_String_operator_assign_Scaleform_String();

    HandleObject* incoming = source->object;
    if (incoming)
        ++incoming->refCount;

    HandleObject* previous = self->object;
    if (previous)
        Scaleform_RefCountNTSImpl_Release((void*)previous);

    self->object = source->object;
    return self;
}
}   // namespace ns_Scaleform_StringLH_HashNode_operator_assign_GFx_TextField

// @f4 0x1422908f0
namespace ns_Scaleform_StringLH_HashNode_operator_assign_GFx_TextField_2 {
namespace Scaleform {

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void Release() const;
    int RefCount;                       // 0x08
};

class String
{
public:
    struct NoCaseHashFunctor {};
    void operator=(const String& src);
    void* pData;
};

class StringLH : public String { public: using String::operator=; };

namespace Render { namespace Text {
struct ImageDesc : public RefCountNTSImpl {};
} }

template <class C>
class Ptr
{
public:
    void operator=(const Ptr& other)
    {
        if (other.pObject)
            ++other.pObject->RefCount;
        if (pObject)
            pObject->Release();
        pObject = other.pObject;
    }
    C* pObject;
};

template <class C, class HashF>
struct StringLH_HashNode
{
    struct NodeRef
    {
        const String* pFirst;
        const C* pSecond;
    };
    StringLH First;
    C Second;
    void operator=(const NodeRef& src);
};

// src: PC_PDB_2019 0x1422908f0
template <>
void StringLH_HashNode<Ptr<Render::Text::ImageDesc>, String::NoCaseHashFunctor>::operator=(const NodeRef& src)
{
    First = *src.pFirst;
    Second = *src.pSecond;
}

}
}   // namespace ns_Scaleform_StringLH_HashNode_operator_assign_GFx_TextField_2

// @f4 0x142290a10
namespace ns_Scaleform_GFx_TextField_CSSHolderBase_UrlZone_operator_assign {
void Scaleform_RefCountNTSImpl_Release(void* ptr);

struct RefCounted
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t refCount;
};

struct SmartPtr
{
    RefCounted* ptr;
    uint32_t unk08;
    uint32_t unk0c;
};

SmartPtr* Scaleform_GFx_TextField_CSSHolderBase_UrlZone_operator_assign(SmartPtr* self, const SmartPtr* rhs)
{
    RefCounted* incoming = rhs->ptr;
    if (incoming != nullptr)
        ++incoming->refCount;

    RefCounted* previous = self->ptr;
    if (previous != nullptr)
        Scaleform_RefCountNTSImpl_Release(previous);

    self->ptr = rhs->ptr;
    self->unk08 = rhs->unk08;
    self->unk0c = rhs->unk0c;
    return self;
}
}   // namespace ns_Scaleform_GFx_TextField_CSSHolderBase_UrlZone_operator_assign

// @f4 0x142290ac0
namespace ns_Scaleform_Render_Text_TextFilter_operator_eq {
extern "C" bool Scaleform_Render_BlurFilterParams_EqualsAll(const void*, const void*);
struct Params { char pad[0x10]; float a, b, c; char pad2[0x24]; int d; float f, g; unsigned char e; };
// src: PC_PDB_2019 0x142290ac0
bool Equals(const Params* self, const Params* other) {

    if (self->a != other->a) return false;
    if (self->b != other->b) return false;
    if (self->c != other->c) return false;
    if (!Scaleform_Render_BlurFilterParams_EqualsAll((char*)self + 0x1c, (char*)other + 0x1c)) return false;
    if (self->d != other->d) return false;
    if (self->e != other->e) return false;
    if (self->f != other->f) return false;
    if (self->g != other->g) return false;
    return true;
}
}   // namespace ns_Scaleform_Render_Text_TextFilter_operator_eq

// @f4 0x142290db0
namespace ns_Scaleform_GFx_TextField_vector_deleting_dtor {
// src: reasoned from the secondary virtual dispatch and the primary base size.
// The concrete types and the purpose of the shared virtual are unknown.
namespace Scaleform
{
    struct PrimaryReceiver
    {
        virtual void Scaleform_GFx_TextField_scalar_deleting_dtor() = 0;

        int RefCount;
        void* pWeakProxy;
    };

    struct SecondaryReceiver
    {
        virtual void Scaleform_GFx_TextField_scalar_deleting_dtor() = 0;
    };

    template <class Primary, class Secondary>
    struct CombinedReceiver : Primary, Secondary
    {
        CombinedReceiver() {}
        virtual void Scaleform_GFx_TextField_scalar_deleting_dtor() override;
    };

    static_assert(sizeof(PrimaryReceiver) == 24, "Unexpected secondary base offset");
    template CombinedReceiver<PrimaryReceiver, SecondaryReceiver>::CombinedReceiver();
}
}   // namespace ns_Scaleform_GFx_TextField_vector_deleting_dtor

// @f4 0x142290dc0
namespace ns_Scaleform_RangeData_scalar_deleting_dtor_GFx_TextField {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void operator_delete_void(void*);
void Scaleform_RefCountNTSImpl_Release(void*, int);

void* Scaleform_RangeData_scalar_deleting_dtor_GFx_TextField(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->m10, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RangeData_scalar_deleting_dtor_GFx_TextField

// @f4 0x142290e00
namespace ns_Scaleform_RefCountBase_Scaleform_Render_Filter_2_scalar_deleting_dtor {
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

void* Scaleform_RefCountBase_Scaleform_Render_Filter_2_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_Scaleform_Render_Filter_2_scalar_deleting_dtor

// @f4 0x142290e40
namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_GFx_TextField {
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
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseNTS_scalar_deleting_dtor_GFx_TextField(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_GFx_TextField

// @f4 0x142290e80
namespace ns_Scaleform_StringHashLH_scalar_deleting_dtor {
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
void Scaleform_HashSetBase_dtor_GFx_TextField(void*, int);

void* Scaleform_StringHashLH_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_HashSetBase_dtor_GFx_TextField(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_StringHashLH_scalar_deleting_dtor

// @f4 0x142290ec0
namespace ns_Scaleform_StringLH_HashNode_scalar_deleting_dtor_GFx_TextField {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct ImageDescHashNode;
struct StringDataDesc;
struct MemoryHeap;

struct ImageDescHashNode
{
    void* First; // StringLH
    void* Second; // Ptr<ImageDesc>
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
    virtual void Free(StringDataDesc*);
};


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void operator_delete_void(void*);
void Scaleform_RefCountNTSImpl_Release(void*, int);

// src: PC_PDB_2019 0x142290ec0 (Scaleform::StringLH_HashNode<Ptr<Text::ImageDesc>, String::NoCaseHashFunctor> scalar deleting destructor)
void* ImageDescHashNode_ScalarDeletingDestructor(ImageDescHashNode* self, int flags)
{
    if (self->Second != 0)
    {
        Scaleform_RefCountNTSImpl_Release(self->Second, flags);
    }
    StringDataDesc* sub = (StringDataDesc*)(((unsigned __int64)self->First) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->RefCount) == 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(sub);
    }
    if ((flags & 1) != 0)
    {
        operator_delete_void(self);
    }
    return self;
}
}   // namespace ns_Scaleform_StringLH_HashNode_scalar_deleting_dtor_GFx_TextField

// @f4 0x142290f20
namespace ns_Scaleform_Render_BlurFilter_scalar_deleting_dtor {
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

void* Scaleform_Render_BlurFilter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_BlurFilter_scalar_deleting_dtor

// @f4 0x142290f60
namespace ns_Scaleform_Render_BlurFilterImpl_scalar_deleting_dtor {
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

void* Scaleform_Render_BlurFilterImpl_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_BlurFilterImpl_scalar_deleting_dtor

// @f4 0x142290fa0
namespace ns_Scaleform_Render_Text_DocView_DocumentListener_scalar_deleting_dtor {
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
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_Render_Text_DocView_DocumentListener_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_DocView_DocumentListener_scalar_deleting_dtor

// @f4 0x142290fe0
namespace ns_Scaleform_Render_Filter_scalar_deleting_dtor {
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

void* Scaleform_Render_Filter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Filter_scalar_deleting_dtor

// @f4 0x142291020
namespace ns_Scaleform_Render_GlowFilter_scalar_deleting_dtor {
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

void* Scaleform_Render_GlowFilter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_GlowFilter_scalar_deleting_dtor

// @f4 0x142291060
namespace ns_Scaleform_Render_Text_StyledText_HTMLImageTagInfo_scalar_deleting_dtor {
namespace Scaleform
{
    // Only the slot this unit calls is named; Free is the thirteenth virtual function.
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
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
        virtual void Free(void* ptr);  // 60
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    struct AtomicOpsRaw_4ByteImpl
    {
        typedef unsigned int T;
        typedef volatile long* InterlockTPtr;

        static T ExchangeAdd_NoSync(volatile T* p, T val) { return (T)_InterlockedExchangeAdd((InterlockTPtr)p, (long)val); }
    };

    template <class C>
    class AtomicOps
    {
        typedef AtomicOpsRaw_4ByteImpl Ops;
        typedef Ops::T T;
        typedef volatile T* PT;
        union C2T_union
        {
            C c;
            T t;
        };

    public:
        static C ExchangeAdd_NoSync(volatile C* p, C val)
        {
            C2T_union u;
            u.c = val;
            u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
            return u.c;
        }
    };
}

namespace Scaleform
{
    class Memory
    {
    public:
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };
}

namespace Scaleform
{
    class RefCountNTSImpl
    {
    public:
        void Release() const;
    };

    template <class C>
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

    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;              // 00
            volatile int RefCount;    // 08
            char Data[1];             // 0C

            void Release()
            {
                if ((AtomicOps<int>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    Memory::Free(this);
            }
        };

        ~String() { GetData()->Release(); }

        typedef union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        } DataDescUnion;

        DataDesc* GetData() const
        {
            DataDescUnion u;
            u.pData = pData;
            u.HeapTypeBits = (u.HeapTypeBits & ~(size_t)3);
            return u.pData;
        }

        union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        };
    };

    class MemoryHeap;

    class StringDH : public String
    {
    public:
        MemoryHeap* pHeap;
    };

    namespace Render
    {
        namespace Text
        {
            class ImageDesc : public RefCountNTSImpl
            {
            };

            class StyledText
            {
            public:
                struct HTMLImageTagInfo
                {
                    Ptr<ImageDesc> pTextImageDesc;  // 00
                    StringDH Url;                   // 08
                    StringDH Id;                    // 18
                    unsigned int Width;             // 28
                    unsigned int Height;            // 2C
                    int VSpace;                     // 30
                    int HSpace;                     // 34
                    unsigned int ParaId;            // 38
                    unsigned char Alignment;        // 3C

                    void operator delete(void* p) { Memory::Free(p); }
                    void* Scaleform_Render_Text_StyledText_HTMLImageTagInfo_scalar_deleting_dtor(unsigned int flags);
                };
            };

            // Q14: the compiler-generated scalar deleting destructor, written by hand.
            // src: PC_PDB_2019 0x142291060
            void* StyledText::HTMLImageTagInfo::Scaleform_Render_Text_StyledText_HTMLImageTagInfo_scalar_deleting_dtor(unsigned int flags)
            {
                Id.~StringDH();
                Url.~StringDH();
                pTextImageDesc.~Ptr<ImageDesc>();
                if (flags & 1)
                    operator delete(this);
                return this;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Text_StyledText_HTMLImageTagInfo_scalar_deleting_dtor

// @f4 0x1422910e0
namespace ns_Scaleform_Render_ShadowFilter_scalar_deleting_dtor {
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

void* Scaleform_Render_ShadowFilter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ShadowFilter_scalar_deleting_dtor

// @f4 0x142291120
namespace ns_Scaleform_GFx_TextField_ShadowParams_scalar_deleting_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct ShadowParams;
struct Object2;
struct Object3;

struct ShadowParams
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

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    void* m10; // +0x10
    uint8_t pad18[0x10];
    void* m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

extern ShadowParams* Scaleform_Memory_pGlobalHeap;
void* Scaleform_GFx_ASStringNode_ReleaseNode(void*);

// src: PC_PDB_2019 0x142291120 (Scaleform::GFx::TextField::ShadowParams scalar deleting destructor)
void* ShadowParams_ScalarDeletingDestructor(Object2* self, int flags)
{
    Scaleform_Memory_pGlobalHeap->vf12(self->m28);
    Scaleform_Memory_pGlobalHeap->vf12(self->m10);
    void* value3 = self->m8;
    if (--self->m8->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(value3);
    }
    if ((flags & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_TextField_ShadowParams_scalar_deleting_dtor

// @f4 0x142291190
namespace ns_Scaleform_GFx_TextField_TextDocumentListener_scalar_deleting_dtor {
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
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_GFx_TextField_TextDocumentListener_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_TextField_TextDocumentListener_scalar_deleting_dtor

// @f4 0x1422911d0
namespace ns_Scaleform_GFx_TextField_scalar_deleting_dtor {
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
void Scaleform_GFx_TextField_dtor(void*, int);

void* Scaleform_GFx_TextField_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_TextField_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_TextField_scalar_deleting_dtor

// @f4 0x142291210
namespace ns_Scaleform_GFx_TextField_AddIdImageDescAssoc {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x120];
    void* m120; // +0x120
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
    virtual void vf12(Object5*);
    virtual void vf13();
    virtual Object3* vf14(Object*, int, void*);
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};


extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImpl_Release(void*);
void Scaleform_String_ctor_char(void*, void*);
void Scaleform_HashSetBase_Set_GFx_TextField(void*, void*, void*);

void Scaleform_GFx_TextField_AddIdImageDescAssoc(Object* apArg1, void* apArg2, Object4* apArg3)
{
    int tmp;
    void* tmp2;
    void* tmp3;
    StackObj20 tmp4;
    if (apArg1->m120 == 0)
    {
        tmp = 2;
        Object3* result = (Object3*)(Scaleform_Memory_pGlobalHeap->vf14(apArg1, 8, &tmp));
        if (result != 0)
        {
            result->m0 = 0;
        }
        apArg1->m120 = result;
    }
    if (apArg3 != 0)
    {
        ++apArg3->m8;
    }
    tmp3 = apArg3;
    Scaleform_String_ctor_char(&tmp2, apArg2);
    void* value3 = apArg1->m120;
    tmp4.m0 = &tmp2;
    tmp4.m8 = &tmp3;
    Scaleform_HashSetBase_Set_GFx_TextField(value3, value3, &tmp4);
    Object5* sub = (Object5*)(((unsigned __int64)tmp2) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    if (tmp3 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(tmp3);
    }
}
}   // namespace ns_Scaleform_GFx_TextField_AddIdImageDescAssoc

// @f4 0x1422912e0
namespace ns_Scaleform_GFx_TextField_AdvanceFrame {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp, TextField::AdvanceFrame
// src: PC_PDB_2019 0x1422912e0

namespace Scaleform {

typedef unsigned char      UInt8;
typedef unsigned int       UInt32;
typedef unsigned long long UInt64;
typedef unsigned long long UPInt;
typedef double             Double;

namespace Render { class TreeNode {}; class TreeText : public TreeNode { public: void NotifyLayoutChanged(); }; }

namespace GFx {
namespace Text {

class StyleManager
{
public:
    enum { Loading = 1, LoadingFinished = 2, LoadingError = 3 };
    char         pad[0x28];
    mutable int  State;
    bool IsLoadingFinished() const { return State == LoadingFinished; }
    bool IsError() const           { return State == LoadingError; }
    void SetReady() const          { State = 0; }
};

class EditorKit
{
public:
    char  pad[0xa0];
    unsigned short Flags;
    bool IsMouseCaptured() const { return (Flags & 0x20) != 0; }
    void Advance(Double timer);
};

class DocView
{
public:
    char       pad0[0xd8];
    EditorKit* pEditorKit;
    char       pad1[0x14b - 0xe0];
    UInt8      Flags;
    bool       HasEditorKit() const    { return pEditorKit != 0; }
    EditorKit* GetEditorKit() const    { return pEditorKit; }
    void       SetCompleteReformatReq() { Flags |= 2; }
};

}

class InteractiveObject;
class TextField;

class MovieImpl
{
public:
    char   pad0[0x250];
    UInt64 TimeElapsed;
    char   pad1[0x2f84 - 0x258];
    UInt32 Flags;
    bool   AreRegisteredFontsChanged() const { return (Flags & 2) != 0; }
    bool   IsFocused(const InteractiveObject* ch) const;
    Double GetTimeElapsed() const { return Double(TimeElapsed) / 1000000.; }
};

class ASRootStandIn
{
public:
    char       pad[0x10];
    MovieImpl* pMovieImpl;
};

class AvmTextFieldBase;

class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual void v01(); virtual void v02(); virtual void v03();
    virtual AvmTextFieldBase* ToAvmTextFieldBase();
};

class AvmTextFieldBase : public AvmDisplayObjBase
{
public:
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual const Text::StyleManager* GetStyleSheet() const;
    virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void v29(); virtual void v30();
    virtual bool UpdateTextFromVariable();
};

class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase();
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06();
    virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42();
    virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48();
    virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66();
    virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72();
    virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78();
    virtual void v79();
    virtual UInt8 GetStateChangeFlags() const;

    enum
    {
        StateChanged_FontLib      = 0x1,
        StateChanged_FontMap      = 0x2,
        StateChanged_FontProvider = 0x4,
        StateChanged_Translator   = 0x8
    };

    bool HasAvmObject() const { return AvmObjOffset != 0; }
    AvmDisplayObjBase* GetAvmObjImpl()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<UInt32*>(this) + AvmObjOffset);
    }
    MovieImpl* GetMovieImpl() const { return pASRoot->pMovieImpl; }
    Render::TreeNode* GetRenderNode() const;

    char           pad0[0x18];
    ASRootStandIn* pASRoot;
    char           pad1[0x6d - 0x28];
    UInt8          AvmObjOffset;
    char           pad2[0x90 - 0x6e];
};

class InteractiveObject : public DisplayObjectBase
{
public:
    enum
    {
        Mask_ReqPartialAdvance            = 0x100000,
        Mask_OptAdvList                   = 0x200000,
        Mask_MarkedToRemoveFromOptAdvList = 0x400000,
        Mask_ChangedFlags                 = 0xf0000,
        Shift_ChangedFlags                = 16
    };

    void ClearReqPartialAdvanceFlag() { Flags &= (~Mask_ReqPartialAdvance); }
    bool IsOptAdvListFlagSet() const { return (Flags & Mask_OptAdvList) != 0; }
    bool IsMarkedToRemoveFromOptimizedPlayList() const { return (Flags & Mask_MarkedToRemoveFromOptAdvList) != 0; }
    void MarkToRemoveFromOptimizedPlayList() { Flags |= Mask_MarkedToRemoveFromOptAdvList; }
    void AddToOptimizedPlayList();

    template <class T>
    void ModifyOptimizedPlayListLocal();

    virtual void SetStateChangeFlags(UInt8 flags)
    {
        Flags = (Flags & ~Mask_ChangedFlags) | ((flags << Shift_ChangedFlags) & Mask_ChangedFlags);
    }

    char   pad3[0xb8 - 0x90];
    UInt32 Flags;
    char   pad4[0xd8 - 0xbc];
};

class StringLH
{
public:
    struct DataDesc { UPInt Size; unsigned RefCount; char Data[1]; };
    UPInt HeapTypeBits;
    const char* ToCStr() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~(UPInt)3)->Data; }
};

class TextField : public InteractiveObject
{
public:
    enum
    {
        Flags_NextFrame           = 0x40,
        Flags_OriginalIsHtml      = 0x1000,
        Flags_ForceOneTimeAdvance = 0x4000,
        Flags_ForceAdvance        = 0x8000,
        Flags_NeedUpdateLayout    = 0x10000
    };

    class TextDocumentListener
    {
    public:
        void TranslatorChanged();
    };

    virtual void AdvanceFrame(bool nextFrame, float framePos);
    virtual int  CheckAdvanceStatus(bool playingNow);
    bool SetTextValue(const char* newText, bool html = false, bool notifyVariable = true);

    bool IsOriginalHtml() const         { return (Flags2 & Flags_OriginalIsHtml) != 0; }
    void ClearForceOneTimeAdvance()     { Flags2 &= (~Flags_ForceOneTimeAdvance); }
    bool IsForceOneTimeAdvance() const  { return (Flags2 & Flags_ForceOneTimeAdvance) != 0; }
    bool IsForceAdvance() const         { return (Flags2 & Flags_ForceAdvance) != 0; }
    void SetNeedUpdateLayoutFlag()      { Flags2 |= Flags_NeedUpdateLayout; }
    bool IsNeedUpdateLayoutFlag() const { return (Flags2 & Flags_NeedUpdateLayout) != 0; }
    void SetDirtyFlag()
    {
        static_cast<Render::TreeText*>(GetRenderNode())->NotifyLayoutChanged();
    }

    AvmTextFieldBase* GetAvmTextField()
    {
        return GetAvmObjImpl()->ToAvmTextFieldBase();
    }
    const Text::StyleManager* GetStyleSheet() const
    {
        if (HasAvmObject())
            return const_cast<TextField*>(this)->GetAvmTextField()->GetStyleSheet();
        return 0;
    }
    Text::EditorKit* GetEditorKit() const { return pDocument->GetEditorKit(); }

    char            pad5[0xe0 - 0xd8];
    Text::DocView*  pDocument;
    char            pad6[0xfc - 0xe8];
    UInt32          Flags2;
    StringLH        OriginalTextValue;
    char            pad7[0x130 - 0x108];
    TextDocumentListener TextDocListener;
};

template <class T>
void InteractiveObject::ModifyOptimizedPlayListLocal()
{
    switch (static_cast<T*>(this)->T::CheckAdvanceStatus(IsOptAdvListFlagSet() && !IsMarkedToRemoveFromOptimizedPlayList()))
    {
    case 1:  AddToOptimizedPlayList();            break;
    case -1: MarkToRemoveFromOptimizedPlayList(); break;
    }
}

void TextField::AdvanceFrame(bool nextFrame, float framePos)
{
    UInt8 stateFlags      = GetStateChangeFlags();
    const UInt8 stateMask = DisplayObjectBase::StateChanged_FontLib | DisplayObjectBase::StateChanged_FontMap |
                            DisplayObjectBase::StateChanged_FontProvider | DisplayObjectBase::StateChanged_Translator;
    bool textValueJustChanged = false;
    if (((stateFlags & stateMask) || GetMovieImpl()->AreRegisteredFontsChanged()) && pDocument)
    {
        ClearReqPartialAdvanceFlag();
        pDocument->SetCompleteReformatReq();
        SetNeedUpdateLayoutFlag();
        if (stateFlags & DisplayObjectBase::StateChanged_Translator)
        {
            TextDocListener.TranslatorChanged();
            SetTextValue(OriginalTextValue.ToCStr(), IsOriginalHtml());
            textValueJustChanged = true;
        }
    }

    InteractiveObject::SetStateChangeFlags(stateFlags & (~stateMask));

    if (IsForceOneTimeAdvance())
    {
        ClearForceOneTimeAdvance();
        ModifyOptimizedPlayListLocal<TextField>();
    }

    const Text::StyleManager* styleMgr = GetStyleSheet();
    if (styleMgr)
    {
        if (styleMgr->IsLoadingFinished())
        {
            styleMgr->SetReady();
            ModifyOptimizedPlayListLocal<TextField>();
            if (!textValueJustChanged)
            {
                SetNeedUpdateLayoutFlag();
                SetTextValue(OriginalTextValue.ToCStr(), IsOriginalHtml());
            }
        }
        else if (styleMgr->IsError())
        {
            styleMgr->SetReady();
            ModifyOptimizedPlayListLocal<TextField>();
        }
    }

    if (nextFrame)
    {
        if (IsForceAdvance() && HasAvmObject())
            GetAvmTextField()->UpdateTextFromVariable();
        Flags2 |= Flags_NextFrame;
    }
    else
    {
        Flags2 &= ~Flags_NextFrame;
    }

    if (pDocument->HasEditorKit())
    {
        MovieImpl* proot = GetMovieImpl();
        Text::EditorKit* peditorKit = GetEditorKit();
        if (proot->IsFocused(this) || peditorKit->IsMouseCaptured())
        {
            Double timer = proot->GetTimeElapsed();
            peditorKit->Advance(timer);
        }
    }
    if (IsNeedUpdateLayoutFlag())
        SetDirtyFlag();
}

}}
}   // namespace ns_Scaleform_GFx_TextField_AdvanceFrame

// @f4 0x142291560
namespace ns_Scaleform_GFx_Text_EditorKit_CalcAbsCursorRectOnScreen {
namespace Scaleform { namespace Render {
template <class T> struct Rect;
}}

namespace Scaleform { namespace GFx { namespace Text {
class EditorKit
{
public:
    bool CalcAbsCursorRectOnScreen(unsigned __int64 charIndex,
        Scaleform::Render::Rect<float>* pcursorRect, unsigned int* plineIndex, unsigned int* pglyphIndex);
    bool CalcCursorRectOnScreen(unsigned __int64 charIndex,
        Scaleform::Render::Rect<float>* pcursorRect, unsigned int* plineIndex,
        unsigned int* pglyphIndex, bool absolute, void* alignment);
};
}}}

// src: PC_PDB_2019 0x142291560
bool Scaleform::GFx::Text::EditorKit::CalcAbsCursorRectOnScreen(unsigned __int64 charIndex,
    Scaleform::Render::Rect<float>* pcursorRect, unsigned int* plineIndex, unsigned int* pglyphIndex)
{
    return CalcCursorRectOnScreen(charIndex, pcursorRect, plineIndex, pglyphIndex, false, nullptr);
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_CalcAbsCursorRectOnScreen

// @f4 0x142291590
namespace ns_Scaleform_Render_BlurFilterParams_CalcOffsetByAngleDistance {
struct Object
{
    float x;
    float y;
};

Object* Scaleform_Render_BlurFilterParams_CalcOffsetByAngleDistance(Object* point, float angle, float radius)
{
    float cosAngle = cosf(angle);
    point->x = cosAngle * radius;
    float sinAngle = sinf(angle);
    point->y = sinAngle * radius;
    return point;
}
}   // namespace ns_Scaleform_Render_BlurFilterParams_CalcOffsetByAngleDistance

// @f4 0x1422915e0
namespace ns_Scaleform_GFx_Translator_CanReceiveHtml {
typedef uint64_t (*Callback0R)(void);

uint32_t Scaleform_GFx_Translator_CanReceiveHtml(int64_t *argument1)
{
  uint32_t value1;

  value1 = (uint32_t)(((Callback0R)(*(uint64_t *)(*argument1 + 8)))());
  return value1 & 1;
}
}   // namespace ns_Scaleform_GFx_Translator_CanReceiveHtml

// @f4 0x142291bd0
namespace ns_Scaleform_GFx_TextField_CheckAdvanceStatus {
namespace Scaleform {
namespace GFx {
class InteractiveObject;
class MovieImpl
{
public:
    bool IsFocused(const InteractiveObject* object) const;
};

class MovieRoot
{
    unsigned char rootState[0x10];

public:
    MovieImpl* pMovieImpl;
};

namespace Text {
class EditorKit
{
public:
    virtual ~EditorKit();
    virtual void AddDrawCursorInfo();
    virtual bool IsReadOnly() const;

    bool IsMouseCaptured() const { return MouseCaptured; }

private:
    unsigned char editorState[0x98];
    unsigned short otherFlags : 5;
    unsigned short MouseCaptured : 1;
};

class StyleManager
{
public:
    enum LoadingState { NotLoading, Loading, LoadFinished, LoadError };
    LoadingState GetLoadingState() const { return State; }

private:
    unsigned char styleState[0x28];
    LoadingState State;
};
}
}

namespace Render {
namespace Text {
class DocView
{
    unsigned char documentState[0xd8];

public:
    GFx::Text::EditorKit* pEditorKit;
};
}
}

namespace GFx {
class AvmTextFieldBase
{
    struct Virtuals
    {
        void* beforeGetStyleSheet[22];
        const Text::StyleManager* (*GetStyleSheet)(const AvmTextFieldBase*);
    };
    const Virtuals* pVirtuals;

public:
    const Text::StyleManager* GetStyleSheet() const { return pVirtuals->GetStyleSheet(this); }
};

class AvmDisplayObjBase
{
    struct Virtuals
    {
        void* beforeToAvmTextFieldBase[4];
        AvmTextFieldBase* (*ToAvmTextFieldBase)(AvmDisplayObjBase*);
    };
    const Virtuals* pVirtuals;

public:
    AvmTextFieldBase* ToAvmTextFieldBase() { return pVirtuals->ToAvmTextFieldBase(this); }
};

class InteractiveObject
{
public:
    virtual int CheckAdvanceStatus(bool playingNow);

protected:
    unsigned char displayState[0x18];
    MovieRoot* pRoot;
    unsigned char characterState[0x42];
    union {
        unsigned short Flags;
        struct {
            unsigned short beforeUnloaded : 6;
            unsigned short Unloaded : 1;
            unsigned short beforeVisible : 7;
            unsigned short Visible : 1;
        };
    };
    unsigned char BlendMode;
    unsigned char AvmObjOffset;
    unsigned char interactiveState[0x4a];
    unsigned int Flags2;

    bool IsLoaded() const { return (~static_cast<unsigned char>(Flags >> 6) & 1) != 0; }
    AvmDisplayObjBase* GetAvmObj()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<char*>(this) + 4 * size_t(AvmObjOffset));
    }
};

class TextFieldDef
{
    unsigned char definitionState[0x80];
    unsigned short otherFlags : 12;
    unsigned short NoAdvance : 1;

public:
    bool IsAdvanceDisabled() const { return NoAdvance; }
};

class TextField : public InteractiveObject
{
public:
    virtual int CheckAdvanceStatus(bool playingNow);

private:
    unsigned char textFieldState[0x18];
    TextFieldDef* pDef;
    Render::Text::DocView* pDocument;
    unsigned char documentState[0x14];
    enum { ForceAdvanceBit = 14, HasVariableBit = 15 };
    unsigned int TextFlags;
};

// src: PC_PDB_2019 0x142291bd0
int TextField::CheckAdvanceStatus(bool playingNow)
{
    int result = 0;
    if ((Flags2 & 0xc) || !IsLoaded() || pDef->IsAdvanceDisabled()) {
        if (playingNow)
            result = -1;
    } else {
        bool needsAdvance = (static_cast<unsigned char>(TextFlags >> ForceAdvanceBit) & 1) ||
                            (static_cast<unsigned char>(TextFlags >> HasVariableBit) & 1);
        if (!needsAdvance) {
            MovieImpl* movie = pRoot->pMovieImpl;
            Text::EditorKit* editor = pDocument->pEditorKit;
            const bool visible = (static_cast<unsigned short>(Flags >> 14) & 1) != 0;
            needsAdvance = visible && editor &&
                           ((!editor->IsReadOnly() && movie->IsFocused(this)) || editor->IsMouseCaptured());
        }
        if (needsAdvance) {
            if (!playingNow)
                return 1;
        } else if (playingNow) {
            result = -1;
        }
    }

    if (AvmObjOffset) {
        const Text::StyleManager* styles = GetAvmObj()->ToAvmTextFieldBase()->GetStyleSheet();
        if (styles && (styles->GetLoadingState() == Text::StyleManager::Loading ||
                       styles->GetLoadingState() == Text::StyleManager::LoadFinished))
            result = 1;
    }
    return result;
}
}
}
}   // namespace ns_Scaleform_GFx_TextField_CheckAdvanceStatus

// @f4 0x142291d10
namespace ns_Scaleform_HashSetBase_CheckExpand_GFx_TextField {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_GFx_TextField(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_GFx_TextField(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_GFx_TextField(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_GFx_TextField(object, context, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_GFx_TextField

// @f4 0x142291d60
namespace ns_Scaleform_RangeDataArray_CheckIntegrity {
// Empty stub: returns immediately without touching any state.
void Scaleform_RangeDataArray_CheckIntegrity() {
}
}   // namespace ns_Scaleform_RangeDataArray_CheckIntegrity

// @f4 0x142291d70
namespace ns_Scaleform_ArrayBase_Clear_GFx_TextField {
struct Manager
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
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_Clear_GFx_TextField(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace ns_Scaleform_ArrayBase_Clear_GFx_TextField

// @f4 0x142291de0
namespace ns_Scaleform_HashSetBase_Clear_GFx_TextField {
struct Manager_142290290;

class MemoryManager {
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
extern Manager_142290290* Scaleform_Memory_pGlobalHeap;

struct RefBlock {
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct Slot {
    int64_t key;
    uint64_t unk08;
    uint64_t refPtr;
    void* unk28;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};

void Scaleform_RefCountNTSImpl_Release(void* ptr);

void Scaleform_HashSetBase_Clear_GFx_TextField(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot& slot = (*self)->slots[index];
            if (slot.key != -2) {
                void* ptr = slot.unk28;
                if (ptr)
                    Scaleform_RefCountNTSImpl_Release(ptr);

                RefBlock* block = (RefBlock*)(slot.refPtr & 0xfffffffffffffffc);
                if (_InterlockedDecrement(&block->refCount) == 0)
                    ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->unk60(block);

                slot.key = -2;
            }
        }
        ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->unk60(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_GFx_TextField

// @f4 0x142291e90
namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_GFx_TextField {
struct Manager_142290290;
struct Object;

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
    uint64_t unk00;
    long refCount;
};

struct Handle
{
    uint64_t marker;
    uint64_t unk08;
    RefCountedBlock* block;
    void* child;
};

extern Manager_142290290* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountNTSImpl_Release(void* ptr);

void Scaleform_HashsetCachedNodeEntry_Clear_GFx_TextField(Handle* handle)
{
    void* child = handle->child;
    if (child != 0)
        Scaleform_RefCountNTSImpl_Release(child);

    RefCountedBlock* block = (RefCountedBlock*)((uintptr_t)handle->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
        (*reinterpret_cast<MemoryManager**>(reinterpret_cast<Object**>(&Scaleform_Memory_pGlobalHeap)))->vtbl->unk60((*reinterpret_cast<MemoryManager**>(reinterpret_cast<Object**>(&Scaleform_Memory_pGlobalHeap))), block);

    handle->marker = 0xfffffffffffffffe;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_GFx_TextField

// @f4 0x142291ed0
namespace ns_Scaleform_GFx_TextField_ClearCompositionString {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0xd8];
    Object3* md8; // +0xd8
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
    virtual void* vf7();
};

extern unsigned char string_1912[];
void Scaleform_RefCountImpl_AddRef(void*);
void Scaleform_RefCountImpl_Release(void*);
void* Scaleform_GFx_DisplayObjectBase_GetRenderNode(Object*);
void Scaleform_GFx_Text_CompositionString_SetText(void*, void*, __int64);
void Scaleform_Render_TreeText_NotifyLayoutChanged(void*);

void Scaleform_GFx_TextField_ClearCompositionString(Object* apArg1)
{
    if (apArg1->me0->md8 != 0)
    {
        void* result = apArg1->me0->md8->vf7();
        if (result != 0)
        {
            Scaleform_RefCountImpl_AddRef(result);
            Scaleform_GFx_Text_CompositionString_SetText(result, string_1912, -1);
        }
        void* result4 = Scaleform_GFx_DisplayObjectBase_GetRenderNode(apArg1);
        Scaleform_Render_TreeText_NotifyLayoutChanged(result4);
        if (result != 0)
        {
            Scaleform_RefCountImpl_Release(result);
        }
    }
}
}   // namespace ns_Scaleform_GFx_TextField_ClearCompositionString

// @f4 0x142291f70
namespace ns_Scaleform_GFx_TextField_ClearIdImageDescAssoc {
struct Manager_142290290;

struct Owner {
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
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    void* target;
};

struct Manager_142291f70 {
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
    virtual void release(void* target);
};

extern Manager_142290290* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_dtor_GFx_TextField(void* target);

void Scaleform_GFx_TextField_ClearIdImageDescAssoc(Owner* owner)
{
    void* target = owner->target;
    if (target) {
        Scaleform_HashSetBase_dtor_GFx_TextField(target);
        Manager_142291f70* manager = (*reinterpret_cast<Manager_142291f70**>(&Scaleform_Memory_pGlobalHeap));
        manager->release(target);
        owner->target = 0;
    } else {
        owner->target = 0;
    }
}
}   // namespace ns_Scaleform_GFx_TextField_ClearIdImageDescAssoc

// @f4 0x142292010
namespace ns_Scaleform_GFx_TextField_ClearRestrict {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0xd8];
    void* md8; // +0xd8
};

void* Scaleform_GFx_Text_EditorKit_ClearRestrict(void*);

void* Scaleform_GFx_TextField_ClearRestrict(Object* apArg1)
{
    if (apArg1->me0->md8 != 0)
    {
        return Scaleform_GFx_Text_EditorKit_ClearRestrict(apArg1->me0->md8);
    }
    return apArg1->me0;
}
}   // namespace ns_Scaleform_GFx_TextField_ClearRestrict

// @f4 0x142292450
namespace ns_Scaleform_GFx_TextField_CommitCompositionString {
namespace Scaleform {
size_t SFwcslen(const wchar_t* text);
extern "C" const wchar_t string_1912[];

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
};

template <class T> class Ptr {
    T* pObject;

public:
    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }
};

namespace Render {
namespace Text {
class StyledText {
public:
    size_t GetLength() const;
};
class DocView;
}
}

namespace GFx {
namespace Text {
class CompositionString : public RefCountVImpl {
public:
    virtual size_t GetPosition() const;
    virtual size_t GetLength() const;
    virtual const wchar_t* GetText() const;
    void SetText(const wchar_t* text, size_t length = size_t(-1));
    void SetPosition(size_t position);
};

class EditorKit {
public:
    virtual ~EditorKit();
    virtual void AddDrawCursorInfo();
    virtual bool IsReadOnly() const;
    virtual void EditorSlot03();
    virtual void EditorSlot04();
    virtual void EditorSlot05();
    virtual size_t GlyphPos2TextPos(size_t position);
    virtual CompositionString* GetCompositionString();
    size_t GetCursorPos() const;
    void SetCursorPos(size_t position, bool selectionAllowed);
    bool OnChar(unsigned long character);
};
}
}

namespace Render {
class TreeNode {};
class TreeText : public TreeNode {
public:
    void NotifyLayoutChanged();
};
namespace Text {
class DocView {
    char documentState[0x10];
    Ptr<StyledText> pDocument;
    char layoutState[0xb0];
    unsigned MaxLength;
    char selectionState[0xc];

public:
    Ptr<GFx::Text::EditorKit> pEditorKit;
    size_t GetLength() const { return pDocument->GetLength(); }
    size_t GetMaxLength() const { return MaxLength ? size_t(MaxLength) : size_t(-1); }
};
}
}

namespace GFx {
class AvmTextFieldBase {
    struct Virtuals {
        void* inheritedMethods[24];
        void (*NotifyChanged)(AvmTextFieldBase*);
        void* textFieldMethods[7];
        void (*NotifyCompositionChanged)(AvmTextFieldBase*);
    };
    const Virtuals* pVirtuals;

public:
    void NotifyChanged() { pVirtuals->NotifyChanged(this); }
    void NotifyCompositionChanged() { pVirtuals->NotifyCompositionChanged(this); }
};

class AvmDisplayObjBase {
    struct Virtuals {
        void* inheritedMethods[4];
        AvmTextFieldBase* (*ToAvmTextFieldBase)(AvmDisplayObjBase*);
    };
    const Virtuals* pVirtuals;

public:
    AvmTextFieldBase* ToAvmTextFieldBase() { return pVirtuals->ToAvmTextFieldBase(this); }
};

class DisplayObjectBase {
protected:
    char displayState[0x6d];
    unsigned char AvmObjOffset;

    bool HasAvmObj() const { return AvmObjOffset != 0; }
    AvmDisplayObjBase* GetAvmObj()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<char*>(this) + 4 * size_t(AvmObjOffset));
    }

public:
    Render::TreeNode* GetRenderNode() const;
};

class TextField : public DisplayObjectBase {
    char textFieldState[0x72];
    Ptr<Render::Text::DocView> pDocument;

public:
    void CommitCompositionString(const wchar_t* text, size_t length);
};

// src: PC_PDB_2019 0x142292450
void TextField::CommitCompositionString(const wchar_t* text, size_t length)
{
    if (pDocument->pEditorKit.GetPtr()) {
        Text::CompositionString* composition = pDocument->pEditorKit->GetCompositionString();
        if (composition) {
            composition->AddRef();
            if (!text) {
                text = composition->GetText();
                length = composition->GetLength();
            } else if (length == size_t(-1)) {
                length = SFwcslen(text);
            }
            size_t documentLength = pDocument->GetLength();
            Render::Text::DocView* document = pDocument.GetPtr();
            const size_t maxLength = document->GetMaxLength();
            Text::EditorKit* editor = document->pEditorKit.GetPtr();
            editor->SetCursorPos(composition->GetPosition(), false);
            for (size_t i = 0; i < length && documentLength < maxLength; ++i) {
                if (pDocument->pEditorKit->OnChar(text[i]))
                    ++documentLength;
            }
            composition->SetText(string_1912);
            composition->SetPosition(pDocument->pEditorKit->GetCursorPos());
            if (HasAvmObj())
                GetAvmObj()->ToAvmTextFieldBase()->NotifyCompositionChanged();
            if (HasAvmObj())
                GetAvmObj()->ToAvmTextFieldBase()->NotifyChanged();
            static_cast<Render::TreeText*>(GetRenderNode())->NotifyLayoutChanged();
            composition->Release();
        }
    }
}
}
}
}   // namespace ns_Scaleform_GFx_TextField_CommitCompositionString

// @f4 0x142292710
namespace ns_Scaleform_GFx_TextField_CreateCompositionString {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0xd8];
    void* md8; // +0xd8
};

extern unsigned char string_1912[];
void Scaleform_RefCountImpl_AddRef(void*);
void Scaleform_RefCountImpl_Release(void*);
void* Scaleform_GFx_DisplayObjectBase_GetRenderNode(Object*);
void* Scaleform_GFx_Text_EditorKit_CreateCompositionString(void*);
void* Scaleform_GFx_Text_EditorKit_GetCursorPos(void*);
void Scaleform_GFx_Text_CompositionString_SetPosition(void*, void*);
void Scaleform_GFx_Text_CompositionString_SetText(void*, void*, __int64);
void Scaleform_Render_TreeText_NotifyLayoutChanged(void*);

void Scaleform_GFx_TextField_CreateCompositionString(Object* apArg1)
{
    if (apArg1->me0->md8 != 0)
    {
        void* result = Scaleform_GFx_Text_EditorKit_CreateCompositionString(apArg1->me0->md8);
        if (result != 0)
        {
            Scaleform_RefCountImpl_AddRef(result);
        }
        Scaleform_GFx_Text_CompositionString_SetText(result, string_1912, -1);
        void* result4 = Scaleform_GFx_Text_EditorKit_GetCursorPos(apArg1->me0->md8);
        Scaleform_GFx_Text_CompositionString_SetPosition(result, result4);
        void* result6 = Scaleform_GFx_DisplayObjectBase_GetRenderNode(apArg1);
        Scaleform_Render_TreeText_NotifyLayoutChanged(result6);
        if (result != 0)
        {
            Scaleform_RefCountImpl_Release(result);
        }
    }
}
}   // namespace ns_Scaleform_GFx_TextField_CreateCompositionString

// @f4 0x142292960
namespace ns_Scaleform_GFx_TextField_CreateRenderNode {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);
extern uint64_t Scaleform_Render_ContextImpl_Context_createEntryHelper(uint64_t, uint64_t);
extern void Scaleform_Render_ContextImpl_Entry_destroyHelper(uint64_t);
extern void Scaleform_Render_TreeText_NodeData_ctor_void(uint64_t);
extern void Scaleform_Render_TreeText_Init_Scaleform_Render_Text_DocView(uint64_t, uint64_t);

int64_t * Scaleform_GFx_TextField_CreateRenderNode(int64_t argument1,int64_t *argument2,uint64_t *argument3)
{
  int64_t *value1;
  int64_t value2;

  value2 = ((Callback3R)(*(uint64_t *)(*(int64_t *)*argument3 + 0x50)))((uint64_t)((int64_t *)*argument3), (uint64_t)(0xb0), (uint64_t)(0));
  if (value2 != 0) {
    Scaleform_Render_TreeText_NodeData_ctor_void((uint64_t)(value2));
  }
  value2 = Scaleform_Render_ContextImpl_Context_createEntryHelper((uint64_t)(argument3), (uint64_t)(value2));
  Scaleform_Render_TreeText_Init_Scaleform_Render_Text_DocView((uint64_t)(value2), (uint64_t)(*(uint64_t *)(argument1 + 0xe0)));
  if (value2 != 0) {
    *(int64_t *)(value2 + 8) = *(int64_t *)(value2 + 8) + 1;
  }
  *argument2 = value2;
  if (value2 != 0) {
    value1 = (int64_t *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Scaleform_Render_ContextImpl_Entry_destroyHelper((uint64_t)(value2));
    }
  }
  return argument2;
}
}   // namespace ns_Scaleform_GFx_TextField_CreateRenderNode

// @f4 0x142292ab0
namespace ns_Scaleform_ConstructorMov_DestructArray_GFx_TextField {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x142292ab0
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

    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();
        void Release() const;

        mutable int RefCount;
    };


    class Range
    {
    public:
        intptr_t Index;
        UPInt    Length;
    };

    template<class T>
    class RangeData : public Range
    {
    public:
        T Data;
    };

    namespace GFx { namespace TextField { namespace CSSHolderBase
    {
        class UrlZoneData : public RefCountNTSImpl
        {
        };

        struct UrlZone
        {
            Ptr<UrlZoneData> unk00;
            uint64_t         unk08;
        };
    } } }

    template void ConstructorMov<RangeData<GFx::TextField::CSSHolderBase::UrlZone> >::DestructArray(RangeData<GFx::TextField::CSSHolderBase::UrlZone>* p, UPInt count);
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_GFx_TextField

// @f4 0x142292b60
namespace ns_Scaleform_Render_Text_DocView_DocumentListener_Editor_OnChanged {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_Text_DocView_DocumentListener_Editor_OnChanged() {
}
}   // namespace ns_Scaleform_Render_Text_DocView_DocumentListener_Editor_OnChanged

// @f4 0x142292b70
namespace ns_Scaleform_GFx_TextField_TextDocumentListener_Editor_OnChanged {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp line 2754 (TextDocumentListener::Editor_OnChanged)
// src: PC_PDB_2019 0x142292b70
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned int UInt32;

namespace Scaleform {

template<class C> class Ptr
{
public:
    C* pObject;
    C* operator->() const { return pObject; }
};

class String
{
public:
    unsigned char data[16];
};

namespace Render {

class TreeNode
{
public:
    virtual ~TreeNode();
};

class TreeText : public TreeNode
{
public:
    void NotifyLayoutChanged();
};

namespace Text {

class EditorKitBase
{
public:
    void* pVtbl;
    volatile int RefCount;
};

class DocView
{
public:
    class DocumentListener
    {
    public:
        virtual ~DocumentListener();
    };
    String& GetText(String*) const;
};

} // Text
} // Render

namespace GFx {

class AvmTextFieldBase
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void NotifyChanged() = 0;
    virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0; virtual void v28() = 0;
    virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void UpdateVariable() = 0;
};

class AvmDisplayObjBase
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
};

class DisplayObjectBase
{
public:
    Render::TreeNode* GetRenderNode() const;
    char pad[0x6d];
    UInt8 AvmObjOffset;
};

class TextField;

class TextField : public DisplayObjectBase
{
public:
    class TextDocumentListener : public Render::Text::DocView::DocumentListener
    {
    public:
        TextField* GetTextField() const;
        virtual void Editor_OnChanged(Render::Text::EditorKitBase& editor);
    };

    bool HasAvmObject() const { return AvmObjOffset != 0; }
    AvmDisplayObjBase* GetAvmObjImpl()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<UInt32*>(this) + AvmObjOffset);
    }
    AvmTextFieldBase* GetAvmTextField() { return GetAvmObjImpl()->ToAvmTextFieldBase(); }
    void SetDirtyFlag()
    {
        static_cast<Render::TreeText*>(GetRenderNode())->NotifyLayoutChanged();
    }
    void NotifyChanged()
    {
        if (HasAvmObject())
            GetAvmTextField()->NotifyChanged();
        SetDirtyFlag();
    }

    char pad1[0xe0 - 0x6e];
    Ptr<Render::Text::DocView> pDocument;
    char pad2[0x100 - 0xe8];
    String OriginalTextValue;
    char pad3[0x130 - 0x110];
    TextDocumentListener TextDocListener;
};

inline TextField* TextField::TextDocumentListener::GetTextField() const
{
    return (TextField*)(((UByte*)this) -
        ((UByte*)&(((TextField*)this)->TextDocListener) - (UByte*)((TextField*)this)));
}

void TextField::TextDocumentListener::Editor_OnChanged(Render::Text::EditorKitBase& editor)
{
    (editor);
    TextField* peditChar = GetTextField();
    peditChar->pDocument->GetText(&peditChar->OriginalTextValue);
    if (peditChar->HasAvmObject())
        peditChar->GetAvmTextField()->UpdateVariable();
    peditChar->NotifyChanged();
}

} // GFx
} // Scaleform
}   // namespace ns_Scaleform_GFx_TextField_TextDocumentListener_Editor_OnChanged

// @f4 0x142292c00
namespace ns_Scaleform_Render_Text_DocView_DocumentListener_Editor_OnCharacter {
namespace Scaleform { namespace Render { namespace Text {
class EditorKitBase;
class DocView { public: class DocumentListener { public: virtual wchar_t Editor_OnCharacter(EditorKitBase&, wchar_t srcChar); }; };
// src: PC_PDB_2019 0x142292c00
wchar_t DocView::DocumentListener::Editor_OnCharacter(EditorKitBase&, wchar_t srcChar) { return srcChar; }
} } }
}   // namespace ns_Scaleform_Render_Text_DocView_DocumentListener_Editor_OnCharacter

// @f4 0x142292c10
namespace ns_Scaleform_Render_Text_DocView_DocumentListener_Editor_OnCursorBlink {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_Text_DocView_DocumentListener_Editor_OnCursorBlink() {
}
}   // namespace ns_Scaleform_Render_Text_DocView_DocumentListener_Editor_OnCursorBlink

// @f4 0x142292c20
namespace ns_Scaleform_GFx_TextField_TextDocumentListener_Editor_OnCursorBlink {
struct Slots
{
    volatile __int64 first; // +0x0
    volatile __int64 second; // +0x8
};

__int64 Scaleform_GFx_DisplayObjectBase_GetRenderNode(__int64, __int64, __int64, __int64);
void Scaleform_Render_TreeText_NotifyLayoutChanged(__int64);

void Scaleform_GFx_TextField_TextDocumentListener_Editor_OnCursorBlink(__int64 self, __int64 editor, __int64 third, __int64 fourth)
{
    Slots slots;
    (&slots.first)[0] = *(__int64*)editor;
    __int64 shifted = self - 0x130;
    (&slots.second)[0] = *((__int64*)editor + 1);
    __int64 result = Scaleform_GFx_DisplayObjectBase_GetRenderNode(shifted, editor, third, fourth);
    Scaleform_Render_TreeText_NotifyLayoutChanged(result);
}
}   // namespace ns_Scaleform_GFx_TextField_TextDocumentListener_Editor_OnCursorBlink

// @f4 0x142292c50
namespace ns_Scaleform_Render_Text_DocView_DocumentListener_Editor_OnCursorMoved {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_Text_DocView_DocumentListener_Editor_OnCursorMoved() {
}
}   // namespace ns_Scaleform_Render_Text_DocView_DocumentListener_Editor_OnCursorMoved

// @f4 0x142292c60
namespace ns_Scaleform_GFx_TextField_TextDocumentListener_Editor_OnCursorMoved {
struct Slots
{
    volatile __int64 first; // +0x0
    volatile __int64 second; // +0x8
};

__int64 Scaleform_GFx_DisplayObjectBase_GetRenderNode(__int64, __int64, __int64, __int64);
void Scaleform_Render_TreeText_NotifyLayoutChanged(__int64);

void Scaleform_GFx_TextField_TextDocumentListener_Editor_OnCursorMoved(__int64 self, __int64 editor, __int64 third, __int64 fourth)
{
    Slots slots;
    (&slots.first)[0] = *(__int64*)editor;
    __int64 shifted = self - 0x130;
    (&slots.second)[0] = *((__int64*)editor + 1);
    __int64 result = Scaleform_GFx_DisplayObjectBase_GetRenderNode(shifted, editor, third, fourth);
    Scaleform_Render_TreeText_NotifyLayoutChanged(result);
}
}   // namespace ns_Scaleform_GFx_TextField_TextDocumentListener_Editor_OnCursorMoved

// @f4 0x142292c90
namespace ns_Scaleform_Render_Text_DocView_DocumentListener_Editor_OnInsertingText {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Render_Text_DocView_DocumentListener_Editor_OnInsertingText()
{
    return true;
}
}   // namespace ns_Scaleform_Render_Text_DocView_DocumentListener_Editor_OnInsertingText

// @f4 0x142292ca0
namespace ns_Scaleform_GFx_TextField_TextDocumentListener_Editor_OnInsertingText {
namespace Scaleform {
namespace Render {
namespace Text {

class EditorKitBase;

} // namespace Text
} // namespace Render

namespace GFx {

class AvmTextFieldBase {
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
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual bool OnEditorInsertingText(unsigned __int64 pos, unsigned __int64 len, const wchar_t* wstr, unsigned int req);
};

class AvmDisplayObjBase {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual AvmTextFieldBase* ToAvmTextFieldBase();
};

class TextField {
public:
    uint8_t pad00[0x6d];
    uint8_t AvmObjOffset;
    uint8_t pad6e[0xc2];

    class TextDocumentListener {
    public:
        virtual bool Editor_OnInsertingText(Render::Text::EditorKitBase& editor, unsigned __int64 pos, unsigned __int64 len, const wchar_t* wstr);
    };
};

// src: PC_PDB_2019 0x142292ca0
bool TextField::TextDocumentListener::Editor_OnInsertingText(Render::Text::EditorKitBase&, unsigned __int64 pos, unsigned __int64 len, const wchar_t* wstr) {
    TextField* ptf = reinterpret_cast<TextField*>(reinterpret_cast<char*>(this) - 0x130);
    if (ptf->AvmObjOffset != 0) {
        AvmDisplayObjBase* avmObj = reinterpret_cast<AvmDisplayObjBase*>(
            reinterpret_cast<char*>(ptf) + static_cast<size_t>(ptf->AvmObjOffset) * 4);
        return avmObj->ToAvmTextFieldBase()->OnEditorInsertingText(pos, len, wstr, 0);
    }
    return true;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_TextField_TextDocumentListener_Editor_OnInsertingText

// @f4 0x142292d10
namespace ns_Scaleform_Render_Text_DocView_DocumentListener_Editor_OnKey {
// src: PC_PDB_2019 0x142292d10
namespace Scaleform { namespace Render { namespace Text { class EditorKitBase; } } }
namespace Scaleform {
namespace Render {
namespace Text {
namespace DocView {
class DocumentListener {
public:
    virtual unsigned int Editor_OnKey(class Scaleform::Render::Text::EditorKitBase &, unsigned int);
};
}
}
}
}

unsigned int Scaleform::Render::Text::DocView::DocumentListener::Editor_OnKey(class Scaleform::Render::Text::EditorKitBase &, unsigned int arg1)
{
    return arg1;
}
}   // namespace ns_Scaleform_Render_Text_DocView_DocumentListener_Editor_OnKey

// @f4 0x142292d20
namespace ns_Scaleform_Render_Text_DocView_DocumentListener_Editor_OnRemovingText {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Render_Text_DocView_DocumentListener_Editor_OnRemovingText()
{
    return true;
}
}   // namespace ns_Scaleform_Render_Text_DocView_DocumentListener_Editor_OnRemovingText

// @f4 0x142292d30
namespace ns_Scaleform_GFx_TextField_TextDocumentListener_Editor_OnRemovingText {
namespace Scaleform {
typedef unsigned char UByte;
typedef unsigned __int64 UPInt;

namespace Render { namespace Text {
class EditorKitBase;
class DocumentListener
{
public:
    virtual ~DocumentListener();
    virtual bool Editor_OnRemovingText(EditorKitBase& editor, UPInt pos, UPInt len);
    void* pOwner;
};
} }

namespace GFx {

class AvmTextFieldBase
{
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29();
    virtual bool OnRemovingText(UPInt pos, UPInt len, bool replacing);
};

class AvmCharacterBase
{
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual AvmTextFieldBase* ToAvmTextFieldBase();
};

class TextField
{
public:
    class TextDocumentListener : public Render::Text::DocumentListener
    {
    public:
        TextField* GetTextField() const;
        virtual bool Editor_OnRemovingText(Render::Text::EditorKitBase& editor, UPInt pos, UPInt len);
    };

    bool HasAvmObject() const { return AvmObjOffset != 0; }
    AvmCharacterBase* GetAvmObjImpl() const
    {
        return reinterpret_cast<AvmCharacterBase*>((UByte*)this + ((UPInt)AvmObjOffset << 2));
    }
    AvmTextFieldBase* GetAvmTextField() const { return GetAvmObjImpl()->ToAvmTextFieldBase(); }

    UByte characterData[0x6d];
    UByte AvmObjOffset;           // 0x6d
    UByte fieldData[0x130 - 0x6e];
    TextDocumentListener TextDocListener; // 0x130
};

inline TextField* TextField::TextDocumentListener::GetTextField() const
{
    return reinterpret_cast<TextField*>((UByte*)this - 0x130);
}

// src: PC_PDB_2019 0x142292d30
bool TextField::TextDocumentListener::Editor_OnRemovingText(Render::Text::EditorKitBase&, UPInt pos, UPInt len)
{
    TextField* ptextField = GetTextField();
    if (ptextField->HasAvmObject())
        return ptextField->GetAvmTextField()->OnRemovingText(pos, len, false);
    return true;
}

}
}
}   // namespace ns_Scaleform_GFx_TextField_TextDocumentListener_Editor_OnRemovingText

// @f4 0x142292da0
namespace ns_Scaleform_Render_BlurFilterParams_EqualsAll {
struct Data {
    uint32_t unk00;
    uint32_t unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

bool Scaleform_Render_BlurFilterParams_EqualsAll(Data* a, Data* b)
{
    return a->unk00 == b->unk00
        && a->unk08 == b->unk08
        && a->unk0c == b->unk0c
        && a->unk04 == b->unk04
        && a->unk10 == b->unk10
        && a->unk14 == b->unk14
        && a->unk18 == b->unk18
        && a->unk1c == b->unk1c
        && a->unk20 == b->unk20;
}
}   // namespace ns_Scaleform_Render_BlurFilterParams_EqualsAll

// @f4 0x142292e10
namespace ns_Scaleform_RangeDataArray_ExpandRange_GFx_TextField {
namespace Scaleform
{
	typedef __int64 SPInt;
	typedef unsigned __int64 UPInt;

	struct ArrayDefaultPolicy
	{
		UPInt Capacity;
	};

	template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
	class Array
	{
	public:
		UPInt GetSize() const { return Size; }
		T& operator[](UPInt index) { return Data[index]; }

		T* Data;
		UPInt Size;
		SizePolicy Policy;
	};

	template <class T>
	class RangeData
	{
	public:
		SPInt NextPos() const { return Index + Length; }
		SPInt LastPos() const { return Index + Length - 1; }
		bool Contains(SPInt pos) const { return pos >= Index && pos <= LastPos(); }
		void ExpandRange(UPInt length) { Length += length; }
		void ShiftRange(SPInt delta) { Index += delta; }

		SPInt Index;
		UPInt Length;
		T Data;
	};

	template <class T, class ArrayType = Array<RangeData<T> > >
	class RangeDataArray
	{
	public:
		typedef RangeData<T> TypedRangeData;

		class Iterator
		{
		public:
			Iterator(RangeDataArray& arArray, SPInt aIndex) : pArray(&arArray), Index(aIndex) {}

			bool IsFinished() const { return Index < 0 || UPInt(Index) >= pArray->Ranges.GetSize(); }
			TypedRangeData* operator->() const { return &pArray->Ranges[Index]; }
			TypedRangeData& operator*() const { return pArray->Ranges[Index]; }
			void operator++()
			{
				if (Index < SPInt(pArray->Ranges.GetSize()))
				{
					++Index;
				}
			}

			RangeDataArray* pArray;
			SPInt Index;
		};

		void ExpandRange(SPInt startPos, UPInt length);

	private:
		UPInt FindNearestRangeIndex(SPInt pos) const;

	public:
		ArrayType Ranges;
	};

	namespace GFx
	{
		class TextField
		{
		public:
			class CSSHolderBase
			{
			public:
				struct UrlZone
				{
					void* pUrl;
					void* pStyle;
				};
			};
		};
	}
}

// src: PC_PDB_2019 0x142292e10
template <class T, class ArrayType>
void Scaleform::RangeDataArray<T, ArrayType>::ExpandRange(SPInt startPos, UPInt length)
{
	const UPInt size = Ranges.GetSize();
	if (size != 0)
	{
		SPInt index = FindNearestRangeIndex(startPos);
		if (index < 0)
		{
			index = 0;
		}
		else if (UPInt(index) >= size)
		{
			index = size - 1;
		}
		Iterator it(*this, index);
		if (index < SPInt(size))
		{
			TypedRangeData* prange = &*it;
			if (prange && (prange->Contains(startPos) || prange->NextPos() == startPos))
			{
				prange->ExpandRange(length);
			}
		}
		++it;
		for (; !it.IsFinished(); ++it)
		{
			it->ShiftRange(length);
		}
	}
}

template void Scaleform::RangeDataArray<Scaleform::GFx::TextField::CSSHolderBase::UrlZone, Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy> >::ExpandRange(SPInt startPos, UPInt length);
}   // namespace ns_Scaleform_RangeDataArray_ExpandRange_GFx_TextField

// @f4 0x142292ee0
namespace ns_Scaleform_RangeDataArray_FindNearestRangeIndex_GFx_TextField {
namespace Scaleform {
namespace Render {
namespace Text {
class TextFormat;
}
}

namespace GFx {
class TextField {
public:
    class CSSHolderBase {
    public:
        struct UrlZone {
            Render::Text::TextFormat* Format;
            unsigned HitCount;
            unsigned PressCount;
        };
    };
};
}

struct ArrayDefaultPolicy {
    size_t Capacity;
};

template <class T, int Stat = 2, class Policy = ArrayDefaultPolicy>
class Array {
public:
    T* Data;
    size_t Size;
    Policy CapacityPolicy;
};

template <class T>
class RangeData {
public:
    intptr_t Index;
    size_t Length;
    T Data;
};

template <class T, class ArrayType>
class RangeDataArray {
    ArrayType Ranges;

    size_t FindNearestRangeIndex(intptr_t index) const;
};

// src: PC_PDB_2019 0x142292ee0
template <class T, class ArrayType>
size_t RangeDataArray<T, ArrayType>::FindNearestRangeIndex(intptr_t index) const
{
    if (Ranges.Size == 0)
        return 0;

    size_t first = 0;
    size_t nearest = first;
    size_t last = Ranges.Size - 1;
    while (first < last && last != size_t(-1)) {
        const size_t middle = (last + first) / 2;
        const RangeData<T>& range = Ranges.Data[middle];
        const int comparison =
            index >= range.Index && index <= range.Index + static_cast<intptr_t>(range.Length) - 1
                ? 0
                : index < range.Index ? static_cast<int>(range.Index - index)
                                      : static_cast<int>(range.Index + static_cast<intptr_t>(range.Length) - 1 - index);
        if (comparison == 0)
            return middle;
        if (comparison < 0) {
            nearest = first;
            first = middle + 1;
        } else {
            last = middle - 1;
        }
    }

    if (first == last) {
        const RangeData<T>& range = Ranges.Data[first];
        const int comparison =
            index >= range.Index && index <= range.Index + static_cast<intptr_t>(range.Length) - 1
                ? 0
                : index < range.Index ? static_cast<int>(range.Index - index)
                                      : static_cast<int>(range.Index + static_cast<intptr_t>(range.Length) - 1 - index);
        if (comparison == 0)
            return first;
    }

    while (nearest < last) {
        const RangeData<T>& range = Ranges.Data[nearest + 1];
        const int comparison =
            index >= range.Index && index <= range.Index + static_cast<intptr_t>(range.Length) - 1
                ? 0
                : index < range.Index ? static_cast<int>(range.Index - index)
                                      : static_cast<int>(range.Index + static_cast<intptr_t>(range.Length) - 1 - index);
        if (comparison >= 0)
            break;
        ++nearest;
    }
    return nearest;
}

typedef GFx::TextField::CSSHolderBase::UrlZone UrlZone;
template size_t RangeDataArray<UrlZone, Array<RangeData<UrlZone>>>::FindNearestRangeIndex(intptr_t) const;
}
}   // namespace ns_Scaleform_RangeDataArray_FindNearestRangeIndex_GFx_TextField

// @f4 0x142293040
namespace ns_Scaleform_HashsetCachedNodeEntry_Free_GFx_TextField {
// src: PC_PDB_2019 0x142293040
void Scaleform_RefCountNTSImpl_Release(void* self);

class Manager
{
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void reclaim();
};

extern Manager* Scaleform_Memory_pGlobalHeap;

struct ValueNode
{
    void* m_ptr;
    void* m_ref;
};

struct Entry
{
    __int64 m_next;
    unsigned __int64 m_hash;
    ValueNode m_value;
};

void Scaleform_HashsetCachedNodeEntry_Free_GFx_TextField(Entry* self)
{
    if (self->m_value.m_ref)
        Scaleform_RefCountNTSImpl_Release(self->m_value.m_ref);
    void* p = (void*)((unsigned __int64)self->m_value.m_ptr & ~3ull);
    if (_InterlockedDecrement((long*)((char*)p + 8)) == 0)
    {
        Manager* manager = Scaleform_Memory_pGlobalHeap;
        manager->reclaim();
    }
    self->m_next = -2;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Free_GFx_TextField

// @f4 0x142293100
namespace ns_Scaleform_GFx_TextField_GetBeginIndex {
namespace Scaleform
{
    typedef size_t UPInt;

    namespace Alg
    {
        template<class T>
        inline const T PMin(const T a, const T b)
        {
            return (a < b) ? a : b;
        }
    }

    template<class C>
    class Ptr
    {
    public:
        C* operator->() const { return pObject; }
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    namespace Render { namespace Text
    {
        class DocView;

        class EditorKitBase : public RefCountImplCore
        {
        public:
            UPInt GetBeginSelection() const;

            Ptr<DocView> pDocView;
        };

        class DocView : public RefCountImplCore
        {
        public:
            bool HasEditorKit() const { return pEditorKit.GetPtr() != 0; }
            EditorKitBase* GetEditorKit() const { return pEditorKit.GetPtr(); }
            UPInt GetBeginSelection() const { return Alg::PMin(BeginSelection, EndSelection); }

        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
            UPInt BeginSelection;
            UPInt EndSelection;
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
        uint64_t unkA0;
        uint64_t unkA8;
        uint64_t unkB0;
        uint64_t unkB8;
        uint64_t unkC0;
        uint64_t unkC8;
        uint64_t unkD0;
            Ptr<EditorKitBase> pEditorKit;
        };

        inline UPInt EditorKitBase::GetBeginSelection() const
        {
            return pDocView->GetBeginSelection();
        }
    } }

    namespace GFx
    {
        class TextFieldDef;

        class InteractiveObject
        {
        public:
            virtual ~InteractiveObject();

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
        uint64_t unkA0;
        uint64_t unkA8;
        uint64_t unkB0;
        uint64_t unkB8;
        uint64_t unkC0;
        uint64_t unkC8;
        uint64_t unkD0;
        };

        class TextField : public InteractiveObject
        {
        public:
            UPInt GetBeginIndex() const;

            Ptr<TextFieldDef>          pDef;
            Ptr<Render::Text::DocView> pDocument;
        };

        // src: PC_PDB_2019 0x142293100
        UPInt TextField::GetBeginIndex() const
        {
            if (pDocument->HasEditorKit())
                return pDocument->GetEditorKit()->GetBeginSelection();
            return 0;
        }
    }
}
}   // namespace ns_Scaleform_GFx_TextField_GetBeginIndex

// @f4 0x142293130
namespace ns_Scaleform_Render_Text_DocView_GetBeginSelection {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {
namespace Text {

class DocView
{
public:
    uint8_t unknown000[0x38];
    uint64_t BeginSelection;
    uint64_t EndSelection;
};

}
}
}

uint64_t Scaleform_Render_Text_DocView_GetBeginSelection(const Scaleform::Render::Text::DocView* object)
{
    uint64_t endSelection = object->EndSelection;
    if (object->BeginSelection < endSelection)
        return object->BeginSelection;
    return endSelection;
}
}   // namespace ns_Scaleform_Render_Text_DocView_GetBeginSelection

// @f4 0x142293140
namespace ns_Scaleform_GFx_Text_EditorKit_GetBeginSelection {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct EditorKitData
{
    uint8_t unknown000[0x38];
    uint64_t unknown038;
    uint64_t unknown040;
};

struct EditorKit
{
    uint8_t unknown000[0x10];
    EditorKitData* unknown010;
};

uint64_t Scaleform_GFx_Text_EditorKit_GetBeginSelection(const EditorKit* object)
{
    EditorKitData* data = object->unknown010;
    uint64_t value = data->unknown040;
    if (data->unknown038 < value)
        value = data->unknown038;
    return value;
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_GetBeginSelection

// @f4 0x142293160
namespace ns_Scaleform_GFx_TextField_GetBorderColor32 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0x138];
    int m138; // +0x138
};


int Scaleform_GFx_TextField_GetBorderColor32(Object* apArg1)
{
    return apArg1->me0->m138;
}
}   // namespace ns_Scaleform_GFx_TextField_GetBorderColor32

// @f4 0x142293170
namespace ns_Scaleform_Render_Text_DocView_GetBorderColor {
namespace Scaleform {
namespace Render {
namespace Text {

// A doc view's layout up to the border colour. The class stores its state in a reference-counted
// base and a set of view members; only the border colour is read here, so the preceding span is
// left as one named region at the offset the class records.
class DocView {
public:
    unsigned long GetBorderColor() const;

private:
    unsigned char m_viewState[0x138];
    unsigned long BorderColor;   // +0x138
};

} // namespace Text
} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x142293170
unsigned long Scaleform::Render::Text::DocView::GetBorderColor() const
{
    return BorderColor;
}
}   // namespace ns_Scaleform_Render_Text_DocView_GetBorderColor

// @f4 0x142293180
namespace ns_Scaleform_GFx_TextField_GetBorderColor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0x138];
    int m138; // +0x138
};

struct Object3
{
    int m0; // +0x0
};


void* Scaleform_GFx_TextField_GetBorderColor(Object* apArg1, Object3* apArg2)
{
    apArg2->m0 = apArg1->me0->m138;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_TextField_GetBorderColor

// @f4 0x1422931e0
namespace ns_Scaleform_GFx_TextField_GetCSSData {
struct Object;

struct Object
{
    uint8_t pad0[0x108];
    void* m108; // +0x108
};


void* Scaleform_GFx_TextField_GetCSSData(Object* apArg1)
{
    return apArg1->m108;
}
}   // namespace ns_Scaleform_GFx_TextField_GetCSSData

// @f4 0x1422931f0
namespace ns_Scaleform_HashsetCachedNodeEntry_GetCachedHash_GFx_TextField {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HashsetCachedNodeEntry_GetCachedHash_GFx_TextField();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HashsetCachedNodeEntry_GetCachedHash_GFx_TextField()
{
    return form;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_GetCachedHash_GFx_TextField

// @f4 0x142293200
namespace ns_Scaleform_ArrayDataBase_GetCapacity_GFx_TextField {
// Scaleform_ArrayDataBase_GetCapacity_GFx_TextField: returns the 64-bit value stored at offset 0x10 of its object.
struct Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_GFx_TextField(Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object *object)
{
    return object->unk10;
}
}   // namespace ns_Scaleform_ArrayDataBase_GetCapacity_GFx_TextField

// @f4 0x142293210
namespace ns_Scaleform_ArrayDataBase_GetCapacity_GFx_TextField_2 {
// Scaleform_ArrayDataBase_GetCapacity_GFx_TextField_2: returns the 64-bit value stored at offset 0x10 of its object.
struct Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_GFx_TextField_2(Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object *object)
{
    return object->unk10;
}
}   // namespace ns_Scaleform_ArrayDataBase_GetCapacity_GFx_TextField_2

// @f4 0x142293220
namespace ns_Scaleform_GFx_TextField_GetCaretIndex {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef intptr_t SPInt;

    template<class C>
    class Ptr
    {
    public:
        C* operator->() const { return pObject; }
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    namespace Render { namespace Text
    {
        class EditorKitBase : public RefCountImplCore
        {
        public:
            virtual void VirtualSlot01();
            virtual bool IsReadOnly() const;

            enum { Flags_Selectable = 0x2 };

            bool IsSelectable() const { return (Flags & Flags_Selectable) != 0; }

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
            uint8_t Flags;
        };

        class DocView : public RefCountImplCore
        {
        public:
            bool HasEditorKit() const { return pEditorKit.GetPtr() != 0; }
            EditorKitBase* GetEditorKit() const { return pEditorKit.GetPtr(); }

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
            uint64_t unkA0;
            uint64_t unkA8;
            uint64_t unkB0;
            uint64_t unkB8;
            uint64_t unkC0;
            uint64_t unkC8;
            uint64_t unkD0;
            Ptr<EditorKitBase> pEditorKit;
        };
    } }

    namespace GFx
    {
        namespace Text
        {
            class EditorKit : public Render::Text::EditorKitBase
            {
            public:
                UPInt GetCursorPos() const;
            };
        }

        class TextFieldDef
        {
        public:
            virtual ~TextFieldDef();

            enum
            {
                Flags_ReadOnly = 0x08,
                Flags_Selectable = 0x20
            };

            bool IsReadOnly() const { return (Flags & Flags_ReadOnly) != 0; }
            bool IsSelectable() const { return (Flags & Flags_Selectable) != 0; }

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
            uint8_t Flags;
        };

        class InteractiveObject
        {
        public:
            virtual ~InteractiveObject();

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
        uint64_t unkA0;
        uint64_t unkA8;
        uint64_t unkB0;
        uint64_t unkB8;
        uint64_t unkC0;
        uint64_t unkC8;
        uint64_t unkD0;
        };

        class TextField : public InteractiveObject
        {
        public:
            Text::EditorKit* GetEditorKit() const { return static_cast<Text::EditorKit*>(pDocument->GetEditorKit()); }
            bool HasEditorKit() const { return pDocument->HasEditorKit(); }

            bool IsReadOnly() const { return HasEditorKit() ? GetEditorKit()->IsReadOnly() : pDef->IsReadOnly(); }
            bool IsSelectable() const { return HasEditorKit() ? GetEditorKit()->IsSelectable() : pDef->IsSelectable(); }

            SPInt GetCaretIndex() const;

            Ptr<TextFieldDef>          pDef;
            Ptr<Render::Text::DocView> pDocument;
        };

        // -1 when the field has no caret (read-only and not selectable, or no editor).
        // src: PC_PDB_2019 0x142293220
        SPInt TextField::GetCaretIndex() const
        {
            if (!IsReadOnly() || IsSelectable())
            {
                if (HasEditorKit())
                    return GetEditorKit()->GetCursorPos();
            }
            return -1;
        }
    }
}
}   // namespace ns_Scaleform_GFx_TextField_GetCaretIndex

// @f4 0x1422932c0
namespace ns_Scaleform_GFx_TextField_GetCharacterDef {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    void* md8; // +0xd8
};


void* Scaleform_GFx_TextField_GetCharacterDef(Object* apArg1)
{
    return apArg1->md8;
}
}   // namespace ns_Scaleform_GFx_TextField_GetCharacterDef

// @f4 0x1422932d0
namespace ns_Scaleform_Render_Text_DocView_DocumentListener_GetCharacterPath {
void Scaleform_String_ctor_void(void*, void*);

void* Scaleform_Render_Text_DocView_DocumentListener_GetCharacterPath(void* apArg1, void* apArg2)
{
    Scaleform_String_ctor_void(apArg2, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_Render_Text_DocView_DocumentListener_GetCharacterPath

// @f4 0x1422932f0
namespace ns_Scaleform_GFx_TextField_TextDocumentListener_GetCharacterPath {
extern void Scaleform_String_ctor_void(uint64_t);
extern void Scaleform_GFx_DisplayObject_GetAbsolutePath(uint64_t, uint64_t);

uint64_t Scaleform_GFx_TextField_TextDocumentListener_GetCharacterPath(int64_t argument1,uint64_t argument2)
{
  Scaleform_String_ctor_void((uint64_t)(argument2));
  Scaleform_GFx_DisplayObject_GetAbsolutePath((uint64_t)(argument1 + -0x130), (uint64_t)(argument2));
  return argument2;
}
}   // namespace ns_Scaleform_GFx_TextField_TextDocumentListener_GetCharacterPath

// @f4 0x142293330
namespace ns_Scaleform_GFx_StateBag_GetClipboard {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* Scaleform_GFx_StateBag_GetClipboard(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0x19);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetClipboard

// @f4 0x142293350
namespace ns_Scaleform_GFx_TextField_GetCompositionString {
struct Result
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void* unk18() = 0;
};

struct Service
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual Result* unk38() = 0;
};

struct Intermediate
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    Service* unkD8;
};

struct Root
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    Intermediate* unkE0;
};

void Scaleform_RefCountImpl_AddRef(Result* result);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_GFx_TextField_GetCompositionString(Root* root)
{
    Service* service = root->unkE0->unkD8;
    Result* result = service->unk38();
    if (result) {
        Scaleform_RefCountImpl_AddRef(result);
        void* value = result->unk18();
        Scaleform_RefCountImpl_Release((void*)result);
        return value;
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_TextField_GetCompositionString

// @f4 0x1422933b0
namespace ns_Scaleform_GFx_TextField_GetCompositionStringLength {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0xd8];
    Object3* md8; // +0xd8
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
    virtual Object4* vf7();
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

void Scaleform_RefCountImpl_AddRef(Object4*);
void Scaleform_RefCountImpl_Release(Object4*);

void* Scaleform_GFx_TextField_GetCompositionStringLength(Object* apArg1)
{
    if (apArg1->me0->md8 != 0)
    {
        Object4* result = apArg1->me0->md8->vf7();
        if (result != 0)
        {
            Scaleform_RefCountImpl_AddRef(result);
            void* result3 = result->vf2();
            Scaleform_RefCountImpl_Release(result);
            return result3;
        }
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_TextField_GetCompositionStringLength

// @f4 0x142293410
namespace ns_Scaleform_GFx_TextField_GetCompositionStringPosition {
struct Result;

struct Found;
struct Interface;
struct Middle;

struct Root {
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    Middle* middle;
};

struct Middle {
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    Interface* target;
};

struct Interface {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual Found* unk38() = 0;
};

struct Found {
    virtual void unk00() = 0;
    virtual int64_t unk08() = 0;
};
void Scaleform_RefCountImpl_AddRef(Result*);
void Scaleform_RefCountImpl_Release(void*);

int64_t Scaleform_GFx_TextField_GetCompositionStringPosition(Root* root)
{
    Middle* middle = root->middle;
    Interface* iface = middle->target;
    if (iface != 0) {
        Found* object = iface->unk38();
        if (object != 0) {
            Scaleform_RefCountImpl_AddRef((Result*)object);
            int64_t value = object->unk08();
            Scaleform_RefCountImpl_Release((void*)object);
            return value;
        }
    }
    return -1;
}
}   // namespace ns_Scaleform_GFx_TextField_GetCompositionStringPosition

// @f4 0x1422935a0
namespace ns_Scaleform_GFx_TextField_GetCursorType {
struct Inner
{
    uint8_t unk00[0x80];
    uint8_t flags80;
};

struct Middle
{
    uint8_t unk00[0xa0];
    uint8_t flagsA0;
};

struct Outer
{
    uint8_t unk00[0xd8];
    Middle* inner;
};

struct Object
{
    uint8_t unk00[0xd8];
    Inner* innerD8;
    Outer* outerE0;
    uint8_t unkE8[0xfc - 0xe8];
    uint32_t flagsFC;
};

int Scaleform_GFx_InteractiveObject_GetCursorType(Object* object);

int Scaleform_GFx_TextField_GetCursorType(Object* object)
{
    if ((uint8_t)(object->flagsFC >> 5) & 1)
        return 1;

    Outer* outer = object->outerE0;
    Middle* middle = outer->inner;

    uint8_t bit;
    if (middle != 0)
        bit = (uint8_t)(middle->flagsA0 >> 1) & 1;
    else
        bit = (uint8_t)(object->innerD8->flags80 >> 5) & 1;

    if (bit)
        return 2;

    return Scaleform_GFx_InteractiveObject_GetCursorType(object);
}
}   // namespace ns_Scaleform_GFx_TextField_GetCursorType

// @f4 0x142293600
namespace ns_Scaleform_RangeData_GetData {
struct Obj
{
    char pad[16];
    char f;
};

void* Scaleform_RangeData_GetData(Obj* p)
{
    return &p->f;
}
}   // namespace ns_Scaleform_RangeData_GetData

// @f4 0x142293610
namespace ns_Scaleform_GFx_FontManager_GetDefImpl {
struct Obj
{
    char pad[48];
    void* f;
    void* Scaleform_GFx_FontManager_GetDefImpl();
};

void* Obj::Scaleform_GFx_FontManager_GetDefImpl()
{
    return f;
}
}   // namespace ns_Scaleform_GFx_FontManager_GetDefImpl

// @f4 0x142293620
namespace ns_Scaleform_Render_Text_DocView_GetDefaultParagraphFormat {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};


void* Scaleform_Render_Text_DocView_GetDefaultParagraphFormat(Object* apArg1)
{
    return apArg1->m10->m30;
}
}   // namespace ns_Scaleform_Render_Text_DocView_GetDefaultParagraphFormat

// @f4 0x142293630
namespace ns_Scaleform_GFx_TextField_GetDefaultParagraphFormat {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};


void* Scaleform_GFx_TextField_GetDefaultParagraphFormat(Object* apArg1)
{
    return apArg1->me0->m10->m30;
}
}   // namespace ns_Scaleform_GFx_TextField_GetDefaultParagraphFormat

// @f4 0x142293640
namespace ns_Scaleform_Render_Text_DocView_GetDefaultTextFormat {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};


void* Scaleform_Render_Text_DocView_GetDefaultTextFormat(Object* apArg1)
{
    return apArg1->m10->m38;
}
}   // namespace ns_Scaleform_Render_Text_DocView_GetDefaultTextFormat

// @f4 0x142293650
namespace ns_Scaleform_GFx_TextField_GetDefaultTextFormat {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};


void* Scaleform_GFx_TextField_GetDefaultTextFormat(Object* apArg1)
{
    return apArg1->me0->m10->m38;
}
}   // namespace ns_Scaleform_GFx_TextField_GetDefaultTextFormat

// @f4 0x142293660
namespace ns_Scaleform_GFx_TextField_GetEditorKit {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0xd8];
    void* md8; // +0xd8
};


void* Scaleform_GFx_TextField_GetEditorKit(Object* apArg1)
{
    return apArg1->me0->md8;
}
}   // namespace ns_Scaleform_GFx_TextField_GetEditorKit

// @f4 0x142293670
namespace ns_Scaleform_GFx_TextField_GetEndIndex {
namespace Scaleform
{
    typedef size_t UPInt;

    namespace Alg
    {
        template<class T>
        inline const T PMax(const T a, const T b)
        {
            return (b < a) ? a : b;
        }
    }

    template<class C>
    class Ptr
    {
    public:
        C* operator->() const { return pObject; }
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    namespace Render { namespace Text
    {
        class DocView;

        class EditorKitBase : public RefCountImplCore
        {
        public:
            UPInt GetEndSelection() const;

            Ptr<DocView> pDocView;
        };

        class DocView : public RefCountImplCore
        {
        public:
            bool HasEditorKit() const { return pEditorKit.GetPtr() != 0; }
            EditorKitBase* GetEditorKit() const { return pEditorKit.GetPtr(); }
            UPInt GetEndSelection() const { return Alg::PMax(BeginSelection, EndSelection); }

        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
            UPInt BeginSelection;
            UPInt EndSelection;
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
        uint64_t unkA0;
        uint64_t unkA8;
        uint64_t unkB0;
        uint64_t unkB8;
        uint64_t unkC0;
        uint64_t unkC8;
        uint64_t unkD0;
            Ptr<EditorKitBase> pEditorKit;
        };

        inline UPInt EditorKitBase::GetEndSelection() const
        {
            return pDocView->GetEndSelection();
        }
    } }

    namespace GFx
    {
        class TextFieldDef;

        class InteractiveObject
        {
        public:
            virtual ~InteractiveObject();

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
        uint64_t unkA0;
        uint64_t unkA8;
        uint64_t unkB0;
        uint64_t unkB8;
        uint64_t unkC0;
        uint64_t unkC8;
        uint64_t unkD0;
        };

        class TextField : public InteractiveObject
        {
        public:
            UPInt GetEndIndex() const;

            Ptr<TextFieldDef>          pDef;
            Ptr<Render::Text::DocView> pDocument;
        };

        // src: PC_PDB_2019 0x142293670
        UPInt TextField::GetEndIndex() const
        {
            if (pDocument->HasEditorKit())
                return pDocument->GetEditorKit()->GetEndSelection();
            return 0;
        }
    }
}
}   // namespace ns_Scaleform_GFx_TextField_GetEndIndex

// @f4 0x1422936a0
namespace ns_Scaleform_Render_Text_DocView_GetEndSelection {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct DocView
{
    uint8_t unknown000[0x38];
    uint64_t unknown038;
    uint64_t unknown040;
};

uint64_t Scaleform_Render_Text_DocView_GetEndSelection(const DocView* object)
{
    uint64_t selection = object->unknown040;
    if (selection < object->unknown038)
        selection = object->unknown038;
    return selection;
}
}   // namespace ns_Scaleform_Render_Text_DocView_GetEndSelection

// @f4 0x1422936b0
namespace ns_Scaleform_GFx_Text_EditorKit_GetEndSelection {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {
namespace Text {
struct DocView
{
    uint8_t unknown000[0x38];
    uint64_t unknown038;
    uint64_t unknown040;
};
}
}
}

namespace Scaleform {
namespace GFx {
namespace Text {

struct EditorKit
{
    uint8_t unknown000[0x10];
    Scaleform::Render::Text::DocView* pDocView;
    uint8_t unknown018[0x20];
    uint64_t CursorPos;
};

}
}
}

uint64_t Scaleform_GFx_Text_EditorKit_GetEndSelection(const Scaleform::GFx::Text::EditorKit* object)
{
    Scaleform::Render::Text::DocView* view = object->pDocView;
    uint64_t end = view->unknown040;
    uint64_t start = view->unknown038;
    return end < start ? start : end;
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_GetEndSelection

// @f4 0x142293cd0
namespace ns_Scaleform_GFx_TextField_GetHtml {
struct Manager;

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    long refCount;
};

struct Global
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

struct Holder
{
    char pad_unk00[0xe0];
    void* unkE0;
};

extern Manager* Scaleform_Memory_pGlobalHeap;

void* Scaleform_GFx_InteractiveObject_GetStringManager(void* self);
void* Scaleform_Render_Text_DocView_GetHtml(void* ptr, void* out);
void* Scaleform_GFx_ASStringManager_CreateStringNode_char_u_int64(void* self, void* data, uint64_t size);

void* Scaleform_GFx_TextField_GetHtml(Holder* self, void** out)
{
    void* base = Scaleform_GFx_InteractiveObject_GetStringManager(self);

    uint64_t token;
    void* entry = Scaleform_Render_Text_DocView_GetHtml(self->unkE0, &token);

    uint8_t* raw = (uint8_t*)((*(uint64_t*)entry & 0xfffffffffffffffc) + 0xc);
    Object* result = (Object*)Scaleform_GFx_ASStringManager_CreateStringNode_char_u_int64(base, raw, *(uint64_t*)(raw - 0xc) & 0x7fffffffffffffff);

    *out = result;
    ++result->refCount;

    uint8_t* ref = (uint8_t*)(token & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)(ref + 8)) == 0)
    {
        (*reinterpret_cast<Global**>(&Scaleform_Memory_pGlobalHeap))->unk60(ref);
    }

    return (void*)out;
}
}   // namespace ns_Scaleform_GFx_TextField_GetHtml

// @f4 0x142294320
namespace ns_Scaleform_RangeDataArray_GetIteratorByNearestIndex_GFx_TextField {
namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T> class RangeData { public: intptr_t Index; intptr_t Length; T Data; };
template <class T, int SID, class P> class Array { public: T* Data; size_t Size; size_t Policy; size_t GetSize() const { return Size; } };
template <class T, class ArrayType>
class RangeDataArray {
public:
    class Iterator {
    public:
        Iterator(RangeDataArray& arr, intptr_t index = 0) : pArray(&arr), Index(index) {}
        RangeDataArray* pArray;
        intptr_t Index;
    };
    Iterator GetIteratorByNearestIndex(intptr_t index);
private:
    size_t FindNearestRangeIndex(intptr_t index) const;
public:
    ArrayType Ranges;
};
namespace GFx { class TextField { public: class CSSHolderBase { public: struct UrlZone { uint64_t a; }; }; }; }
}

using namespace Scaleform;
typedef GFx::TextField::CSSHolderBase::UrlZone UZ;
typedef RangeDataArray<UZ, Array<RangeData<UZ>, 2, ArrayDefaultPolicy> > UZArray;

// src: PC_PDB_2019 0x142294320
template <>
UZArray::Iterator UZArray::GetIteratorByNearestIndex(intptr_t index) {
    intptr_t i = static_cast<intptr_t>(FindNearestRangeIndex(index));
    Iterator it(*this);
    if (i < 0)
        it.Index = 0;
    else if (static_cast<size_t>(i) >= Ranges.GetSize())
        it.Index = static_cast<intptr_t>(Ranges.GetSize()) - 1;
    else
        it.Index = i;
    return it;
}
}   // namespace ns_Scaleform_RangeDataArray_GetIteratorByNearestIndex_GFx_TextField

// @f4 0x142294560
namespace ns_Scaleform_GFx_TextField_GetRectBounds {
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
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61(void*);
};


void* Scaleform_GFx_TextField_GetRectBounds(Object* apArg1, void* apArg2)
{
    apArg1->vf61(apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_TextField_GetRectBounds

// @f4 0x142294580
namespace ns_Scaleform_GFx_ResourceBinding_GetResourceData_Scaleform_GFx_ResourceHandle {
void Scaleform_GFx_Resource_AddRef(void* payload);
void Scaleform_GFx_Resource_Release(void* ptr);

struct Object {
    void* object;

    Object& operator=(void* value)
    {
        if (value != 0)
            Scaleform_GFx_Resource_AddRef(value);
        if (object != 0)
            Scaleform_GFx_Resource_Release(object);
        object = value;
        return *this;
    }
};

struct Result {
    Object unk00;
    void* unk08;
};

struct Source {
    int kind;
    int unk04;
    void* payload;
};

void Scaleform_GFx_ResourceBinding_GetResourceData_Scaleform_GFx_ResourceBindData_u_int(void* a, Result* result, int value);

Result* Scaleform_GFx_ResourceBinding_GetResourceData_Scaleform_GFx_ResourceHandle(void* a, Result* result, Source* source)
{
    result->unk00.object = 0;
    result->unk08 = 0;

    if (source->kind == 1) {
        Scaleform_GFx_ResourceBinding_GetResourceData_Scaleform_GFx_ResourceBindData_u_int(a, result, *(int*)((char*)source + 8));
        return result;
    }

    result->unk08 = a;

    result->unk00 = source->kind == 0 ? source->payload : 0;
    return result;
}
}   // namespace ns_Scaleform_GFx_ResourceBinding_GetResourceData_Scaleform_GFx_ResourceHandle

// @f4 0x1422945f0
namespace ns_Scaleform_GFx_TextField_GetRestrict {
struct Inner
{
    uint8_t unk00[0xd8];
    void* target;
};

struct Outer
{
    uint8_t unk00[0xe0];
    Inner* inner;
};

void* Scaleform_GFx_Text_EditorKit_GetRestrict(void* target);

void* Scaleform_GFx_TextField_GetRestrict(Outer* outer)
{
    void* target = outer->inner->target;
    if (target != 0)
        return Scaleform_GFx_Text_EditorKit_GetRestrict(target);
    return 0;
}
}   // namespace ns_Scaleform_GFx_TextField_GetRestrict

// @f4 0x142294610
namespace ns_Scaleform_GFx_TextField_GetSelectedBackgroundColor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0xd8];
    Object3* md8; // +0xd8
};

struct Object3
{
    uint8_t pad0[0x90];
    int m90; // +0x90
};


int Scaleform_GFx_TextField_GetSelectedBackgroundColor(Object* apArg1)
{
    if (apArg1->me0->md8 != 0)
    {
        return apArg1->me0->md8->m90;
    }
    return 0xff000000;
}
}   // namespace ns_Scaleform_GFx_TextField_GetSelectedBackgroundColor

// @f4 0x142294630
namespace ns_Scaleform_GFx_TextField_GetSelectedTextColor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0xd8];
    Object3* md8; // +0xd8
};

struct Object3
{
    uint8_t pad0[0x94];
    int m94; // +0x94
};


int Scaleform_GFx_TextField_GetSelectedTextColor(Object* apArg1)
{
    if (apArg1->me0->md8 != 0)
    {
        return apArg1->me0->md8->m94;
    }
    return -1;
}
}   // namespace ns_Scaleform_GFx_TextField_GetSelectedTextColor

// @f4 0x142294650
namespace ns_Scaleform_Render_Text_DocView_GetShadowColor {
struct UnkObject {
    uint8_t unk000[0x118];
    uint32_t unk118;
};

uint32_t Scaleform_Render_Text_DocView_GetShadowColor(UnkObject* obj)
{
    return obj->unk118 & 0xffffff;
}
}   // namespace ns_Scaleform_Render_Text_DocView_GetShadowColor

// @f4 0x142294720
namespace ns_Scaleform_GFx_TextField_GetStyleSheet {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct TextField;
struct Object2;
struct Object3;

struct TextField
{
    int GetStyleSheet() const;
    uint8_t pad0[0x6d];
    unsigned char m6d; // +0x6d
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual Object3* vf4();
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
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual int vf22();
};


// src: PC_PDB_2019 0x142294720
int TextField::GetStyleSheet() const
{
    if (this->m6d != 0)
    {
        Object2* sub = (Object2*)((uint8_t*)this + ((unsigned __int64)(unsigned int)this->m6d) * 4);
        Object3* result = (Object3*)sub->vf4();
        return result->vf22();
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_TextField_GetStyleSheet

// @f4 0x142294760
namespace ns_Scaleform_GFx_TextField_GetText {
namespace Scaleform {

struct StringStorage {
    uint64_t sizeAndFlags;
    long references;
    char text[1];
};

class StringHeap {
public:
    virtual void Reserved00();
    virtual void Reserved01();
    virtual void Reserved02();
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual void Reserved07();
    virtual void Reserved08();
    virtual void Reserved09();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Free(void* memory);
};

class String {
    uintptr_t taggedStorage;

    StringStorage* Storage() const {
        return reinterpret_cast<StringStorage*>(taggedStorage & ~uintptr_t(3));
    }

public:
    ~String();
    const char* Text() const { return Storage()->text; }
    uint64_t Size() const { return Storage()->sizeAndFlags & 0x7fffffffffffffffULL; }
};

namespace Render { namespace Text {
class DocView {
public:
    String GetHtml() const;
    String GetText() const;
};
} }

namespace GFx {
struct ASStringNode {
    unsigned char reserved[0x18];
    unsigned int references;
};

class ASStringManager {
public:
    ASStringNode* CreateStringNode(const char* text, uint64_t size) throw();
};

class ASString {
    ASStringNode* node;

public:
    ASString(ASStringManager* manager, const String& text) throw()
        : node(manager->CreateStringNode(text.Text(), text.Size())) {
        ++node->references;
    }
};

class TextFieldScript {
public:
    virtual void Reserved00();
    virtual void Reserved01();
    virtual void Reserved02();
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual void Reserved07();
    virtual void Reserved08();
    virtual void Reserved09();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Reserved15();
    virtual void Reserved16();
    virtual void Reserved17();
    virtual void Reserved18();
    virtual void Reserved19();
    virtual void Reserved20();
    virtual void Reserved21();
    virtual void Reserved22();
    virtual bool HasSourceText() const;
};

class TextFieldAdapter {
public:
    virtual void Reserved00();
    virtual void Reserved01();
    virtual void Reserved02();
    virtual void Reserved03();
    virtual TextFieldScript* Script() const;
};

class InteractiveObject {
protected:
    unsigned char reserved[0x6d];
    unsigned char adapterOffset;
    unsigned char reservedTail[0x72];

    const TextFieldAdapter* Adapter() const {
        return reinterpret_cast<const TextFieldAdapter*>(reinterpret_cast<const unsigned int*>(this) + adapterOffset);
    }

public:
    ASStringManager* GetStringManager() const;
};

class TextField : public InteractiveObject {
    Render::Text::DocView* document;
    unsigned char reservedText[0x14];
    unsigned int textFlags;
    String sourceText;

public:
    ASString GetText(bool html) const;
};
} }

extern Scaleform::StringHeap* Scaleform_Memory_pGlobalHeap;

inline Scaleform::String::~String() {
    StringStorage* const storage = Storage();
    if (_InterlockedDecrement(&storage->references) == 0) {
        Scaleform_Memory_pGlobalHeap->Free(storage);
    }
}

// src: PC_PDB_2019 0x142294760
Scaleform::GFx::ASString Scaleform::GFx::TextField::GetText(bool html) const {
    ASStringManager* const manager = GetStringManager();
    if (html) {
        if (adapterOffset) {
            if (Adapter()->Script()->HasSourceText()) {
                return ASString(manager, sourceText);
            }
        }
        const unsigned char sourceKind = static_cast<unsigned char>(textFlags >> 1);
        switch (sourceKind & 1u) {
        default:
            return ASString(manager, document->GetHtml());
        case 0u:
            return ASString(manager, document->GetText());
        }
    }
    return ASString(manager, document->GetText());
}
}   // namespace ns_Scaleform_GFx_TextField_GetText

// @f4 0x1422948e0
namespace ns_Scaleform_GFx_TextField_GetTextColor32 {
// addr: 0x1422948e0
// src: reasoned

struct Value
{
    uint64_t pad[8];
    uint32_t value;
};

struct LevelB
{
    uint64_t pad[7];
    Value* data;
};

struct LevelA
{
    uint64_t pad[2];
    LevelB* next;
};

struct Outer
{
    uint64_t pad[28];
    LevelA* inner;
};

union Un1422948e0
{
    uint32_t value;
    uint8_t bytes[4];
};

uint32_t Scaleform_GFx_TextField_GetTextColor32(const Outer* outer)
{
    Un1422948e0 u;
    u.value = outer->inner->next->data->value;
    return ((uint32_t)u.bytes[2] << 16) | ((uint32_t)u.bytes[1] << 8) | (uint32_t)u.bytes[0];
}
}   // namespace ns_Scaleform_GFx_TextField_GetTextColor32

// @f4 0x142294920
namespace ns_Scaleform_GFx_TextField_GetTextColor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x38];
    Object4* m38; // +0x38
};

struct Object4
{
    uint8_t pad0[0x40];
    int m40; // +0x40
};

struct Object5
{
    int m0; // +0x0
};


void* Scaleform_GFx_TextField_GetTextColor(Object* apArg1, Object5* apArg2)
{
    apArg2->m0 = apArg1->me0->m10->m38->m40;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_TextField_GetTextColor

// @f4 0x142294940
namespace ns_Scaleform_GFx_TextField_TextDocumentListener_GetTextField {
namespace Scaleform { namespace GFx {

class TextField
{
public:
    // Listener object embedded in the text field; it finds its owner from its own address.
    class TextDocumentListener
    {
    public:
        TextField* GetTextField() const;

        void* Unknown00[3];
    };

    char                 Unknown000[0x130];
    TextDocumentListener TextDocListener;   // offset 0x130
};

// src: PC_PDB_2019 0x142294940
// TextDocumentListener::GetTextField: the owning TextField, from the listener's offset in it.
TextField* TextField::TextDocumentListener::GetTextField() const
{
    return reinterpret_cast<TextField*>(
        reinterpret_cast<char*>(const_cast<TextDocumentListener*>(this)) - offsetof(TextField, TextDocListener));
}

} }
}   // namespace ns_Scaleform_GFx_TextField_TextDocumentListener_GetTextField

// @f4 0x142294950
namespace ns_Scaleform_GFx_TextField_GetTextHeight {
extern const float real_3d4ccccd;   // 1/20 (twips -> pixels)
namespace Scaleform {
namespace Render { namespace Text { class DocView { public: float GetTextHeight(); }; } }
namespace GFx {
inline float TwipsToPixels(float x) { return x * real_3d4ccccd; }
class TextField {
public:
    double GetTextHeight() const;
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
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    Render::Text::DocView* pDocument;   // e0
};
}}

// src: PC_PDB_2019 0x142294950
double Scaleform::GFx::TextField::GetTextHeight() const {
    return pDocument->GetTextHeight() * real_3d4ccccd;
}
}   // namespace ns_Scaleform_GFx_TextField_GetTextHeight

// @f4 0x142294980
namespace ns_Scaleform_GFx_StateBag_GetTextKeyMap {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* Scaleform_GFx_StateBag_GetTextKeyMap(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0x1a);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetTextKeyMap

// @f4 0x1422949a0
namespace ns_Scaleform_GFx_TextField_GetTextWidth {
// src: PC_PDB_2019 0x1422949a0
// Scaleform::GFx::TextField::GetTextWidth

extern "C" float Scaleform_Render_Text_DocView_GetTextWidth(void* self);

namespace Scaleform { namespace GFx {

class TextField
{
public:
    double GetTextWidth() const;

private:
    unsigned char m_state[0xE0];    // 0x00
    void* pDocument;                // 0xE0
};

double TextField::GetTextWidth() const
{
    return Scaleform_Render_Text_DocView_GetTextWidth(pDocument) * 0.05f;
}

} } // namespace Scaleform::GFx
}   // namespace ns_Scaleform_GFx_TextField_GetTextWidth

// @f4 0x142295050
namespace ns_Scaleform_GFx_StateBag_GetTranslator {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* Scaleform_GFx_StateBag_GetTranslator(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(1);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetTranslator

// @f4 0x142295070
namespace ns_Scaleform_GFx_TextField_GetType {
// Fixed result: always reports four.
int Scaleform_GFx_TextField_GetType()
{
    return 4;
}
}   // namespace ns_Scaleform_GFx_TextField_GetType

// @f4 0x142295080
namespace ns_Scaleform_GFx_StateBag_GetVirtualKeyboardInterface {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* Scaleform_GFx_StateBag_GetVirtualKeyboardInterface(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(9);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetVirtualKeyboardInterface

// @f4 0x1422951f0
namespace ns_Scaleform_GFx_Translator_HandlesBidirectionalText {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

class Translator
{
public:
    virtual void* unknown000(uint32_t flags);
    virtual uint32_t GetCaps() const;
};

}
}

bool Scaleform_GFx_Translator_HandlesBidirectionalText(const Scaleform::GFx::Translator* object)
{
    return (object->GetCaps() >> 2) & 1;
}
}   // namespace ns_Scaleform_GFx_Translator_HandlesBidirectionalText

// @f4 0x142295220
namespace ns_Scaleform_GFx_Text_EditorKit_HasCursor {
class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual bool unknown010();
};

bool Scaleform_GFx_Text_EditorKit_HasCursor(Object* object)
{
    return !object->unknown010();
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_HasCursor

// @f4 0x142295270
namespace ns_Scaleform_GFx_TextField_HasStyleSheet {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct StyleSheet;

namespace Scaleform {
namespace GFx {

struct TextField
{
    struct CSSHolderBase
    {
        virtual void* unknown000();
        virtual void* unknown008();
        virtual void* unknown010();
        virtual void* unknown018();
        virtual StyleSheet* unknown020();
    };

    uint32_t unknown000[0x1b];
    uint8_t unknown06c;
    uint8_t unknown06d;
};

}
}

struct StyleSheet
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
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual bool unknown0b8();
};

bool Scaleform_GFx_TextField_HasStyleSheet(const Scaleform::GFx::TextField* object)
{
    uint8_t index = object->unknown06d;
    if (index != 0)
    {
        Scaleform::GFx::TextField::CSSHolderBase* holder =
            (Scaleform::GFx::TextField::CSSHolderBase*)&object->unknown000[index];
        StyleSheet* sheet = holder->unknown020();
        return sheet->unknown0b8();
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_TextField_HasStyleSheet

// @f4 0x1422952b0
namespace ns_Scaleform_GFx_TextField_HighlightCompositionStringText {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0xd8];
    Object3* md8; // +0xd8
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
    virtual void* vf7(void*, void*, int);
};

void Scaleform_RefCountImpl_AddRef(void*);
void Scaleform_RefCountImpl_Release(void*);
void* Scaleform_GFx_DisplayObjectBase_GetRenderNode(Object*);
void Scaleform_GFx_Text_CompositionString_HighlightText(void*, void*, void*, int);
void Scaleform_Render_TreeText_NotifyLayoutChanged(void*);

void Scaleform_GFx_TextField_HighlightCompositionStringText(Object* apArg1, void* apArg2, void* apArg3, int apArg4)
{
    if (apArg1->me0->md8 != 0)
    {
        void* result = apArg1->me0->md8->vf7(apArg2, apArg3, apArg4);
        if (result != 0)
        {
            Scaleform_RefCountImpl_AddRef(result);
            Scaleform_GFx_Text_CompositionString_HighlightText(result, apArg2, apArg3, apArg4);
            void* result4 = Scaleform_GFx_DisplayObjectBase_GetRenderNode(apArg1);
            Scaleform_Render_TreeText_NotifyLayoutChanged(result4);
            Scaleform_RefCountImpl_Release(result);
        }
    }
}
}   // namespace ns_Scaleform_GFx_TextField_HighlightCompositionStringText

// @f4 0x142295370
namespace ns_Scaleform_ArrayBase_InsertAt_GFx_TextField {
extern "C" void* memmove_2(void* dst, const void* src, size_t n);

namespace sf_ia {

struct RefObj {
    uint64_t f00;
    int32_t refCount;
};

struct RefPtr {
    RefObj* pObject;
    RefPtr(const RefPtr& src) {
        if (src.pObject) {
            ++src.pObject->refCount;
        }
        pObject = src.pObject;
    }
};

struct SpanHeader {
    uint64_t a;
    uint64_t b;
    SpanHeader(const SpanHeader& o) {
        uint64_t t0 = o.a;
        uint64_t t1 = o.b;
        a = t0;
        b = t1;
    }
};

struct UrlZoneRange {
    SpanHeader p;
    RefPtr ptr;
    uint32_t f18;
    uint32_t f1c;
};

struct ArrayData {
    UrlZoneRange* Data;
    size_t Size;
    size_t Policy;
};

struct ArrayBase {
    ArrayData Data;
    __forceinline void InsertAt(size_t index, const UrlZoneRange& val);
};

} // namespace sf_ia

extern "C" void Scaleform_ArrayData_Resize_GFx_TextField(sf_ia::ArrayData* self, size_t newSize);

namespace sf_ia {

__forceinline void ArrayBase::InsertAt(size_t index, const UrlZoneRange& val) {
    Scaleform_ArrayData_Resize_GFx_TextField(&Data, Data.Size + 1);
    if (index < Data.Size - 1) {
        memmove_2(Data.Data + index + 1, Data.Data + index, (Data.Size - index - 1) * sizeof(UrlZoneRange));
    }
    UrlZoneRange* dst = Data.Data + index;
    if (dst) {
        ::new (dst) UrlZoneRange(val);
    }
}

} // namespace sf_ia

extern "C" void Scaleform_ArrayBase_InsertAt_GFx_TextField(sf_ia::ArrayBase* self, size_t index, const sf_ia::UrlZoneRange& val) {
    self->InsertAt(index, val);
}
}   // namespace ns_Scaleform_ArrayBase_InsertAt_GFx_TextField

// @f4 0x142295420
namespace ns_Scaleform_RangeDataArray_InsertRange {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void Scaleform_RefCountNTSImpl_Release(void*);
void Scaleform_RangeDataArray_ExpandRange_GFx_TextField(void*, void*, void*, void*);
void Scaleform_RangeDataArray_SetRange_GFx_TextField(void*, void*);

void Scaleform_RangeDataArray_InsertRange(void* apArg1, void* apArg2, void* apArg3, Object* apArg4)
{
    StackObj20 tmp;
    Scaleform_RangeDataArray_ExpandRange_GFx_TextField(apArg1, apArg2, apArg3, apArg4);
    Object2* value2 = apArg4->m0;
    tmp.m0 = apArg2;
    tmp.m8 = apArg3;
    if (value2 != 0)
    {
        ++value2->m8;
    }
    tmp.m10 = apArg4->m0;
    tmp.m18 = apArg4->m8;
    tmp.m1c = apArg4->mc;
    Scaleform_RangeDataArray_SetRange_GFx_TextField(apArg1, &tmp);
    if (tmp.m10 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(tmp.m10);
    }
}
}   // namespace ns_Scaleform_RangeDataArray_InsertRange

// @f4 0x1422955a0
namespace ns_Scaleform_RangeDataArray_Iterator_IsFinished_GFx_TextField {
// src: PC_PDB_2019 0x1422955a0

// A range array keeps its element count in the second member; its iterator holds
// the array and the current index. The template hierarchy behind them is not
// described by the shared headers.
struct RangeArrayBase
{
    unsigned char* m_data;
    unsigned long long m_size;
};

struct RangeIterator
{
    const RangeArrayBase* m_array;
    long long m_index;
};

bool Scaleform_RangeDataArray_Iterator_IsFinished_GFx_TextField(const RangeIterator* iterator)
{
    return iterator->m_index < 0 || (unsigned long long)iterator->m_index >= iterator->m_array->m_size;
}
}   // namespace ns_Scaleform_RangeDataArray_Iterator_IsFinished_GFx_TextField

// @f4 0x1422955c0
namespace ns_Scaleform_GFx_TextField_IsFocusAllowed_GFx_TextField {
// Scaleform::GFx::TextField::IsFocusAllowed: a text field that cannot take focus refuses it; otherwise it must belong
// to the asking controller (or to all of them) and pass the interactive-object test.
// src: symbol map (?IsFocusAllowed@TextField@GFx@Scaleform@@UEAA_NPEAVMovieImpl@23@I@Z)

namespace Scaleform
{
namespace GFx
{
    class MovieImpl;

    struct TextDocView
    {
        uint8_t unk00[0x80];
        uint16_t Flags;

        bool IsNoFocus() const { return (uint16_t)(Flags >> 12) & 1; }
    };

    class InteractiveObject
    {
    public:
        virtual bool IsFocusAllowed(MovieImpl* proot, unsigned int controllerIdx);
    };

    class TextField : public InteractiveObject
    {
    public:
        virtual bool IsFocusAllowed(MovieImpl* proot, unsigned int controllerIdx);

        uint8_t unk08[0xd8 - 0x08];
        TextDocView* pDocument;
        uint8_t unke0[0x128 - 0xe0];
        unsigned int FocusGroupMask;
    };

    bool TextField::IsFocusAllowed(MovieImpl* proot, unsigned int controllerIdx)
    {
        if (pDocument->IsNoFocus())
            return false;
        return (FocusGroupMask == ~0u || FocusGroupMask == controllerIdx) &&
               InteractiveObject::IsFocusAllowed(proot, controllerIdx);
    }
}
}
}   // namespace ns_Scaleform_GFx_TextField_IsFocusAllowed_GFx_TextField

// @f4 0x142295610
namespace ns_Scaleform_GFx_TextField_IsFocusAllowed_GFx_TextField_2 {
// virtual bool Scaleform::GFx::TextField::IsFocusAllowed(Scaleform::GFx::MovieImpl* proot, unsigned int controllerIdx) const
// src: PC_PDB_2019 0x142295610
namespace Scaleform { namespace GFx {

class MovieImpl;

class TextFieldDef
{
public:
    char pad[0x80];
    unsigned short Flags;
    bool IsFlag12Set() const { return ((Flags >> 12) & 1) != 0; }
};

class InteractiveObject
{
public:
    virtual bool IsFocusAllowed(MovieImpl* proot, unsigned int controllerIdx) const;
};

class TextField : public InteractiveObject
{
public:
    char pad[0xd0];
    TextFieldDef* pDef;
    char pad2[0x128 - 0xe0];
    unsigned int FocusedControllerIdx;
    virtual bool IsFocusAllowed(MovieImpl* proot, unsigned int controllerIdx) const;
};

// src: PC_PDB_2019 0x142295610
bool TextField::IsFocusAllowed(MovieImpl* proot, unsigned int controllerIdx) const
{
    if (pDef->IsFlag12Set())
        return false;
    return (FocusedControllerIdx == ~0u || FocusedControllerIdx == controllerIdx) &&
           InteractiveObject::IsFocusAllowed(proot, controllerIdx);
}

}}
}   // namespace ns_Scaleform_GFx_TextField_IsFocusAllowed_GFx_TextField_2

// @f4 0x142295660
namespace ns_Scaleform_GFx_TextField_IsFocusEnabled {
namespace Scaleform { namespace GFx {
enum FocusMovedType { GFx_FocusMovedByMouse = 1 };
class AvmTextFieldBase {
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
    virtual bool IsFocusEnabled(FocusMovedType fmt) const;   // a0
};
class AvmDisplayObjBase {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual AvmTextFieldBase* ToAvmTextFieldBase();   // 20
};
class TextField {
public:
    virtual bool IsFocusEnabled(FocusMovedType fmt) const;
    bool HasAvmObject() const { return AvmObjOffset != 0; }
    AvmDisplayObjBase* GetAvmObjImpl() const { return (AvmDisplayObjBase*)((uint32_t*)this + AvmObjOffset); }
    AvmTextFieldBase* GetAvmTextField() const { return GetAvmObjImpl()->ToAvmTextFieldBase(); }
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
    uint32_t unk68;
    uint8_t unk6c;
    uint8_t AvmObjOffset;   // 6d
};
}}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x142295660
bool TextField::IsFocusEnabled(FocusMovedType fmt) const {
    if (HasAvmObject())
        return GetAvmTextField()->IsFocusEnabled(fmt);
    return false;
}
}   // namespace ns_Scaleform_GFx_TextField_IsFocusEnabled

// @f4 0x1422956a0
namespace ns_Scaleform_GFx_TextField_IsFocusRectEnabled {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_TextField_IsFocusRectEnabled()
{
    return false;
}
}   // namespace ns_Scaleform_GFx_TextField_IsFocusRectEnabled

// @f4 0x1422956b0
namespace ns_Scaleform_GFx_TextField_IsForceAdvance {
// src: PC_PDB_2019 0x1422956b0
// Scaleform::GFx::TextField::IsHandCursor

namespace Scaleform
{
namespace GFx
{

// The interactive-object base of a display object; its state is not used here.
class InteractiveObject
{
public:
	char m_state[0xd8];
};

class TextField : public InteractiveObject
{
public:
	bool IsHandCursor() const;

	void* pDef;                         // 0xd8
	void* pDocument;                    // 0xe0
	void* pBinding;                     // 0xe8
	void* pFilters;                     // 0xf0
	int Alignment;                      // 0xf8
	unsigned long Flags;                // 0xfc
};

bool TextField::IsHandCursor() const
{
	return (Flags >> 15) & 1;
}

}   // namespace GFx
}   // namespace Scaleform
}   // namespace ns_Scaleform_GFx_TextField_IsForceAdvance

// @f4 0x1422956c0
namespace ns_Scaleform_GFx_TextField_IsForceOneTimeAdvance {
namespace Scaleform {
namespace GFx {

// A text field. Its base state and own members run up to the flags word; only that word is read here.
class TextField {
public:
    bool IsForceOneTimeAdvance() const;

private:
    unsigned char m_textFieldState[0xFC];
    unsigned long Flags;   // +0xFC
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422956c0
bool Scaleform::GFx::TextField::IsForceOneTimeAdvance() const
{
    return (Flags >> 14) & 1;
}
}   // namespace ns_Scaleform_GFx_TextField_IsForceOneTimeAdvance

// @f4 0x1422956d0
namespace ns_Scaleform_GFx_TextField_IsHandCursor {
struct UnkObject {
    uint8_t unk00[0xfc];
    uint32_t flags;
};

uint32_t Scaleform_GFx_TextField_IsHandCursor(UnkObject* obj)
{
    return (obj->flags >> 5) & 1;
}
}   // namespace ns_Scaleform_GFx_TextField_IsHandCursor

// @f4 0x1422956e0
namespace ns_Scaleform_GFx_TextFieldDef_IsHtml {
struct UnkObject
{
    uint8_t unk00[0x80];
    uint16_t flags;
};

uint32_t Scaleform_GFx_TextFieldDef_IsHtml(const UnkObject* obj)
{
    return (obj->flags >> 7) & 1;
}
}   // namespace ns_Scaleform_GFx_TextFieldDef_IsHtml

// @f4 0x1422956f0
namespace ns_Scaleform_Render_Font_IsItalic {
// src: PC_PDB_2019 0x1422956f0

namespace Scaleform
{
    namespace Render
    {
        // The font; only the italic bit of its flags is read here.
        class Font
        {
        public:
            bool IsItalic() const;

        private:
            uint8_t m_reserved[0x1c];
            unsigned int Flags;
        };

        // src: PC_PDB_2019 0x1422956f0
        bool Font::IsItalic() const
        {
            return (Flags & 1) != 0;
        }
    }
}
}   // namespace ns_Scaleform_Render_Font_IsItalic

// @f4 0x142295700
namespace ns_Scaleform_GFx_Text_StyleManager_IsLoading {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};


bool Scaleform_GFx_Text_StyleManager_IsLoading(Object* apArg1)
{
    return (apArg1->m28 == 1);
}
}   // namespace ns_Scaleform_GFx_Text_StyleManager_IsLoading

// @f4 0x142295710
namespace ns_Scaleform_GFx_Text_StyleManager_IsLoadingFinished {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};


bool Scaleform_GFx_Text_StyleManager_IsLoadingFinished(Object* apArg1)
{
    return (apArg1->m28 == 2);
}
}   // namespace ns_Scaleform_GFx_Text_StyleManager_IsLoadingFinished

// @f4 0x142295720
namespace ns_Scaleform_GFx_Text_EditorKit_IsMouseCaptured {
struct UnkObject {
    uint8_t unk00[0xa0];
    uint16_t flags;
};

uint32_t Scaleform_GFx_Text_EditorKit_IsMouseCaptured(const UnkObject* obj)
{
    return (obj->flags >> 5) & 1;
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_IsMouseCaptured

// @f4 0x142295730
namespace ns_Scaleform_GFx_TextField_IsMouseWheelEnabled {
struct UnkObject {
    uint8_t unk000[0xfc];
    uint32_t flags;
};

uint32_t Scaleform_GFx_TextField_IsMouseWheelEnabled(UnkObject* obj)
{
    return (obj->flags >> 7) & 1;
}
}   // namespace ns_Scaleform_GFx_TextField_IsMouseWheelEnabled

// @f4 0x142295740
namespace ns_Scaleform_ConstructorMov_Scaleform_Render_Point_float_IsMovable {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_Scaleform_Render_Point_float_IsMovable()
{
    return true;
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_Render_Point_float_IsMovable

// @f4 0x142295750
namespace ns_Scaleform_ConstructorMov_IsMovable_GFx_TextField {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_GFx_TextField()
{
    return true;
}
}   // namespace ns_Scaleform_ConstructorMov_IsMovable_GFx_TextField

// @f4 0x142295760
namespace ns_Scaleform_GFx_TextField_IsMultiline {
uint8_t Scaleform_GFx_TextField_IsMultiline(int64_t argument1)
{
  return (*(uint8_t *)(*(int64_t *)(argument1 + 0xe0) + 0x148) >> 2) & 1;
}
}   // namespace ns_Scaleform_GFx_TextField_IsMultiline

// @f4 0x142295780
namespace ns_Scaleform_GFx_TextFieldDef_IsMultiline {
struct UnkObject {
    uint8_t unk00[0x80];
    uint16_t flags;
};

uint32_t Scaleform_GFx_TextFieldDef_IsMultiline(const UnkObject* obj)
{
    return (obj->flags >> 1) & 1;
}
}   // namespace ns_Scaleform_GFx_TextFieldDef_IsMultiline

// @f4 0x142295790
namespace ns_Scaleform_GFx_TextField_IsNeedUpdateLayoutFlag {
struct Object;

struct Object
{
    uint8_t pad0[0xfe];
    unsigned short mfe; // +0xfe
};


int Scaleform_GFx_TextField_IsNeedUpdateLayoutFlag(Object* apArg1)
{
    return apArg1->mfe & 1;
}
}   // namespace ns_Scaleform_GFx_TextField_IsNeedUpdateLayoutFlag

// @f4 0x1422957a0
namespace ns_Scaleform_GFx_TextField_IsNoAutoSelection {
struct UnkObject {
    uint8_t unk000[0xfc];
    uint32_t flags;
};

uint32_t Scaleform_GFx_TextField_IsNoAutoSelection(UnkObject* obj)
{
    return (obj->flags >> 10) & 1;
}
}   // namespace ns_Scaleform_GFx_TextField_IsNoAutoSelection

// @f4 0x1422957b0
namespace ns_Scaleform_GFx_TextField_IsNoTranslate {
struct UnkObject {
    uint8_t unk00[0xfc];
    uint32_t flags;
};

bool Scaleform_GFx_TextField_IsNoTranslate(UnkObject* obj)
{
    return (obj->flags >> 3) & 1;
}
}   // namespace ns_Scaleform_GFx_TextField_IsNoTranslate

// @f4 0x1422957c0
namespace ns_Scaleform_GFx_TextField_IsOriginalHtml {
struct UnkObject {
    uint8_t unk00[0xfc];
    uint32_t flags;
};

uint32_t Scaleform_GFx_TextField_IsOriginalHtml(UnkObject* obj)
{
    return (obj->flags >> 12) & 1;
}
}   // namespace ns_Scaleform_GFx_TextField_IsOriginalHtml

// @f4 0x1422957d0
namespace ns_Scaleform_GFx_Text_EditorKit_IsOverwriteMode {
struct UnkObject {
    uint8_t unk00[0xa0];
    uint16_t flags;
};

uint32_t Scaleform_GFx_Text_EditorKit_IsOverwriteMode(const UnkObject* obj)
{
    return (obj->flags >> 7) & 1;
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_IsOverwriteMode

// @f4 0x1422957e0
namespace ns_Scaleform_GFx_TextField_IsOverwriteMode {
struct Inner {
    uint8_t unk00[0xa0];
    uint16_t flags;
};

struct Middle {
    uint8_t unk00[0xd8];
    Inner* inner;
};

struct Outer {
    uint8_t unk00[0xe0];
    Middle* middle;
};

bool Scaleform_GFx_TextField_IsOverwriteMode(Outer* outer)
{
    Inner* inner = outer->middle->inner;
    if (inner)
        return ((inner->flags >> 7) & 1) != 0;
    return false;
}
}   // namespace ns_Scaleform_GFx_TextField_IsOverwriteMode

// @f4 0x142295810
namespace ns_Scaleform_GFx_TextField_IsPassword {
struct UnkObject {
    uint8_t unk000[0xfc];
    uint32_t unkFC;
};

bool Scaleform_GFx_TextField_IsPassword(UnkObject* obj)
{
    return (obj->unkFC >> 2) & 1;
}
}   // namespace ns_Scaleform_GFx_TextField_IsPassword

// @f4 0x142295820
namespace ns_Scaleform_GFx_TextFieldDef_IsPassword {
struct UnkObject {
    uint8_t unk00[0x80];
    uint16_t flags;
};

uint32_t Scaleform_GFx_TextFieldDef_IsPassword(const UnkObject* obj)
{
    return (obj->flags >> 2) & 1;
}
}   // namespace ns_Scaleform_GFx_TextFieldDef_IsPassword

// @f4 0x142295830
namespace ns_Scaleform_GFx_TextField_IsReadOnly {
namespace Scaleform {
namespace Render {
class TextLayout {
public:
    class Builder;
};

namespace Text {
class EditorKitBase {
public:
    virtual ~EditorKitBase();
    virtual void AddDrawCursorInfo(TextLayout::Builder&);
    virtual bool IsReadOnly() const;
};

class DocView {
public:
    const EditorKitBase* GetEditorKit() const
    {
        return *reinterpret_cast<EditorKitBase* const*>(reinterpret_cast<const char*>(this) + 0xd8);
    }
};
}
}

namespace GFx {
class TextFieldDef {
    struct CharacterFlags {
        unsigned char : 3;
        bool ReadOnly : 1;
    };

public:
    bool IsReadOnly() const
    {
        const CharacterFlags& flags =
            *reinterpret_cast<const CharacterFlags*>(reinterpret_cast<const char*>(this) + 0x80);
        return flags.ReadOnly;
    }
};

class TextField {
    const TextFieldDef* GetTextFieldDef() const
    {
        return *reinterpret_cast<TextFieldDef* const*>(reinterpret_cast<const char*>(this) + 0xd8);
    }

    const Render::Text::DocView* GetDocView() const
    {
        return *reinterpret_cast<Render::Text::DocView* const*>(
            reinterpret_cast<const char*>(this) + 0xe0);
    }

public:
    bool IsReadOnly() const;
};

// src: PC_PDB_2019 0x142295830
bool TextField::IsReadOnly() const
{
    if (const Render::Text::EditorKitBase* editor = GetDocView()->GetEditorKit())
        return editor->IsReadOnly();
    return GetTextFieldDef()->IsReadOnly();
}
}
}
}   // namespace ns_Scaleform_GFx_TextField_IsReadOnly

// @f4 0x142295870
namespace ns_Scaleform_GFx_TextFieldDef_IsReadOnly {
struct UnkObject {
    uint8_t unk00[0x80];
    uint16_t unk80;
};

uint32_t Scaleform_GFx_TextFieldDef_IsReadOnly(const UnkObject* obj)
{
    return (obj->unk80 >> 3) & 1;
}
}   // namespace ns_Scaleform_GFx_TextFieldDef_IsReadOnly

// @f4 0x142295880
namespace ns_Scaleform_GFx_TextField_SetTextValue_TranslateInfo_IsResultHtml {
// src: PC_PDB_2019 0x142295880

// The translation record the text field fills in; only the flags byte this accessor reads is
// declared here.

class TranslateInfo
{
public:
    bool IsResultHtml() const;

    unsigned char m_unk000[0x18];  // 0x00
    unsigned char m_flags;         // 0x18: bit 1 records that the result is HTML
};

bool TranslateInfo::IsResultHtml() const
{
    return (m_flags >> 1) & 1;
}
}   // namespace ns_Scaleform_GFx_TextField_SetTextValue_TranslateInfo_IsResultHtml

// @f4 0x142295890
namespace ns_Scaleform_GFx_Text_EditorKit_IsSelectable {
struct UnkObject {
    uint8_t unk00[0xa0];
    uint16_t unkA0;
};

uint32_t Scaleform_GFx_Text_EditorKit_IsSelectable(const UnkObject* obj)
{
    return (obj->unkA0 >> 1) & 1;
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_IsSelectable

// @f4 0x1422958a0
namespace ns_Scaleform_GFx_TextField_IsSelectable {
struct TextFieldData
{
    uint8_t unknown000[0xa0];
    uint8_t unknown0a0Bit0 : 1;
    uint8_t unknown0a0Bit1 : 1;
    uint8_t unknown0a0Bits2to7 : 6;
};

struct DisplayObject
{
    uint8_t unknown000[0x80];
    uint8_t unknown080Bits0to4 : 5;
    uint8_t unknown080Bit5 : 1;
    uint8_t unknown080Bits6to7 : 2;
    uint8_t unknown081[0x57];
    TextFieldData* textFieldData;
};

class ScaleformGFxTextField
{
public:
    bool Scaleform_GFx_TextField_IsSelectable() const;

    uint8_t unknown000[0xd8];
    DisplayObject* unknown0d8;
    DisplayObject* unknown0e0;
};

bool ScaleformGFxTextField::Scaleform_GFx_TextField_IsSelectable() const
{
    DisplayObject* object = unknown0e0;
    TextFieldData* data = object->textFieldData;
    if (data != nullptr)
    {
        return data->unknown0a0Bit1;
    }
    DisplayObject* fallback = unknown0d8;
    return fallback->unknown080Bit5;
}
}   // namespace ns_Scaleform_GFx_TextField_IsSelectable

// @f4 0x1422958e0
namespace ns_Scaleform_GFx_TextFieldDef_IsSelectable {
struct UnkObject {
    uint8_t unk00[0x80];
    uint16_t flags;
};

uint32_t Scaleform_GFx_TextFieldDef_IsSelectable(const UnkObject* obj)
{
    return (obj->flags >> 5) & 1;
}
}   // namespace ns_Scaleform_GFx_TextFieldDef_IsSelectable

// @f4 0x1422958f0
namespace ns_Scaleform_GFx_InteractiveObject_IsTabEnabledFlagFalse {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx {

class InteractiveObject
{
public:
    bool IsTabEnabledFlagFalse() const;

    uint8_t unknown000[0xb8];
    unsigned long Flags;
};

bool InteractiveObject::IsTabEnabledFlagFalse() const
{
    unsigned long value = Flags & 0x60;
    if (value == 0 || value == 0x60)
        return false;
    return true;
}

} }
}   // namespace ns_Scaleform_GFx_InteractiveObject_IsTabEnabledFlagFalse

// @f4 0x142295910
namespace ns_Scaleform_GFx_TextField_IsTabable {
// src: PDB 1.10.155
struct TextFieldDef
{
    char reserved00[0x80];
    unsigned short Flags; // Flags_WasStatic is bit 12
};

// src: PDB 1.10.155
struct DocView
{
    char reserved00[0xd8];
    void* pEditorKit;
};

// src: PDB 1.10.155
struct TextField
{
    void** vtable;                 // 0x00
    char reserved08[0x65];
    unsigned char AvmObjOffset;    // 0x6d
    char reserved6e[0x4a];
    unsigned int Flags;            // 0xb8
    char reservedbc[0x1c];
    TextFieldDef* pDef;            // 0xd8
    DocView* pDocument;            // 0xe0
};

struct Matrix3x4
{
    void** vtable;
};

typedef bool (*BoolCall)(const void*);
typedef Matrix3x4* (*GetMatrixCall)(const void*);
typedef bool (*MatrixBoolCall)(Matrix3x4*);

inline bool IsTabEnabledFlagFalse(const TextField* self)
{
    unsigned int flags = self->Flags & 0x60;
    return flags != 0 && flags != 0x60;
}

// src: PC_PDB_2019 0x142295910
bool Scaleform_GFx_TextField_IsTabable(const TextField* self)
{
    if (((unsigned char)(self->pDef->Flags >> 12) & 1) == 0 &&
        ((BoolCall)self->vtable[0x1d8 / 8])(self))
    {
        void* editorKit = self->pDocument->pEditorKit;
        bool readOnly;
        if (editorKit != nullptr)
            readOnly = ((BoolCall)(*(void***)editorKit)[2])(editorKit);
        else
            readOnly = ((unsigned char)(self->pDef->Flags >> 3) & 1) != 0;

        if (!readOnly)
        {
            unsigned int flags = self->Flags & 0x60;
            if (flags == 0)
            {
                unsigned char offset = self->AvmObjOffset;
                if (offset != 0)
                {
                    unsigned __int64 index = offset;
                    void** subVtable = *(void***)((char*)self + index * 4u);
                    Matrix3x4* matrix = ((GetMatrixCall)subVtable[4])((char*)self + index * 4u);
                    return ((MatrixBoolCall)matrix->vtable[0xa8 / 8])(matrix);
                }
            }
            return !IsTabEnabledFlagFalse(self);
        }
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_TextField_IsTabable

// @f4 0x142295a00
namespace ns_Scaleform_GFx_TextField_IsUrlTheSame {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp, TextField::IsUrlTheSame
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Range.h, Range / RangeData / RangeDataArray
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.h, TextField::CSSHolderBase
// src: PC_PDB_2019 0x142295a00

namespace Scaleform {

typedef size_t UPInt;
typedef long long SPInt;

class Range
{
public:
    SPInt Index;
    UPInt Length;
    SPInt LastIndex() const { return Index + Length - 1; }
    SPInt FirstIndex() const { return Index; }
    bool Intersects(const Range& r) const { return (r.LastIndex() >= FirstIndex()) && (LastIndex() >= r.FirstIndex()); }
};

template<class T>
class RangeData : public Range
{
public:
    T Data;
};

template<class T>
class ArrayStub
{
public:
    T* pData;
    UPInt Size;
    UPInt Capacity;
    UPInt GetSize() const { return Size; }
};

template<class T>
class RangeDataArray
{
public:
    ArrayStub<RangeData<T> > Ranges;
    UPInt Count() const { return Ranges.GetSize(); }
    RangeData<T>& operator[](UPInt position) { return Ranges.pData[position]; }
    const RangeData<T>& operator[](UPInt position) const { return Ranges.pData[position]; }
};

namespace GFx {

class TextField
{
public:
    struct UrlZone
    {
        void* SavedFmt;
        unsigned HitCount;
        unsigned OverCount;
    };
    struct CSSHolderBase
    {
        virtual ~CSSHolderBase() {}
        RangeDataArray<UrlZone> UrlZones;
        struct MouseStateType
        {
            unsigned UrlZoneIndex;
            bool OverBit;
            bool HitBit;
        } MouseState[1];
    };

    bool IsUrlTheSame(unsigned mouseIndex, const Scaleform::Range& urlRange);

private:
    char pad[0x108];
    CSSHolderBase* pCSSData;
};

bool TextField::IsUrlTheSame(unsigned mouseIndex, const Scaleform::Range& urlRange)
{
    bool rv = true;
    if (pCSSData)
    {
        for (unsigned i = 0, zonesNum = (unsigned)pCSSData->UrlZones.Count(); i < zonesNum; ++i)
        {
            if (pCSSData->UrlZones[i].Intersects(urlRange))
            {
                if (pCSSData->MouseState[mouseIndex].UrlZoneIndex != i + 1)
                {
                    rv = false;
                    break;
                }
            }
        }
    }
    return rv;
}

} // GFx
} // Scaleform
}   // namespace ns_Scaleform_GFx_TextField_IsUrlTheSame

// @f4 0x142295c60
namespace ns_Scaleform_GFx_Translator_NeedStripNewLines {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {

class Translator {
public:
    virtual void unknown000() const;
    virtual uint32_t unknown008() const;

    bool NeedStripNewLines() const;
};

bool Translator::NeedStripNewLines() const
{
    return (unknown008() >> 1) & 1;
}

}
}
}   // namespace ns_Scaleform_GFx_Translator_NeedStripNewLines

// @f4 0x142295c80
namespace ns_Scaleform_GFx_TextField_NotifyChanged {
struct Outer;

struct ResultObj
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
};

struct ChildObj
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual ResultObj* unk20() = 0;
};

struct Object
{
    uint32_t slots[0x1b];
    uint8_t unk6c;
    uint8_t selector;
};
void* Scaleform_GFx_DisplayObjectBase_GetRenderNode(Outer*);
extern void* Scaleform_Render_TreeText_NotifyLayoutChanged(void* value);

void* Scaleform_GFx_TextField_NotifyChanged(Object* object)
{
    uint8_t selector = object->selector;
    if (selector != 0)
    {
        ChildObj* child = reinterpret_cast<ChildObj*>(&object->slots[selector]);
        ResultObj* result = child->unk20();
        result->unkc0();
    }
    return Scaleform_Render_TreeText_NotifyLayoutChanged(Scaleform_GFx_DisplayObjectBase_GetRenderNode((Outer*)object));
}
}   // namespace ns_Scaleform_GFx_TextField_NotifyChanged

// @f4 0x142295cc0
namespace ns_Scaleform_GFx_TextField_OnCharEvent {
// src: PC_PDB_2019 0x142295cc0
//
// TextField::OnCharEvent feeds a character to the text field when it has the focus. A static
// field ignores characters; a field without an editor kit, or a read-only one that cannot be
// selected, does not take them either. The character is handed to the script object first and
// reaches the editor kit only if that object accepts it.

namespace Scaleform
{
namespace GFx
{

class MovieImpl
{
};

// The object that owns the movie; only the movie pointer this unit reaches is described.
class MovieContext
{
public:
    unsigned char m_reserved[0x10];  // 0x00
    MovieImpl* pMovieImpl;           // 0x10
};

// Reference-counted pointer to an engine object.
template <class T>
class Ptr
{
public:
    T* pObject;  // 0x00

    T* operator->() const
    {
        return pObject;
    }
};

class TextFieldDef
{
public:
    unsigned char m_reserved[0x80];  // 0x00
    unsigned short m_flags;          // 0x80

    bool WasStatic() const
    {
        return ((m_flags >> 12) & 1) != 0;
    }
};

namespace Text
{
class EditorKit;
}

namespace Render
{
namespace Text
{
class DocView
{
public:
    unsigned char m_reserved[0xd8];       // 0x00
    GFx::Text::EditorKit* pEditorKit;     // 0xd8

    bool HasEditorKit() const
    {
        return pEditorKit != 0;
    }
};
}  // namespace Text
}  // namespace Render

namespace AS3
{
class AvmTextField;
class AvmObject;

class AvmObject
{
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual AvmTextField* GetAvmTextField();
};

class AvmTextField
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
    virtual bool OnCharEvent(unsigned short wcharCode, unsigned int controllerIdx);
};
}  // namespace AS3

namespace Text
{
class EditorKit
{
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual bool IsReadOnly();
    virtual void Unused03();

    bool OnChar(unsigned long wcharCode);
};
}  // namespace Text

class InteractiveObject
{
public:
    virtual void Unused00();

    unsigned char m_displayObject[0x18];             // 0x08
    MovieContext* m_pMovieContext;                   // 0x20
    unsigned char m_displayObjectRest[0x6d - 0x28];  // 0x28
    unsigned char m_avmSlot;                         // 0x6d
    unsigned char m_padding[0xd8 - 0x6e];            // 0x6e
};

class TextField : public InteractiveObject
{
public:
    virtual bool OnCharEvent(unsigned long wcharCode, unsigned int controllerIdx);

    bool IsSelectable() const;

    Ptr<TextFieldDef> pDef;           // 0xd8
    Ptr<Render::Text::DocView> pDocument;  // 0xe0
    unsigned char m_reserved0[0x128 - 0xe8];  // 0xe8
    unsigned int FocusedControllerIdx;        // 0x128

    MovieImpl* GetMovieImpl() const
    {
        return m_pMovieContext->pMovieImpl;
    }

    Text::EditorKit* GetEditorKit() const
    {
        return pDocument->pEditorKit;
    }

    AS3::AvmObject* GetAvmObject() const
    {
        unsigned int* const pSlot = reinterpret_cast<unsigned int*>(const_cast<TextField*>(this)) + m_avmSlot;
        return reinterpret_cast<AS3::AvmObject*>(pSlot);
    }
};

bool TextField::OnCharEvent(unsigned long wcharCode, unsigned int controllerIdx)
{
    if (pDef->WasStatic())
        return false;

    // cursor positioning is available for selectable readonly text fields
    MovieImpl* proot = GetMovieImpl();
    if (!proot || !pDocument->HasEditorKit() ||
        (GetEditorKit()->IsReadOnly() && !IsSelectable()))
        return true;

    if (FocusedControllerIdx != controllerIdx)
        return true;

    AS3::AvmTextField* pavmTextField = GetAvmObject()->GetAvmTextField();
    if (pavmTextField->OnCharEvent((unsigned short)wcharCode, controllerIdx))
        GetEditorKit()->OnChar(wcharCode);

    return true;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_TextField_OnCharEvent

// @f4 0x142295e90
namespace ns_Scaleform_GFx_TextField_OnEventUnload {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern void Scaleform_RefCountImpl_Release(uint64_t);
extern uint64_t Scaleform_GFx_DisplayObjectBase_GetRenderNode(uint64_t);
extern void Scaleform_GFx_InteractiveObject_OnEventUnload(uint64_t);
extern void Scaleform_Render_TreeText_NotifyLayoutChanged(uint64_t);

void Scaleform_GFx_TextField_OnEventUnload(int64_t argument1)
{
  int64_t value1;
  uint64_t value2;

  *(uint16_t *)(argument1 + 0x6a) = *(uint16_t *)(argument1 + 0x6a) | 0x1000;
  value1 = *(int64_t *)(*(int64_t *)(argument1 + 0x20) + 0x10);
  if (value1 != 0) {
    value1 = ((Callback2R)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x18)))((uint64_t)(value1 + 0x10), (uint64_t)(0x1b));
    if (value1 != 0) {
      Scaleform_RefCountImpl_Release((uint64_t)(value1));
    }
  }
  value2 = Scaleform_GFx_DisplayObjectBase_GetRenderNode((uint64_t)(argument1));
  Scaleform_Render_TreeText_NotifyLayoutChanged((uint64_t)(value2));
  Scaleform_GFx_InteractiveObject_OnEventUnload((uint64_t)(argument1));
  return;
}
}   // namespace ns_Scaleform_GFx_TextField_OnEventUnload

// @f4 0x142296280
namespace ns_Scaleform_GFx_TextField_OnKeyEvent {
// src: PC_PDB_2019 0x142296280 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, member States)
    class KeyModifiers
    {
    public:
        enum
        {
            Initialized_Bit = 0x80
        };

        KeyModifiers() : States(0) {}
        KeyModifiers(unsigned char st) : States((unsigned char)(st | Initialized_Bit)) {}

        unsigned char States;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (flag helper of the library)
        template <unsigned bitPos>
        inline bool G_IsFlagSet(unsigned long value)
        {
            return ((value >> bitPos) & 1) != 0;
        }

        // src: PDB 1.10.155 (class, members Id, KeyCode, KeyboardIndex, KeysState)
        class EventId
        {
        public:
            enum IdCode
            {
                Event_KeyDown = 0x000040,
                Event_KeyUp = 0x000080
            };

            unsigned long Id;
            unsigned char unknown004[4];
            unsigned long KeyCode;
            unsigned char unknown00c[4];
            unsigned char RollOverCnt;
            char KeyboardIndex;
            KeyModifiers KeysState;
        };

        class InteractiveObject;

        // src: PDB 1.10.155 (class, member IsFocused)
        class FocusGroupDescr
        {
        public:
            bool IsFocused(const InteractiveObject* ch) const;

            unsigned char unknown000[0x60];
        };

        // src: PDB 1.10.155 (class, members FocusGroups, FocusGroupIndexes)
        class MovieImpl
        {
        public:
            unsigned GetFocusGroupIndex(unsigned controllerIdx) const { return FocusGroupIndexes[controllerIdx]; }

            const FocusGroupDescr& GetFocusGroup(unsigned controllerIdx) const
            {
                return FocusGroups[FocusGroupIndexes[controllerIdx]];
            }

            bool IsFocused(const InteractiveObject* ch, unsigned controllerIdx) const
            {
                return GetFocusGroup(controllerIdx).IsFocused(ch);
            }

            unsigned char unknown000[0x2950];
            FocusGroupDescr FocusGroups[16];
            unsigned char unknown2f50[4];
            unsigned char FocusGroupIndexes[1];
        };

        // src: PDB 1.10.155 (class, member pMovieImpl)
        class ASMovieRootBase
        {
        public:
            unsigned char unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        // src: PDB 1.10.155 (class, the script object of a text field; OnKeyEvent is its 19th virtual, earlier slots are the object's own)
        class AvmTextFieldBase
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
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual bool OnKeyEvent(const EventId& id, int* pkeyMask);
        };

        // src: PDB 1.10.155 (class, the script object interface; ToAvmTextFieldBase is its fifth virtual)
        class AvmDisplayObjBase
        {
        public:
            virtual void unknown000();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual AvmTextFieldBase* ToAvmTextFieldBase();
        };

        // src: PDB 1.10.155 (class, base members of the display object)
        class DisplayObjectBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pASRoot->pMovieImpl; }
            bool HasAvmObject() const { return AvmObjOffset != 0; }
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned*>(this) + AvmObjOffset);
            }

            virtual void unknown000();

            unsigned char unknown008[0x18];
            ASMovieRootBase* pASRoot;
            unsigned char unknown028[0x6d - 0x28];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (class, base of the text field; key mask of the interactive object)
        class InteractiveObject : public DisplayObjectBase
        {
        public:
            enum
            {
                KeyMask_FocusedItemHandledMask = 0xFFFF
            };

            unsigned char unknown070[0xd8 - 0x70];
        };

        // src: PDB 1.10.155 (class, member Flags)
        class TextFieldDef
        {
        public:
            enum
            {
                Flags_WasStaticBit = 12
            };

            bool WasStatic() const { return G_IsFlagSet<Flags_WasStaticBit>(Flags); }

            unsigned char unknown000[0x80];
            unsigned short Flags;
        };

        namespace Text
        {
            // src: PDB 1.10.155 (class, members Flags, OnKeyDown, OnKeyUp)
            class EditorKit
            {
            public:
                enum
                {
                    Flags_OverwriteMode = 0x80
                };

                bool OnKeyDown(int keyCode, const KeyModifiers& mods);
                bool OnKeyUp(int keyCode, const KeyModifiers& mods);
                bool IsOverwriteMode() const { return (Flags & Flags_OverwriteMode) != 0; }

                unsigned char unknown000[0xa0];
                unsigned short Flags;
            };

            // src: PDB 1.10.155 (class, member pEditorKit)
            class DocView
            {
            public:
                bool HasEditorKit() const { return pEditorKit != 0; }

                unsigned char unknown000[0xd8];
                EditorKit* pEditorKit;
            };
        }

        // src: PDB 1.10.155 (class, base InteractiveObject, members pDef, pDocument)
        class TextField : public InteractiveObject
        {
        public:
            enum
            {
                Key_Insert = 0x2d
            };

            virtual bool OnKeyEvent(const EventId& id, int* pkeyMask);
            bool IsReadOnly() const;
            bool IsSelectable() const;
            void SetOverwriteMode(bool overwMode);

            bool IsOverwriteMode() const
            {
                if (pDocument->HasEditorKit())
                    return pDocument->pEditorKit->IsOverwriteMode();
                return false;
            }

            AvmTextFieldBase* GetAvmTextField() { return GetAvmObjImpl()->ToAvmTextFieldBase(); }
            Text::EditorKit* GetEditorKit() const { return pDocument->pEditorKit; }

            TextFieldDef* pDef;
            Text::DocView* pDocument;
        };

        bool TextField::OnKeyEvent(const EventId& id, int* pkeyMask)
        {
            if (pDef->WasStatic())
                return false;

            MovieImpl* proot = GetMovieImpl();
            unsigned focusGroup = proot->GetFocusGroupIndex(id.KeyboardIndex);
            if (!((*pkeyMask) & ((1 << focusGroup) & InteractiveObject::KeyMask_FocusedItemHandledMask)))
            {
                if (proot && proot->IsFocused(this, id.KeyboardIndex))
                {
                    if (HasAvmObject())
                        GetAvmTextField()->OnKeyEvent(id, pkeyMask);
                    if (pDocument->HasEditorKit() && (!IsReadOnly() || IsSelectable()))
                    {
                        if (id.Id == EventId::Event_KeyDown)
                        {
                            GetEditorKit()->OnKeyDown((int)id.KeyCode, id.KeysState.States);

                            if (id.KeyCode == Key_Insert)
                            {
                                SetOverwriteMode(!IsOverwriteMode());
                            }
                        }
                        else if (id.Id == EventId::Event_KeyUp)
                        {
                            GetEditorKit()->OnKeyUp((int)id.KeyCode, id.KeysState.States);
                        }
                    }
                    (*pkeyMask) |= ((1 << focusGroup) & InteractiveObject::KeyMask_FocusedItemHandledMask);
                    return true;
                }
            }
            return false;
        }
    }
}
}   // namespace ns_Scaleform_GFx_TextField_OnKeyEvent

// @f4 0x142296450
namespace ns_Scaleform_GFx_TextField_OnLosingKeyboardFocus {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_TextField_OnLosingKeyboardFocus()
{
    return true;
}
}   // namespace ns_Scaleform_GFx_TextField_OnLosingKeyboardFocus

// @f4 0x142296460
namespace ns_Scaleform_GFx_TextField_OnMouseEvent {
struct EventId;

struct TextFieldDef
{
    uint8_t pad00[0x80];
    uint16_t flags;
};

struct AvmInteractiveObjBase
{
    virtual ~AvmInteractiveObjBase();
    virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50(); virtual void vf58();
    virtual void vf60(); virtual void vf68(); virtual void vf70(); virtual void vf78();
    virtual void vf80(); virtual void vf88(); virtual void vf90(); virtual void vf98();
    virtual void vfA0(); virtual void vfA8(); virtual void vfB0(); virtual void vfB8();
    virtual void vfC0(); virtual void vfC8();
    virtual bool OnMouseEvent(const EventId& event);
};

struct AvmDisplayObjBase
{
    virtual ~AvmDisplayObjBase();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
};

namespace Scaleform {
namespace GFx {

struct TextField
{
    virtual ~TextField();
    virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0a0(); virtual void vf0a8(); virtual void vf0b0(); virtual void vf0b8();
    virtual void vf0c0(); virtual void vf0c8(); virtual void vf0d0(); virtual void vf0d8();
    virtual void vf0e0(); virtual void vf0e8(); virtual void vf0f0(); virtual void vf0f8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1a0(); virtual void vf1a8(); virtual void vf1b0(); virtual void vf1b8();
    virtual void vf1c0(); virtual void vf1c8(); virtual void vf1d0(); virtual void vf1d8();
    virtual void vf1e0(); virtual void vf1e8(); virtual void vf1f0(); virtual void vf1f8();
    virtual void vf200(); virtual void vf208(); virtual void vf210(); virtual void vf218();
    virtual void vf220(); virtual void vf228(); virtual void vf230(); virtual void vf238();
    virtual void vf240(); virtual void vf248(); virtual void vf250(); virtual void vf258();
    virtual void vf260(); virtual void vf268(); virtual void vf270(); virtual void vf278();
    virtual void vf280(); virtual void vf288(); virtual void vf290(); virtual void vf298();
    virtual void vf2a0(); virtual void vf2a8(); virtual void vf2b0(); virtual void vf2b8();
    virtual void vf2c0(); virtual void vf2c8(); virtual void vf2d0(); virtual void vf2d8();
    virtual void vf2e0(); virtual void vf2e8(); virtual void vf2f0(); virtual void vf2f8();
    virtual void vf300(); virtual void vf308(); virtual void vf310();
    virtual void NotifyChanged();

    uint8_t pad08[0x65];
    uint8_t avmObjOffset;
    uint8_t pad6E[0x6A];
    TextFieldDef* pDef;

    // src: PC_PDB_2019 0x142296460
    bool OnMouseEvent(const EventId& event);
};

bool TextField::OnMouseEvent(const EventId& event)
{
    if ((static_cast<uint8_t>(pDef->flags >> 12) & 1) != 0)
    {
        return false;
    }

    NotifyChanged();

    if (avmObjOffset != 0)
    {
        AvmDisplayObjBase* avm = reinterpret_cast<AvmDisplayObjBase*>(
            reinterpret_cast<uint32_t*>(this) + avmObjOffset);
        return avm->ToAvmInteractiveObjBase()->OnMouseEvent(event);
    }
    return false;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_TextField_OnMouseEvent

// @f4 0x1422964d0
namespace ns_Scaleform_GFx_TextField_OnMouseWheelEvent {
struct Outer;

struct Object
{
    char unk00[0xE0];
    void* buffer;
    uint32_t unkE8;
    char unkEC[0x10];
    uint32_t flags;
};

uint32_t Scaleform_Render_Text_DocView_GetVScrollOffset(void* buffer);
uint32_t Scaleform_Render_Text_DocView_GetMaxVScroll(void* buffer);
void Scaleform_Render_Text_DocView_SetVScrollOffset(void* buffer, uint32_t count);
void* Scaleform_GFx_DisplayObjectBase_GetRenderNode(Outer*);
void* Scaleform_Render_TreeText_NotifyLayoutChanged(void*);

bool Scaleform_GFx_TextField_OnMouseWheelEvent(Object* object, uint32_t amount)
{
    if (((uint8_t)(object->flags >> 7) & 1) != 0)
    {
        uint32_t available = Scaleform_Render_Text_DocView_GetVScrollOffset(object->buffer);
        uint32_t remaining = available - amount;
        if ((int32_t)remaining < 0)
            remaining = 0;

        uint32_t capacity = Scaleform_Render_Text_DocView_GetMaxVScroll(object->buffer);
        if ((int32_t)remaining > (int32_t)capacity)
            remaining = Scaleform_Render_Text_DocView_GetMaxVScroll(object->buffer);

        Scaleform_Render_Text_DocView_SetVScrollOffset(object->buffer, remaining);
        Scaleform_Render_TreeText_NotifyLayoutChanged(Scaleform_GFx_DisplayObjectBase_GetRenderNode((Outer*)object));
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_TextField_OnMouseWheelEvent

// @f4 0x142296570
namespace ns_Scaleform_GFx_TextField_TextDocumentListener_OnScroll {
struct Result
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
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
};

struct Object
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Result* unk20();
};

void Scaleform_GFx_TextField_TextDocumentListener_OnScroll(uint8_t* base)
{
    uint8_t count = base[-0xc3];
    if (count == 0)
        return;

    uint8_t* objAddr = (uint8_t*)((uint32_t*)base + count);
    objAddr += -0x130;
    Object* obj = (Object*)objAddr;
    Result* result = obj->unk20();
    result->unke0();
}
}   // namespace ns_Scaleform_GFx_TextField_TextDocumentListener_OnScroll

// @f4 0x1422965b0
namespace ns_Scaleform_GFx_TextField_PointTestLocal {
// src: PC_PDB_2019 0x1422965b0
namespace Scaleform {
namespace Render {
template <class T> class Point { public: T x, y; };
template <class T> class Rect
{
public:
    T x1, y1, x2, y2;
    bool Contains(const Point<T>& pt) const
    {
        return (pt.x <= x2) && (pt.x >= x1) && (pt.y <= y2) && (pt.y >= y1);
    }
};
namespace Text {
class DocView
{
public:
    const Rect<float>& GetViewRect();
};
}
}
namespace GFx {

class TextField
{
public:
    struct VTable
    {
        void* slots[59];
        bool (*Slot59)(const TextField* self); // vtable +0x1d8
    };
    VTable* vtbl;
    char pad08[0xb0];
    unsigned int Flags; // +0xb8
    char padbc[0x24];
    Render::Text::DocView* pDocument; // +0xe0

    bool IsFlag11() const { return (Flags >> 11) & 1; }
    bool PointTestLocal(const Render::Point<float>& pt, unsigned char hitTestMask) const;
};

bool TextField::PointTestLocal(const Render::Point<float>& pt, unsigned char hitTestMask) const
{
    if (IsFlag11())
        return false;
    if ((hitTestMask & 2) && !vtbl->Slot59(this))
        return false;
    return pDocument->GetViewRect().Contains(pt);
}

}
}
}   // namespace ns_Scaleform_GFx_TextField_PointTestLocal

// @f4 0x142297410
namespace ns_Scaleform_ArrayData_PushBack_Scaleform_Render_Point_float {
namespace Scaleform
{
namespace Render
{
template <typename T>
class Point
{
public:
    T x;
    T y;

    Point(T x, T y) : x(x), y(y) {}
};
} // namespace Render

template <class T, int SID>
struct AllocatorLH
{
};

struct ArrayDefaultPolicy
{
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    size_t Size;
    size_t Capacity;

    void Reserve(const void* pheapAddr, size_t newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Capacity >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Capacity)
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    void PushBack(const T& val);
};
} // namespace Scaleform

// src: PC_PDB_2019 0x142297410
void Scaleform::ArrayData<Scaleform::Render::Point<float>, Scaleform::AllocatorLH<Scaleform::Render::Point<float>, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::Render::Point<float> const& val)
{
    this->ResizeNoConstruct(this, this->Size + 1);
    new (this->Data + this->Size - 1) Scaleform::Render::Point<float>(val.x, val.y);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Scaleform_Render_Point_float

// @f4 0x1422974a0
namespace ns_Scaleform_GFx_TextField_ReleaseCompositionString {
struct Outer_142297c60;

struct Inner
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
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkD8;
};

struct Object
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
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    Inner* unkE0;
};

void Scaleform_GFx_Text_EditorKit_ReleaseCompositionString(void* ptr);
void* Scaleform_GFx_DisplayObjectBase_GetRenderNode(Outer_142297c60*);
void* Scaleform_Render_TreeText_NotifyLayoutChanged(void*);

void Scaleform_GFx_TextField_ReleaseCompositionString(Object* obj)
{
    Inner* inner = obj->unkE0;
    void* ptr = inner->unkD8;
    if (ptr != 0) {
        Scaleform_GFx_Text_EditorKit_ReleaseCompositionString(ptr);
        void* result = Scaleform_GFx_DisplayObjectBase_GetRenderNode((Outer_142297c60*)obj);
        Scaleform_Render_TreeText_NotifyLayoutChanged(result);
    }
}
}   // namespace ns_Scaleform_GFx_TextField_ReleaseCompositionString

// @f4 0x142297520
namespace ns_Scaleform_ArrayBase_RemoveAt_GFx_TextField {
// src: PC_PDB_2019 0x142297520
//
// Scaleform::ArrayBase<...>::RemoveAt. It releases the reference-counted zone of
// the entry, slides the entries above it down by one and shrinks the array; an
// array that holds that single entry is handed back to the resizer instead.

namespace Scaleform
{
	class RefCountNTSImpl
	{
	public:
		void Release() const;
	};

	// One CSS url zone entry: the byte range it covers, the zone it belongs to and
	// a second reference-counted pointer.
	struct UrlZone
	{
		const char*      m_pStart;   // +0x00
		const char*      m_pEnd;     // +0x08
		RefCountNTSImpl* m_pZone;    // +0x10
		void*            m_pOwner;   // +0x18
	};

	template <typename T>
	class ArrayData
	{
	public:
		T*      m_pData;      // +0x00
		size_t  m_size;       // +0x08
		size_t  m_capacity;   // +0x10
	};

	template <typename T>
	class ArrayBase
	{
	public:
		void RemoveAt(size_t index);

		ArrayData<T> Data;    // +0x00
	};
}

// The array resizer, reached through the address its original code lives at.
void Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_TextField(void* a_self, const void* a_pData, size_t a_newSize);

// The block move the array uses to close the gap.
void memmove_2(void* a_dest, const void* a_src, size_t a_size);

template <typename T>
void Scaleform::ArrayBase<T>::RemoveAt(size_t index)
{
	if (Data.m_size == 1)
	{
		Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_TextField(this, this, 0);
		return;
	}

	if (Data.m_pData[index].m_pZone)
		Data.m_pData[index].m_pZone->Release();
	memmove_2(&Data.m_pData[index], &Data.m_pData[index + 1],
		(Data.m_size - index - 1) * sizeof(T));
	--Data.m_size;
}

// The url-zone array the text field keeps; its RemoveAt is the definition above.
template class Scaleform::ArrayBase<Scaleform::UrlZone>;
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_GFx_TextField

// @f4 0x1422975a0
namespace ns_Scaleform_GFx_TextField_RemoveIdImageDescAssoc {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x120];
    void* m120; // +0x120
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
void Scaleform_String_ctor_char(void*);
void Scaleform_HashSetBase_RemoveAlt_Scaleform_String(void*, void*);

void Scaleform_GFx_TextField_RemoveIdImageDescAssoc(Object* apArg1)
{
    void* tmp;
    if (apArg1->m120 != 0)
    {
        Scaleform_String_ctor_char(&tmp);
        Scaleform_HashSetBase_RemoveAlt_Scaleform_String(apArg1->m120, &tmp);
        Object2* sub = (Object2*)(((unsigned __int64)tmp) & 0xfffffffffffffffc);
        if (_InterlockedDecrement((long*)&sub->m8) == 0)
        {
            Scaleform_Memory_pGlobalHeap->vf12(sub);
        }
    }
}
}   // namespace ns_Scaleform_GFx_TextField_RemoveIdImageDescAssoc

// @f4 0x1422976d0
namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_TextField {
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
namespace Render {
template <class T>
class Point
{
    T x, y;
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422976d0
template <>
void ArrayDataBase<Scaleform::Render::Point<float>, AllocatorLH<Scaleform::Render::Point<float>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::Point<float>, 2> Allocator;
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
            Data = (Scaleform::Render::Point<float>*)Allocator::Realloc(Data, sizeof(Scaleform::Render::Point<float>) * newCapacity);
        } else {
            Data = (Scaleform::Render::Point<float>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::Point<float>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_TextField

// @f4 0x142297770
namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_TextField_2 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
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
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};

	namespace GFx { namespace TextField { struct CSSHolderBase { struct UrlZone { char data[16]; }; }; } }
	template <class T> class RangeData { public: char data[32]; };

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x142297770
	template <>
	void ArrayDataBase<RangeData<GFx::TextField::CSSHolderBase::UrlZone>, AllocatorGH<RangeData<GFx::TextField::CSSHolderBase::UrlZone>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorGH<RangeData<GFx::TextField::CSSHolderBase::UrlZone>, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			newCapacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (RangeData<GFx::TextField::CSSHolderBase::UrlZone>*)AllocatorGH<RangeData<GFx::TextField::CSSHolderBase::UrlZone>, 2>::Realloc(Data, sizeof(RangeData<GFx::TextField::CSSHolderBase::UrlZone>) * newCapacity);
			else
				Data = (RangeData<GFx::TextField::CSSHolderBase::UrlZone>*)AllocatorGH<RangeData<GFx::TextField::CSSHolderBase::UrlZone>, 2>::Alloc(pheapAddr, sizeof(RangeData<GFx::TextField::CSSHolderBase::UrlZone>) * newCapacity);
			Policy.SetCapacity(newCapacity);
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_TextField_2

// @f4 0x142297810
namespace ns_Scaleform_AutoPtr_Scaleform_GFx_TextField_CSSHolderBase_Reset {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object2
{
    virtual void vf0(int, unsigned char);
};


void Scaleform_AutoPtr_Scaleform_GFx_TextField_CSSHolderBase_Reset(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg1->m0 != apArg2)
    {
        if (apArg1->m0 != 0)
        {
            if (apArg1->m8 != 0)
            {
                Object2* value = apArg1->m0;
                apArg1->m8 = 0;
                value->vf0(1, apArg3);
            }
        }
        apArg1->m0 = (Object2*)apArg2;
    }
    if (apArg2 != 0)
    {
        if (apArg3 != 0)
        {
            apArg1->m8 = 1;
            return;
        }
    }
    apArg1->m8 = 0;
}
}   // namespace ns_Scaleform_AutoPtr_Scaleform_GFx_TextField_CSSHolderBase_Reset

// @f4 0x142297880
namespace ns_Scaleform_GFx_TextField_ResetBlink {
struct Outer_142297c60;

struct Inner {
    virtual void unk00();
    virtual void unk08();
    virtual bool unk10();
};

struct Holder {
    uint8_t unk000[0xd8];
    Inner* inner;
};

struct Outer_142297880 {
    uint8_t unk000[0xe0];
    Holder* holder;
};

void Scaleform_GFx_Text_EditorKit_ResetBlink(Inner* inner, uint8_t a, uint8_t b);
void* Scaleform_GFx_DisplayObjectBase_GetRenderNode(Outer_142297c60*);
void* Scaleform_Render_TreeText_NotifyLayoutChanged(void*);

void Scaleform_GFx_TextField_ResetBlink(Outer_142297880* outer, uint8_t a, uint8_t b)
{
    Inner* inner = outer->holder->inner;
    if (inner != 0 && !inner->unk10())
    {
        Scaleform_GFx_Text_EditorKit_ResetBlink(outer->holder->inner, a, b);
        Scaleform_Render_TreeText_NotifyLayoutChanged(Scaleform_GFx_DisplayObjectBase_GetRenderNode((Outer_142297c60*)outer));
    }
}
}   // namespace ns_Scaleform_GFx_TextField_ResetBlink

// @f4 0x142297910
namespace ns_Scaleform_ArrayData_Resize_GFx_TextField {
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

}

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
    static void Construct(void* p) { ::new(p) T; }
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize);
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

namespace Scaleform {
namespace Render {
template <class T>
class Point
{
    T x, y;
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142297910
template <>
void ArrayData<Scaleform::Render::Point<float>, AllocatorLH<Scaleform::Render::Point<float>, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize)
{
    UPInt oldSize = this->Size;
    BaseType::ResizeNoConstruct(this, newSize);
    if (newSize > oldSize)
        AllocatorType::ConstructArray(this->Data + oldSize, newSize - oldSize);
}
}
}   // namespace ns_Scaleform_ArrayData_Resize_GFx_TextField

// @f4 0x142297990
namespace ns_Scaleform_ArrayData_Resize_GFx_TextField_2 {
// src: PC_PDB_2019 0x142297990
// Scaleform ArrayData<RangeData<TextField::CSSHolderBase::UrlZone>>::Resize: resizes the storage without
// constructing, then default-constructs (zeroes) any newly added url-zone ranges.

namespace Scaleform
{
namespace GFx
{
class TextField
{
public:
    class CSSHolderBase
    {
    public:
        struct UrlZone
        {
            UrlZone() : pUrl(0), uiA(0), uiB(0) {}

            void* pUrl;
            unsigned int uiA;
            unsigned int uiB;
        };
    };
};
}

template <class T>
class RangeData
{
public:
    RangeData() : Index(0), Length(0) {}

    __int64 Index;
    unsigned __int64 Length;
    T Data;
};

template <class T, int SID>
struct AllocatorGH
{
    static void Construct(void* p) { ::new (p) T(); }
    static void ConstructArray(void* p, unsigned __int64 count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (unsigned __int64 i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
};

struct ArrayDefaultPolicy
{
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(unsigned __int64 newSize);
};

typedef RangeData<GFx::TextField::CSSHolderBase::UrlZone> UrlZoneRange;

template <>
void ArrayData<UrlZoneRange, AllocatorGH<UrlZoneRange, 2>, ArrayDefaultPolicy>::Resize(unsigned __int64 newSize)
{
    unsigned __int64 oldSize = this->Size;
    BaseType::ResizeNoConstruct(this, newSize);
    if (newSize > oldSize)
        AllocatorGH<UrlZoneRange, 2>::ConstructArray(this->Data + oldSize, newSize - oldSize);
}
}
}   // namespace ns_Scaleform_ArrayData_Resize_GFx_TextField_2

// @f4 0x142297a10
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_TextField {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void Scaleform_ArrayDataBase_Reserve_GFx_TextField(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_GFx_TextField(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_GFx_TextField(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_TextField

// @f4 0x142297a70
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_TextField_2 {
namespace Scaleform
{
class RefCountNTSImpl
{
public:
    void Release() const;
};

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

namespace GFx
{
namespace TextField
{
namespace CSSHolderBase
{
struct UrlZone
{
    unsigned char m_pad[4];
};
}
}
}

template <class T>
class RangeData
{
    unsigned char m_pad[0x10];
    Ptr<RefCountNTSImpl> m_ptr;
    unsigned char m_pad2[8];
};

template <class T, int Stat>
struct AllocatorGH
{
    static void DestructArray(T* first, size_t count)
    {
        uintptr_t last = reinterpret_cast<uintptr_t>(first) + count * sizeof(T) - sizeof(T);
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

typedef RangeData<GFx::TextField::CSSHolderBase::UrlZone> UrlZoneRange;

// src: PC_PDB_2019 0x142297a70
template <>
void ArrayDataBase<UrlZoneRange, AllocatorGH<UrlZoneRange, 2>, ArrayDefaultPolicy>::
    ResizeNoConstruct(const void* pheapAddr, size_t newSize)
{
    if (newSize < Size)
    {
        AllocatorGH<UrlZoneRange, 2>::DestructArray(Data + newSize, Size - newSize);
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
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_TextField_2

// @f4 0x142297b30
namespace ns_Scaleform_StringHashLH_Set_GFx_TextField {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void Scaleform_HashSetBase_Set_GFx_TextField(void*, void*, void*);

void Scaleform_StringHashLH_Set_GFx_TextField(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg3;
    tmp.m0 = apArg2;
    Scaleform_HashSetBase_Set_GFx_TextField(apArg1, apArg1, &tmp);
}
}   // namespace ns_Scaleform_StringHashLH_Set_GFx_TextField

// @f4 0x142297b60
namespace ns_Scaleform_Render_BlurFilterImpl_SetAngleDistance {
extern "C" float cosf_2(float value);
extern "C" float sinf_2(float value);

namespace Scaleform
{
namespace Render
{
struct BlurFilterPoint
{
    float x;
    float y;
};

class BlurFilterImpl
{
public:
    void SetAngleDistance(float angle, float distance);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    BlurFilterPoint Offset;
    uint64_t unk30;
    uint32_t unk38;
    float Distance;
    float Angle;
};
}
}

// src: PC_PDB_2019 0x142297b60
void Scaleform::Render::BlurFilterImpl::SetAngleDistance(float angle, float distance)
{
    Angle = angle;
    Distance = distance;
    float cosValue = cosf_2(angle) * distance;
    float sinValue = sinf_2(angle) * distance;
    Offset.x = cosValue;
    Offset.y = sinValue;
}
}   // namespace ns_Scaleform_Render_BlurFilterImpl_SetAngleDistance

// @f4 0x142297bd0
namespace ns_Scaleform_GFx_TextField_SetBackground {
namespace Scaleform {
namespace Render {
class Color {
    unsigned char Blue, Green, Red, Alpha;

public:
    explicit Color(unsigned long color) { memcpy(this, &color, sizeof(color)); }
    void SetAlpha(unsigned char alpha) { Alpha = alpha; }
    unsigned long ToColor32() const { return *reinterpret_cast<const unsigned long*>(this); }
};

class TreeNode {};
class TreeText : public TreeNode {
public:
    void NotifyLayoutChanged();
};

namespace Text {
class DocView {
    unsigned long& BackgroundColor()
    {
        return *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0x13c);
    }

public:
    Color GetBackgroundColor() { return Color(BackgroundColor()); }
    void SetBackgroundColor(const Color& color) { BackgroundColor() = color.ToColor32(); }
};
}
}

namespace GFx {
class DisplayObjectBase {
public:
    Render::TreeNode* GetRenderNode() const;
};
class DisplayObject : public DisplayObjectBase {};
class InteractiveObject : public DisplayObject {};

class TextField : public InteractiveObject {
    Render::Text::DocView* GetDocView() const
    {
        return *reinterpret_cast<Render::Text::DocView* const*>(
            reinterpret_cast<const char*>(this) + 0xe0);
    }

    Render::TreeText* GetTextNode() const { return static_cast<Render::TreeText*>(GetRenderNode()); }

public:
    void SetBackground(bool enabled);
    void SetBackgroundColor(const Render::Color& color)
    {
        GetDocView()->SetBackgroundColor(color);
        GetTextNode()->NotifyLayoutChanged();
    }
};

// src: PC_PDB_2019 0x142297bd0
void TextField::SetBackground(bool enabled)
{
    Render::Color color = GetDocView()->GetBackgroundColor();
    color.SetAlpha(enabled ? 255 : 0);
    SetBackgroundColor(color);
    GetTextNode()->NotifyLayoutChanged();
}
}
}
}   // namespace ns_Scaleform_GFx_TextField_SetBackground

// @f4 0x142297c30
namespace ns_Scaleform_GFx_TextField_SetBackgroundColor_Scaleform_Render_Color {
extern uint64_t Scaleform_GFx_DisplayObjectBase_GetRenderNode(void);
extern void Scaleform_Render_TreeText_NotifyLayoutChanged(uint64_t);

void Scaleform_GFx_TextField_SetBackgroundColor_Scaleform_Render_Color(int64_t argument1,uint32_t *argument2)
{
  uint64_t value1;

  *(uint32_t *)(*(int64_t *)(argument1 + 0xe0) + 0x13c) = *argument2;
  value1 = Scaleform_GFx_DisplayObjectBase_GetRenderNode();
  Scaleform_Render_TreeText_NotifyLayoutChanged((uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_GFx_TextField_SetBackgroundColor_Scaleform_Render_Color

// @f4 0x142297c60
namespace ns_Scaleform_GFx_TextField_SetBackgroundColor_u_long {
struct Inner {
    uint8_t unk00[0x13c];
    uint32_t flags : 24;
};

struct Outer_142297c60 {
    uint8_t unk00[0xe0];
    Inner* inner;
};

void* Scaleform_GFx_DisplayObjectBase_GetRenderNode(Outer_142297c60* outer);
void* Scaleform_Render_TreeText_NotifyLayoutChanged(void* value);

void* Scaleform_GFx_TextField_SetBackgroundColor_u_long(Outer_142297c60* outer, uint32_t value)
{
    outer->inner->flags = value;
    return Scaleform_Render_TreeText_NotifyLayoutChanged(Scaleform_GFx_DisplayObjectBase_GetRenderNode(outer));
}
}   // namespace ns_Scaleform_GFx_TextField_SetBackgroundColor_u_long

// @f4 0x142297ca0
namespace ns_Scaleform_GFx_TextField_SetBorder {
struct Outer_142297c60;

union Flags {
    uint32_t value;
    struct {
        uint8_t unk00;
        uint8_t unk01;
        uint8_t unk02;
        uint8_t flag;
    } fields;
};

struct State {
    uint8_t unk00_pad[0x138];
    Flags flags;
};

struct Owner {
    uint8_t unk00_pad[0xe0];
    State* state;
};
void* Scaleform_GFx_DisplayObjectBase_GetRenderNode(Outer_142297c60*);
void* Scaleform_Render_TreeText_NotifyLayoutChanged(void* value);

void* Scaleform_GFx_TextField_SetBorder(Owner* self, bool enable)
{
    State* state = self->state;
    Flags flags = state->flags;
    flags.fields.flag = enable ? -1 : 0;
    state->flags = flags;
    void* first = Scaleform_GFx_DisplayObjectBase_GetRenderNode((Outer_142297c60*)self);
    Scaleform_Render_TreeText_NotifyLayoutChanged(first);
    void* second = Scaleform_GFx_DisplayObjectBase_GetRenderNode((Outer_142297c60*)self);
    return Scaleform_Render_TreeText_NotifyLayoutChanged(second);
}
}   // namespace ns_Scaleform_GFx_TextField_SetBorder

// @f4 0x142297d00
namespace ns_Scaleform_GFx_TextField_SetBorderColor_Scaleform_Render_Color {
extern uint64_t Scaleform_GFx_DisplayObjectBase_GetRenderNode(void);
extern void Scaleform_Render_TreeText_NotifyLayoutChanged(uint64_t);

void Scaleform_GFx_TextField_SetBorderColor_Scaleform_Render_Color(int64_t argument1,uint32_t *argument2)
{
  uint64_t value1;

  *(uint32_t *)(*(int64_t *)(argument1 + 0xe0) + 0x138) = *argument2;
  value1 = Scaleform_GFx_DisplayObjectBase_GetRenderNode();
  Scaleform_Render_TreeText_NotifyLayoutChanged((uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_GFx_TextField_SetBorderColor_Scaleform_Render_Color

// @f4 0x142297d30
namespace ns_Scaleform_GFx_TextField_SetBorderColor_u_long {
extern uint64_t Scaleform_GFx_DisplayObjectBase_GetRenderNode(void);
extern void Scaleform_Render_TreeText_NotifyLayoutChanged(uint64_t);

void Scaleform_GFx_TextField_SetBorderColor_u_long(int64_t argument1,uint32_t argument2)
{
  uint32_t *value1;
  uint64_t value2;

  value1 = (uint32_t *)(*(int64_t *)(argument1 + 0xe0) + 0x138);
  *value1 = *value1 ^ (*(uint32_t *)(*(int64_t *)(argument1 + 0xe0) + 0x138) ^ argument2) & 0xffffff;
  value2 = Scaleform_GFx_DisplayObjectBase_GetRenderNode();
  Scaleform_Render_TreeText_NotifyLayoutChanged((uint64_t)(value2));
  return;
}
}   // namespace ns_Scaleform_GFx_TextField_SetBorderColor_u_long

// @f4 0x142297d70
namespace ns_Scaleform_GFx_TextField_SetCSSData {
typedef void (*Callback2V)(uint64_t, uint64_t);

void Scaleform_GFx_TextField_SetCSSData(int64_t argument1,uint64_t *argument2)
{
  uint64_t *value1;

  value1 = *(uint64_t **)(argument1 + 0x108);
  if (value1 != argument2) {
    if ((value1 != (uint64_t *)0x0) && (*(char *)(argument1 + 0x110) != '\0')) {
      *(uint8_t *)(argument1 + 0x110) = 0;
      ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(1));
    }
    *(uint64_t **)(argument1 + 0x108) = argument2;
  }
  *(bool *)(argument1 + 0x110) = argument2 != (uint64_t *)0x0;
  return;
}
}   // namespace ns_Scaleform_GFx_TextField_SetCSSData

// @f4 0x142297de0
namespace ns_Scaleform_GFx_TextField_SetCandidateListFont {
namespace Scaleform
{
struct RefCountVTable;
extern const RefCountVTable Scaleform_GFx_FontHandle_vftable;

// src: reasoned layout of the engine reference count and virtual dispatch pointer
class RefCountVImpl
{
public:
    void Release() throw();

protected:
    const RefCountVTable* pVTable;

private:
    long RefCount;
};

template<class T>
class Ptr
{
public:
    Ptr() throw() : pObject(0) {}
    enum PickType { PickValue };
    Ptr(T* object, PickType) throw() : pObject(object) {}
    explicit Ptr(T* object) throw()
    {
        if (object)
            object->AddRef();
        pObject = object;
    }
    Ptr(const Ptr& other) throw()
    {
        if (other.pObject)
            other.pObject->AddRef();
        pObject = other.pObject;
    }
    ~Ptr() throw()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const throw() { return pObject; }
    T* operator->() const { return pObject; }
    void Pick(T* object) throw()
    {
        if (pObject)
            pObject->Release();
        pObject = object;
    }

private:
    T* pObject;
};

// src: reasoned layout of the heap allocation and release slots
struct AllocInfo;

class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;

    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* AllocSysDirect(size_t bytes);
    virtual void FreeSysDirect(void* block, size_t bytes);
    virtual MemoryHeap* GetAllocHeap(const void* block);
    virtual size_t GetUsableSize(const void* block) const;
    virtual void* Alloc(size_t bytes, size_t alignment, const AllocInfo* info);
    virtual void* Alloc(size_t bytes, const AllocInfo* info = 0) throw();
    virtual void Free(void* block) throw();
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String
{
public:
    String(const String& other) throw();
    ~String() throw()
    {
        GetData()->Release();
    }

    const char* ToCStr() const throw() { return GetData()->Data; }

private:
    struct DataDesc
    {
        size_t Size;
        long RefCount;
        char Data[1];

        void Release() throw()
        {
            long count = _InterlockedExchangeAdd(&RefCount, -1);
            if (--count == 0)
                Scaleform_Memory_pGlobalHeap->Free(this);
        }
    };

    DataDesc* GetData() const throw() { return reinterpret_cast<DataDesc*>(DataAndType & ~uintptr_t(3)); }
    uintptr_t DataAndType;
};

namespace GFx
{
namespace Text
{
class EditorKit
{
public:
    size_t GetCursorPos() const throw();
};
}
}

namespace Render
{
class Font;

struct RectF
{
    float x1;
    float y1;
    float x2;
    float y2;
};

namespace Text
{
class FontManagerBase;
class ParagraphFormat;

// src: reasoned layout from the font access and style tests
class TextFormat
{
public:
    const String& GetFontList() const throw();
    bool IsBold() const { return (Flags & 1) != 0; }
    bool IsItalic() const { return (Flags & 2) != 0; }

private:
    void* pAllocator;
    void* pFontHandle;
    void* pImageDesc;
    String FontList;
    String URL;
    String Target;
    unsigned int Color;
    float FontSize;
    float LetterSpacing;
    unsigned int PresentMask;
    unsigned int Leading;
    unsigned int Kerning;
    unsigned char Flags;
};

class StyledText
{
public:
    bool GetTextAndParagraphFormat(const TextFormat** textFormat,
                                   const ParagraphFormat** paragraphFormat, size_t position) throw();
};

// src: reasoned layout of the document and editor pointers
class DocView : public RefCountVImpl
{
public:
    StyledText* pDocument;
    void* pTextAllocator;
    void* pDocumentListener;
    void* pImageSubstitutor;
    void* pHighlighter;
    void* pTextFilter;
    void* pDefaultParagraphFormat;
    void* pDefaultTextFormat;
    RectF ViewBounds;
    RectF TextBounds;
    RectF VisibleBounds;
    RectF ScrollBounds;
    void* pLineBuffer;
    void* pFormatAllocator;
    void* pLineCache;
    void* pTextMeshProvider;
    void* pRenderNode;
    void* pFontManager;
    void* pDrawTextManager;
    void* pWordWrapHelper;
    void* pDocumentText;
    GFx::Text::EditorKit* pEditorKit;
};

// src: PC_PDB_2019 0x14226b010
class FontHandle : public RefCountVImpl
{
public:
    FontHandle(FontManagerBase* manager, Font* font, const char* name, unsigned int flags) throw();

    Font* GetFont() const throw() { return pFont; }

private:
    FontManagerBase* pFontManager;
    String FontName;
    unsigned int Flags;
    unsigned int FontFlags;
    void* pFontCache;
    Font* pFont;
};
}
}

namespace GFx
{
class Resource
{
public:
    void AddRef() throw();
    void Release() throw();
};

class MovieDef : public Resource
{
};

// src: PC_PDB_2019 0x14226afc0
class FontHandle : public Render::Text::FontHandle
{
public:
    FontHandle(Render::Text::FontManagerBase* manager, Render::Font* font,
               const char* name, unsigned int flags, MovieDef* source) throw()
        : Render::Text::FontHandle(manager, font, name, flags),
          pSourceMovieDef(InitSourceMovieDef(source))
    {
    }

    void* operator new(size_t bytes, MemoryHeap* heap) throw() { return heap->Alloc(bytes); }
    void operator delete(void* block, MemoryHeap* heap) throw() { heap->Free(block); }

    const Ptr<MovieDef>& GetSourceMovieDef() const throw() { return pSourceMovieDef; }

private:
    MovieDef* InitSourceMovieDef(MovieDef* source) throw()
    {
        // Install the GFx dispatch table after the Render base is constructed.
        pVTable = &Scaleform_GFx_FontHandle_vftable;
        return source;
    }

    Ptr<MovieDef> pSourceMovieDef;
};

// src: PC_PDB_2019 0x1422e0300
class FontManager
{
public:
    virtual ~FontManager();
    virtual FontHandle* CreateFontHandle(const char* name, unsigned int flags, bool allowDevice,
                                         void* searchPath) throw();

    void* pWeakLibrary;
    void* pFontLibrary;
    void* pFontMap;
    void* pFontProvider;
    void* pCache;
    MovieDef* pMovieDef;
};

// src: reasoned names for the movie and display-object links
class MovieImpl
{
public:
    void* pInterface;
    void* pStateBag;
    void* pViewport;
    void* pMovieDef;
    void* pLevels;
    void* pActionQueue;
    void* pRenderContext;
    void* pMovieRoot;
    MemoryHeap* pHeap;
};

class ASMovieRootBase
{
public:
    void* pInterface;
    void* pMemoryContext;
    MovieImpl* pMovieImpl;
};

class DisplayObjectBase : public RefCountVImpl
{
    struct FontManagerDispatch
    {
        FontManager* (*Get)(const DisplayObjectBase*) throw();
    };

public:
    void* pWeakProxy;
    void* pScriptObject;
    ASMovieRootBase* pASRoot;
    void* pRenderNode;
    void* pResource;
    DisplayObjectBase* pParent;

    FontManager* GetFontManager() const throw()
    {
        enum { GetFontManagerSlot = 67 };
        const FontManagerDispatch* methods = reinterpret_cast<const FontManagerDispatch*>(pVTable);
        return methods[GetFontManagerSlot].Get(this);
    }
};

// src: reasoned partial layout of the interactive object base
class InteractiveObject : public DisplayObjectBase
{
private:
    void* pGeomData;
    void* pPerspectiveData;
    void* pNameHandle;
    void* pMaskCharacter;
    void* pScrollRect;
    void* pScale9Grid;
    void* pAvmObject;
    void* pHitArea;
    void* pDisplayList;
    void* pNextUnloaded;
    void* pPlayListNext;
    void* pPlayListPrev;
    void* pOptimizedPlayListNext;
    void* pOptimizedPlayListPrev;
    void* pPlayListParent;
    unsigned int Id;
    unsigned int CreateFrame;
    unsigned int ClipDepth;
    unsigned int FocusGroupMask;
    unsigned int Flags;
    unsigned int InteractiveFlags;
    unsigned int RolloverCount;
    unsigned int TabIndex;
};

class DisplayObjContainer : public InteractiveObject
{
};

class Sprite : public DisplayObjContainer
{
public:
    MemoryHeap* GetMovieHeap() const throw() { return pASRoot->pMovieImpl->pHeap; }
    void SetIMECandidateListFont(FontHandle* font) throw();
};

class TextFieldDef;

// src: PC_PDB_2019 0x142297de0
class TextField : public InteractiveObject
{
public:
    void SetCandidateListFont(Sprite* psprite) throw();

private:
    Ptr<TextFieldDef> pDef;
    Ptr<Render::Text::DocView> pDocument;
};

void TextField::SetCandidateListFont(Sprite* psprite) throw()
{
    using Render::Text::ParagraphFormat;
    using Render::Text::TextFormat;

    Ptr<FontHandle> candidateFont;
    const TextFormat* ptextFormat;
    const ParagraphFormat* pparaFormat;
    GFx::Text::EditorKit* editor = pDocument->pEditorKit;
    size_t cursorPos = editor ? editor->GetCursorPos() : size_t(-1);
    pDocument->pDocument->GetTextAndParagraphFormat(&ptextFormat, &pparaFormat, cursorPos);

    String fontList = ptextFormat->GetFontList();
    enum FontStyle { Italic = 1, Bold = 2 };
    unsigned int style = (ptextFormat->IsBold() ? Bold : 0) | (ptextFormat->IsItalic() ? Italic : 0);
    if (pParent)
    {
        FontManager* fontManager = pParent->GetFontManager();
        Ptr<FontHandle> font(fontManager->CreateFontHandle(fontList.ToCStr(), style, true, 0),
                             Ptr<FontHandle>::PickValue);
        if (font.GetPtr())
        {
            MemoryHeap* heap = psprite->GetMovieHeap();
            candidateFont.Pick(new (heap) FontHandle(
                0, font->GetFont(), "$IMECandidateListFont", 0,
                (font->GetSourceMovieDef().GetPtr() ? Ptr<MovieDef>(font->GetSourceMovieDef())
                                                    : Ptr<MovieDef>(fontManager->pMovieDef)).GetPtr()));
            psprite->SetIMECandidateListFont(candidateFont.GetPtr());
        }
    }
}
}
}
}   // namespace ns_Scaleform_GFx_TextField_SetCandidateListFont

// @f4 0x142298060
namespace ns_Scaleform_GFx_Text_EditorKit_SetClipboard {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void Scaleform_GFx_Text_EditorKit_SetClipboard(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m18 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m18);
    }
    apArg1->m18 = apArg2;
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_SetClipboard

// @f4 0x1422980a0
namespace ns_Scaleform_GFx_TextField_SetCompositionStringPosition {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0xd8];
    Object3* md8; // +0xd8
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
    virtual void* vf7(void*);
};

void Scaleform_RefCountImpl_AddRef(void*);
void Scaleform_RefCountImpl_Release(void*);
void* Scaleform_GFx_DisplayObjectBase_GetRenderNode(Object*);
void Scaleform_GFx_Text_CompositionString_SetPosition(void*, void*);
void Scaleform_Render_TreeText_NotifyLayoutChanged(void*);

void Scaleform_GFx_TextField_SetCompositionStringPosition(Object* apArg1, void* apArg2)
{
    if (apArg1->me0->md8 != 0)
    {
        void* result = apArg1->me0->md8->vf7(apArg2);
        if (result != 0)
        {
            Scaleform_RefCountImpl_AddRef(result);
            Scaleform_GFx_Text_CompositionString_SetPosition(result, apArg2);
            void* result4 = Scaleform_GFx_DisplayObjectBase_GetRenderNode(apArg1);
            Scaleform_Render_TreeText_NotifyLayoutChanged(result4);
            Scaleform_RefCountImpl_Release(result);
        }
    }
}
}   // namespace ns_Scaleform_GFx_TextField_SetCompositionStringPosition

// @f4 0x142298120
namespace ns_Scaleform_GFx_TextField_SetCompositionStringText {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0xd8];
    Object3* md8; // +0xd8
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
    virtual void* vf7(void*, void*);
};

void Scaleform_RefCountImpl_AddRef(void*);
void Scaleform_RefCountImpl_Release(void*);
void* Scaleform_GFx_DisplayObjectBase_GetRenderNode(Object*);
void Scaleform_GFx_Text_CompositionString_SetText(void*, void*, void*);
void Scaleform_Render_TreeText_NotifyLayoutChanged(void*);

void Scaleform_GFx_TextField_SetCompositionStringText(Object* apArg1, void* apArg2, void* apArg3)
{
    if (apArg1->me0->md8 != 0)
    {
        void* result = apArg1->me0->md8->vf7(apArg2, apArg3);
        if (result != 0)
        {
            Scaleform_RefCountImpl_AddRef(result);
            Scaleform_GFx_Text_CompositionString_SetText(result, apArg2, apArg3);
            void* result4 = Scaleform_GFx_DisplayObjectBase_GetRenderNode(apArg1);
            Scaleform_Render_TreeText_NotifyLayoutChanged(result4);
            Scaleform_RefCountImpl_Release(result);
        }
    }
}
}   // namespace ns_Scaleform_GFx_TextField_SetCompositionStringText

// @f4 0x1422981b0
namespace ns_Scaleform_GFx_TextField_SetCursorInCompositionString {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0xd8];
    Object3* md8; // +0xd8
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
    virtual void* vf7(void*);
};

void Scaleform_RefCountImpl_AddRef(void*);
void Scaleform_RefCountImpl_Release(void*);
void* Scaleform_GFx_DisplayObjectBase_GetRenderNode(Object*);
void Scaleform_GFx_Text_CompositionString_SetCursorPosition(void*, void*);
void Scaleform_Render_TreeText_NotifyLayoutChanged(void*);

void Scaleform_GFx_TextField_SetCursorInCompositionString(Object* apArg1, void* apArg2)
{
    if (apArg1->me0->md8 != 0)
    {
        void* result = apArg1->me0->md8->vf7(apArg2);
        if (result != 0)
        {
            Scaleform_RefCountImpl_AddRef(result);
            Scaleform_GFx_Text_CompositionString_SetCursorPosition(result, apArg2);
            void* result4 = Scaleform_GFx_DisplayObjectBase_GetRenderNode(apArg1);
            Scaleform_Render_TreeText_NotifyLayoutChanged(result4);
            Scaleform_RefCountImpl_Release(result);
        }
    }
}
}   // namespace ns_Scaleform_GFx_TextField_SetCursorInCompositionString

// @f4 0x142298240
namespace ns_Scaleform_GFx_TextField_SetDefaultParagraphFormat {
extern void Scaleform_Render_Text_StyledText_SetDefaultParagraphFormat_Text_StyledText(uint64_t);

void Scaleform_GFx_TextField_SetDefaultParagraphFormat(int64_t argument1)
{
  Scaleform_Render_Text_StyledText_SetDefaultParagraphFormat_Text_StyledText((uint64_t)(*(uint64_t *)(*(int64_t *)(argument1 + 0xe0) + 0x10)));
  *(uint32_t *)(argument1 + 0xfc) = *(uint32_t *)(argument1 + 0xfc) | 0x10000;
  return;
}
}   // namespace ns_Scaleform_GFx_TextField_SetDefaultParagraphFormat

// @f4 0x142298280
namespace ns_Scaleform_GFx_TextField_SetDefaultTextFormat {
extern void Scaleform_Render_Text_StyledText_SetDefaultTextFormat_Text_StyledText(uint64_t);

void Scaleform_GFx_TextField_SetDefaultTextFormat(int64_t argument1)
{
  Scaleform_Render_Text_StyledText_SetDefaultTextFormat_Text_StyledText((uint64_t)(*(uint64_t *)(*(int64_t *)(argument1 + 0xe0) + 0x10)));
  *(uint32_t *)(argument1 + 0xfc) = *(uint32_t *)(argument1 + 0xfc) | 0x10000;
  return;
}
}   // namespace ns_Scaleform_GFx_TextField_SetDefaultTextFormat

// @f4 0x1422982b0
namespace ns_Scaleform_GFx_TextField_SetDirtyFlag {
namespace Scaleform {
namespace Render {
class TreeNode {};
class TreeText : public TreeNode { public: void NotifyLayoutChanged(); };
}
namespace GFx {
class DisplayObjectBase {
public:
    Render::TreeNode* GetRenderNode() const;
};
class TextField : public DisplayObjectBase {
public:
    void SetDirtyFlag();
    Render::TreeText* GetRenderNode() const { return static_cast<Render::TreeText*>(DisplayObjectBase::GetRenderNode()); }
};
}}

// src: PC_PDB_2019 0x1422982b0
void Scaleform::GFx::TextField::SetDirtyFlag() {
    GetRenderNode()->NotifyLayoutChanged();
}
}   // namespace ns_Scaleform_GFx_TextField_SetDirtyFlag

// @f4 0x1422982d0
namespace ns_Scaleform_Render_Text_DocView_SetFilters {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xe0];
    unsigned char me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    float m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    int m40; // +0x40
    int m44; // +0x44
    int m48; // +0x48
    unsigned char m4c; // +0x4c
};

struct Object3
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    float m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    int m40; // +0x40
    int m44; // +0x44
    int m48; // +0x48
    unsigned char m4c; // +0x4c
};

unsigned char Scaleform_Render_Text_TextFilter_operator_eq(void*, void*);

bool Scaleform_Render_Text_DocView_SetFilters(Object* apArg1, Object2* apArg2)
{
    if ((Scaleform_Render_Text_TextFilter_operator_eq(&apArg1->me0, apArg2)) != 0)
    {
        return false;
    }
    Object3* sub = (Object3*)&apArg1->me0;
    sub->m10 = apArg2->m10;
    sub->m14 = apArg2->m14;
    sub->m18 = apArg2->m18;
    sub->m1c = apArg2->m1c;
    sub->m20 = apArg2->m20;
    sub->m24 = apArg2->m24;
    sub->m28 = apArg2->m28;
    float value2 = apArg2->m30;
    sub->m2c = apArg2->m2c;
    sub->m30 = value2;
    sub->m34 = apArg2->m34;
    sub->m38 = apArg2->m38;
    sub->m3c = apArg2->m3c;
    sub->m40 = apArg2->m40;
    sub->m44 = apArg2->m44;
    sub->m48 = apArg2->m48;
    sub->m4c = apArg2->m4c;
    return true;
}
}   // namespace ns_Scaleform_Render_Text_DocView_SetFilters

// @f4 0x142298920
namespace ns_Scaleform_GFx_TextField_SetTextValue_TranslateInfo_SetKey {
extern void Scaleform_UTF8Util_DecodeString(uint64_t, uint64_t, uint64_t);
extern uint64_t Scaleform_UTF8Util_GetLength(uint64_t, uint64_t);
extern void Scaleform_WStringBuffer_Resize(uint64_t, uint64_t);

void Scaleform_GFx_TextField_SetTextValue_TranslateInfo_SetKey(uint64_t *argument1,uint64_t argument2)
{
  int value1;

  value1 = (int)Scaleform_UTF8Util_GetLength((uint64_t)(argument2), (uint64_t)(0xffffffffffffffff));
  Scaleform_WStringBuffer_Resize((uint64_t)(argument1 + 0x10c), (uint64_t)((int64_t)(value1 + 1)));
  Scaleform_UTF8Util_DecodeString((uint64_t)(argument1[0x10c]), (uint64_t)(argument2), (uint64_t)(0xffffffffffffffff));
  *argument1 = argument1[0x10c];
  return;
}
}   // namespace ns_Scaleform_GFx_TextField_SetTextValue_TranslateInfo_SetKey

// @f4 0x1422989a0
namespace ns_Scaleform_GFx_Text_EditorKit_SetKeyMap {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void Scaleform_GFx_Text_EditorKit_SetKeyMap(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m20 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m20);
    }
    apArg1->m20 = apArg2;
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_SetKeyMap

// @f4 0x142298a80
namespace ns_Scaleform_GFx_TextField_SetOverwriteMode {
struct Inner
{
    uint8_t unk00[0xa0];
    uint16_t flags;
};

struct Middle
{
    uint8_t unk00[0xd8];
    Inner* inner;
};

struct Outer
{
    uint8_t unk00[0xe0];
    Middle* middle;
};

void Scaleform_GFx_TextField_SetOverwriteMode(Outer* outer, bool enable)
{
    Inner* inner = outer->middle->inner;
    if (inner == 0)
        return;

    if (enable)
        inner->flags |= 0x80;
    else
        inner->flags &= 0xff7f;
}
}   // namespace ns_Scaleform_GFx_TextField_SetOverwriteMode

// @f4 0x142298ac0
namespace ns_Scaleform_GFx_TextField_SetPassword {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

struct TextField
{
    uint8_t unknown000[0xfc];
    uint32_t unknown0fc;
};

} }

void Scaleform_GFx_TextField_SetPassword(Scaleform::GFx::TextField* object, bool password)
{
    if (password)
    {
        object->unknown0fc |= 4;
        return;
    }
    object->unknown0fc &= 0xfffffffb;
}
}   // namespace ns_Scaleform_GFx_TextField_SetPassword

// @f4 0x142298ae0
namespace ns_Scaleform_Render_Text_DocView_SetPasswordMode {
namespace Scaleform { namespace Render { namespace Text {

class DocView
{
public:
    enum
    {
        Flags_PasswordMode = 0x10
    };

    void SetPasswordMode();

    char          Unknown000[0x148];
    unsigned char Flags;           // offset 0x148
    unsigned char AlignProps;
    unsigned char FlagsEx;
    unsigned char RTFlags;
};

// src: PC_PDB_2019 0x142298ae0
// DocView::SetPasswordMode: turns on password display (characters shown masked).
void DocView::SetPasswordMode()
{
    Flags |= Flags_PasswordMode;
}

} } }
}   // namespace ns_Scaleform_Render_Text_DocView_SetPasswordMode

// @f4 0x142298ff0
namespace ns_Scaleform_RangeDataArray_SetRange_int64_u_int64_Scaleform_GFx_TextField_CSSHolderBase_UrlZone {
void Scaleform_RefCountNTSImpl_Release(__int64);
void Scaleform_RangeDataArray_SetRange_GFx_TextField(__int64, __int64);

void Scaleform_RangeDataArray_SetRange_int64_u_int64_Scaleform_GFx_TextField_CSSHolderBase_UrlZone(__int64 a0, __int64 a1, __int64 a2, __int64 a3)
{
    __int64 releasedPtr;
    {
        struct { __int64 q[4]; } rangeData;
        __int64 sourcePtr;
        __int64 copiedPtr;
        __int64 rangeAddress;
        unsigned int hitCount;
        unsigned int overCount;
        sourcePtr = (__int64)(*(__int64*)((char*)((__int64)(a3))));
        *(__int64*)((char*)((__int64)&rangeData)) = (__int64)((__int64)(a1));
        *(__int64*)((char*)((__int64)&rangeData) + 8) = (__int64)((__int64)(a2));
        if (sourcePtr != (__int64)0) {
            *(int*)((char*)(sourcePtr) + 8) += (int)1;
        }
        copiedPtr = (__int64)(*(__int64*)((char*)((__int64)(a3))));
        rangeAddress = (__int64)((__int64)&rangeData);
        *(__int64*)((char*)((__int64)&rangeData) + 16) = (__int64)(copiedPtr);
        hitCount = (unsigned int)(*(int*)((char*)((__int64)(a3)) + 8));
        *(int*)((char*)((__int64)&rangeData) + 24) = (int)(hitCount);
        overCount = (unsigned int)(*(int*)((char*)((__int64)(a3)) + 12));
        *(int*)((char*)((__int64)&rangeData) + 28) = (int)(overCount);
        Scaleform_RangeDataArray_SetRange_GFx_TextField((__int64)((__int64)(a0)), (__int64)(rangeAddress));
        releasedPtr = (__int64)(*(__int64*)((char*)((__int64)&rangeData) + 16));
    }
    if (releasedPtr != (__int64)0) {
        Scaleform_RefCountNTSImpl_Release((__int64)(releasedPtr));
    }
}
}   // namespace ns_Scaleform_RangeDataArray_SetRange_int64_u_int64_Scaleform_GFx_TextField_CSSHolderBase_UrlZone

// @f4 0x142299130
namespace ns_Scaleform_GFx_TextField_SetRotation {
struct Object;

struct Object
{
    uint8_t pad0[0xfc];
    unsigned long Flags;
};

void* Scaleform_GFx_DisplayObjectBase_GetRenderNode(Object*);
void Scaleform_GFx_DisplayObjectBase_SetRotation(Object*, double);
void Scaleform_Render_TreeText_NotifyLayoutChanged(void*);

void Scaleform_GFx_TextField_SetRotation(Object* apArg1, double apArg2)
{
    apArg1->Flags |= 0x2000;
    void* temp1 = Scaleform_GFx_DisplayObjectBase_GetRenderNode(apArg1);
    Scaleform_Render_TreeText_NotifyLayoutChanged(temp1);
    Scaleform_GFx_DisplayObjectBase_SetRotation(apArg1, apArg2);
}
}   // namespace ns_Scaleform_GFx_TextField_SetRotation

// @f4 0x142299180
namespace ns_Scaleform_GFx_TextField_SetSelectable {
namespace Scaleform {
class RefCountVImpl;
namespace GFx {
class TextField;
}
}
namespace Scaleform {
namespace GFx {
class TextField {
public:
    void SetSelectable(bool v);
};
}
class RefCountVImpl {
public:
    void AddRef();
    void Release();
};
}

uint8_t * Scaleform_GFx_TextField_CreateEditorKit(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x142299180
void Scaleform::GFx::TextField::SetSelectable(bool v)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v1;
    struct { int64_t v; } w_v2;
    int64_t home_8;

    w_v2.v = *(int64_t *)(*(int64_t *)(self + 0xe0) + 0xd8);
    if (w_v2.v != 0) {
        ((Scaleform::RefCountVImpl *)(w_v2.v))->AddRef();
    }
    if (v) {
        v1 = Scaleform_GFx_TextField_CreateEditorKit(self,(uint8_t *)&home_8);
        if (*(int64_t *)v1 != 0) {
            ((Scaleform::RefCountVImpl *)(*(int64_t *)v1))->AddRef();
        }
        if (w_v2.v != 0) {
            ((Scaleform::RefCountVImpl *)(w_v2.v))->Release();
        }
        w_v2.v = *(int64_t *)v1;
        if (home_8 != 0) {
            ((Scaleform::RefCountVImpl *)(home_8))->Release();
        }
        *(uint16_t *)(w_v2.v + 0xa0) = *(uint16_t *)(w_v2.v + 0xa0) | 2;
    }
    else {
        if (w_v2.v == 0) {
            return;
        }
        *(uint16_t *)(w_v2.v + 0xa0) = *(uint16_t *)(w_v2.v + 0xa0) & 0xfffd;
    }
    ((Scaleform::RefCountVImpl *)(w_v2.v))->Release();
    return;
}
}   // namespace ns_Scaleform_GFx_TextField_SetSelectable

// @f4 0x142299230
namespace ns_Scaleform_GFx_TextField_SetSelection {
struct EditorKitPtr {
    void* ptr;
    ~EditorKitPtr() throw() {
        if (ptr) {
            void Scaleform_RefCountImpl_Release(void*);
            Scaleform_RefCountImpl_Release(ptr);
        }
    }
};

struct TextDocView {
    uint8_t pad0[0x10];
    void* text;
    uint8_t pad18[0xc0];
    void* editorKit;
};

struct TextField {
    uint8_t pad0[0xe0];
    TextDocView* docView;

    EditorKitPtr Scaleform_GFx_TextField_CreateEditorKit();
    void SetSelection(int64_t beginIndex, int64_t endIndex);
};

void Scaleform_RefCountImpl_Release(void*);
void* Scaleform_GFx_DisplayObjectBase_GetRenderNode(TextField*);
uint64_t Scaleform_Render_Text_StyledText_GetLength(void*);
void Scaleform_GFx_Text_EditorKit_SetSelection(void*, uint64_t, uint64_t);
void Scaleform_Render_TreeText_NotifyLayoutChanged(void*);

void TextField::SetSelection(int64_t beginIndex, int64_t endIndex)
{
    if (!docView->editorKit) {
        Scaleform_GFx_TextField_CreateEditorKit();
    }
    if (docView->editorKit) {
        if (beginIndex < 0) {
            beginIndex = 0;
        }
        if (endIndex < 0) {
            endIndex = 0;
        }
        int64_t len = (int64_t)Scaleform_Render_Text_StyledText_GetLength(docView->text);
        Scaleform_GFx_Text_EditorKit_SetSelection(
            docView->editorKit,
            (uint64_t)(len < beginIndex ? len : beginIndex),
            (uint64_t)(len < endIndex ? len : endIndex));
        Scaleform_Render_TreeText_NotifyLayoutChanged(Scaleform_GFx_DisplayObjectBase_GetRenderNode(this));
    }
}
}   // namespace ns_Scaleform_GFx_TextField_SetSelection

// @f4 0x142299310
namespace ns_Scaleform_GFx_TextField_SetShadowColor {
extern uint64_t Scaleform_GFx_DisplayObjectBase_GetRenderNode(uint64_t);
extern void Scaleform_Render_TreeText_NotifyLayoutChanged(uint64_t);

void Scaleform_GFx_TextField_SetShadowColor(int64_t argument1,uint32_t argument2)
{
  uint64_t value1;
  uint32_t value2;

  *(uint32_t *)(*(int64_t *)(argument1 + 0xe0) + 0x118) =
       (((uint32_t)*(uint8_t *)(*(int64_t *)(argument1 + 0xe0) + 300)) << 0x18) | argument2 & 0xffffff;
  if (*(uint8_t **)(argument1 + 0x118) != (uint8_t *)0x0) {
    value2 = *(uint32_t *)(*(int64_t *)(argument1 + 0xe0) + 0x118) & 0xffffff;
    **(uint8_t **)(argument1 + 0x118) = (char)value2;
    *(char *)(*(int64_t *)(argument1 + 0x118) + 1) = (char)(value2 >> 8);
    *(char *)(*(int64_t *)(argument1 + 0x118) + 2) = (char)(value2 >> 0x10);
  }
  value1 = Scaleform_GFx_DisplayObjectBase_GetRenderNode((uint64_t)(argument1));
  Scaleform_Render_TreeText_NotifyLayoutChanged((uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_GFx_TextField_SetShadowColor

// @f4 0x1422997a0
namespace ns_Scaleform_GFx_TextField_SetStateChangeFlags {
namespace Scaleform { namespace GFx {

class InteractiveObject
{
public:
    virtual void v0();
    bool IsInPlayList() const;
    void AddToOptimizedPlayList();
    void AddToPlayList();       // add to play list

    char pad08[0xb8 - 0x08];
    uint32_t Flags;             // 0xb8

    bool IsAdvanceDisabled() const { return (Flags >> 21) & 1; }
    bool IsUnloaded() const { return (Flags >> 22) & 1; }
};

class TextField : public InteractiveObject
{
public:
    virtual void SetStateChangeFlags(unsigned char flags);
    virtual int CheckAdvanceStatus(bool playingNow);

    char padbc[0xfc - 0xbc - 4];
    uint32_t TextFlags;         // 0xfc
};

// src: PC_PDB_2019 0x1422997a0
void TextField::SetStateChangeFlags(unsigned char flags)
{
    Flags &= 0xfff0ffff;
    TextFlags |= 0x4000;
    Flags |= ((flags & 0xf) | 0x10) << 16;
    if (!IsInPlayList())
        AddToPlayList();
    int status = TextField::CheckAdvanceStatus(IsAdvanceDisabled() && !IsUnloaded() ? true : false);
    switch (status)
    {
    case -1:
        Flags |= 0x400000;
        break;
    case 1:
        AddToOptimizedPlayList();
        break;
    }
}

} }
}   // namespace ns_Scaleform_GFx_TextField_SetStateChangeFlags

// @f4 0x142299a10
namespace ns_Scaleform_GFx_TextField_SetTextFilters {
struct Outer;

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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    void* unkE0;
};

bool Scaleform_Render_Text_DocView_SetFilters(void* arg);
void* Scaleform_GFx_DisplayObjectBase_GetRenderNode(Outer*);
void* Scaleform_Render_TreeText_NotifyLayoutChanged(void*);

void Scaleform_GFx_TextField_SetTextFilters(Object* object)
{
    void* child = object->unkE0;
    if (child != 0 && Scaleform_Render_Text_DocView_SetFilters(child))
        Scaleform_Render_TreeText_NotifyLayoutChanged(Scaleform_GFx_DisplayObjectBase_GetRenderNode((Outer*)object));
}
}   // namespace ns_Scaleform_GFx_TextField_SetTextFilters

// @f4 0x14229a310
namespace ns_Scaleform_GFx_TextField_SetWideCursor {
struct Outer;

struct SubObject
{
    uint8_t unk00[0xA0];
    uint16_t flags;
};

struct Inner
{
    uint8_t unk00[0xD8];
    SubObject *sub;
};

struct Object
{
    uint8_t unk00[0xE0];
    Inner *inner;
};

void Scaleform_GFx_Text_EditorKit_ClearWideCursor(SubObject *sub);
void* Scaleform_GFx_DisplayObjectBase_GetRenderNode(Outer*);
void* Scaleform_Render_TreeText_NotifyLayoutChanged(void*);

void Scaleform_GFx_TextField_SetWideCursor(Object *object, char flag)
{
    SubObject *sub = object->inner->sub;
    if (sub)
    {
        if (flag)
            sub->flags |= 0x100;
        else
            Scaleform_GFx_Text_EditorKit_ClearWideCursor(sub);

        Scaleform_Render_TreeText_NotifyLayoutChanged(Scaleform_GFx_DisplayObjectBase_GetRenderNode((Outer*)object));
    }
}
}   // namespace ns_Scaleform_GFx_TextField_SetWideCursor

// @f4 0x14229a410
namespace ns_Scaleform_GFx_TextField_SetX {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14229a410
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
    typedef double  Double;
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
namespace Scaleform { namespace Alg {
template <typename T> inline int     IRound(const T a)
    { return (a > 0.0) ? (int)(a + 0.5) : (int)(a - 0.5); }
}}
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
class   WeakPtrProxy;
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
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
protected:
    mutable WeakPtrProxy*   pWeakProxy;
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
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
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
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
}
namespace Scaleform { namespace GFx {
class InteractiveObject;
}}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point()                     { }
    inline explicit Point(T value)     { SetPoint(value); }
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T val)                { x=y=val; }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline void SetPoint(const Point<T> &pt)   { SetPoint(pt.x, pt.y); }
    inline const Point<T>& operator = (const Point<T> &pt) { SetPoint(pt); return *this; }
};
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Point<T> TopLeft() const       { return Point<T>(x1, y1); }
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4(const Matrix2x4 &m);
    inline void        SetMatrix(const Matrix2x4 &m);
     void     SetIdentity();
     void     SetInverse(const Matrix2x4& m);
    inline Matrix2x4&      Invert();
     void		Transform(Point<T>* result, const Point<T>& p) const;
    inline Point<T>		Transform(const Point<T>& p) const;
     void     TransformByInverse(Point<T>* result, const Point<T>& p) const;
    inline Point<T>    TransformByInverse(const Point<T>& p) const;
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4(const Matrix2x4<T> &m)
{
    SetMatrix(m);
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
{
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
}
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::Invert()
{
    SetInverse( Matrix2x4<T>(*this) );
    return *this;
}
template<typename T>
inline Point<T> Matrix2x4<T>::Transform(const Point<T>& p) const
{
    Point<T> pt;
    Transform(&pt, p);
    return pt;
}
template<typename T>
inline Point<T> Matrix2x4<T>::TransformByInverse(const Point<T>& p) const
{
    Point<T> pt;
    TransformByInverse(&pt, p);
    return pt;
}
template<typename T>
void    Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}
template<typename T>
void    Matrix2x4<T>::Transform(Point<T>* result, const Point<T>& p) const
{
    result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
    result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
}
template<typename T>
void    Matrix2x4<T>::TransformByInverse(Point<T>* result, const Point<T>& p) const
{
    Matrix2x4<T>(*this).Invert().Transform(result, p);
}
template<typename T>
void    Matrix2x4<T>::SetInverse(const Matrix2x4& m)
{
    T   det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
    if (det == 0.0f)
    {
        SetIdentity();
        M[0][3] = -m.M[0][3];
        M[1][3] = -m.M[1][3];
    }
    else
    {
        T   invDet = 1.0f / det;
        M[0][0] =  m.M[1][1] * invDet;
        M[1][1] =  m.M[0][0] * invDet;
        M[0][1] = -m.M[0][1] * invDet;
        M[1][0] = -m.M[1][0] * invDet;
        M[0][3] = -(M[0][0] * m.M[0][3] + M[0][1] * m.M[1][3]);
        M[1][3] = -(M[1][0] * m.M[0][3] + M[1][1] * m.M[1][3]);
    }
}
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
}}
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
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
template <typename T> T TwipsToPixels(T x) ;
template <typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }
template <> inline float  TwipsToPixels(float x)  { return x * 0.05f; }
}}
namespace Scaleform {
namespace GFx {
using Render::Matrix2F;
using Render::TwipsToPixels;
using Render::PixelsToTwips;
}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
class CharacterDef : public Resource
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
protected:
    virtual bool    IsVerboseActionErrors() const   ;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class Entry
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
}}
namespace Scaleform {
namespace GFx {
class Value : public ListNode<Value>
{
};
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
};
}}
namespace Scaleform { namespace GFx {
namespace NumberUtil {
    inline bool __stdcall IsNaN(Double v)
    {
        typedef char assertion_failed___FILE___80[2*!!(sizeof(double) == sizeof(UInt64))-1] ;;
        union
        {
            UInt64  I;
            double  D;
        } u;
        u.D = v;
        return ((u.I & 0x7FF0000000000000) == 0x7FF0000000000000 && (u.I & 0xFFFFFFFFFFFFF));
    }
    inline bool __stdcall IsPOSITIVE_INFINITY(Double v)
    {
        typedef char assertion_failed___FILE___91[2*!!(sizeof(double) == sizeof(UInt64))-1] ;;
        union
        {
            UInt64  I;
            double  D;
        } u;
        u.D = v;
        return (u.I == 0x7FF0000000000000);
    }
    inline bool __stdcall IsNEGATIVE_INFINITY(Double v)
    {
        typedef char assertion_failed___FILE___102[2*!!(sizeof(double) == sizeof(UInt64))-1] ;;
        union
        {
            UInt64  I;
            double  D;
        } u;
        u.D = v;
        return (u.I == 0xFFF0000000000000);
    }
}
}}
namespace Scaleform {
namespace GFx {
class AvmDisplayObjBase
{
};
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    typedef Matrix2F                    Matrix;
    struct GeomDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
        int     X, Y;
    };
    struct IndirectTransformDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct PerspectiveDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
protected:
    virtual Ptr<Render::TreeNode>   CreateRenderNode(Render::Context& context) const =0;
public:
    virtual const Matrix&   GetMatrix() const;
    virtual void            SetX(Double x);
public:
protected:
    ASMovieRootBase*        pASRoot;
    ResourceId              Id;
    int                     Depth;
    unsigned                CreateFrame;
    union
    {
        InteractiveObject*  pParent;
        DisplayObjectBase*  pParentChar;
    };
    mutable float           LastHitTestX;
    mutable Ptr<Render::TreeNode> pRenNode;
    GeomDataType*           pGeomData;
    PerspectiveDataType*    pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
    UInt8                   AvmObjOffset;
};
class CharacterHandle : public NewOverrideBase<StatMV_MovieClip_Mem>
{
};
class DisplayObject : public DisplayObjectBase
{
protected:
    mutable Ptr<CharacterHandle>    pNameHandle;
    union
    {
        DisplayObject*              pMaskCharacter;
        DisplayObject*              pMaskOwner;
    };
    struct ScrollRectInfo : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    ScrollRectInfo*                 pScrollRect;
    UInt16                          Flags;
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
public:
    InteractiveObject*  pPlayNext;
    InteractiveObject*  pPlayPrev;
    union
    {
        InteractiveObject* pPlayNextOpt;
        InteractiveObject* pNextUnloaded;
    };
    InteractiveObject*  pPlayPrevOpt;
protected:
    Ptr<MovieDefImpl>               pDefImpl;
    UInt32      Flags;
    SInt16      TabIndex;
    UInt16      FocusGroupMask;
    UInt8       RollOverCnt;
public:
    void                    (__cdecl *pDisplayCallback)(void*);
    void*                   DisplayCallbackUserPtr;
};
}}
namespace Scaleform {
namespace GFx {
struct TextFieldDef : public CharacterDef
{
};
}}
namespace Scaleform {
namespace Render {
namespace Text {
class DocView : public RefCountBase<DocView, StatRender_Text_Mem>
{
public:
    const RectF& GetViewRect();
};
}}}
namespace Scaleform {
namespace GFx {
namespace Text {
using namespace Render::Text;
}}}
namespace Scaleform {
namespace GFx {
class TextField : public InteractiveObject
{
protected:
    Ptr<TextFieldDef>   pDef;
    Ptr<Text::DocView>  pDocument;
public:
    virtual void            SetX(Double x);
};
}}
namespace Scaleform {
namespace GFx {
void TextField::SetX(Double x)
{
    if (NumberUtil::IsNaN(x))
        return;
    if (NumberUtil::IsNEGATIVE_INFINITY(x) || NumberUtil::IsPOSITIVE_INFINITY(x))
        x = 0;
    Matrix m    = GetMatrix();
    Double newX = PixelsToTwips(x);
    Render::PointF     p((float)newX);
    p           = m.TransformByInverse(p);
    Render::PointF r   = pDocument->GetViewRect().TopLeft();
    p.x         -= r.x;
    p           = m.Transform(p);
    DisplayObjectBase::SetX(TwipsToPixels(p.x));
    if (pGeomData)
        pGeomData->X = Alg::IRound(newX);
}
}}
}   // namespace ns_Scaleform_GFx_TextField_SetX

// @f4 0x14229a660
namespace ns_Scaleform_GFx_TextField_SetXScale {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct TextField;

struct TextField
{
    void SetXScale(float xscale);
    uint8_t pad0[0xfc];
    int mfc; // +0xfc
};

void* Scaleform_GFx_DisplayObjectBase_GetRenderNode(TextField*);
void Scaleform_GFx_DisplayObjectBase_SetXScale(TextField*, float);
void* Scaleform_Render_TreeText_NotifyLayoutChanged(void*);

// src: PC_PDB_2019 0x14229a660
void TextField::SetXScale(float xscale)
{
    this->mfc |= 0x2000;
    void* result = Scaleform_GFx_DisplayObjectBase_GetRenderNode(this);
    Scaleform_Render_TreeText_NotifyLayoutChanged(result);
    Scaleform_GFx_DisplayObjectBase_SetXScale(this, xscale);
}
}   // namespace ns_Scaleform_GFx_TextField_SetXScale

// @f4 0x14229a6a0
namespace ns_Scaleform_GFx_TextField_SetY {
namespace Scaleform {
namespace Render {
template <class T> struct Point {
  T x, y;
  Point(T x_, T y_) : x(x_), y(y_) {}
};
template <class T> class __declspec(align(16)) Matrix2x4 {
public:
  T M[2][4];
  Matrix2x4(const Matrix2x4 &other) {
    M[0][0] = other.M[0][0];
    M[0][1] = other.M[0][1];
    M[0][2] = other.M[0][2];
    M[0][3] = other.M[0][3];
    M[1][0] = other.M[1][0];
    M[1][1] = other.M[1][1];
    M[1][2] = other.M[1][2];
    M[1][3] = other.M[1][3];
  }
  void SetInverse(const Matrix2x4 &other);
  Point<T> Transform(const Point<T> &p) const {
    Point<T> out(0,0);
    out.y = M[1][0]*p.x + M[1][1]*p.y + M[1][3];
    out.x = M[0][0]*p.x + M[0][1]*p.y + M[0][3];
    return out;
  }
  Matrix2x4 GetInverse() const {
    Matrix2x4 inv(*this);
    Matrix2x4 src(inv);
    inv.SetInverse(src);
    return inv;
  }
  Point<T> TransformByInverse(const Point<T> &p) const {
    Matrix2x4 inv = GetInverse();
    return inv.Transform(p);
  }
};
}

namespace Render { template<class T> class Rect { public: T x1,y1,x2,y2; }; namespace Text {
class DocView { public: const Rect<float>& GetViewRect(); };
} }
namespace GFx {
class DisplayObjectBase {
public:
    virtual ~DisplayObjectBase();
    virtual void Release();
    virtual const Render::Matrix2x4<float>& GetMatrix() const;
    char displayState[72];
    struct GeomDataType { int X,Y; } *pGeomData;
    virtual void SetY(double);
};
class TextField : public DisplayObjectBase {
    char interactiveState[136];
    Render::Text::DocView* pDocument;
public:
    void SetY(double y);
};
union NumberBits { double number; unsigned __int64 bits; };
inline bool IsNaN(double n) {
    NumberBits value; value.number=n;
    return (value.bits & 0x7ff0000000000000ULL)==0x7ff0000000000000ULL && (value.bits & 0xfffffffffffffULL)!=0;
}
inline bool IsNegativeInfinity(double n) {
    NumberBits value; value.number=n; return value.bits==0xfff0000000000000ULL;
}
inline bool IsPositiveInfinity(double n) {
    NumberBits value; value.number=n; return value.bits==0x7ff0000000000000ULL;
}
// src: PC_PDB_2019 0x14229a6a0
void TextField::SetY(double y) {
    if (IsNaN(y)) return;
    if (IsNegativeInfinity(y) || IsPositiveInfinity(y)) y = 0.0;
    y *= 20.0;
    const Render::Matrix2x4<float> matrix(GetMatrix());
    Render::Point<float> pos(0,float(y));
    Render::Point<float> pt=matrix.TransformByInverse(pos);
    pt.y -= pDocument->GetViewRect().y1;
    DisplayObjectBase::SetY(matrix.Transform(pt).y * 0.05f);
    if (pGeomData)
        pGeomData->Y = int(y > 0 ? y + 0.5 : y - 0.5);
}
}}
}   // namespace ns_Scaleform_GFx_TextField_SetY

// @f4 0x14229a8f0
namespace ns_Scaleform_GFx_TextField_SetYScale {
struct Object;

struct Object
{
    uint8_t pad0[0xfc];
    int mfc; // +0xfc
};

void* Scaleform_GFx_DisplayObjectBase_GetRenderNode(Object*);
void Scaleform_GFx_DisplayObjectBase_SetYScale(Object*, float);
void* Scaleform_Render_TreeText_NotifyLayoutChanged(void*);

void Scaleform_GFx_TextField_SetYScale(Object* apArg1, float apArg2)
{
    apArg1->mfc |= 0x2000;
    void* result = Scaleform_GFx_DisplayObjectBase_GetRenderNode(apArg1);
    Scaleform_Render_TreeText_NotifyLayoutChanged(result);
    Scaleform_GFx_DisplayObjectBase_SetYScale(apArg1, apArg2);
}
}   // namespace ns_Scaleform_GFx_TextField_SetYScale

// @f4 0x14229a980
namespace ns_Scaleform_GFx_TextField_TransformToTextRectSpace {
namespace Scaleform {
namespace Render {
template <class T> class Point
{
public:
    Point(T x, T y) { SetPoint(x, y); }
    Point() {}
    Point(const Point& point) { SetPoint(point); }
    const Point& operator=(const Point& point)
    {
        SetPoint(point);
        return *this;
    }
    void SetPoint(T newX, T newY)
    {
        x = newX;
        y = newY;
    }
    void SetPoint(const Point& point) { SetPoint(point.x, point.y); }
    T x, y;
};

template <class T> class Rect
{
public:
    Point<T> TopLeft() const { return Point<T>(x1, y1); }
    T x1, y1, x2, y2;
};

template <class T> class Matrix2x4
{
public:
    void TransformByInverse(Point<T>* result, const Point<T>& point) const;
    Point<T> TransformByInverse(const Point<T>& point) const
    {
        Point<T> transformed;
        TransformByInverse(&transformed, point);
        return transformed;
    }
    Point<T> Transform(const Point<T>& point) const
    {
        Point<T> transformed;
        Transform(&transformed, point);
        return transformed;
    }
    void Transform(Point<T>* result, const Point<T>& point) const
    {
        result->x = M[0][0] * point.x + M[0][1] * point.y + M[0][3];
        result->y = M[1][0] * point.x + M[1][1] * point.y + M[1][3];
    }
private:
    T M[2][4];
};

namespace Text {
class DocView
{
public:
    const Rect<float>& GetViewRect();
};
}
}

namespace GFx {
class Value
{
public:
    class DisplayInfo
    {
    public:
        enum Flag { V_x = 1, V_y = 2 };
        bool IsFlagSet(Flag flag) const { return (Flags & flag) != 0; }
        double GetX() const { return X; }
        double GetY() const { return Y; }

    private:
        double X, Y;
        unsigned char otherProperties[0xc4];
        unsigned short Flags;
    };
};

class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase();
    virtual void SetMatrix(const Render::Matrix2x4<float>&);
    virtual const Render::Matrix2x4<float>& GetMatrix() const;

protected:
    struct GeomDataType
    {
        int X, Y;
    };

    unsigned char objectState[0x48];
    GeomDataType* pGeomData;
};

class TextField : public DisplayObjectBase
{
public:
    Render::Point<float> TransformToTextRectSpace(const Value::DisplayInfo& info) const;

private:
    unsigned char textState[0x88];
    Render::Text::DocView* pDocument;
};

// src: PC_PDB_2019 0x14229a980
Render::Point<float> TextField::TransformToTextRectSpace(const Value::DisplayInfo& info) const
{
    const Render::Matrix2x4<float>& matrix = GetMatrix();
    Render::Point<float> point(
        info.IsFlagSet(Value::DisplayInfo::V_x) ? static_cast<float>(info.GetX() * 20.0) : static_cast<float>(pGeomData->X),
        info.IsFlagSet(Value::DisplayInfo::V_y) ? static_cast<float>(info.GetY() * 20.0) : static_cast<float>(pGeomData->Y));
    point = matrix.TransformByInverse(point);
    const Render::Point<float> origin = pDocument->GetViewRect().TopLeft();
    point.x -= origin.x;
    point.y -= origin.y;
    point = matrix.Transform(point);
    point.x = point.x * 0.05f;
    point.y = point.y * 0.05f;
    return point;
}
}
}
}   // namespace ns_Scaleform_GFx_TextField_TransformToTextRectSpace

// @f4 0x14229ab40
namespace ns_Scaleform_GFx_TextField_UpdateAndGetGeomData {
namespace Scaleform {
namespace Render {
template <class T> class Rect {
public:
    T x1, y1, x2, y2;
};
class Matrix2F {
public:
    float m[2][4];
};
namespace Text {
class DocView {
public:
    Rect<float> const& GetViewRect();
};
}
}
namespace GFx {
class DisplayObjectBase {
public:
    struct GeomDataType {
        int X;
        int Y;
        double XScale;
        double YScale;
        double Rotation;
        Render::Matrix2F OrigMatrix;
        double Z;
        double XRotation;
        double YRotation;
        double ZScale;
    };
    virtual ~DisplayObjectBase();
    virtual void SetMatrix(Render::Matrix2F const&);
    virtual Render::Matrix2F const& GetMatrix() const;
    GeomDataType& GetGeomData(GeomDataType&) const;
    void SetGeomData(GeomDataType const&);
};
class TextField : public DisplayObjectBase {
public:
    GeomDataType& UpdateAndGetGeomData(GeomDataType*, bool);
private:
    char displayData[0xd8];
    Render::Text::DocView* pDocument;
    char textState[0x14];
    unsigned int Flags;
};

// src: PC_PDB_2019 0x14229ab40
DisplayObjectBase::GeomDataType& TextField::UpdateAndGetGeomData(GeomDataType* output, bool forceUpdate)
{
    GetGeomData(*output);
    if (forceUpdate || (Flags & 0x2000)) {
        Render::Rect<float> const& view = pDocument->GetViewRect();
        float x = view.x1;
        float y = view.y1;
        Render::Matrix2F const& matrix = GetMatrix();
        double transformedX = double(matrix.m[0][0]) * x;
        double transformedY = double(matrix.m[1][0]) * x;
        transformedX += double(matrix.m[0][1]) * y;
        transformedY += double(matrix.m[1][1]) * y;
        transformedX += matrix.m[0][3];
        transformedY += matrix.m[1][3];
        output->X = static_cast<int>(transformedX > 0.0 ? transformedX + 0.5 : transformedX - 0.5);
        output->Y = static_cast<int>(transformedY > 0.0 ? transformedY + 0.5 : transformedY - 0.5);
        SetGeomData(*output);
        Flags &= ~0x2000u;
    }
    return *output;
}
}
}
}   // namespace ns_Scaleform_GFx_TextField_UpdateAndGetGeomData

// @f4 0x14229b4a0
namespace ns_Scaleform_Render_Text_DocView_DocumentListener_View_OnChanged {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_Text_DocView_DocumentListener_View_OnChanged() {
}
}   // namespace ns_Scaleform_Render_Text_DocView_DocumentListener_View_OnChanged

// @f4 0x14229b4b0
namespace ns_Scaleform_GFx_TextField_TextDocumentListener_View_OnChanged {
// src: PC_PDB_2019 0x14229b4b0

namespace Scaleform
{
namespace Render
{
class TreeNode
{
public:
    virtual ~TreeNode();
};

class TreeText : public TreeNode
{
public:
    void NotifyLayoutChanged();
};

namespace Text
{
class DocView
{
public:
    class DocumentListener
    {
    public:
        virtual void View_OnChanged(DocView& view);
    };
};
}
}

namespace GFx
{
class DisplayObjectBase
{
public:
    Render::TreeNode* GetRenderNode() const;
};

class TextField : public DisplayObjectBase
{
public:
    class TextDocumentListener : public Render::Text::DocView::DocumentListener
    {
    public:
        virtual void View_OnChanged(Render::Text::DocView& view);
    };

    // The listener is embedded in the text field after its display-object state; its engine
    // layout is not part of the shared include set, so the owner is reached from the prefix
    // length the listener is placed at.
    TextDocumentListener DocumentListener;
};
}
}

void Scaleform::GFx::TextField::TextDocumentListener::View_OnChanged(Scaleform::Render::Text::DocView& view)
{
    Scaleform::GFx::TextField* ptextField = (Scaleform::GFx::TextField*)((char*)this - 0x130);
    Scaleform::Render::TreeText* ptext = (Scaleform::Render::TreeText*)ptextField->GetRenderNode();
    ptext->NotifyLayoutChanged();
}
}   // namespace ns_Scaleform_GFx_TextField_TextDocumentListener_View_OnChanged

// @f4 0x14229b4d0
namespace ns_Scaleform_Render_Text_DocView_DocumentListener_View_OnHScroll {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_Text_DocView_DocumentListener_View_OnHScroll() {
}
}   // namespace ns_Scaleform_Render_Text_DocView_DocumentListener_View_OnHScroll

// @f4 0x14229b4e0
namespace ns_Scaleform_GFx_TextField_TextDocumentListener_View_OnHScroll {
struct Result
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
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
};

struct Object
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Result* unk20();
};

void Scaleform_GFx_TextField_TextDocumentListener_View_OnHScroll(uint8_t* base)
{
    uint8_t count = base[-0xc3];
    if (count == 0)
        return;

    uint8_t* objAddr = (uint8_t*)((uint32_t*)base + count);
    objAddr += -0x130;
    Object* obj = (Object*)objAddr;
    Result* result = obj->unk20();
    result->unke0();
}
}   // namespace ns_Scaleform_GFx_TextField_TextDocumentListener_View_OnHScroll

// @f4 0x14229b520
namespace ns_Scaleform_Render_Text_DocView_DocumentListener_View_OnLineFormat {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_Text_DocView_DocumentListener_View_OnLineFormat()
{
    return false;
}
}   // namespace ns_Scaleform_Render_Text_DocView_DocumentListener_View_OnLineFormat

// @f4 0x14229b670
namespace ns_Scaleform_Render_Text_DocView_DocumentListener_View_OnMaxScrollChanged {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_Text_DocView_DocumentListener_View_OnMaxScrollChanged() {
}
}   // namespace ns_Scaleform_Render_Text_DocView_DocumentListener_View_OnMaxScrollChanged

// @f4 0x14229b680
namespace ns_Scaleform_GFx_TextField_TextDocumentListener_View_OnMaxScrollChanged {
struct Result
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
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
};

struct Object
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Result* unk20();
};

void Scaleform_GFx_TextField_TextDocumentListener_View_OnMaxScrollChanged(uint8_t* base)
{
    uint8_t count = base[-0xc3];
    if (count == 0)
        return;

    uint8_t* objAddr = (uint8_t*)((uint32_t*)base + count);
    objAddr += -0x130;
    Object* obj = (Object*)objAddr;
    Result* result = obj->unk20();
    result->unke0();
}
}   // namespace ns_Scaleform_GFx_TextField_TextDocumentListener_View_OnMaxScrollChanged

// @f4 0x14229b6c0
namespace ns_Scaleform_Render_Text_DocView_DocumentListener_View_OnVScroll {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_Text_DocView_DocumentListener_View_OnVScroll() {
}
}   // namespace ns_Scaleform_Render_Text_DocView_DocumentListener_View_OnVScroll

// @f4 0x14229b6d0
namespace ns_Scaleform_GFx_TextField_TextDocumentListener_View_OnVScroll {
struct Result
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
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
};

struct Object
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Result* unk20();
};

void Scaleform_GFx_TextField_TextDocumentListener_View_OnVScroll(uint8_t* base)
{
    uint8_t count = base[-0xc3];
    if (count == 0)
        return;

    uint8_t* objAddr = (uint8_t*)((uint32_t*)base + count);
    objAddr += -0x130;
    Object* obj = (Object*)objAddr;
    Result* result = obj->unk20();
    result->unke0();
}
}   // namespace ns_Scaleform_GFx_TextField_TextDocumentListener_View_OnVScroll

// @f4 0x14229b710
namespace ns_Scaleform_Render_Text_DocView_DocumentListener_View_PrepareBidiText {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_Text_DocView_DocumentListener_View_PrepareBidiText()
{
    return false;
}
}   // namespace ns_Scaleform_Render_Text_DocView_DocumentListener_View_PrepareBidiText

// @f4 0x142b21350
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_GFx_TextField {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_TextField()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_GFx_TextField
