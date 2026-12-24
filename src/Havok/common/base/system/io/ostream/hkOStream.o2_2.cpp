// Functions of Havok/common/base/system/io/ostream/hkOStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14174cb40
namespace ns_hkOstream_ctor_hkStreamWriter {
struct hkOstream;

struct hkOstream
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};


extern unsigned char hkOstream_vftable[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void* hkOstream_ctor_hkStreamWriter(hkOstream* apThis, void* sw)
{
    apThis->m8 = 0xffff0001;
    apThis->m0 = hkOstream_vftable;
    if (sw != 0)
    {
        HkAddReference(sw);
    }
    apThis->m10 = sw;
    return apThis;
}
}   // namespace ns_hkOstream_ctor_hkStreamWriter

// @f4 0x14174cba0
namespace ns_hkOstream_ctor_char {
// src: PC_PDB_2019 0x14174cba0
class __declspec(novtable) hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() { m_countAndSize = (long)0xFFFF0001; }
    virtual void V1();
    virtual void V2();
    virtual void deleteThisReferencedObject() const; // slot 3
    void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long updated;
            for (;;)
            {
                long old = m_countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
                if (_InterlockedCompareExchange(&m_countAndSize, updated, old) == old)
                    break;
            }
            if ((unsigned short)updated == 0)
                deleteThisReferencedObject();
        }
    }
    union
    {
        mutable long m_countAndSize;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

template <class T> class hkRefNew
{
public:
    explicit hkRefNew(T* t) : m_pntr(t) {}
    T* stealOwnership() { T* p = m_pntr; m_pntr = 0; return p; }
    T* m_pntr;
};

template <class T> class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}
    void operator=(hkRefNew<T> rp)
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.stealOwnership();
    }
    T* m_pntr;
};

class hkStreamWriter : public hkReferencedObject {};

class hkFileSystem
{
public:
    enum OpenFlags { OPEN_DEFAULT = 3 };
    virtual ~hkFileSystem();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual hkRefNew<hkStreamWriter> openWriter(const char* name, OpenFlags flags); // slot 5
};
extern hkFileSystem* hkSingleton_hkFileSystem_s_instance; // hkSingleton<hkFileSystem>::s_instance

class hkOstream : public hkReferencedObject
{
public:
    hkOstream(const char* filename);
    virtual ~hkOstream();
    hkRefPtr<hkStreamWriter> m_writer;
};

hkOstream::hkOstream(const char* filename)
{
    m_writer = hkSingleton_hkFileSystem_s_instance->openWriter(filename, hkFileSystem::OPEN_DEFAULT);
}
}   // namespace ns_hkOstream_ctor_char

// @f4 0x14174cd20
namespace ns_hkOstream_ctor_hkArray_char_hkContainerHeapAllocator {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    unsigned int m8;
    uint8_t padc[0x4];
    void* m10;
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkOstream_vftable[];
void* hkArrayStreamWriter_ctor(void*, void*, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

Object* hkOstream_ctor_hkArray_char_hkContainerHeapAllocator(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 0xffff0001;
    (&apArg1->m0)[0] = hkOstream_vftable;
    apArg1->m10 = 0;
    Object2* result = (Object2*)(TlsGetValue(hkMemoryRouter_s_memoryRouter, apArg2));
    void* result2 = result->m58->vf1(0 + 0x28);
    void* value4 = 0;
    if (result2 != 0)
    {
        void* result3 = hkArrayStreamWriter_ctor(result2, apArg2, 0 + 1);
        value4 = result3;
    }
    if (apArg1->m10 != 0 && (void*)apArg1->m10 != (void*)value4)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = value4;
    return apArg1;
}
}   // namespace ns_hkOstream_ctor_hkArray_char_hkContainerHeapAllocator

// @f4 0x14174ceb0
namespace ns_hkOstream_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};


extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkOstream_vftable[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkOstream_dtor(Object* apArg1)
{
    apArg1->m0 = hkOstream_vftable;
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkOstream_dtor

// @f4 0x14174cf30
namespace ns_hkOstream_isOk {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual Object3* vf4(void*);
};

struct Object3
{
    unsigned char m0; // +0x0
};

struct Object4
{
    unsigned char m0; // +0x0
};


void* hkOstream_isOk(Object* apArg1, Object4* apArg2)
{
    __int64 tmp;
    if (apArg1->m10 != 0)
    {
        if (apArg1->m10->vf4(&tmp)->m0 != 0)
        {
            apArg2->m0 = 1;
            return apArg2;
        }
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkOstream_isOk

// @f4 0x14174cf70
namespace ns_hkOstream_operator_shl_void {
extern const char string_1442[];

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void hkString_snprintf(void* buffer, unsigned int size, const char* format, void* arg);
void writeString_hkOStream(void* owner, void* buffer);

Context* hkOstream_operator_shl_void(Context* context, void* arg)
{
    char buffer[0x2750 - 0x28];

    hkString_snprintf(buffer, sizeof(buffer), string_1442, arg);
    writeString_hkOStream(context->unk10, buffer);

    return context;
}
}   // namespace ns_hkOstream_operator_shl_void

// @f4 0x14174cfc0
namespace ns_hkOstream_operator_shl_hkBool {
// src: Havok 2014.1.0 SDK, Common/Base/System/Io/OStream/hkOStream.h, Common/Base/System/Io/Writer/hkStreamWriter.h,
// Common/Base/Object/hkBaseObject.h, Common/Base/Object/hkReferencedObject.h, Common/Base/Types/hkRefPtr.h and
// hkRefPtr.inl, Common/Base/Types/hkBaseTypes.h

typedef unsigned int hkUint32;

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }

    operator bool() const { return m_bool != 0; }

private:
    char m_bool;
};

template <class TYPE>
class hkRefPtr
{
public:
    TYPE* val() const { return m_pntr; }
    operator TYPE*() const { return val(); }

private:
    TYPE* m_pntr;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
private:
    hkUint32 m_memSizeAndRefCount;
};

class hkStreamWriter;

// writeString(hkStreamWriter*, const char*), file-static in hkOStream (src: PDB 1.10.155)
void writeString_hkOStream(hkStreamWriter* sb, const char* s);

class hkOstream : public hkReferencedObject
{
public:
    // src: PC_PDB_2019 0x14174cfc0
    hkOstream& operator<<(hkBool b);

protected:
    hkRefPtr<hkStreamWriter> m_writer;
};

// src: PC_PDB_2019 0x14174cfc0 (function name)
// src: PDB 1.10.155 (parameter names)
hkOstream& hkOstream::operator<<(hkBool b)
{
    writeString_hkOStream(m_writer, b ? "true" : "false");
    return *this;
}
}   // namespace ns_hkOstream_operator_shl_hkBool
