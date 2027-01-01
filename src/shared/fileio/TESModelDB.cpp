// Functions of shared/fileio/TESModelDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "shared/ManagedObject.h"
#include "types/TESModel.h"

// @f4 0x140137300  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESModelDB_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESModelDB_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESModelDB_lambda_3917b636_operator_call

// @f4 0x140137350  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESModelDB_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESModelDB_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESModelDB_lambda_4b841932_operator_call

// @f4 0x1401373a0  shared/fileio/TESModelDB.cpp:135
namespace ns_TESModelDB_QueueTextureSet {
struct TESModel;
struct Object2;
struct Object3;
struct BSTSmartPointer;
struct BSMaterialDB_QueuedHandles;
struct IOTask;
struct BSTextureDB_QueuedHandles;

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

struct BSTSmartPointer
{
    BSMaterialDB_QueuedHandles* pPtr;
};

struct BSMaterialDB_QueuedHandles
{
    uint8_t pad0[0x80];
    unsigned char bWarnOnError;
};

struct IOTask
{
    virtual ~IOTask();
    uint8_t pad8[0x28];
    int iRefCount;
};

struct BSTextureDB_QueuedHandles
{
    virtual ~BSTextureDB_QueuedHandles();
    uint8_t pad8[0x28];
    int iRefCount;
};

struct BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles
{
    void* m0;
    IOTask* spCollection;
    void* pParent;
    int ePriority;
};

struct BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles
{
    void* m0;
    BSTextureDB_QueuedHandles* spCollection;
    void* pParent;
    int ePriority;
};

extern unsigned char BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_vftable[];
extern unsigned char BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles_vftable[];
Object2* BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_operator_arrow(void*, TESModel*, int);
BSTSmartPointer* BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles_operator_arrow(void*);
void TESModel_QueueMaterials(void*, void*);
void TESModel_QueueTextures(void*, void*, int);
void QueuedFile_QueueMe(void*);

void TESModelDB_QueueTextureSet(TESModel* apThis, TESModel* apParent, unsigned int aTextureLoadLevel)
{
    BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles queuedtex;
    BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles queuedmat;
    if (apThis == 0)
        return;
    if (apParent == 0)
        goto L_115;
    unsigned int level = aTextureLoadLevel;
    TESModel* model = apParent;
    void* db = apThis;
    unsigned char flags = apParent->mf;
    (&queuedtex.spCollection)[0] = 0;
    (&queuedtex.pParent)[0] = model;
    (&queuedtex.m0)[0] = BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_vftable;
    (&queuedtex.ePriority)[0] = flags;
    Object2* result = BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_operator_arrow(&queuedtex, model, level);
    (&result->m0->m80)[0] = 0;
    TESModel_QueueTextures(db, &queuedtex, level);
    unsigned char flags2 = model->mf;
    (&queuedmat.m0)[0] = BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles_vftable;
    (&queuedmat.ePriority)[0] = flags2;
    (&queuedmat.spCollection)[0] = 0;
    (&queuedmat.pParent)[0] = model;
    BSTSmartPointer* result3 = BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles_operator_arrow(&queuedmat);
    (&result3->pPtr->bWarnOnError)[0] = 0;
    TESModel_QueueMaterials(db, &queuedmat);
    IOTask* ptr = queuedmat.spCollection;
    (&queuedmat.m0)[0] = BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles_vftable;
    if (ptr != 0)
    {
        QueuedFile_QueueMe(ptr);
        ptr = queuedmat.spCollection;
        if (ptr != 0)
        {
            long count0 = _InterlockedDecrement((long*)&ptr->iRefCount);
            if (count0 == 0)
            {
                IOTask* obj = ptr;
                delete obj;
            }
        }
    }
    BSTextureDB_QueuedHandles* ptr2 = queuedtex.spCollection;
    (&queuedtex.m0)[0] = BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_vftable;
    if (ptr2 != 0)
    {
        QueuedFile_QueueMe(ptr2);
        ptr2 = queuedtex.spCollection;
        if (ptr2 != 0)
        {
            if (_InterlockedDecrement((long*)&ptr2->iRefCount) == 0)
            {
                BSTextureDB_QueuedHandles* obj2 = ptr2;
                delete obj2;
            }
        }
    }
L_115: ;
}
}   // namespace ns_TESModelDB_QueueTextureSet

// @f4 0x1401374d0  shared/fileio/TESModelDB.cpp:164
namespace ns_TESModelDB_Request {
struct ArgsType { char pad00[0x4]; unsigned int uiLoadLevel; };   // the members used here

extern "C" void TESModelDB_QueueTextureSet(void* self, void* a, uint32_t b);
extern "C" void BSModelDB_Request(void* self, void* a, void* b, uint32_t c);


extern "C" void TESModelDB_Request(TESModel* apTESModel, void* arResult, uint8_t* apParent, ArgsType* arArgs)
{
    uint32_t r8d = arArgs->uiLoadLevel;
    TESModelDB_QueueTextureSet(apTESModel, apParent, r8d);
    uint8_t bl = apParent[0xF];
    void* result = (void *)apTESModel->GetModel();
    BSModelDB_Request(result, arResult, arArgs, bl);
}
}   // namespace ns_TESModelDB_Request

// @f4 0x140137540  shared/fileio/TESModelDB.cpp:202
namespace ns_TESModelDB_ExistsIn {
struct FileSystem;

struct ID
{
    void* name;
    uint32_t uiDir;
};

char* BSResource_PrepareName(char* buffer, uint32_t capacity, const char* path, const char* prefix);
ID* BSResource_ID_ctor_char_BSResourceID(ID* result, const char* path);
bool BSResource_IEntryDB_ExistsIn(FileSystem* fileSystem, const ID* path);
extern FileSystem* BSTSingletonSDMBase_pinstanceS_BSModelDB;

struct RelativeMeshPath
{
    char cBuff[260];
    const char* pName;

    explicit RelativeMeshPath(const char* source)
    {
        pName = BSResource_PrepareName(cBuff, sizeof(cBuff), source, "meshes\\");
    }

    const char* GetPath() const { return pName; }
};

bool TESModelDB_ExistsIn(const char* apNameText)
{
    RelativeMeshPath ctx(apNameText);
    FileSystem* fileSystem = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    ID path;
    return BSResource_IEntryDB_ExistsIn(fileSystem, BSResource_ID_ctor_char_BSResourceID(&path, ctx.GetPath()));
}
}   // namespace ns_TESModelDB_ExistsIn

// @f4 0x1401375a0  shared/fileio/TESModelDB.cpp:211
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

// @f4 0x140137680  shared/fileio/TESModelDB.cpp:232
namespace ns_TESModelDB_KillSDM {
uint64_t BSModelDB_KillSDM();
class BSModelProcessor {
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
    return reinterpret_cast<BSModelProcessor*>(value2)->Invoke(1);
}
}   // namespace ns_TESModelDB_KillSDM

// @f4 0x1401376b0  shared/fileio/TESModelDB.cpp:196
namespace ns_TESModelDB_TESQueuedHandles_AddRequest {
// Stand-ins (Q5 flagged until include/ has the classes).
class TESModel {
public:
    virtual void Slot0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot5();
    virtual void Slot6();
    virtual void* GetModel();
};

struct ArgsType {
    uint32_t eLODFadeMult;       // +0x00
    uint32_t uiLoadLevel;        // +0x04
};

extern void TESModelDB_QueueTextureSet(void*, void*, uint32_t);
extern void* BSModelDB_QueuedHandles_AddRequest(void*, void*, void*);

void* TESModelDB_TESQueuedHandles_AddRequest(void* self, TESModel* apTESModel, ArgsType* arArgs)
{
    void* v = apTESModel->GetModel();
    TESModelDB_QueueTextureSet(apTESModel, self, arArgs->uiLoadLevel);
    return BSModelDB_QueuedHandles_AddRequest(self, v, arArgs);
}
}   // namespace ns_TESModelDB_TESQueuedHandles_AddRequest

// @f4 0x140137710  shared/fileio/TESModelDB.cpp:174
namespace ns_TESModelDB_TESQueuedHandles_AddRequest_char {
struct ArgsType { char pad00[0x4]; unsigned int uiLoadLevel; };   // the members used here

class TESModel;
extern "C" void TESModelDB_QueueTextureSet(void* self, void* arg2, uint32_t arg3);
extern "C" void BSModelDB_QueuedHandles_AddRequest(void* self, void* arg2, void* arg3);

extern "C" void TESModelDB_TESQueuedHandles_AddRequest_char(void* self, TESModel* apTESModel, void* apAlternateName, ArgsType* arArgs)
{
    uint32_t count = arArgs->uiLoadLevel;
    TESModelDB_QueueTextureSet(apTESModel, self, count);
    BSModelDB_QueuedHandles_AddRequest(self, apAlternateName, arArgs);
}
}   // namespace ns_TESModelDB_TESQueuedHandles_AddRequest_char

// @f4 0x140137770  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESModelDB_lambda_099559f4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESModelDB_lambda_099559f4_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESModelDB_lambda_099559f4_operator_call

// @f4 0x1401377f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESModelDB_lambda_4e07e778_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESModelDB_lambda_4e07e778_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESModelDB_lambda_4e07e778_operator_call

// @f4 0x140137880  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESModelDB_lambda_b8a5e4f1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESModelDB_lambda_b8a5e4f1_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESModelDB_lambda_b8a5e4f1_operator_call

// @f4 0x1401378d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESModelDB_lambda_b8a5e4f1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESModelDB_lambda_b8a5e4f1_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESModelDB_lambda_b8a5e4f1_helper_func_cdecl

// @f4 0x140137950  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESModelDB_lambda_0622fedc_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESModelDB_lambda_0622fedc_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESModelDB_lambda_0622fedc_operator_call

// @f4 0x140137970  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESModelDB_lambda_0622fedc_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESModelDB_lambda_0622fedc_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESModelDB_lambda_0622fedc_helper_func_cdecl

// @f4 0x140137a50  shared/fileio/TESModelDB.cpp:42
namespace ns_TESModelDB_NameContext_ctor {
struct NameContext {
    uint8_t unknown000[0x108];
    void* pName;
};

void* BSResource_PrepareName(NameContext* object, int size, const char* name, const char* directory);

NameContext* TESModelDB_NameContext_ctor(NameContext* object, const char* apNameText)
{
    object->pName = BSResource_PrepareName(object, 0x104, apNameText, "meshes\\");
    return object;
}
}   // namespace ns_TESModelDB_NameContext_ctor

// @f4 0x140137a80  bsresource/bsresourceutil.h:131
namespace ns_BSResource_NameContext_ctor {
struct NameContext;

struct NameContext
{
	char pad00[0x108];
	unsigned __int64 pName;
};

unsigned __int64 BSResource_PrepareName(NameContext*, unsigned int, unsigned __int64, unsigned __int64);

NameContext* BSResource_NameContext_ctor(NameContext* apThis, unsigned __int64 apNameText, unsigned __int64 apPrefix)
{
	unsigned __int64 prepareName = BSResource_PrepareName(apThis, 0x104, apNameText, apPrefix);
	apThis->pName = prepareName;
	return apThis;
}
}   // namespace ns_BSResource_NameContext_ctor

// @f4 0x140137af0  bsmain/BSQueuedResourceCollection.h:310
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

// @f4 0x140137ba0  bssystem/BSTSmartPointer.h:175
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x28];
    volatile long iRefCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* pPtr;

    RefPtr* BSTSmartPointer_operator_assign_BSMaterialDB(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_BSMaterialDB(RefObject* other)
{
    RefObject* old = pPtr;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->iRefCount);
        pPtr = other;
        if (old && _InterlockedDecrement(&old->iRefCount) == 0)
            delete old;
    }
    return this;
}

// @f4 0x140137c20  bsmain/BSQueuedResourceCollection.h:291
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
class IOTask
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&iRefCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         iKey;       // 08
	void*         pLeft;       // 10
	void*         pRight;       // 18
	void*         ppRoot;       // 20
	void*         uiParentAndBlack;       // 28
	volatile long iRefCount;  // 30
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The constructor of the object created here (0xd0 bytes): takes the owner's word at +0x18 and pointer at +0x10.
IOTask* BSMaterialDB_QueuedHandles_ctor(void* a_memory, unsigned int a_value, void* a_pointer);

// An owner of a lazily created reference-counted object: the object pointer at +8, then the two values its
// constructor is given.
struct LazyObjectOwner137c20
{
	void*                         unk00;     // 00
	NiPointer<IOTask> m_object;  // 08
	void*                         m_pointer; // 10
	unsigned int                  m_value;   // 18

	NiPointer<IOTask>& BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles_operator_arrow();
};

// Returns the object, creating it on first use from the game's memory manager (set up first if needed).
NiPointer<IOTask>& LazyObjectOwner137c20::BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles_operator_arrow()
{
	if (!m_object.m_object) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		void* memory = MemoryManager_Instance_cbuffer.Allocate(0xd0, 0, false);
		IOTask* object = memory ? BSMaterialDB_QueuedHandles_ctor(memory, m_value, m_pointer) : 0;
		IOTask* old = m_object.m_object;
		if (object != old) {
			if (object) {
				_InterlockedIncrement(&object->iRefCount);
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

struct IOTask {
    virtual ~IOTask();
    uint8_t unk08[0x28];
    volatile long iRefCount;
};

struct BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles {
    void* vtable;
    IOTask* spCollection;
};

extern "C" BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles* BSAutoQueuedResourceCollection_scalar_deleting_dtor_BSMaterialDB(BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles* self, uint32_t flags)
{
    self->vtable = &BSAutoQueuedResourceCollection_BSMaterialDB_QueuedHandles_vftable;
    IOTask* p = self->spCollection;
    if (p != nullptr) {
        QueuedFile_QueueMe(p);
    }
    IOTask* q = self->spCollection;
    if (q != nullptr) {
        if (_InterlockedDecrement(&q->iRefCount) == 0) {
            delete q;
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

// @f4 0x140137e50  shared/fileio/TESModelDB.cpp:62
namespace ns_TESModelDB_TESProcessor_PostCreate {
struct NiPointer_NiNode;
struct NiControllerManager;
struct NiNode;
struct NiAVObjectPalette;
struct ArgsType;
struct Object6;
struct Object7;

struct NiPointer_NiNode
{
    NiNode* m_pObject; // +0x0
};

struct NiControllerManager
{
    uint8_t pad0[0xc0];
    NiAVObjectPalette* m_spObjectPalette; // +0xc0
};

struct NiNode
{
    virtual void vf0();
    virtual void* DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
    virtual void IsSwitchNode();
    virtual void* IsFadeNode();
    int m_uiRefCount; // +0x8
    uint8_t padc[0x4];
    void* m_kName; // +0x10
};

struct NiAVObjectPalette
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void GetAVObject();
    virtual void* SetAVObject(void*, int);
};

struct ArgsType
{
    int eLODFadeMult; // +0x0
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

struct NiUpdateData
{
    float fTime; // +0x0
    uint8_t pad4[0x4];
    void* pCamera; // +0x8
    __int64 m10; // +0x10
    int FadeNodeDepth; // +0x18
};


extern int uGridsToLoad_uValue_str;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char bRenameModel;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* RemoveEditorMarkers(void*, void*, void*, NiPointer_NiNode*);
void* ConfigureFadeNodeRange(void*, float, int);
void* MemoryManager_Allocate(void*, int, int, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_QString(void*);
void* NiAVObject_Update(void*, void*);
NiControllerManager* NiControllerManager_GetNiControllerManager(void*);
void* BSModelDB_BSModelProcessor_PostCreate(void*, void*, void*, NiPointer_NiNode*, void*);
Object7* BSFadeNode_ctor_NiNode(void*, void*);
void* BSFadeNode_SetLODMultType(void*, int);

void TESModelDB_TESProcessor_PostCreate(void* apThis, ArgsType* arArgs, void* apNameText, NiPointer_NiNode* arNode, Object6* aruiFlags)
{
    NiUpdateData UpdateData;
    void* value18;
    void* result;
    NiControllerManager* pman;
    void* value6;
    NiAVObjectPalette* value3;
    void* result3;
    void* result4;
    void* result5;
    void* result6;
    Object7* value17;
    void* result7;
    void* result8;
    Object7* result9;
    NiNode* value15;
    void* value14;
    void* result10;
    void* value22;
    void* result11;
    void* result12;
    void* result13;
    result = RemoveEditorMarkers(arNode->m_pObject, arArgs, apNameText, arNode);
    if (bRenameModel != 0)
    {
        pman = NiControllerManager_GetNiControllerManager(arNode->m_pObject);
        value6 = pman->m_spObjectPalette;
        if (pman != 0 && pman->m_spObjectPalette != 0)
        {
            value3 = pman->m_spObjectPalette;
            result3 = BSFixedString_QString(&arNode->m_pObject->m_kName);
            if (result3 != 0)
            {
                result4 = value3->SetAVObject(&arNode->m_pObject->m_kName, 0);
            }
            value6 = value3;
        }
    }
    result5 = BSModelDB_BSModelProcessor_PostCreate(apThis, arArgs, apNameText, arNode, aruiFlags);
    if ((arArgs->m8 & 1) != 0)
    {
        aruiFlags->m0 = 2;
    }
    result6 = arNode->m_pObject->IsFadeNode();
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
            result9 = (Object7*)(BSFadeNode_ctor_NiNode(result8, arNode->m_pObject));
            value13 = result9;
        }
        else
        {
            value13 = 0;
        }
        if (arNode->m_pObject != (void*)value13)
        {
            value15 = arNode->m_pObject;
            if (value13 != 0)
            {
                value14 = arNode->m_pObject;
                _InterlockedIncrement((long*)&value13->m8);
                value15 = (NiNode*)value14;
            }
            arNode->m_pObject = (NiNode*)value13;
            if (value15 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value15->m_uiRefCount);
                if (count0 == 0)
                {
                    result10 = value15->DeleteThis();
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
        UpdateData.pCamera = 0;
        UpdateData.m10 = 8;
        UpdateData.FadeNodeDepth = 0;
        UpdateData.fTime = 0.0f;
        result11 = NiAVObject_Update(value18, &UpdateData);
        result12 = ConfigureFadeNodeRange(value18, (float)((__int64)((unsigned int)uGridsToLoad_uValue_str)), 0);
        result13 = BSFadeNode_SetLODMultType(value18, arArgs->eLODFadeMult);
        value22 = value18;
    }
}
}   // namespace ns_TESModelDB_TESProcessor_PostCreate

// @f4 0x1429aa6d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESModelDB[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESModelDB()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESModelDB, 0);
}
