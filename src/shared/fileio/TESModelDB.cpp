// Functions of shared/fileio/TESModelDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x140137300
namespace ns_TESModelDB_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESModelDB_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESModelDB_lambda_3917b636_operator_call

// @f4 0x140137350
namespace ns_TESModelDB_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESModelDB_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESModelDB_lambda_4b841932_operator_call

// @f4 0x1401373a0
namespace ns_TESModelDB_QueueTextureSet {
struct TESModel;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct TESModel
{
    uint8_t pad0[0xf];
    unsigned char mf;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    uint8_t pad0[0x80];
    unsigned char m80;
};

struct Object4
{
    Object5* m0;
};

struct Object5
{
    uint8_t pad0[0x80];
    unsigned char m80;
};

struct Object6
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30;
};

struct Object7
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30;
};

struct StackObj20
{
    void* m0;
    Object6* m8;
    void* m10;
    int m18;
};

struct StackObj40
{
    void* m0;
    Object7* m8;
    void* m10;
    int m18;
};

extern unsigned char BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_vftable[];
extern unsigned char BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles_vftable[];
Object2* BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_operator_arrow(void*, TESModel*, int);
Object4* BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles_operator_arrow(void*);
void TESModel_QueueMaterials(void*, void*);
void TESModel_QueueTextures(void*, void*, int);
void QueuedFile_QueueMe(void*);

void TESModelDB_QueueTextureSet(void* apThis, TESModel* apTESModel, unsigned int aTextureLoadLevel)
{
    StackObj40 queuedtex;
    StackObj20 queuedmat;
    if (apThis == 0)
        return;
    if (apTESModel == 0)
        goto L_115;
    unsigned int level = aTextureLoadLevel;
    TESModel* model = apTESModel;
    void* db = apThis;
    unsigned char flags = apTESModel->mf;
    (&queuedtex.m8)[0] = 0;
    (&queuedtex.m10)[0] = model;
    (&queuedtex.m0)[0] = BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_vftable;
    (&queuedtex.m18)[0] = flags;
    Object2* result = BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_operator_arrow(&queuedtex, model, level);
    (&result->m0->m80)[0] = 0;
    TESModel_QueueTextures(db, &queuedtex, level);
    unsigned char flags2 = model->mf;
    (&queuedmat.m0)[0] = BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles_vftable;
    (&queuedmat.m18)[0] = flags2;
    (&queuedmat.m8)[0] = 0;
    (&queuedmat.m10)[0] = model;
    Object4* result3 = BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles_operator_arrow(&queuedmat);
    (&result3->m0->m80)[0] = 0;
    TESModel_QueueMaterials(db, &queuedmat);
    Object6* ptr = queuedmat.m8;
    (&queuedmat.m0)[0] = BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles_vftable;
    if (ptr != 0)
    {
        QueuedFile_QueueMe(ptr);
        ptr = queuedmat.m8;
        if (ptr != 0)
        {
            long count0 = _InterlockedDecrement((long*)&ptr->m30);
            if (count0 == 0)
            {
                Object6* obj = ptr;
                obj->vf0(1);
            }
        }
    }
    Object7* ptr2 = queuedtex.m8;
    (&queuedtex.m0)[0] = BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_vftable;
    if (ptr2 != 0)
    {
        QueuedFile_QueueMe(ptr2);
        ptr2 = queuedtex.m8;
        if (ptr2 != 0)
        {
            if (_InterlockedDecrement((long*)&ptr2->m30) == 0)
            {
                Object7* obj2 = ptr2;
                obj2->vf0(1);
            }
        }
    }
L_115: ;
}
}   // namespace ns_TESModelDB_QueueTextureSet

// @f4 0x1401374d0
namespace ns_TESModelDB_Request {
extern "C" void TESModelDB_QueueTextureSet(void* self, void* a, uint32_t b);
extern "C" void BSModelDB_Request(void* self, void* a, void* b, uint32_t c);

struct Cls {
    void* vtable;
};

extern "C" void TESModelDB_Request(Cls* self, void* a, uint8_t* b, void* d)
{
    uint32_t r8d = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(d) + 4);
    TESModelDB_QueueTextureSet(self, b, r8d);
    void** vt = *reinterpret_cast<void***>(self);
    uint8_t bl = b[0xF];
    void* result = reinterpret_cast<void* (*)(void*)>(vt[7])(self);
    BSModelDB_Request(result, a, d, bl);
}
}   // namespace ns_TESModelDB_Request

// @f4 0x140137540
namespace ns_TESModelDB_ExistsIn {
struct FileSystem;

struct FilePath
{
    void* name;
    uint32_t hash;
};

char* BSResource_PrepareName(char* buffer, uint32_t capacity, const char* path, const char* prefix);
FilePath* BSResource_ID_ctor_char_BSResourceID(FilePath* result, const char* path);
bool BSResource_IEntryDB_ExistsIn(FileSystem* fileSystem, const FilePath* path);
extern FileSystem* BSTSingletonSDMBase_pinstanceS_BSModelDB;

struct RelativeMeshPath
{
    char buffer[260];
    const char* path;

    explicit RelativeMeshPath(const char* source)
    {
        path = BSResource_PrepareName(buffer, sizeof(buffer), source, "meshes\\");
    }

    const char* GetPath() const { return path; }
};

bool TESModelDB_ExistsIn(const char* source)
{
    RelativeMeshPath meshPath(source);
    FileSystem* fileSystem = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    FilePath path;
    return BSResource_IEntryDB_ExistsIn(fileSystem, BSResource_ID_ctor_char_BSResourceID(&path, meshPath.GetPath()));
}
}   // namespace ns_TESModelDB_ExistsIn

// @f4 0x1401375a0
namespace ns_TESModelDB_InitSDM {
// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage (cbuffer)
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence (uiinitFence)

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(BSFixedString&& arString) throw();

    const char* pString;
};

namespace BSModelDB
{
    class BSModelProcessor;
}

extern BSModelDB::BSModelProcessor* BSTSingletonExplicit_BSModelDB_BSModelProcessor_QinstancePtr_pInstanceS;   // BSTSingletonExplicit<BSModelDB::BSModelProcessor>::pInstanceS

// src: PC_PDB_2019 (BSTSingletonExplicit<T>)
template <class T>
class BSTSingletonExplicit
{
public:
    BSTSingletonExplicit() { BSTSingletonExplicit_BSModelDB_BSModelProcessor_QinstancePtr_pInstanceS = static_cast<T*>(this); }
};

namespace BSModelDB
{
    // src: PC_PDB_2019 (BSModelDB::BSModelProcessor)
    class __declspec(novtable) BSModelProcessor : public BSTSingletonExplicit<BSModelProcessor>
    {
    public:
        virtual ~BSModelProcessor();

        static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
        static void operator delete(void* apMemory);
    };

    void InitSDM() throw();
}

extern const void* const TESModelDB_TESProcessor_vftable[];   // TESModelDB::`anonymous namespace'::TESProcessor vftable

namespace TESModelDB
{
    namespace
    {
        // src: PC_PDB_2019 (TESModelDB::`anonymous namespace'::TESProcessor)
        class __declspec(novtable) TESProcessor : public BSModelDB::BSModelProcessor
        {
        public:
            TESProcessor() throw()
            {
                *reinterpret_cast<const void* const**>(this) = TESModelDB_TESProcessor_vftable;
            }
        };
    }

    void InitSDM();
}

extern BSFixedString BSModelDB_ErrorObjectName;   // the error marker model name

// src: PC_PDB_2019 0x1401375a0
void TESModelDB::InitSDM()
{
    MemoryContextScope scope(0x10);
    new TESProcessor();
    BSModelDB_ErrorObjectName = BSFixedString("Meshes\\Marker_Error.NIF");
    BSModelDB::InitSDM();
}
}   // namespace ns_TESModelDB_InitSDM

// @f4 0x140137680
namespace ns_TESModelDB_KillSDM {
uint64_t BSModelDB_KillSDM();
class DispatchInterface_21 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint64_t BSTSingletonExplicit_BSModelDB_BSModelProcessor_QinstancePtr_pInstanceS;

uint64_t TESModelDB_KillSDM()
{
    const uint64_t callResult1 = BSModelDB_KillSDM();
    const uint64_t value2 = BSTSingletonExplicit_BSModelDB_BSModelProcessor_QinstancePtr_pInstanceS;
    if (value2 == 0) {
        return callResult1;
    }
    return reinterpret_cast<DispatchInterface_21*>(value2)->Invoke(1);
}
}   // namespace ns_TESModelDB_KillSDM

// @f4 0x1401376b0
namespace ns_TESModelDB_TESQueuedHandles_AddRequest {
// Stand-ins (Q5 flagged until include/ has the classes).
class LocalP2 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void* Slot7();
};

struct LocalP3 {
    uint32_t u00;       // +0x00
    uint32_t f4;        // +0x04
};

extern void TESModelDB_QueueTextureSet(void*, void*, uint32_t);
extern void* BSModelDB_QueuedHandles_AddRequest(void*, void*, void*);

void* TESModelDB_TESQueuedHandles_AddRequest(void* p1, LocalP2* p2, LocalP3* p3)
{
    void* v = p2->Slot7();
    TESModelDB_QueueTextureSet(p2, p1, p3->f4);
    return BSModelDB_QueuedHandles_AddRequest(p1, v, p3);
}
}   // namespace ns_TESModelDB_TESQueuedHandles_AddRequest

// @f4 0x140137710
namespace ns_TESModelDB_TESQueuedHandles_AddRequest_char {
extern "C" void TESModelDB_QueueTextureSet(void* self, void* arg2, uint32_t arg3);
extern "C" void BSModelDB_QueuedHandles_AddRequest(void* self, void* arg2, void* arg3);

extern "C" void TESModelDB_TESQueuedHandles_AddRequest_char(void* self, void* arg2, void* arg3, void* arg4)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg4) + 4);
    TESModelDB_QueueTextureSet(arg2, self, count);
    BSModelDB_QueuedHandles_AddRequest(self, arg3, arg4);
}
}   // namespace ns_TESModelDB_TESQueuedHandles_AddRequest_char

// @f4 0x140137770
namespace ns_TESModelDB_lambda_099559f4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESModelDB_lambda_099559f4_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESModelDB_lambda_099559f4_operator_call

// @f4 0x1401377f0
namespace ns_TESModelDB_lambda_4e07e778_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESModelDB_lambda_4e07e778_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESModelDB_lambda_4e07e778_operator_call

// @f4 0x140137880
namespace ns_TESModelDB_lambda_b8a5e4f1_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESModelDB_lambda_b8a5e4f1_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESModelDB_lambda_b8a5e4f1_operator_call

// @f4 0x1401378d0
namespace ns_TESModelDB_lambda_b8a5e4f1_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESModelDB_lambda_b8a5e4f1_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESModelDB_lambda_b8a5e4f1_helper_func_cdecl

// @f4 0x140137950
namespace ns_TESModelDB_lambda_0622fedc_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESModelDB_lambda_0622fedc_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TESModelDB_lambda_0622fedc_operator_call

// @f4 0x140137970
namespace ns_TESModelDB_lambda_0622fedc_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESModelDB_lambda_0622fedc_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_TESModelDB_lambda_0622fedc_helper_func_cdecl

// @f4 0x140137a50
namespace ns_TESModelDB_NameContext_ctor {
struct Object {
    uint8_t unknown000[0x108];
    void* unknown108;
};

void* BSResource_PrepareName(Object* object, int size, const char* name, const char* directory);

Object* TESModelDB_NameContext_ctor(Object* object, const char* name)
{
    object->unknown108 = BSResource_PrepareName(object, 0x104, name, "meshes\\");
    return object;
}
}   // namespace ns_TESModelDB_NameContext_ctor

// @f4 0x140137a80
namespace ns_BSResource_NameContext_ctor {
struct Object;

struct Object
{
	char pad00[0x108];
	unsigned __int64 u108;
};

unsigned __int64 BSResource_PrepareName(Object*, unsigned int, unsigned __int64, unsigned __int64);

Object* BSResource_NameContext_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 r0 = BSResource_PrepareName(apThis, 0x104, auiArg1, auiArg2);
	apThis->u108 = r0;
	return apThis;
}
}   // namespace ns_BSResource_NameContext_ctor

// @f4 0x140137af0
namespace ns_BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles_dtor {
namespace BSMaterialDB
{
    // Handles of queued material loads; counted, deleted through its virtual destructor.
    class QueuedHandles
    {
    public:
        virtual ~QueuedHandles();

        uint8_t unk08[0x28];
        volatile long refCount;  // 0x30
    };
}

void QueuedFile_QueueMe(BSMaterialDB::QueuedHandles* handles);

// Owns a set of queued resource handles and cancels them when destroyed.  src: RTTI
template <class Handles>
class BSAutoQueuedResourceCollection
{
public:
    virtual ~BSAutoQueuedResourceCollection()
    {
        if (handles)
            QueuedFile_QueueMe(handles);
        Handles* held = handles;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }

    Handles* handles;  // 0x08
};

// The material database's queued collection.
class MaterialQueueCollection : public BSAutoQueuedResourceCollection<BSMaterialDB::QueuedHandles>
{
public:
    void BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles_dtor();
};

// Destructor: cancels the queued handles and drops the reference to them.
void MaterialQueueCollection::BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles_dtor()
{
    this->BSAutoQueuedResourceCollection<BSMaterialDB::QueuedHandles>::~BSAutoQueuedResourceCollection();
}
}   // namespace ns_BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles_dtor

// @f4 0x140137ba0
namespace ns_BSTSmartPointer_operator_assign_BSMaterialDB {
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x28];
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_BSMaterialDB(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_BSMaterialDB(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSMaterialDB

// @f4 0x140137c20
namespace ns_BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles_operator_arrow {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The constructor of the object created here (0xd0 bytes): takes the owner's word at +0x18 and pointer at +0x10.
RefObjectCountAt30* BSMaterialDB_QueuedHandles_ctor(void* a_memory, unsigned int a_value, void* a_pointer);

// An owner of a lazily created reference-counted object: the object pointer at +8, then the two values its
// constructor is given.
struct LazyObjectOwner137c20
{
	void*                         unk00;     // 00
	NiPointer<RefObjectCountAt30> m_object;  // 08
	void*                         m_pointer; // 10
	unsigned int                  m_value;   // 18

	NiPointer<RefObjectCountAt30>& BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles_operator_arrow();
};

// Returns the object, creating it on first use from the game's memory manager (set up first if needed).
NiPointer<RefObjectCountAt30>& LazyObjectOwner137c20::BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles_operator_arrow()
{
	if (!m_object.m_object) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		void* memory = MemoryManager_Instance_cbuffer.Allocate(0xd0, 0, false);
		RefObjectCountAt30* object = memory ? BSMaterialDB_QueuedHandles_ctor(memory, m_value, m_pointer) : 0;
		RefObjectCountAt30* old = m_object.m_object;
		if (object != old) {
			if (object) {
				_InterlockedIncrement(&object->m_refCount);
			}
			m_object.m_object = object;
			if (old) {
				old->DecRefCount();
			}
		}
	}
	return m_object;
}
}   // namespace ns_BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles_operator_arrow

// @f4 0x140137ce0
namespace ns_BSAutoQueuedResourceCollection_scalar_deleting_dtor_BSMaterialDB {
extern "C" void* BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles_vftable;
extern "C" void QueuedFile_QueueMe(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct RefCounted {
    virtual void Release(int flag);
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct Cls {
    void* vtable;
    RefCounted* unk08;
};

extern "C" Cls* BSAutoQueuedResourceCollection_scalar_deleting_dtor_BSMaterialDB(Cls* self, uint32_t flags)
{
    self->vtable = &BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles_vftable;
    RefCounted* p = self->unk08;
    if (p != nullptr) {
        QueuedFile_QueueMe(p);
    }
    RefCounted* q = self->unk08;
    if (q != nullptr) {
        if (_InterlockedDecrement(&q->refCount) == 0) {
            q->Release(1);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSAutoQueuedResourceCollection_scalar_deleting_dtor_BSMaterialDB

// @f4 0x140137d70
namespace ns_BSModelDB_BSModelProcessor_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSModelDB_BSModelProcessor_dtor(void* object);

void* BSModelDB_BSModelProcessor_scalar_deleting_dtor(void* object, unsigned int flags)
{
    BSModelDB_BSModelProcessor_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSModelDB_BSModelProcessor_scalar_deleting_dtor

// @f4 0x140137dd0
namespace ns_TESModelDB_TESProcessor_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSModelDB_BSModelProcessor_dtor(void* object);

void* TESModelDB_TESProcessor_scalar_deleting_dtor(void* object, unsigned int flags)
{
    BSModelDB_BSModelProcessor_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_TESModelDB_TESProcessor_scalar_deleting_dtor

// @f4 0x140137e50
namespace ns_TESModelDB_TESProcessor_PostCreate {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object3* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0xc0];
    Object4* mc0; // +0xc0
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* vf6();
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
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
    virtual void* vf41(void*, int);
};

struct Object5
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

struct Object6
{
    int m0; // +0x0
};

struct Object7
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct StackObj30
{
    float m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    __int64 m10; // +0x10
    int m18; // +0x18
};


extern int uGridsToLoad_uValue_str;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char bRenameModel;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* RemoveEditorMarkers(void*, void*, void*, Object*);
void* ConfigureFadeNodeRange(void*, float, int);
void* MemoryManager_Allocate(void*, int, int, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_QString(void*);
void* NiAVObject_Update(void*, void*);
Object2* NiControllerManager_GetNiControllerManager(void*);
void* BSModelDB_BSModelProcessor_PostCreate(void*, void*, void*, Object*, void*);
Object7* BSFadeNode_ctor_NiNode(void*, void*);
void* BSFadeNode_SetLODMultType(void*, int);

void TESModelDB_TESProcessor_PostCreate(void* apThis, Object5* arArgs, void* apNameText, Object* arNode, Object6* aruiFlags)
{
    StackObj30 tmp;
    void* value18;
    void* result;
    Object2* result2;
    void* value6;
    Object4* value3;
    void* result3;
    void* result4;
    void* result5;
    void* result6;
    Object7* value17;
    void* result7;
    void* result8;
    Object7* result9;
    Object3* value15;
    void* value14;
    void* result10;
    void* value22;
    void* result11;
    void* result12;
    void* result13;
    result = RemoveEditorMarkers(arNode->m0, arArgs, apNameText, arNode);
    if (bRenameModel != 0)
    {
        result2 = (Object2*)NiControllerManager_GetNiControllerManager(arNode->m0);
        value6 = result2->mc0;
        if (result2 != 0 && result2->mc0 != 0)
        {
            value3 = result2->mc0;
            result3 = BSFixedString_QString(&arNode->m0->m10);
            if (result3 != 0)
            {
                result4 = value3->vf41(&arNode->m0->m10, 0);
            }
            value6 = value3;
        }
    }
    result5 = BSModelDB_BSModelProcessor_PostCreate(apThis, arArgs, apNameText, arNode, aruiFlags);
    if ((arArgs->m8 & 1) != 0)
    {
        aruiFlags->m0 = 2;
    }
    result6 = arNode->m0->vf6();
    value17 = (Object7*)result6;
    if ((arArgs->m8 & 0x10) != 0)
    {
        if (result6 != 0)
        {
            value18 = result6;
            goto L_12a;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            result7 = MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        result8 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x1c0, 0x10, 1);
        Object7* value13;
        if (result8 != 0)
        {
            result9 = (Object7*)(BSFadeNode_ctor_NiNode(result8, arNode->m0));
            value13 = result9;
        }
        else
        {
            value13 = 0;
        }
        if ((void*)arNode->m0 != (void*)value13)
        {
            value15 = arNode->m0;
            if (value13 != 0)
            {
                value14 = arNode->m0;
                _InterlockedIncrement((long*)&value13->m8);
                value15 = (Object3*)value14;
            }
            arNode->m0 = (Object3*)value13;
            if (value15 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value15->m8);
                if (count0 == 0)
                {
                    result10 = value15->vf1();
                }
            }
        }
        value17 = value13;
    }
    value22 = value17;
    if (value17 != 0)
    {
        value18 = value17;
        L_12a: ;
        tmp.m8 = 0;
        tmp.m10 = 8;
        tmp.m18 = 0;
        tmp.m0 = 0.0f;
        result11 = NiAVObject_Update(value18, &tmp);
        result12 = ConfigureFadeNodeRange(value18, (float)((__int64)((unsigned int)uGridsToLoad_uValue_str)), 0);
        result13 = BSFadeNode_SetLODMultType(value18, arArgs->m0);
        value22 = value18;
    }
}
}   // namespace ns_TESModelDB_TESProcessor_PostCreate

// @f4 0x1429aa6d0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESModelDB {
extern unsigned char EmptyIdentifierSC_TESModelDB[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESModelDB()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESModelDB, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESModelDB
