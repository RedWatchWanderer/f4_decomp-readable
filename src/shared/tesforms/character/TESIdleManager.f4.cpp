// Functions of shared/tesforms/character/TESIdleManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x1405aa020
namespace ns_IDLE_ANIM_ROOT_ctor {
class TESForm;

class BSFixedString
{
public:
	BSFixedString();
	BSFixedString(const char* apString);
	~BSFixedString();
	BSFixedString& operator=(BSFixedString&& arString);

	const char* pData;
};

template <class T>
class NiTMallocInterface
{
public:
	static T* Allocate(unsigned int uiNumElements) { return static_cast<T*>(malloc(sizeof(T) * uiNumElements)); }
};

template <class T, class TAlloc>
class NiTLargeArray
{
public:
	NiTLargeArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
	{
		m_uiMaxSize = uiMaxSize;
		m_uiGrowBy = uiGrowBy;
		m_uiSize = 0;
		m_uiESize = 0;
		if (m_uiMaxSize > 0)
		{
			m_pBase = TAlloc::Allocate(m_uiMaxSize);
		}
		else
		{
			m_pBase = 0;
		}
	}
	virtual ~NiTLargeArray();

	void SetSize(unsigned int uiMaxSize);
	void SetGrowBy(unsigned int uiGrowBy) { m_uiGrowBy = uiGrowBy; }

	T* m_pBase;
	unsigned int m_uiMaxSize;
	unsigned int m_uiSize;
	unsigned int m_uiESize;
	unsigned int m_uiGrowBy;
};

class NiFormArray : public NiTLargeArray<TESForm*, NiTMallocInterface<TESForm*> >
{
public:
	virtual ~NiFormArray();
};

// The number of action animations (no symbol yet).
extern unsigned int BGSAction_uiActionCount;

struct IDLE_ANIM_ROOT
{
	IDLE_ANIM_ROOT(const char* apBehaviorGraphName);

	NiFormArray ActionAnimA;
	NiFormArray LooseAnimA;
	BSFixedString BehaviorGraphName;
};

// src: PC_PDB_2019 0x1405aa020
IDLE_ANIM_ROOT::IDLE_ANIM_ROOT(const char* apBehaviorGraphName)
{
	BehaviorGraphName = BSFixedString(apBehaviorGraphName);
	ActionAnimA.SetSize(BGSAction_uiActionCount);
	ActionAnimA.SetGrowBy(1);
	LooseAnimA.SetSize(1);
	LooseAnimA.SetGrowBy(1);
}
}   // namespace ns_IDLE_ANIM_ROOT_ctor

// @f4 0x1405aa120
namespace ns_TESIdleManager_ctor {
class TESIdleManager;
extern TESIdleManager* BSTSingletonSDMBase_pinstanceS_30;
struct IdleSingletonTraits {};
struct IdleSingletonStaticBuffer {};
class IdleManagerSingleton : public IdleSingletonTraits, public IdleSingletonStaticBuffer {
public:
    IdleManagerSingleton() { BSTSingletonSDMBase_pinstanceS_30 = reinterpret_cast<TESIdleManager*>(this); }
};
void* NiMalloc(unsigned __int64);
template<class K, class V> class NiTMapItem;
template<class T> class DFALL {};
template<class Allocator, class K, class V> class NiTMapBase {
public:
    virtual ~NiTMapBase();
    unsigned int m_uiHashSize;
    NiTMapItem<K,V>** m_ppkHashTable;
    struct AntiBloatAllocator : Allocator {
        unsigned int m_uiCount;

    } m_kAllocator;
    NiTMapBase(unsigned int hashSize) {
        m_uiHashSize = hashSize;
        m_kAllocator.m_uiCount = 0;
        m_ppkHashTable = static_cast<NiTMapItem<K,V>**>(NiMalloc(hashSize * sizeof(NiTMapItem<K,V>*)));
        memset(m_ppkHashTable, 0, m_uiHashSize * sizeof(NiTMapItem<K,V>*));
    }
};
template<class K,class V> class NiTMap : public NiTMapBase<DFALL<NiTMapItem<K,V> >,K,V> {
public:
    NiTMap(unsigned int hashSize) : NiTMapBase<DFALL<NiTMapItem<K,V> >,K,V>(hashSize) {}
};
template<class Map,class V> class NiTStringTemplateMap : public Map {
public:
    bool m_bCopy;
    NiTStringTemplateMap(unsigned int hashSize, bool copy) : Map(hashSize), m_bCopy(copy) {}
};
template<class V> class NiTStringMap : public NiTStringTemplateMap<NiTMap<const char*,V>,V> {
public:
    NiTStringMap(unsigned int hashSize, bool copy) : NiTStringTemplateMap<NiTMap<const char*,V>,V>(hashSize,copy) {}
};
template<class V> class BSTCaseInsensitiveStringMap : public NiTStringMap<V> {
public:
    BSTCaseInsensitiveStringMap(unsigned int hashSize=37, bool copy=true) : NiTStringMap<V>(hashSize,copy) {}
    virtual ~BSTCaseInsensitiveStringMap();
};
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
template<class T> class IdleArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    IdleArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};
class IDLE_ANIM_ROOT;
class TESIdleForm;
class TESIdleManager : public IdleManagerSingleton {
public:
    BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT*> IdleArrayMap;
    IdleArray<TESIdleForm*> LoadedIdleArray;
    TESIdleManager();
};
// src: PC_PDB_2019 0x1405aa120
TESIdleManager::TESIdleManager() {}
}   // namespace ns_TESIdleManager_ctor

// @f4 0x1405aa1b0
namespace ns_TESIdleManager_dtor {
// src: PC_PDB_2019 0x1405aa1b0
// TESIdleManager::~TESIdleManager

class IDLE_ANIM_ROOT;

extern "C" void* BSTSingletonSDMBase_pinstanceS_30;

// The shared header does not declare the array destructors yet; they are
// called through their placeholders, as the header says to.
void BSTArrayBase_dtor(BSTArrayBase* self);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self);

// ---- engine map types -------------------------------------------------

template <class Key, class T>
class NiTMap
{
public:
    virtual ~NiTMap();

protected:
    void* m_lists;        // +0x08
    uint32_t m_hashSize;  // +0x10
    uint32_t m_numItems;  // +0x14
    void* m_freeList;     // +0x18
    uint32_t m_numFree;   // +0x20
    uint32_t m_pad;       // +0x24
};

template <class Parent, class T>
class NiTStringTemplateMap : public Parent
{
public:
    virtual ~NiTStringTemplateMap();
};

template <class T>
class BSTCaseInsensitiveStringMap
    : public NiTStringTemplateMap<NiTMap<const char*, T>, T>
{
public:
    ~BSTCaseInsensitiveStringMap() {}
};

// ---- engine array type ------------------------------------------------

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

    T* m_items;
};

// ---- the manager ------------------------------------------------------

template <class T>
class BSTSingletonSDM
{
public:
    ~BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_30 = 0; }
};

class TESIdleManager : public BSTSingletonSDM<TESIdleManager>
{
public:
    ~TESIdleManager();

    void DestroyRootIdleArrays();

    uint64_t unk00;                                                // +0x00
    BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT*> idleAnimRootMap;  // +0x08
    BSTArray<IDLE_ANIM_ROOT*> idleAnimRoots;                       // +0x30
};

TESIdleManager::~TESIdleManager()
{
    DestroyRootIdleArrays();
}
}   // namespace ns_TESIdleManager_dtor

// @f4 0x1405aa3b0
namespace ns_TESIdleManager_InitLoadedIdles {
class TESForm {
public:
    virtual ~TESForm();
    void *sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    bool GetInitialized() const { return (formFlags >> 3) & 1; }
    void InitItem();
};

class TESIdleForm : public TESForm {
public:
    bool InitParents(bool abForcePrevOnNext);
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    struct IteratorBase {
        ~IteratorBase() {}
    };
    class iterator : public IteratorBase {
    public:
        T *current;
        iterator(T *p) : current(p) {}
        T &operator*() const { return *current; }
        iterator &operator++() {
            ++current;
            return *this;
        }
        bool operator!=(const iterator &other) const { return current != other.current; }
    };
    T *entries() const { return static_cast<T *>(data); }
    iterator begin() const { return size == 0 ? 0 : entries(); }
    iterator end() const { return size == 0 ? 0 : entries() + size; }
    T *RemoveFast(T *it, unsigned int count = 1) {
        unsigned int index = static_cast<unsigned int>(it - entries());
        unsigned int remaining = size - index - count;
        unsigned int moveCount = remaining < count ? remaining : count;
        MoveItems(data, index, size - moveCount, moveCount, sizeof(T));
        size -= count;
        return size == 0 ? 0 : entries() + index;
    }
};

class TESIdleManager {
public:
    char singleton[8];
    char IdleArrayMap[0x28];
    BSTArray<TESIdleForm *> LoadedIdleArray;
    void InitLoadedIdles();
};

// src: PC_PDB_2019 0x1405aa3b0
void TESIdleManager::InitLoadedIdles() {
    BSTArray<TESIdleForm *> *pArray = &LoadedIdleArray;
    for (BSTArray<TESIdleForm *>::iterator it = pArray->begin(); pArray && it != pArray->end();) {
        TESIdleForm *pIdle = *it;
        if (pIdle && !pIdle->GetInitialized()) {
            pIdle->InitItem();
            ++it;
        } else {
            it = pArray->RemoveFast(it.current);
        }
    }
    for (BSTArray<TESIdleForm *>::iterator it = pArray->begin(); pArray && it != pArray->end();) {
        TESIdleForm *pIdle = *it;
        if (pIdle && pIdle->InitParents(false))
            it = pArray->RemoveFast(it.current);
        else
            ++it;
    }
}
}   // namespace ns_TESIdleManager_InitLoadedIdles

// @f4 0x1405aa690
namespace ns_TESIdleManager_DestroyRootIdleArrays {
extern void NiFree_void(void*);
template<class T>class NiTMallocInterface {};
template<class T,class A>class NiTLargeArray {public:virtual ~NiTLargeArray(){NiFree_void(data);}T* data;unsigned int capacity,size,filled,growth;T NiFormArray_GetFormAt(unsigned int);};
struct String {void* field0;void BSFixedString_dtor();~String(){BSFixedString_dtor();}};
extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct Value {NiTLargeArray<TESForm*,NiTMallocInterface<TESForm*>> first,second;String name;static void operator delete(void* p){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.Deallocate(p,false);}};
struct Node {Node* next;unsigned __int64 key;Value* value;};
struct Map {virtual void slot0();virtual unsigned int Hash(unsigned __int64)const;unsigned int buckets;Node** table;unsigned int count;Node* First()const{for(unsigned int i=0;i<buckets;++i)if(table[i])return table[i];return 0;}void Next(Node*& pos,Value*& value)const{Node* item=pos;value=item->value;if(item->next){pos=item->next;return;}unsigned int i=Hash(item->key);for(++i;i<buckets;++i){item=table[i];if(item){pos=item;return;}}pos=0;}void NiTMapBase_RemoveAll_TESIdleManager();};
struct OwnedPointers:BSTArrayHeapAllocator,BSTArrayBase {TESForm** begin(){if(!size)return 0;return (TESForm**)data;}TESForm** end(){if(!size)return 0;return (TESForm**)data+size;}void Clear(){for(TESForm** p=begin(),**last=end();p!=last;++p)if(*p)delete *p;if(data){Deallocate();size=0;}}};
struct Owner {void* field0;Map map;void* field28;OwnedPointers extras;void TESIdleManager_DestroyRootIdleArrays();};
void Owner::TESIdleManager_DestroyRootIdleArrays(){Node* pos=map.First();while(pos){Value* value;map.Next(pos,value);if(value){unsigned int count=value->first.size;for(unsigned int i=0;i<count;++i){TESForm* form=value->first.NiFormArray_GetFormAt(i);if(form)delete form;}count=value->second.size;for(unsigned int i=0;i<count;++i){TESForm* form=value->second.NiFormArray_GetFormAt(i);if(form)delete form;}delete value;}}extras.Clear();map.NiTMapBase_RemoveAll_TESIdleManager();}
}   // namespace ns_TESIdleManager_DestroyRootIdleArrays

// @f4 0x1405aad20
namespace ns_TESIdleManager_GetIdleAnimRootOverrides {
// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    ~BSFixedString();
    const char* QString() const;

    const char* data;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTArray on the scrap heap.  src: PC_PDB_2019 0x1405aad20 (parameter type)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:

    explicit BSScrapArray(uint32_t count)
    {
        heap = nullptr;
        data = nullptr;
        capacity = 0;
        BSTArrayBase_ctor(this);
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, count, sizeof(T));
    }
    ~BSScrapArray()
    {
        T* items = static_cast<T*>(data);
        if (items) {
            DestroyItems(items, size);
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    static void DestroyItems(T* items, uint32_t count)
    {
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
    }

    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = 0xffffffff;
        for (int i = 0; static_cast<uint32_t>(i) < size; ++i) {
            if (index != 0xffffffff) {
                break;
            }
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }


    uint32_t Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(item);
        }
        return index;
    }
};

class IDLE_ANIM_ROOT;

// A placed reference.  src: RTTI
class TESObjectREFR {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual void Unk1D0();
    virtual void Unk1D8();
    virtual void Unk1E0();
    virtual void Unk1E8();
    virtual void Unk1F0();
    virtual void Unk1F8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2A0();
    virtual void Unk2A8();
    virtual void Unk2B0();
    virtual void Unk2B8();
    virtual void Unk2C0();
    virtual void Unk2C8();
    virtual void Unk2D0();
    virtual void Unk2D8();
    virtual void Unk2E0();
    virtual void Unk2E8();
    virtual void Unk2F0();
    virtual void Unk2F8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3A0();
    virtual void Unk3A8();
    virtual void Unk3B0();
    virtual void Unk3B8();
    virtual void Unk3C0();
    virtual void Unk3C8();
    virtual void Unk3D0();
    virtual void Unk3D8();
    virtual void Unk3E0();
    virtual void Unk3E8();
    virtual void Unk3F0();
    virtual void Unk3F8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual void Unk460();
    virtual void Unk468();
    virtual void Unk470();
    virtual void Unk478();
    virtual void Unk480();
    virtual void Unk488();
    virtual void Unk490();
    virtual void Unk498();
    virtual void Unk4A0();

    // Fills overrides with the names of the reference's idle overrides.
    virtual bool Unk4A8(BSScrapArray<BSFixedString>& overrides) const;
};

// The idle animation trees.  src: PC_PDB_2019 0x1405aad20
class TESIdleManager {
public:
    IDLE_ANIM_ROOT* GetIdleAnimRoot(const char* name) const;
    bool GetIdleAnimRootOverrides(const TESObjectREFR& arRefr, BSScrapArray<IDLE_ANIM_ROOT*>& arOverrideA) const;
};

// Collects the idle trees named by the reference's overrides into arOverrideA (each once); true when any was found.
// src: PC_PDB_2019 0x1405aad20
bool TESIdleManager::GetIdleAnimRootOverrides(const TESObjectREFR& arRefr, BSScrapArray<IDLE_ANIM_ROOT*>& arOverrideA) const
{
    BSScrapArray<BSFixedString> idleOverrideA(16);
    bool result = false;
    if (arRefr.Unk4A8(idleOverrideA)) {
        for (uint32_t i = 0; i < idleOverrideA.size; ++i) {
            IDLE_ANIM_ROOT* root = GetIdleAnimRoot(idleOverrideA[i].QString());
            if (root) {
                result = arOverrideA.GetItemIndex(root) != 0xffffffff || arOverrideA.Add(root) != 0xffffffff || result;
            }
        }
    }
    return result;
}
}   // namespace ns_TESIdleManager_GetIdleAnimRootOverrides

// @f4 0x1405ab380
namespace ns_TESIdleManager_HasAction {
class ScrapHeap;      // src: PDB 1.10.155
class TESForm;        // src: PDB 1.10.155
class TESObjectREFR;  // src: PDB 1.10.155

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable`  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// BSScrapArrayAllocator: the heap block of an array taken from the thread's scrap heap.  // src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;  // +0x00
    void* pBuffer;          // +0x08
    uint32_t uiAllocSize;   // +0x10
};

// NiFormArray: a growing array of form pointers.  // src: PDB 1.10.155
class NiFormArray
{
public:
    void* __vftable;     // +0x00
    TESForm** pBase;     // +0x08
    uint32_t uiMaxSize;  // +0x10
    uint32_t uiSize;     // +0x14
    uint32_t uiElemSize; // +0x18
    uint32_t uiGrowBy;   // +0x1c
};

// IDLE_ANIM_ROOT: the animation roots that belong to one idle.  // src: PDB 1.10.155
struct IDLE_ANIM_ROOT
{
    NiFormArray ActionAnimA; // +0x00
    NiFormArray LooseAnimA;  // +0x20
    void* BehaviorGraphName; // +0x40
};

// BGSKeyword: the form half of an action.  // src: PDB 1.10.155
struct BGSKeyword
{
    char form[0x28]; // TESForm base, not modelled here
};

// BGSAction: an actor action; uiIndex selects its entry in the animation tables.  // src: PDB 1.10.155
struct BGSAction : BGSKeyword
{
    uint32_t uiIndex; // +0x28
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* vftable;               // +0x00
    BSScrapArrayAllocator* pAllocator; // +0x08

    explicit ScrapAllocatorFunctor(BSScrapArrayAllocator* apAllocator)
        : vftable(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable), pAllocator(apAllocator)
    {
    }
};

// BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
void BSTArrayBase_ctor(BSTArrayBase* apBase);
// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
bool BSTArrayBase_InitialReserve(BSTArrayBase* apBase, ScrapAllocatorFunctor* arFunctor, uint32_t auiReserveSize, uint32_t auiElemSize);
// BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
void BSTArrayBase_dtor(BSTArrayBase* apBase);
// BSScrapArrayAllocator::Deallocate  // src: PDB 1.10.155
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* apAllocator);
// NiFormArray::GetFormAt  // src: PDB 1.10.155
TESForm* NiFormArray_GetFormAt(NiFormArray* apForms, uint32_t auiIndex);

// BSTArray<IDLE_ANIM_ROOT*, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct IdleAnimRootArray : BSScrapArrayAllocator, BSTArrayBase
{
    explicit IdleAnimRootArray(uint32_t auiReserve)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(static_cast<BSTArrayBase*>(this));

        ScrapAllocatorFunctor functor(this);
        BSTArrayBase_InitialReserve(static_cast<BSTArrayBase*>(this), &functor, auiReserve, sizeof(IDLE_ANIM_ROOT*));
    }

    ~IdleAnimRootArray()
    {
        if (pBuffer != nullptr)
        {
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(static_cast<BSTArrayBase*>(this));
    }

    IDLE_ANIM_ROOT*& operator[](uint32_t auiIndex)
    {
        return static_cast<IDLE_ANIM_ROOT**>(pBuffer)[auiIndex];
    }
};

class TESIdleManager;

// TESIdleManager::GetIdleAnimRoot  // src: PDB 1.10.155
IDLE_ANIM_ROOT* TESIdleManager_GetIdleAnimRoot_TESObjectREFR(TESIdleManager* apManager, const TESObjectREFR* apActionRef);
// TESIdleManager::GetIdleAnimRootOverrides  // src: PDB 1.10.155
void TESIdleManager_GetIdleAnimRootOverrides(TESIdleManager* apManager, const TESObjectREFR* apActionRef, IdleAnimRootArray* apRoots);

class TESIdleManager
{
public:
    bool HasAction(const TESObjectREFR* apActionRef, const BGSAction* apAction); // src: PC_PDB_2019 0x1405ab380

private:
    char idleArrayMap[0x40];   // IdleArrayMap
    char loadedIdleArray[0x18]; // LoadedIdleArray
};

// Whether the action has an animation root on the reference or on one of its override roots.
bool TESIdleManager::HasAction(const TESObjectREFR* apActionRef, const BGSAction* apAction)
{
    if (apActionRef == nullptr || apAction == nullptr)
        return false;

    IDLE_ANIM_ROOT* pIdleAnimRoot = TESIdleManager_GetIdleAnimRoot_TESObjectREFR(this, apActionRef);
    if (pIdleAnimRoot != nullptr && NiFormArray_GetFormAt(&pIdleAnimRoot->ActionAnimA, apAction->uiIndex) != nullptr)
        return true;

    bool hasAction = false;
    IdleAnimRootArray overrideA(0x10);
    TESIdleManager_GetIdleAnimRootOverrides(this, apActionRef, &overrideA);
    for (uint32_t i = 0; i < overrideA.size; ++i)
    {
        if (hasAction)
            break;

        IDLE_ANIM_ROOT* pRoot = overrideA[i];
        hasAction = pRoot != nullptr && NiFormArray_GetFormAt(&pRoot->ActionAnimA, apAction->uiIndex) != nullptr;
    }
    return hasAction;
}
}   // namespace ns_TESIdleManager_HasAction

// @f4 0x1405abdd0
namespace ns_GetEventsFromIdles {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;
class TESFile;
class NiFormArray;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::SetAllocSize  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

// The files that define a form.  src: PC_PDB_2019 TESForm (field type)
class TESFileContainer {
public:
    TESFile** pArray;
};

// src: PC_PDB_2019 TESForm (layout)
class TESForm {
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// A list of conditions.  src: PC_PDB_2019 TESIdleForm (field type)
class TESCondition {
public:
    void* pHead;
};

// src: PC_PDB_2019 IDLE_DATA
struct IDLE_DATA {
    uint8_t cLoopMin;
    uint8_t cLoopMax;
    uint8_t cFlags;
    uint16_t sReplayDelay;
};

// An idle animation form.  src: PC_PDB_2019 TESIdleForm
class TESIdleForm : public TESForm {
public:
    TESCondition Conditions;
    IDLE_DATA data;
    NiFormArray* pChildIdles;
    TESIdleForm* pParentIdle;
    TESIdleForm* pPrevIdle;
    BSFixedString BehaviorGraphName;
    BSFixedString AnimEventName;
    BSFixedString AnimFileName;
};

// A BSScrapArray<TESIdleForm*>.  src: PC_PDB_2019 0x1405abdd0 (parameter type)
class Unknown_IdleArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    TESIdleForm* const& operator[](uint32_t index) const { return static_cast<TESIdleForm* const*>(pBuffer)[index]; }
};

// A BSScrapArray<BSFixedString>.  src: PC_PDB_2019 0x1405abdd0 (parameter type)
class Unknown_EventArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Reserve(uint32_t count)
    {
        uint32_t newSize = size + count;
        if (newSize > uiAllocSize) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            functor.allocator = this;
            BSTArrayBase_SetAllocSize(this, functor, uiAllocSize, newSize, sizeof(BSFixedString));
        }
    }

    void Add(const BSFixedString& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BSFixedString*>(pBuffer) + index) BSFixedString(item);
        }
    }
};

// Adds the animation event of each idle to arOutEvents.  src: PC_PDB_2019 0x1405abdd0 (GetEventsFromIdles, in an anonymous namespace)
void GetEventsFromIdles_BSScrapArray_TESIdleForm_BSScrapArray_BSFixedString(const Unknown_IdleArray& arIdles, Unknown_EventArray& arOutEvents)
{
    arOutEvents.Reserve(arIdles.size);
    for (uint32_t i = 0; i < arIdles.size; ++i) {
        if (arIdles[i]) {
            arOutEvents.Add(arIdles[i]->AnimEventName);
        }
    }
}
}   // namespace ns_GetEventsFromIdles

// @f4 0x1405ac280
namespace ns_BSTArray_ConditionalRemove_lambda_88342bdd_bool {
extern "C" void TESForm_InitItem(void* form);

struct TESForm {
    uint8_t pad00[0x10];
    uint32_t formFlags;
};

struct Ctx {
    int operator()(TESForm* form, bool& remove) const {
        if (!form || ((uint8_t)(form->formFlags >> 3) & 1)) {
            remove = true;
            return 1;
        }
        TESForm_InitItem(form);
        remove = false;
        return 1;
    }
};

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    TESForm** Data() const { return static_cast<TESForm**>(data); }

    struct Iter {
        TESForm** ptr;
        Iter(TESForm** p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx& ctx, bool fastRemove);
};

// Initializes valid non-initialized forms and removes null or already-initialized entries.
// src: PC_PDB_2019 0x1405ac280
void Array::ForEachRemovable(Ctx& ctx, bool fastRemove) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = ctx(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (fastRemove) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(TESForm*));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(TESForm*));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_88342bdd_bool
