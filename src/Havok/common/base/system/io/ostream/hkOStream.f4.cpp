// Functions of Havok/common/base/system/io/ostream/hkOStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x14174cde0
namespace ns_hkOstream_ctor_hkMemoryTrack {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkReferencedObject
{
public:
    hkReferencedObject() throw() : m_refAndSize(0xffff0001) {}
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hkStreamWriter : public hkReferencedObject
{
public:
    hkStreamWriter() throw() {}
};

class hkMemoryTrack;

class hkMemoryTrackStreamWriter : public hkStreamWriter
{
public:
    enum Mode { TRACK_BORROWED = 1 };
    hkMemoryTrackStreamWriter(hkMemoryTrack* track, int mode) throw() : m_track(track), m_mode(mode) {}
    virtual ~hkMemoryTrackStreamWriter();

    void* operator new(size_t, void* p) throw() { return p; }

    hkMemoryTrack* m_track;     // 0x10
    int m_mode;                 // 0x18
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr() throw() : m_pntr(0) {}
    void setAndDontIncrementRefCount(T* p)
    {
        T* old = m_pntr;
        if (old && old != p)
            old->removeReference();
        m_pntr = p;
    }
    T* m_pntr;
};

class hkOstream : public hkReferencedObject
{
public:
    hkOstream(hkMemoryTrack* buf);
    virtual ~hkOstream();

    hkRefPtr<hkStreamWriter> m_writer;      // 0x10
};

// src: PC_PDB_2019 0x14174cde0
hkOstream::hkOstream(hkMemoryTrack* buf)
{
    void* mem = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkMemoryTrackStreamWriter));
    hkMemoryTrackStreamWriter* writer = mem ? new (mem) hkMemoryTrackStreamWriter(buf, hkMemoryTrackStreamWriter::TRACK_BORROWED) : 0;
    hkStreamWriter* old = m_writer.m_pntr;
    if (old && old != writer)
        old->removeReference();
    m_writer.m_pntr = writer;
}
}   // namespace ns_hkOstream_ctor_hkMemoryTrack
