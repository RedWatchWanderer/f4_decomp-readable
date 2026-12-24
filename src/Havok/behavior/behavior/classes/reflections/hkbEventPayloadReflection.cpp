// Functions of Havok/behavior/behavior/classes/reflections/hkbEventPayloadReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141986080
namespace ns_hkbStringEventPayload_staticClass {
extern unsigned char hkbStringEventPayloadClass[];

void* hkbStringEventPayload_staticClass()
{
    return hkbStringEventPayloadClass;
}
}   // namespace ns_hkbStringEventPayload_staticClass

// @f4 0x141986090
namespace ns_hkbNamedEventPayload_staticClass {
extern unsigned char hkbNamedEventPayloadClass[];

void* hkbNamedEventPayload_staticClass()
{
    return hkbNamedEventPayloadClass;
}
}   // namespace ns_hkbNamedEventPayload_staticClass

// @f4 0x1419860a0
namespace ns_hkbNamedRealEventPayload_staticClass {
extern unsigned char hkbNamedRealEventPayloadClass[];

void* hkbNamedRealEventPayload_staticClass()
{
    return hkbNamedRealEventPayloadClass;
}
}   // namespace ns_hkbNamedRealEventPayload_staticClass

// @f4 0x1419860b0
namespace ns_hkbNamedIntEventPayload_staticClass {
extern unsigned char hkbNamedIntEventPayloadClass[];

void* hkbNamedIntEventPayload_staticClass()
{
    return hkbNamedIntEventPayloadClass;
}
}   // namespace ns_hkbNamedIntEventPayload_staticClass

// @f4 0x1419860c0
namespace ns_hkbNamedStringEventPayload_staticClass {
extern unsigned char hkbNamedStringEventPayloadClass[];

void* hkbNamedStringEventPayload_staticClass()
{
    return hkbNamedStringEventPayloadClass;
}
}   // namespace ns_hkbNamedStringEventPayload_staticClass

// @f4 0x1419860d0
namespace ns_hkbEventPayloadList_staticClass {
extern unsigned char hkbEventPayloadListClass[];

void* hkbEventPayloadList_staticClass()
{
    return hkbEventPayloadListClass;
}
}   // namespace ns_hkbEventPayloadList_staticClass

// @f4 0x1419860e0
namespace ns_finishLoadedObjecthkbEventPayload {
extern uint8_t hkbEventPayload_vftable;

void finishLoadedObjecthkbEventPayload(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbEventPayload_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbEventPayload

// @f4 0x141986100
namespace ns_cleanupLoadedObjecthkbEventPayload {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbEventPayload(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbEventPayload

// @f4 0x141986110
namespace ns_getVtablehkbEventPayload {
extern unsigned char hkbEventPayload_vftable[];

void* getVtablehkbEventPayload()
{
    return hkbEventPayload_vftable;
}
}   // namespace ns_getVtablehkbEventPayload

// @f4 0x141986120
namespace ns_finishLoadedObjecthkbEventPayloadList {
extern uint8_t hkbEventPayloadList_vftable;

void finishLoadedObjecthkbEventPayloadList(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbEventPayloadList_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbEventPayloadList

// @f4 0x141986140
namespace ns_cleanupLoadedObjecthkbEventPayloadList {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbEventPayloadList(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbEventPayloadList

// @f4 0x141986150
namespace ns_getVtablehkbEventPayloadList {
extern unsigned char hkbEventPayloadList_vftable[];

void* getVtablehkbEventPayloadList()
{
    return hkbEventPayloadList_vftable;
}
}   // namespace ns_getVtablehkbEventPayloadList

// @f4 0x141986160
namespace ns_finishLoadedObjecthkbIntEventPayload {
extern uint8_t hkbIntEventPayload_vftable;

void finishLoadedObjecthkbIntEventPayload(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbIntEventPayload_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbIntEventPayload

// @f4 0x141986180
namespace ns_cleanupLoadedObjecthkbIntEventPayload {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbIntEventPayload(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbIntEventPayload

// @f4 0x141986190
namespace ns_getVtablehkbIntEventPayload {
extern unsigned char hkbIntEventPayload_vftable[];

void* getVtablehkbIntEventPayload()
{
    return hkbIntEventPayload_vftable;
}
}   // namespace ns_getVtablehkbIntEventPayload

// @f4 0x1419861a0
namespace ns_finishLoadedObjecthkbNamedEventPayload {
extern void* hkbNamedEventPayload_vftable;

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* p);

void finishLoadedObjecthkbNamedEventPayload(void* self)
{
    if (self != 0)
    {
        *(void**)self = &hkbNamedEventPayload_vftable;
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((char*)self + 0x10);
    }
}
}   // namespace ns_finishLoadedObjecthkbNamedEventPayload

// @f4 0x1419861d0
namespace ns_cleanupLoadedObjecthkbNamedEventPayload {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbNamedEventPayload(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbNamedEventPayload

// @f4 0x1419861e0
namespace ns_getVtablehkbNamedEventPayload {
// src: PC_PDB_2019 0x1419861e0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);

private:
    char m_pad[8];
};

class hkbNamedEventPayload
{
public:
    hkbNamedEventPayload(hkFinishLoadedObjectFlag flag) : m_name(flag) {}

    virtual void Slot0();

private:
    char m_pad[8];
    hkStringPtr m_name;
};

const void* getVtablehkbNamedEventPayload()
{
    hkbNamedEventPayload u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace ns_getVtablehkbNamedEventPayload

// @f4 0x141986210
namespace ns_finishLoadedObjecthkbNamedIntEventPayload {
// src: PC_PDB_2019 0x141986210
extern "C" void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* self);
extern const unsigned char hkbNamedEventPayload_vftable[];
extern const unsigned char hkbNamedIntEventPayload_vftable[];

struct hkbNamedIntEventPayload {
    const void* m_vtable;       // +0x00
    const void* m_pad;          // +0x08
    const void* m_name;         // +0x10
};

void finishLoadedObjecthkbNamedIntEventPayload(hkbNamedIntEventPayload* p)
{
    if (!p)
        return;
    p->m_vtable = hkbNamedEventPayload_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&p->m_name);
    p->m_vtable = hkbNamedIntEventPayload_vftable;
}
}   // namespace ns_finishLoadedObjecthkbNamedIntEventPayload

// @f4 0x141986250
namespace ns_cleanupLoadedObjecthkbNamedIntEventPayload {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbNamedIntEventPayload(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbNamedIntEventPayload

// @f4 0x141986260
namespace ns_getVtablehkbNamedIntEventPayload {
extern unsigned char hkbNamedEventPayload_vftable[];
extern unsigned char hkbNamedIntEventPayload_vftable[];

// src: PC_PDB_2019 0x141986260
extern "C" void* hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* out, int zero);

struct LocalU {
    void* vt;
    void* pad;
    unsigned char rest[8];
};

void* getVtablehkbNamedIntEventPayload()
{
    LocalU u;
    u.vt = hkbNamedEventPayload_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(u.rest, 0);
    return hkbNamedIntEventPayload_vftable;
}
}   // namespace ns_getVtablehkbNamedIntEventPayload

// @f4 0x141986290
namespace ns_finishLoadedObjecthkbNamedRealEventPayload {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char hkbNamedEventPayload_vftable[];
extern unsigned char hkbNamedRealEventPayload_vftable[];
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void finishLoadedObjecthkbNamedRealEventPayload(Object* apArg1)
{
    if (apArg1 != 0)
    {
        apArg1->m0 = hkbNamedEventPayload_vftable;
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apArg1->m10);
        apArg1->m0 = hkbNamedRealEventPayload_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbNamedRealEventPayload

// @f4 0x1419862d0
namespace ns_cleanupLoadedObjecthkbNamedRealEventPayload {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbNamedRealEventPayload(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbNamedRealEventPayload

// @f4 0x1419862e0
namespace ns_getVtablehkbNamedRealEventPayload {
extern unsigned char hkbNamedEventPayload_vftable[];
extern unsigned char hkbNamedRealEventPayload_vftable[];

// src: PC_PDB_2019 0x1419862e0
extern "C" void* hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* out, int zero);

struct LocalU {
    void* vt;
    void* pad;
    unsigned char rest[8];
};

void* getVtablehkbNamedRealEventPayload()
{
    LocalU u;
    u.vt = hkbNamedEventPayload_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(u.rest, 0);
    return hkbNamedRealEventPayload_vftable;
}
}   // namespace ns_getVtablehkbNamedRealEventPayload

// @f4 0x141986310
namespace ns_finishLoadedObjecthkbNamedStringEventPayload {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag) throw();
    const char* m_stringAndFlag;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
};

class hkbEventPayload : public hkReferencedObject
{
public:
    virtual ~hkbEventPayload();
};

class hkbNamedEventPayload : public hkbEventPayload
{
public:
    hkbNamedEventPayload(hkFinishLoadedObjectFlag flag) throw() : m_name(flag) {}
    virtual ~hkbNamedEventPayload();
    hkStringPtr m_name;                 // 0x10
};

class hkbNamedStringEventPayload : public hkbNamedEventPayload
{
public:
    hkbNamedStringEventPayload(hkFinishLoadedObjectFlag flag) throw() : hkbNamedEventPayload(flag), m_data(flag) {}
    virtual ~hkbNamedStringEventPayload();
    hkStringPtr m_data;                 // 0x18
};

// src: PC_PDB_2019 0x141986310
void finishLoadedObjecthkbNamedStringEventPayload(void* p, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    if (p)
        new (p) hkbNamedStringEventPayload(flag);
}
}   // namespace ns_finishLoadedObjecthkbNamedStringEventPayload

// @f4 0x141986360
namespace ns_cleanupLoadedObjecthkbNamedStringEventPayload {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbNamedStringEventPayload(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbNamedStringEventPayload

// @f4 0x141986370
namespace ns_getVtablehkbNamedStringEventPayload {
// addr: 0x141986370
// src: RTTI (hkbNamedStringEventPayload finish-constructed vtable getter)

struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

struct NamedStringEventPayload
{
    const void* vtable;
    uint64_t m_memSizeAndRefCount;
    const char* m_name;
    const char* m_data;
};

extern "C" {
    void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* self, hkFinishLoadedObjectFlag flag);
    extern const void* const hkbNamedEventPayload_vftable[];
    extern const void* const hkbNamedStringEventPayload_vftable[];
}

const void* getVtablehkbNamedStringEventPayload()
{
    NamedStringEventPayload payload;
    hkFinishLoadedObjectFlag flag;

    flag.m_finishing = 0;
    payload.vtable = hkbNamedEventPayload_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&payload.m_name, flag);
    payload.vtable = hkbNamedStringEventPayload_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&payload.m_data, flag);
    return payload.vtable;
}
}   // namespace ns_getVtablehkbNamedStringEventPayload

// @f4 0x1419863c0
namespace ns_finishLoadedObjecthkbRealEventPayload {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbRealEventPayload_vftable;

void finishLoadedObjecthkbRealEventPayload(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbRealEventPayload_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbRealEventPayload

// @f4 0x1419863e0
namespace ns_cleanupLoadedObjecthkbRealEventPayload {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbRealEventPayload(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbRealEventPayload

// @f4 0x1419863f0
namespace ns_getVtablehkbRealEventPayload {
extern unsigned char hkbRealEventPayload_vftable[];

void* getVtablehkbRealEventPayload()
{
    return hkbRealEventPayload_vftable;
}
}   // namespace ns_getVtablehkbRealEventPayload

// @f4 0x141986400
namespace ns_finishLoadedObjecthkbStringEventPayload {
extern void* hkbStringEventPayload_vftable;

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* p);

void finishLoadedObjecthkbStringEventPayload(void* self)
{
    if (self != 0)
    {
        *(void**)self = &hkbStringEventPayload_vftable;
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((char*)self + 0x10);
    }
}
}   // namespace ns_finishLoadedObjecthkbStringEventPayload

// @f4 0x141986430
namespace ns_cleanupLoadedObjecthkbStringEventPayload {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbStringEventPayload(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbStringEventPayload

// @f4 0x1419864f0
namespace ns_hkbNamedIntEventPayload_ctor {
// src: PC_PDB_2019 0x1419864f0
// hkbNamedRealEventPayload's constructor (the same code serves the int payload, whose vtable is stored last).
class hkFinishLoadedObjectFlag {
public:
	int m_finishing;
};

class hkStringPtr {
public:
	hkStringPtr(hkFinishLoadedObjectFlag flag) throw();
	const char *m_stringAndFlag;
};

class hkbEventPayload {
public:
	virtual ~hkbEventPayload();
	void *refCountAndSize;
};

class hkbNamedEventPayload : public hkbEventPayload {
public:
	hkbNamedEventPayload(hkFinishLoadedObjectFlag flag) : m_name(flag) {}
	hkStringPtr m_name;
};

class hkbNamedIntEventPayload : public hkbNamedEventPayload {
public:
	hkbNamedIntEventPayload(hkFinishLoadedObjectFlag flag) : hkbNamedEventPayload(flag) {}
	int m_data;
};

hkbNamedIntEventPayload *hkbNamedIntEventPayload_ctor(hkbNamedIntEventPayload *self, hkFinishLoadedObjectFlag flag)
{
	self->hkbNamedIntEventPayload::hkbNamedIntEventPayload(flag);
	return self;
}
}   // namespace ns_hkbNamedIntEventPayload_ctor

// @f4 0x141986520
namespace ns_hkbNamedRealEventPayload_ctor {
// src: PC_PDB_2019 0x141986520

// hkStringPtr's finish-loaded constructor: an empty string pointer.
extern "C" void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* self);

// The two vtables, written out because the staging pack declares no shared types for this unit.
extern const void* const hkbNamedEventPayload_vftable[];
extern const void* const hkbNamedRealEventPayload_vftable[];

struct hkFinishLoadedObjectFlag {
    int m_finishing;
};

struct hkbNamedEventPayload {
    virtual ~hkbNamedEventPayload();
    void* unk08;
};

struct hkStringPtr {
    void* unk00;
};

struct hkbNamedRealEventPayload : hkbNamedEventPayload {
    hkStringPtr m_name;
    float m_data;
    hkbNamedRealEventPayload(hkFinishLoadedObjectFlag flag);
};

// A finish-loaded constructor: the base vtable is installed, the name's string pointer is
// constructed in place, then the final vtable replaces the base one before returning this.
hkbNamedRealEventPayload::hkbNamedRealEventPayload(hkFinishLoadedObjectFlag flag)
{
    *(const void**)(this) = hkbNamedEventPayload_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&m_name);
    *(const void**)(this) = hkbNamedRealEventPayload_vftable;
}
}   // namespace ns_hkbNamedRealEventPayload_ctor

// @f4 0x141986550
namespace ns_hkbNamedStringEventPayload_ctor {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag) throw();
    const char* m_stringAndFlag;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
};

class hkbEventPayload : public hkReferencedObject
{
public:
    virtual ~hkbEventPayload();
};

class hkbNamedEventPayload : public hkbEventPayload
{
public:
    hkbNamedEventPayload(hkFinishLoadedObjectFlag flag) throw() : m_name(flag) {}
    virtual ~hkbNamedEventPayload();
    hkStringPtr m_name;                 // 0x10
};

class hkbNamedStringEventPayload : public hkbNamedEventPayload
{
public:
    hkbNamedStringEventPayload(hkFinishLoadedObjectFlag flag) throw();
    virtual ~hkbNamedStringEventPayload();
    hkStringPtr m_data;                 // 0x18
};

// src: PC_PDB_2019 0x141986550
hkbNamedStringEventPayload::hkbNamedStringEventPayload(hkFinishLoadedObjectFlag flag) throw()
    : hkbNamedEventPayload(flag), m_data(flag)
{
}
}   // namespace ns_hkbNamedStringEventPayload_ctor

// @f4 0x1419865e0
namespace ns_hkbNamedEventPayload_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char hkBaseObject_vftable[];
void hkStringPtr_dtor(void*);

void* hkbNamedEventPayload_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbNamedEventPayload_dtor

// @f4 0x141986610
namespace ns_hkbNamedIntEventPayload_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char hkBaseObject_vftable[];
void hkStringPtr_dtor(void*);

void* hkbNamedIntEventPayload_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbNamedIntEventPayload_dtor

// @f4 0x141986640
namespace ns_hkbNamedRealEventPayload_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char hkBaseObject_vftable[];
void hkStringPtr_dtor(void*);

void* hkbNamedRealEventPayload_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbNamedRealEventPayload_dtor

// @f4 0x141986670
namespace ns_hkbNamedStringEventPayload_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
};

extern unsigned char hkBaseObject_vftable[];
void hkStringPtr_dtor(void*);

void* hkbNamedStringEventPayload_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m18);
    hkStringPtr_dtor(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbNamedStringEventPayload_dtor

// @f4 0x141986740
namespace ns_hkbIntEventPayload_operator_delete {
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

void hkbIntEventPayload_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbIntEventPayload_operator_delete

// @f4 0x141986790
namespace ns_hkbNamedEventPayload_operator_delete {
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

void hkbNamedEventPayload_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbNamedEventPayload_operator_delete

// @f4 0x1419867e0
namespace ns_hkbNamedIntEventPayload_operator_delete {
// src: PC_PDB_2019 0x1419867e0

// Thread-local storage lookup, imported from the system DLL.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok's memory allocator interface: a payload is handed back with blockFree.
class MemoryAllocator
{
public:
    virtual ~MemoryAllocator();                    // 0x00
    virtual void* BlockAlloc(int numBytes);        // 0x08
    virtual void BlockFree(void* p, int numBytes); // 0x10
};

// The per-thread memory state; the allocator the thread allocates from hangs
// off it.
class ThreadMemory
{
public:
    unsigned char unknown_00[0x58]; // 0x00: thread memory state
    MemoryAllocator* pAllocator;    // 0x58
};

// The TLS index of the thread memory state.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkbNamedIntEventPayload
{
public:
    static void operator delete(void* p, unsigned __int64 nbytes);

private:
    unsigned char unknown_00[0x0a]; // 0x00: event payload header
    unsigned short m_sizeHint;      // 0x0a
    unsigned char unknown_0c[0x0c]; // 0x0c
    int m_data;                     // 0x18
};

// Returns the payload's block to the thread's allocator, with the size the
// payload itself records when it carries one.
void hkbNamedIntEventPayload::operator delete(void* p, unsigned __int64 nbytes)
{
    hkbNamedIntEventPayload* pThis = static_cast<hkbNamedIntEventPayload*>(p);
    unsigned int numBytes = static_cast<unsigned int>(nbytes);
    unsigned short hint = pThis->m_sizeHint;
    if (hint != 0xFFFF)
        numBytes = hint;

    ThreadMemory* pThreadMemory = static_cast<ThreadMemory*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    pThreadMemory->pAllocator->BlockFree(p, numBytes);
}
}   // namespace ns_hkbNamedIntEventPayload_operator_delete

// @f4 0x141986830
namespace ns_hkbNamedRealEventPayload_operator_delete {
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

void hkbNamedRealEventPayload_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbNamedRealEventPayload_operator_delete

// @f4 0x141986880
namespace ns_hkbNamedStringEventPayload_operator_delete {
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

void hkbNamedStringEventPayload_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbNamedStringEventPayload_operator_delete

// @f4 0x1419868d0
namespace ns_hkbRealEventPayload_operator_delete {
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

void hkbRealEventPayload_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbRealEventPayload_operator_delete

// @f4 0x141986920
namespace ns_hkbIntEventPayload_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbIntEventPayload_scalar_deleting_dtor

// @f4 0x1419869f0
namespace ns_hkbNamedIntEventPayload_scalar_deleting_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkbNamedIntEventPayload;
struct hkMemoryRouter;
struct hkMemoryAllocator;

struct hkbNamedIntEventPayload
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short m_memSize; // +0xa, upper half of m_memSizeAndRefCount
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct hkMemoryRouter
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m_heap; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void vf1();
    virtual void* blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
void* hkStringPtr_dtor(void*, int);
extern "C" __declspec(dllimport) hkMemoryRouter* __stdcall TlsGetValue(int);

// src: PC_PDB_2019 0x1419869f0 (hkbNamedIntEventPayload vector deleting destructor)
void* hkbNamedIntEventPayload_VectorDeletingDestructor(hkbNamedIntEventPayload* self, int flags)
{
    hkStringPtr_dtor(&self->m10, flags);
    self->m0 = hkBaseObject_vftable;
    int value5 = flags;
    if ((flags & 1) != 0)
    {
        int value2 = 0x20;
        if (self->m_memSize != 0xffff)
        {
            value2 = self->m_memSize;
        }
        hkMemoryRouter* result2 = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m_heap->blockFree(self, value2);
        value5 = value2;
    }
    return self;
}
}   // namespace ns_hkbNamedIntEventPayload_scalar_deleting_dtor

// @f4 0x141986a60
namespace ns_hkbNamedRealEventPayload_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
void* hkStringPtr_dtor(void*, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkbNamedRealEventPayload_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    hkStringPtr_dtor(&apArg1->m10, apArg2);
    apArg1->m0 = hkBaseObject_vftable;
    int value5 = apArg2;
    if ((apArg2 & 1) != 0)
    {
        int value2 = 0x20;
        if (apArg1->ma != 0xffff)
        {
            value2 = apArg1->ma;
        }
        Object2* result2 = (Object2*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(apArg1, value2);
        value5 = value2;
    }
    return apArg1;
}
}   // namespace ns_hkbNamedRealEventPayload_scalar_deleting_dtor

// @f4 0x141986b40
namespace ns_hkbRealEventPayload_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbRealEventPayload_scalar_deleting_dtor

// @f4 0x142ae3490
namespace ns_init_hkbEventPayloadClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbEventPayloadClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkbEventPayloadClass()
{
    hkClass_ctor(hkbEventPayloadClass, "hkbEventPayload", hkReferencedObjectClass_2, 16,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbEventPayloadClass

// @f4 0x142ae34f0
namespace ns_init_hkbEventPayloadListClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbEventPayloadListClass;
extern const hkClass hkbEventPayloadClass;
extern hkClassMember const hkbEventPayloadListClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbEventPayloadList"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbEventPayloadList()
{
    hkClass_ctor(&hkbEventPayloadListClass, "hkbEventPayloadList", &hkbEventPayloadClass, 0x20, 0, 0,
                  0, 0, hkbEventPayloadListClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbEventPayloadListClass

// @f4 0x142ae3560
namespace ns_init_hkbEventPayloadListTypeInfo {
extern const char* hkbEventPayloadListTypeInfo;
extern const char* hkbEventPayloadListTypeInfo_m_scopedName;
extern void* hkbEventPayloadListTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbEventPayloadListTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbEventPayloadListTypeInfo_m_vtable;
extern unsigned __int64 hkbEventPayloadListTypeInfo_m_size;
void* getVtablehkbEventPayloadList();
void finishLoadedObjecthkbEventPayloadList(void* apObject);
void cleanupLoadedObjecthkbEventPayloadList(void* apObject);

void init_hkbEventPayloadListTypeInfo()
{
	void* pType = getVtablehkbEventPayloadList();
	hkbEventPayloadListTypeInfo = "hkbEventPayloadList";
	hkbEventPayloadListTypeInfo_m_scopedName = "!hkbEventPayloadList";
	hkbEventPayloadListTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbEventPayloadList;
	hkbEventPayloadListTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbEventPayloadList;
	hkbEventPayloadListTypeInfo_m_vtable = pType;
	hkbEventPayloadListTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkbEventPayloadListTypeInfo

// @f4 0x142ae35c0
namespace ns_init_hkbEventPayloadTypeInfo {
void cleanupLoadedObjecthkbEventPayload(void* object);
void finishLoadedObjecthkbEventPayload(void* object);
void* getVtablehkbEventPayload();

struct TypeInfo
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo hkbEventPayloadTypeInfo;

// Registers the Havok type info for hkbEventPayload (src: STRING "hkbEventPayload").
void init_hkbEventPayloadTypeInfo()
{
    void* classInfo = getVtablehkbEventPayload();
    hkbEventPayloadTypeInfo.name = "hkbEventPayload";
    hkbEventPayloadTypeInfo.scopedName = "!hkbEventPayload";
    hkbEventPayloadTypeInfo.finishLoaded = finishLoadedObjecthkbEventPayload;
    hkbEventPayloadTypeInfo.cleanupLoaded = cleanupLoadedObjecthkbEventPayload;
    hkbEventPayloadTypeInfo.classInfo = classInfo;
    hkbEventPayloadTypeInfo.size = 0x10;
}
}   // namespace ns_init_hkbEventPayloadTypeInfo

// @f4 0x142ae3620
namespace ns_init_hkbIntEventPayloadClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbIntEventPayloadClass;
extern const hkClass hkbEventPayloadClass;
extern hkClassMember const hkbIntEventPayloadClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbIntEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbIntEventPayload()
{
    hkClass_ctor(&hkbIntEventPayloadClass, "hkbIntEventPayload", &hkbEventPayloadClass, 0x18, 0, 0,
                  0, 0, hkbIntEventPayloadClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbIntEventPayloadClass

// @f4 0x142ae3690
namespace ns_init_hkbIntEventPayloadTypeInfo {
extern const char* hkbIntEventPayloadTypeInfo;
extern const char* hkbIntEventPayloadTypeInfo_m_scopedName;
extern void* hkbIntEventPayloadTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbIntEventPayloadTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbIntEventPayloadTypeInfo_m_vtable;
extern unsigned __int64 hkbIntEventPayloadTypeInfo_m_size;
void* getVtablehkbIntEventPayload();
void finishLoadedObjecthkbIntEventPayload(void* apObject);
void cleanupLoadedObjecthkbIntEventPayload(void* apObject);

void init_hkbIntEventPayloadTypeInfo()
{
	void* pType = getVtablehkbIntEventPayload();
	hkbIntEventPayloadTypeInfo = "hkbIntEventPayload";
	hkbIntEventPayloadTypeInfo_m_scopedName = "!hkbIntEventPayload";
	hkbIntEventPayloadTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbIntEventPayload;
	hkbIntEventPayloadTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbIntEventPayload;
	hkbIntEventPayloadTypeInfo_m_vtable = pType;
	hkbIntEventPayloadTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hkbIntEventPayloadTypeInfo

// @f4 0x142ae36f0
namespace ns_init_hkbNamedEventPayloadClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbNamedEventPayloadClass;
extern const hkClass hkbEventPayloadClass;
extern hkClassMember const hkbNamedEventPayloadClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbNamedEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbNamedEventPayload()
{
    hkClass_ctor(&hkbNamedEventPayloadClass, "hkbNamedEventPayload", &hkbEventPayloadClass, 0x18, 0, 0,
                  0, 0, hkbNamedEventPayloadClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbNamedEventPayloadClass

// @f4 0x142ae3760
namespace ns_init_hkbNamedEventPayloadTypeInfo {
struct hkbNamedEventPayload
{
    const void* vtable;
    uint16_t memorySizeAndFlags;
    int16_t referenceCount;
    const char* name;
};


const void* getVtablehkbNamedEventPayload();
void finishLoadedObjecthkbNamedEventPayload(hkbNamedEventPayload* payload, int finishing);
void cleanupLoadedObjecthkbNamedEventPayload(hkbNamedEventPayload* payload);

extern const char* hkbNamedEventPayloadTypeInfo;
extern const char* hkbNamedEventPayloadTypeInfo_m_scopedName;
extern void (*hkbNamedEventPayloadTypeInfo_m_finishLoadedObjectFunction)(hkbNamedEventPayload*, int);
extern void (*hkbNamedEventPayloadTypeInfo_m_cleanupLoadedObjectFunction)(hkbNamedEventPayload*);
extern const void* hkbNamedEventPayloadTypeInfo_m_vtable;
extern size_t hkbNamedEventPayloadTypeInfo_m_size;

void init_hkbNamedEventPayloadTypeInfo()
{
    const void* payloadVtable = getVtablehkbNamedEventPayload();
    hkbNamedEventPayloadTypeInfo = "hkbNamedEventPayload";
    hkbNamedEventPayloadTypeInfo_m_scopedName = "!hkbNamedEventPayload";
    hkbNamedEventPayloadTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbNamedEventPayload;
    hkbNamedEventPayloadTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbNamedEventPayload;
    hkbNamedEventPayloadTypeInfo_m_vtable = payloadVtable;
    hkbNamedEventPayloadTypeInfo_m_size = sizeof(hkbNamedEventPayload);
}
}   // namespace ns_init_hkbNamedEventPayloadTypeInfo

// @f4 0x142ae37c0
namespace ns_init_hkbNamedIntEventPayloadClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbNamedIntEventPayloadClass;
extern const hkClass hkbNamedEventPayloadClass;
extern hkClassMember const hkbNamedIntEventPayloadClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbNamedIntEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbNamedIntEventPayload()
{
    hkClass_ctor(&hkbNamedIntEventPayloadClass, "hkbNamedIntEventPayload", &hkbNamedEventPayloadClass, 0x20, 0, 0,
                  0, 0, hkbNamedIntEventPayloadClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbNamedIntEventPayloadClass

// @f4 0x142ae3830
namespace ns_init_hkbNamedIntEventPayloadTypeInfo {
extern const char* hkbNamedIntEventPayloadTypeInfo;
extern const char* hkbNamedIntEventPayloadTypeInfo_m_scopedName;
extern void* hkbNamedIntEventPayloadTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbNamedIntEventPayloadTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbNamedIntEventPayloadTypeInfo_m_vtable;
extern unsigned __int64 hkbNamedIntEventPayloadTypeInfo_m_size;
void* getVtablehkbNamedIntEventPayload();
void finishLoadedObjecthkbNamedIntEventPayload(void* apObject);
void cleanupLoadedObjecthkbNamedIntEventPayload(void* apObject);

void init_hkbNamedIntEventPayloadTypeInfo()
{
	void* pType = getVtablehkbNamedIntEventPayload();
	hkbNamedIntEventPayloadTypeInfo = "hkbNamedIntEventPayload";
	hkbNamedIntEventPayloadTypeInfo_m_scopedName = "!hkbNamedIntEventPayload";
	hkbNamedIntEventPayloadTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbNamedIntEventPayload;
	hkbNamedIntEventPayloadTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbNamedIntEventPayload;
	hkbNamedIntEventPayloadTypeInfo_m_vtable = pType;
	hkbNamedIntEventPayloadTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkbNamedIntEventPayloadTypeInfo

// @f4 0x142ae3890
namespace ns_init_hkbNamedRealEventPayloadClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbNamedRealEventPayloadClass;
extern const hkClass hkbNamedEventPayloadClass;
extern hkClassMember const hkbNamedRealEventPayloadClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbNamedRealEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbNamedRealEventPayload()
{
    hkClass_ctor(&hkbNamedRealEventPayloadClass, "hkbNamedRealEventPayload", &hkbNamedEventPayloadClass, 0x20, 0, 0,
                  0, 0, hkbNamedRealEventPayloadClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbNamedRealEventPayloadClass

// @f4 0x142ae3900
namespace ns_init_hkbNamedRealEventPayloadTypeInfo {
extern const char* hkbNamedRealEventPayloadTypeInfo;
extern const char* hkbNamedRealEventPayloadTypeInfo_m_scopedName;
extern void* hkbNamedRealEventPayloadTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbNamedRealEventPayloadTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbNamedRealEventPayloadTypeInfo_m_vtable;
extern unsigned __int64 hkbNamedRealEventPayloadTypeInfo_m_size;
void* getVtablehkbNamedRealEventPayload();
void finishLoadedObjecthkbNamedRealEventPayload(void* apObject);
void cleanupLoadedObjecthkbNamedRealEventPayload(void* apObject);

void init_hkbNamedRealEventPayloadTypeInfo()
{
	void* pType = getVtablehkbNamedRealEventPayload();
	hkbNamedRealEventPayloadTypeInfo = "hkbNamedRealEventPayload";
	hkbNamedRealEventPayloadTypeInfo_m_scopedName = "!hkbNamedRealEventPayload";
	hkbNamedRealEventPayloadTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbNamedRealEventPayload;
	hkbNamedRealEventPayloadTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbNamedRealEventPayload;
	hkbNamedRealEventPayloadTypeInfo_m_vtable = pType;
	hkbNamedRealEventPayloadTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkbNamedRealEventPayloadTypeInfo

// @f4 0x142ae3960
namespace ns_init_hkbNamedStringEventPayloadClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbNamedStringEventPayloadClass;
extern const hkClass hkbNamedEventPayloadClass;
extern hkClassMember const hkbNamedStringEventPayloadClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbNamedStringEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbNamedStringEventPayload()
{
    hkClass_ctor(&hkbNamedStringEventPayloadClass, "hkbNamedStringEventPayload", &hkbNamedEventPayloadClass, 0x20, 0, 0,
                  0, 0, hkbNamedStringEventPayloadClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbNamedStringEventPayloadClass

// @f4 0x142ae39d0
namespace ns_init_hkbNamedStringEventPayloadTypeInfo {
extern const char* hkbNamedStringEventPayloadTypeInfo;
extern const char* hkbNamedStringEventPayloadTypeInfo_m_scopedName;
extern void* hkbNamedStringEventPayloadTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbNamedStringEventPayloadTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbNamedStringEventPayloadTypeInfo_m_vtable;
extern unsigned __int64 hkbNamedStringEventPayloadTypeInfo_m_size;
void* getVtablehkbNamedStringEventPayload();
void finishLoadedObjecthkbNamedStringEventPayload(void* apObject);
void cleanupLoadedObjecthkbNamedStringEventPayload(void* apObject);

void init_hkbNamedStringEventPayloadTypeInfo()
{
	void* pType = getVtablehkbNamedStringEventPayload();
	hkbNamedStringEventPayloadTypeInfo = "hkbNamedStringEventPayload";
	hkbNamedStringEventPayloadTypeInfo_m_scopedName = "!hkbNamedStringEventPayload";
	hkbNamedStringEventPayloadTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbNamedStringEventPayload;
	hkbNamedStringEventPayloadTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbNamedStringEventPayload;
	hkbNamedStringEventPayloadTypeInfo_m_vtable = pType;
	hkbNamedStringEventPayloadTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkbNamedStringEventPayloadTypeInfo

// @f4 0x142ae3a30
namespace ns_init_hkbRealEventPayloadClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbRealEventPayloadClass;
extern const hkClass hkbEventPayloadClass;
extern hkClassMember const hkbRealEventPayloadClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbRealEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbRealEventPayload()
{
    hkClass_ctor(&hkbRealEventPayloadClass, "hkbRealEventPayload", &hkbEventPayloadClass, 0x18, 0, 0,
                  0, 0, hkbRealEventPayloadClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbRealEventPayloadClass

// @f4 0x142ae3aa0
namespace ns_init_hkbRealEventPayloadTypeInfo {
// A Havok class registration entry (hkTypeInfo-style): names, finish/cleanup callbacks, class and size.
struct HavokClassEntry {
    const char* name;                 // 00
    const char* scopedName;           // 08
    void (*finishFunction)(void*);    // 10
    void (*cleanupFunction)(void*);   // 18
    void* classInfo;                  // 20
    uint64_t size;                    // 28
};

extern HavokClassEntry hkbRealEventPayloadTypeInfo;
// Returns the hkClass of hkbRealEventPayload.
void* getVtablehkbRealEventPayload();
void finishLoadedObjecthkbRealEventPayload(void* object);
void cleanupLoadedObjecthkbRealEventPayload(void* object);

// src: string "hkbRealEventPayload" - static initializer of its class entry.
void init_hkbRealEventPayloadTypeInfo()
{
    void* classInfo = getVtablehkbRealEventPayload();
    hkbRealEventPayloadTypeInfo.name = "hkbRealEventPayload";
    hkbRealEventPayloadTypeInfo.scopedName = "!hkbRealEventPayload";
    hkbRealEventPayloadTypeInfo.finishFunction = finishLoadedObjecthkbRealEventPayload;
    hkbRealEventPayloadTypeInfo.cleanupFunction = cleanupLoadedObjecthkbRealEventPayload;
    hkbRealEventPayloadTypeInfo.classInfo = classInfo;
    hkbRealEventPayloadTypeInfo.size = 0x18;
}
}   // namespace ns_init_hkbRealEventPayloadTypeInfo

// @f4 0x142ae3b00
namespace ns_init_hkbStringEventPayloadClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbStringEventPayloadClass;
extern const hkClass hkbEventPayloadClass;
extern hkClassMember const hkbStringEventPayloadClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbStringEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbStringEventPayload()
{
    hkClass_ctor(&hkbStringEventPayloadClass, "hkbStringEventPayload", &hkbEventPayloadClass, 0x18, 0, 0,
                  0, 0, hkbStringEventPayloadClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbStringEventPayloadClass

// @f4 0x142ae3b70
namespace ns_init_hkbStringEventPayloadTypeInfo {
extern const char* hkbStringEventPayloadTypeInfo;
extern const char* hkbStringEventPayloadTypeInfo_m_scopedName;
extern void* hkbStringEventPayloadTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbStringEventPayloadTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbStringEventPayloadTypeInfo_m_vtable;
extern unsigned __int64 hkbStringEventPayloadTypeInfo_m_size;
void* getVtablehkbStringEventPayload();
void finishLoadedObjecthkbStringEventPayload(void* apObject);
void cleanupLoadedObjecthkbStringEventPayload(void* apObject);

void init_hkbStringEventPayloadTypeInfo()
{
	void* pType = getVtablehkbStringEventPayload();
	hkbStringEventPayloadTypeInfo = "hkbStringEventPayload";
	hkbStringEventPayloadTypeInfo_m_scopedName = "!hkbStringEventPayload";
	hkbStringEventPayloadTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbStringEventPayload;
	hkbStringEventPayloadTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbStringEventPayload;
	hkbStringEventPayloadTypeInfo_m_vtable = pType;
	hkbStringEventPayloadTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hkbStringEventPayloadTypeInfo
