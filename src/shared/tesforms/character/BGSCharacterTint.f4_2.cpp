// Functions of shared/tesforms/character/BGSCharacterTint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1402a5c40
namespace ns_BGSCharacterTint_Template_Groups_AddGroup {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initState);

void BGSLocalizedString_ctor(void* object);
void BGSLocalizedString_SetString(void* object, void* source);
void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* arrayBase);

// Returns the heap, setting it up on first use.
inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The 0x28-byte entry this function creates.
struct EntryBase {
    EntryBase() { BGSLocalizedString_ctor(this); }
    void* header;
};

struct Entry : EntryBase {
    static void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }

    Entry() : index(-1), count(0) {}

    int32_t index;
    uint32_t count;
    struct Items {
        Items()
        {
            BSTArrayHeapAllocator_ctor(&allocator);
            BSTArrayBase_ctor(&base);
        }
        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
    } items;
};

// An array of entry pointers.
struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* BGSCharacterTint_Template_Groups_AddGroup(void* source);
};

// Creates an entry, copies it from source when one is given, and appends it.
Entry* EntryList::BGSCharacterTint_Template_Groups_AddGroup(void* source)
{
    Entry* entry = new Entry;
    if (source) {
        BGSLocalizedString_SetString(entry, source);
    }
    uint32_t index = base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&allocator), allocator.capacity, sizeof(Entry*));
    if (index != 0xFFFFFFFF) {
        new (&static_cast<Entry**>(allocator.data)[index]) Entry*(entry);
    }
    return entry;
}
}   // namespace ns_BGSCharacterTint_Template_Groups_AddGroup

// @f4 0x1402a9db0
namespace ns_BGSCharacterTint_Template_Group_dtor {
// src: PC_PDB_2019 0x1402a9db0
// BGSCharacterTint::Template::Group::~Group() (Shared/TESForms/Character/BGSCharacterTint.cpp): frees the entry list,
// then the localized name.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: symbol map (~BSFixedStringCS is bound)
class BSFixedStringCS
{
public:
    ~BSFixedStringCS();

    const char* data;
};

// src: PC_PDB_2019 (BGSLocalizedString)
class BGSLocalizedString
{
public:
    BSFixedStringCS kString;
};

// src: PC_PDB_2019 (BGSCharacterTint)
class BGSCharacterTint
{
public:
    class Template
    {
    public:
        class Entry;

        // src: PC_PDB_2019 (BGSCharacterTint::Template::Group)
        class Group
        {
        public:
            ~Group();

            BGSLocalizedString Name;                                    // 00
            unsigned int ID;                                            // 08
            unsigned int ChargenIndex;                                  // 0c
            BSTArray<Entry*, BSTArrayHeapAllocator> EntriesA;           // 10
        };
    };
};

BGSCharacterTint::Template::Group::~Group()
{
}
}   // namespace ns_BGSCharacterTint_Template_Group_dtor

// @f4 0x1402aa110
namespace ns_BSContainer_ArrayElementDeleter_operator_call_Group {
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apFence);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class BSFixedStringCS
{
public:
    ~BSFixedStringCS();

    const char* pData;
};

class BGSLocalizedString : public BSFixedStringCS
{
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };

    template <class T>
    struct ArrayElementDeleter
    {
        ForEachResult operator()(T* apThing);
    };
}

namespace BGSCharacterTint
{
    class Template
    {
    public:
        class Entry;

        class Group
        {
        public:
            static void operator delete(void* apMemory)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Instance_cbuffer.Deallocate(apMemory, false);
            }

            BGSLocalizedString Name;
            unsigned int ID;
            unsigned int ChargenIndex;
            BSTArray<Entry*> EntriesA;
        };
    };
}

// src: PC_PDB_2019 0x1402aa110
template <>
BSContainer::ForEachResult BSContainer::ArrayElementDeleter<BGSCharacterTint::Template::Group>::operator()(BGSCharacterTint::Template::Group* apThing)
{
    delete apThing;
    return kContinue;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_operator_call_Group
