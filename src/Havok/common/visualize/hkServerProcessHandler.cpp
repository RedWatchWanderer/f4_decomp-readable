// Functions of Havok/common/visualize/hkServerProcessHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "hkMultiMap.h"

// @f4 0x141a775e0
namespace ns_hkServerProcessHandler_dtor {
class hkStreamReader
{
public:
    virtual ~hkStreamReader() throw() {}
};
class hkDisplayHandler
{
public:
    virtual ~hkDisplayHandler() throw() {}
};
class hkProcessContext;

class hkProcessHandler
{
public:
    virtual ~hkProcessHandler() throw() {}
};

class hkProcess
{
public:
    virtual ~hkProcess() throw() {}
    int m_id;                         // 20
    bool m_selected;                  // 24
    hkStreamReader* m_inStream;       // 28
    hkStreamWriter* m_outStream;      // 30
    hkDisplayHandler* m_displayHandler;   // 38
    void* m_processHandler;           // 40
};

void hkMultiMap_dtor_hkMultiMap(hkMultiMap<hkUlong, hkUlong>* map);

class hkCommandRouter : public hkBaseObject
{
public:
    struct HandlerMap : public hkMultiMap<hkUlong, hkUlong>
    {
        ~HandlerMap() throw() { hkMultiMap_dtor_hkMultiMap(this); }
    };
    void* m_owner;   // 50
    HandlerMap m_handlers;   // 58
    void* m_reserved;   // 68
};

class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess
{
public:
    virtual ~hkServerProcessHandler() throw();
    hkCommandRouter m_commandRouter;
    hkArray<hkProcess*, hkContainerHeapAllocator> m_processList;
    hkArray<hkProcessContext*, hkContainerHeapAllocator> m_contexts;
};

// src: PC_PDB_2019 0x141a775e0
hkServerProcessHandler::~hkServerProcessHandler() throw()
{
    for (int i = m_processList.getSize() - 1; i >= 0; i--) {
        hkProcess* p = m_processList[i];
        m_processList.removeAt(i);
        delete p;
    }
    delete m_inStream;
    delete m_outStream;
    delete m_displayHandler;
}
}   // namespace ns_hkServerProcessHandler_dtor

// @f4 0x141a77750
namespace ns_hkServerProcessHandler_getConsumableCommands {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

extern unsigned char cmds[];

void* hkServerProcessHandler_getConsumableCommands(void* apArg1, Object* apArg2, Object2* apArg3)
{
    apArg2->m0 = cmds;
    apArg3->m0 = 2;
    return cmds;
}
}   // namespace ns_hkServerProcessHandler_getConsumableCommands

// @f4 0x141a77770
namespace ns_hkServerProcessHandler_consumeCommand {
class hkBool
{
public:
    char m_bool;
    operator bool() const { return m_bool != 0; }
};

struct hkResult
{
    int m_enum;
};

class hkIArchive
{
public:
    void readArrayGeneric(void* buf, int elementSize, int count);
    hkBool isOk() const;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    char pad08[8];
};

class hkProcessHandler
{
public:
    virtual ~hkProcessHandler();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual hkResult selectProcess(int id);       // 0x38
    virtual hkResult deselectProcess(int id);     // 0x40
};

class hkProcess
{
public:
    virtual ~hkProcess();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void consumeCommand(unsigned char command);     // slot 4

    char pad08[8];
    hkIArchive* m_inStream;     // 0x10
    char pad18[0x18];
};

class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess
{
public:
    virtual void consumeCommand(unsigned char command);

    char pad48[0x48 - 0x30];
};

// src: PC_PDB_2019 0x141a77770
void hkServerProcessHandler::consumeCommand(unsigned char command)
{
    switch (command)
    {
    case 0xc2:
    {
        int id;
        m_inStream->readArrayGeneric(&id, 4, 1);
        if (m_inStream->isOk())
            selectProcess(id);
        break;
    }
    case 0xc3:
    {
        int id;
        m_inStream->readArrayGeneric(&id, 4, 1);
        if (m_inStream->isOk())
            deselectProcess(id);
        break;
    }
    }
}
}   // namespace ns_hkServerProcessHandler_consumeCommand

// @f4 0x141a77820
namespace ns_hkServerProcessHandler_registerProcess {
struct hkResult
{
    int m_enum;
};

namespace hkString
{
    int strLen(const char* s);
}

class hkOArchive
{
public:
    int writeRaw(const void* buf, int nbytes);
};
void hkOArchive_write8u(hkOArchive* a, unsigned char v);
void hkOArchive_write16u(hkOArchive* a, unsigned short v);
void hkOArchive_write32(hkOArchive* a, unsigned int v);

class hkServerProcessHandler
{
public:
    virtual void slot0();
    virtual hkResult registerProcess(const char* name, int id);

    char pad08[0x18];
    hkOArchive* m_outStream;    // 0x20
};

// src: PC_PDB_2019 0x141a77820
hkResult hkServerProcessHandler::registerProcess(const char* name, int id)
{
    int len = hkString::strLen(name);
    if (len > 0xffff)
        len = 0xffff;
    hkOArchive_write32(m_outStream, len + 7);
    hkOArchive_write8u(m_outStream, 0xc0);
    hkOArchive_write32(m_outStream, id);
    hkOArchive_write16u(m_outStream, (unsigned short)len);
    m_outStream->writeRaw(name, len);
    hkResult r;
    r.m_enum = 0;
    return r;
}
}   // namespace ns_hkServerProcessHandler_registerProcess

// @f4 0x141a778d0
namespace ns_hkServerProcessHandler_selectProcess {
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write32(uint64_t, uint64_t);

uint32_t * hkServerProcessHandler_selectProcess(int64_t argument1,uint32_t *argument2,uint32_t argument3)
{
  hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint64_t)(5));
  hkOArchive_write8u((uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint8_t)(0xc1));
  hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint64_t)(argument3));
  *argument2 = 0;
  return argument2;
}
}   // namespace ns_hkServerProcessHandler_selectProcess

// @f4 0x141a77930
namespace ns_hkServerProcessHandler_createProcess {
struct hkResult {
    int m_enum;
};

void hkArrayUtil_reserveMore(void* allocator, void* array, uint32_t itemSize);
extern "C" uint8_t hkContainerHeapAllocator_s_alloc;
struct hkArrayPtr {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(void* const& e)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(void*));
        m_data[m_size++] = e;
    }
};

struct hkObjectBase {
    virtual void unk00_141a77930();
    uint64_t unk08;
};

struct hkHandlerBase {
    virtual void unk00_141a77930();
    virtual void unk08_141a77930();
    virtual void unk10_141a77930();
    virtual void unk18_141a77930();
    virtual void unk20_141a77930();
    virtual void unk28_141a77930();
    virtual void dispatch(uint32_t* info, uint32_t tag);
    virtual hkResult createProcess(int id);
};

struct hkProcessBase {
    virtual void unk00_141a77930();
    void* unk08;
    void* value18;
    void* value20;
    void* value28;
    uint64_t unk28;
};

struct hkCommandRouter {
    uint64_t unk00, unk08, unk10, unk18, unk20;
};

struct hkServerProcessHandler : public hkObjectBase, public hkHandlerBase, public hkProcessBase {
    virtual hkResult createProcess(int id);

    hkCommandRouter m_commandRouter;
    hkArrayPtr m_processList;
    uint64_t m_contexts;
};

struct NewObject {
    virtual void unk00_141a77930();
    virtual void unk08_141a77930();
    virtual void unk10_141a77930();
    virtual void unk18_141a77930();
    virtual void unk20_141a77930();
    virtual void unk28_141a77930();
    virtual void finalize();

    void* unk08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
};

extern "C" {
extern void* hkSingleton_hkProcessFactory_s_instance;
int hkServerProcessHandler_findProcessByTag(hkServerProcessHandler* handler, uint32_t tag);
void* hkProcessFactory_createProcess_int_hkArray_hkProcessContext_hkContainerHeapAllocator(void* global, uint32_t tag, void* field);
void hkCommandRouter_registerProcess(void* state, void* object);
}

// src: PC_PDB_2019 0x141a77930
hkResult hkServerProcessHandler::createProcess(int id)
{
    hkResult status;

    if (hkServerProcessHandler_findProcessByTag(this, id) >= 0) {
        status.m_enum = 0;
        return status;
    }

    void* storage = hkProcessFactory_createProcess_int_hkArray_hkProcessContext_hkContainerHeapAllocator(hkSingleton_hkProcessFactory_s_instance, id, &m_contexts);

    if (storage != 0) {
        NewObject* created = (NewObject*)storage;
        created->field10 = value18;
        created->field18 = value20;
        void* owner = 0;
        if (this) owner = static_cast<hkHandlerBase*>(this);
        created->field28 = owner;
        created->field20 = value28;

        m_processList.pushBack(created);

        hkCommandRouter_registerProcess(&m_commandRouter, created);
        created->finalize();

        uint32_t info;
        dispatch(&info, id);

        status.m_enum = 0;
    } else {
        status.m_enum = 1;
    }
    return status;
}
}   // namespace ns_hkServerProcessHandler_createProcess

// @f4 0x141a77a40
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkServerProcessHandler_deleteProcess {
// src: PC_PDB_2019 0x141a77a40

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

#define HK_FORCE_INLINE __forceinline

typedef unsigned long long hkUint64;

namespace hkMemUtil {
    // Copies one SIZE-byte element.
    template <unsigned int SIZE, unsigned int ALIGN>
    HK_FORCE_INLINE void memCpyOneAligned(void* dst, const void* src) {
        for (unsigned int i = 0; i < SIZE / sizeof(hkUint64); ++i) {
            static_cast<hkUint64*>(dst)[i] = static_cast<const hkUint64*>(src)[i];
        }
    }
}

struct hkContainerHeapAllocator {};

template <class T>
class hkArrayBase {
public:
    // Removes the element at index by moving the last element into its place (order not kept).
    HK_FORCE_INLINE void removeAt(int index) {
        m_size--;
        if (m_size != index) {
            hkMemUtil::memCpyOneAligned<sizeof(T), sizeof(T)>(m_data + index, m_data + m_size);
        }
    }

    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    unsigned int m_memSizeAndRefCount;
};

class hkProcessContext;

class hkProcess {
public:
    virtual ~hkProcess();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
};

class hkProcessHandler {
public:
    virtual ~hkProcessHandler();
    virtual hkResult createProcess(int tag) = 0;
    virtual hkResult deleteProcess(int tag) = 0;
};

class hkCommandRouter {
public:
    void unregisterProcess(hkProcess* p);

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
};

class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess {
public:
    virtual hkResult createProcess(int tag);
    virtual hkResult deleteProcess(int id);

protected:
    int findProcessByTag(int tag);

public:
    hkCommandRouter m_commandRouter;
    hkArray<hkProcess*, hkContainerHeapAllocator> m_processList;
    hkArray<hkProcessContext*, hkContainerHeapAllocator> m_contexts;
};

// Removes the process with the given tag from the process list and the command router, then deletes it.
hkResult hkServerProcessHandler::deleteProcess(int id) {
    int index = findProcessByTag(id);
    if (index >= 0) {
        hkProcess* p = m_processList[index];
        m_processList.removeAt(index);
        m_commandRouter.unregisterProcess(p);
        if (p) {
            delete p;
        }
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkServerProcessHandler_deleteProcess
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141a77af0
namespace ns_hkServerProcessHandler_getProcessByName {
typedef uint64_t (*Callback0R)(void);
extern uint64_t hkServerProcessHandler_findProcessByTag(uint64_t, uint32_t);

uint64_t hkServerProcessHandler_getProcessByName(int64_t *argument1)
{
  int value1;

  value1 = (int32_t)(((Callback0R)(*(uint64_t *)(*argument1 + 0x10)))());
  if (value1 != -1) {
    value1 = (int)hkServerProcessHandler_findProcessByTag((uint64_t)(argument1 + -2), (uint32_t)(value1));
    if (value1 != -1) {
      return *(uint64_t *)(argument1[0xc] + (int64_t)value1 * 8);
    }
  }
  return 0;
}
}   // namespace ns_hkServerProcessHandler_getProcessByName

// @f4 0x141a77b40
namespace ns_hkServerProcessHandler_getProcessesByType {
class hkProcess;
class hkProcessContext;

// Havok 2014.1 hkCommandRouter.h
class hkCommandRouter : public hkReferencedObject
{
	protected:
		hkPointerMultiMap< hkUint8, hkProcess* > m_commandMap;
		bool m_haveClientVersion;
};

// Havok 2014.1 hkProcessHandler.h
class hkProcessHandler
{
	public:
		virtual ~hkProcessHandler() {}
		virtual hkResult registerProcess(const char* name, int id) = 0;
		virtual int getProcessId(const char* name) = 0;
		virtual const char* getProcessName( int id ) = 0;
		virtual hkProcess* getProcessByName( const char* name ) = 0;
		virtual void getProcessesByType( int type, hkArray<hkProcess*>& processes ) = 0;
		virtual hkResult selectProcess(int id) = 0;
		virtual hkResult createProcess(int id) = 0;
		virtual hkResult deleteProcess(int id) = 0;
};

class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkDebugDisplayHandler;

// Havok 2014.1 hkProcess.h
class hkProcess
{
	public:
		enum ProcessType
		{
			HK_PROCESS_TYPE_UNKNOWN = -1,
		};
		virtual ~hkProcess() {}
		virtual int getProcessTag() = 0;
		virtual ProcessType getType() const { return HK_PROCESS_TYPE_UNKNOWN; }

		hkBool m_selectable;
		hkDisplaySerializeIStream* m_inStream;
		hkDisplaySerializeOStream* m_outStream;
		hkDebugDisplayHandler* m_displayHandler;
		hkProcessHandler* m_processHandler;
};

// Havok 2014.1 hkServerProcessHandler.h
class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess
{
	public:
		virtual hkResult registerProcess(const char* name, int tag);
		virtual hkResult selectProcess(int tag);
		virtual hkResult createProcess(int tag);
		virtual hkResult deleteProcess(int tag);
		virtual int getProcessId(const char* name);
		virtual const char* getProcessName( int tag );
		virtual hkProcess* getProcessByName( const char* name );
		virtual void getProcessesByType( int type, hkArray<hkProcess*>& processes );
		virtual int getProcessTag();

	protected:
		hkCommandRouter m_commandRouter;
		hkArray<hkProcess*> m_processList;
		hkArray<hkProcessContext*> m_contexts;
};

// src: PC_PDB_2019 0x141a77b40
void hkServerProcessHandler::getProcessesByType( int type, hkArray<hkProcess*>& processes )
{
	processes.clear();
	for (int i = 0; i < m_processList.getSize(); ++i)
	{
		if ( m_processList[i]->getType() == type )
		{
			processes.pushBack( m_processList[i] );
		}
	}
}
}   // namespace ns_hkServerProcessHandler_getProcessesByType

// @f4 0x141a77bf0
namespace ns_hkServerProcessHandler_step {
class hkDisplaySerializeIStream;

class hkBool {
public:
    hkBool();
    hkBool(const hkBool& other);
    unsigned char m_value;
};

class hkCommandRouter {
public:
    hkBool consumeCommands(hkDisplaySerializeIStream* stream);
};

class hkProcessBase {
public:
    virtual void f0() = 0;
    virtual void f1() = 0;
    virtual void f2() = 0;
    virtual void f3() = 0;
    virtual void f4() = 0;
    virtual void f5() = 0;
    virtual void f6() = 0;
    virtual void step(float frameTimeInMs) = 0;
};

struct ProcessList {
    hkProcessBase** m_data;
    int m_size;
    int m_capacity;
};

class DelegateBase {
public:
    virtual void g0() {}
    virtual void g1() {}
    virtual void g2() {}
    virtual void g3() {}
    virtual void g4() {}
    virtual void g5() {}
    virtual void g6() {}
    virtual void step(float frameTimeInMs) {}
};

struct DelegateHolder {
    char m_pad[0x10];
    DelegateBase m_base;
    char m_rest[0x30];
};

struct Handler {
    char m_pad0[0x10];
    hkDisplaySerializeIStream* m_stream;
    char m_pad18[8];
    char* m_delegateField;
    char m_pad28[8];
    hkCommandRouter m_router;
    char m_pad31[0x27];
    ProcessList m_processes;
    char m_pad68[0x10];
};

void hkServerProcessHandler_step(Handler* self, float frameTimeInMs)
{
    int count = self->m_processes.m_size - 1;
    for (int i = count; i >= 0; --i)
        self->m_processes.m_data[i]->step(frameTimeInMs);

    if (self->m_stream)
        self->m_router.consumeCommands(self->m_stream);

    DelegateHolder* holder = self->m_delegateField
        ? reinterpret_cast<DelegateHolder*>(self->m_delegateField - 0x40)
        : 0;
    holder->m_base.step(frameTimeInMs);
}
}   // namespace ns_hkServerProcessHandler_step

// @f4 0x141a77c80
namespace ns_hkServerProcessHandler_registerAllAvailableProcesss {
struct hkResult
{
    int m_enum;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    char pad08[8];
};

class hkProcessHandler
{
public:
    virtual ~hkProcessHandler();
    virtual hkResult registerProcess(const char* name, int id);
};

class hkProcess
{
public:
    virtual ~hkProcess();
    char pad08[0x10];
};

struct hkProcessFactoryEntry
{
    const char* m_name;
    char pad[0x10];
};

struct hkProcessFactory
{
    char pad[0x18];
    hkProcessFactoryEntry* m_entries;
    int m_size;
};

extern hkProcessFactory* hkSingleton_hkProcessFactory_s_instance;

class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess
{
public:
    char pad30[0x70 - 0x30];
    hkResult registerAllAvailableProcesss();
};

// src: PC_PDB_2019 0x141a77c80
hkResult hkServerProcessHandler::registerAllAvailableProcesss()
{
    hkProcessFactory* factory = hkSingleton_hkProcessFactory_s_instance;
    for (int i = 0; i < factory->m_size; i++)
    {
        registerProcess((const char*)((uintptr_t)factory->m_entries[i].m_name & ~(uintptr_t)1), i);
    }
    hkResult result;
    result.m_enum = 0;
    return result;
}
}   // namespace ns_hkServerProcessHandler_registerAllAvailableProcesss

// @f4 0x141a77d10
namespace ns_hkServerProcessHandler_findProcessByTag {
struct Item {
    virtual int unk00();
    virtual int unk08();
};

struct ItemList {
    uint8_t unk00[0x70];
    Item** items;
    int32_t count;
};

int hkServerProcessHandler_findProcessByTag(ItemList* list, int id)
{
    int64_t count = list->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0) {
        do {
            Item* item = list->items[i];
            if (item->unk08() == id)
                return index;
            ++i;
            ++index;
        } while (i < count);
    }
    return -1;
}
}   // namespace ns_hkServerProcessHandler_findProcessByTag

// @f4 0x141a77d80
namespace ns_hkMemoryAllocator_bufAlloc_hkProcessContext {
struct Allocator {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_hkProcessContext(Allocator* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkProcessContext

// @f4 0x141a77e00
namespace ns_hkPointerMultiMap_unsigned_char_hkProcess_ctor {
void hkMultiMap_ctor_hkMultiMap(void*);

void* hkPointerMultiMap_unsigned_char_hkProcess_ctor(void* apArg1)
{
    hkMultiMap_ctor_hkMultiMap(apArg1);
    return apArg1;
}
}   // namespace ns_hkPointerMultiMap_unsigned_char_hkProcess_ctor

// @f4 0x141a77e20
namespace ns_hkCommandRouter_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

extern unsigned char hkCommandRouter_vftable[];
void hkMultiMap_ctor_hkMultiMap(void*);

void* hkCommandRouter_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkCommandRouter_vftable;
    hkMultiMap_ctor_hkMultiMap(&apArg1->m10);
    return apArg1;
}
}   // namespace ns_hkCommandRouter_ctor

// @f4 0x141a77e70
namespace ns_hkCommandRouter_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char hkBaseObject_vftable[];
void hkMultiMap_dtor_hkMultiMap(void*);

void* hkCommandRouter_dtor(Object* apArg1)
{
    hkMultiMap_dtor_hkMultiMap(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkCommandRouter_dtor

// @f4 0x141a77eb0
namespace ns_hkDisplaySerializeIStream_operator_new {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// Havok's allocator interface: slot 0 is the destructor, slot 1 allocates a block.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
};

// Each thread's allocators; heap() serves the class allocators of Havok objects.
class hkMemoryRouter {
public:
    hkMemoryAllocator& heap() { return *m_heap; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    char m_stackAndTemp[0x58];
    hkMemoryAllocator* m_heap;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long hkMemoryRouter_s_memoryRouter;
};

// src: PC_PDB_2019 (class)
class hkDisplaySerializeOStream {
public:
    static void* operator new(size_t nbytes);
};

// The class allocator: blocks come from the heap of the calling thread's router.
// src: PC_PDB_2019 0x141a77eb0
void* hkDisplaySerializeOStream::operator new(size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkDisplaySerializeIStream_operator_new

// @f4 0x141a77ee0
namespace ns_hkDisplaySerializeOStream_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkDisplaySerializeOStream_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkDisplaySerializeOStream_operator_new

// @f4 0x141a77f10
namespace ns_hkServerDebugDisplayHandler_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkServerDebugDisplayHandler_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkServerDebugDisplayHandler_operator_new

// @f4 0x141a77f40
namespace ns_hkCommandRouter_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkCommandRouter_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkCommandRouter_operator_delete

// @f4 0x141a77f90
namespace ns_hkServerProcessHandler_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkServerProcessHandler_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkServerProcessHandler_operator_delete

// @f4 0x141a77fe0
namespace ns_hkArray_hkProcessContext_hkContainerHeapAllocator_operator_assign {
struct hkMemoryAllocator {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141a77fe0
hkArray& hkArray::operator=(const hkArray& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace ns_hkArray_hkProcessContext_hkContainerHeapAllocator_operator_assign
