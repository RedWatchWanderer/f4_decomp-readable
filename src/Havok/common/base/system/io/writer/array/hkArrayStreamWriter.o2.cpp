// Functions of Havok/common/base/system/io/writer/array/hkArrayStreamWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x1418e2ac0
namespace ns_hkMemoryTrack_dtor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10;
    int m18;
    int m1c;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMemoryTrack_clear(void*);

void hkMemoryTrack_dtor(Object* apArg1)
{
    hkMemoryTrack_clear(apArg1);
    int value2 = apArg1->m1c;
    apArg1->m18 = 0;
    if (value2 >= 0)
    {
        void* sectors = apArg1->m10;
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(sectors, (value2 & 0x3fffffff) * 8);
    }
    apArg1->m1c = 0x80000000;
    (&apArg1->m10)[0] = 0;
}
}   // namespace ns_hkMemoryTrack_dtor

// @f4 0x1418e2b20
namespace ns_hkMemoryTrack_clear {
// Havok 2014.1 hkArrayStreamWriter.h
class hkMemoryTrack
{
public:
	void clear();

	int m_numBytesPerSector;
	int m_numBytesLastSector;
	int m_numBytesRead;
	int m_numSectorsUnloaded;
	hkArray<hkUint8*> m_sectors;
};

// src: PC_PDB_2019 0x1418e2b20
void hkMemoryTrack::clear()
{
	for (int i = 0; i < m_sectors.getSize(); i++)
	{
		hkDeallocateChunk<hkUint8>(m_sectors[i], m_numBytesPerSector, HK_MEMORY_CLASS_ARRAY);
	}
	m_sectors.clearAndDeallocate();
	m_numBytesLastSector = m_numBytesPerSector;
	m_numBytesRead = 0;
	m_numSectorsUnloaded = 0;
}
}   // namespace ns_hkMemoryTrack_clear

// @f4 0x1418e2bf0
namespace ns_hkMemoryTrack_write {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// hkMemoryRouter::s_memoryRouter's TLS slot and hkContainerHeapAllocator::s_alloc.
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern char hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

struct hkMemoryRouter_1418e2bf0 {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    hkMemoryAllocator* m_heap;
};

// hkArrayUtil::_reserveMore
void hkArrayUtil_reserveMore(void* alloc, void* array, int sizeElem);
// hkString::memCpy
void hkString_memCpy(void* dst, const void* src, int n);

struct hkArrayCharPtr {
    char** m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(char* const& e)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(char*));
        m_data[m_size++] = e;
    }
};

class hkMemoryTrack {
public:
    void write(const void* data, int numBytes);

    int m_numBytesPerBlock;
    int m_numBytesLastBlock;
    uint64_t unk08;
    hkArrayCharPtr m_blocks;
};

// src: PC_PDB_2019 0x1418e2bf0
void hkMemoryTrack::write(const void* data, int numBytes)
{
    const char* cur = static_cast<const char*>(data);
    int bufIndex = m_blocks.m_size - 1;
    while (numBytes > 0)
    {
        int blockSize = m_numBytesPerBlock;
        int space = blockSize - m_numBytesLastBlock;
        if (space == 0)
        {
            hkMemoryRouter_1418e2bf0* router = static_cast<hkMemoryRouter_1418e2bf0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            char* block = static_cast<char*>(router->m_heap->blockAlloc(blockSize));
            m_blocks.pushBack(block);
            space = m_numBytesPerBlock;
            m_numBytesLastBlock = 0;
            bufIndex++;
        }
        char* dst = m_blocks.m_data[bufIndex] + m_numBytesLastBlock;
        if (numBytes > space)
        {
            hkString_memCpy(dst, cur, space);
            numBytes -= space;
            cur += space;
            m_numBytesLastBlock = m_numBytesPerBlock;
        }
        else
        {
            hkString_memCpy(dst, cur, numBytes);
            m_numBytesLastBlock += numBytes;
            break;
        }
    }
}
}   // namespace ns_hkMemoryTrack_write

// @f4 0x1418e2d00
namespace ns_hkMemoryTrack_unloadReadSectors {
class hkMemoryTrack
{
public:
    int m_numBytesPerSector;
    int m_numBytesLastSector;
    int m_numBytesRead;
    int m_numSectorsUnloaded;
    hkArray<unsigned char*, hkContainerHeapAllocator> m_sectors;

    void unloadReadSectors();
};

// src: PC_PDB_2019 0x1418e2d00
void hkMemoryTrack::unloadReadSectors()
{
    int count = (m_numBytesRead - m_numBytesPerSector * m_numSectorsUnloaded) / m_numBytesPerSector;
    for (int i = 0; i < count; ++i)
    {
        int sectorSize = m_numBytesPerSector;
        unsigned char* sector = m_sectors[0];
        hkMemoryRouter::getInstance().heap().blockFree(sector, sectorSize);
        m_sectors.removeAtAndCopy(0);
        m_numSectorsUnloaded++;
    }
}
}   // namespace ns_hkMemoryTrack_unloadReadSectors

// @f4 0x1418e2dc0
namespace ns_hkMemoryTrack_appendByMove {
// src: PC_PDB_2019 0x1418e2dc0

extern "C" {
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern uint32_t hkMemoryRouter_s_memoryRouter;
}

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <typename T>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    inline void clearAndDeallocate() {
        int cap = m_capacityAndFlags;
        m_size = 0;
        if (cap >= 0) {
            hkMemoryAllocator& alloc = hkContainerHeapAllocator_s_alloc;
            alloc.bufFree(m_data, (cap & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

class hkMemoryTrack {
public:
    void write(const void* data, int numBytes);
    void clear();
    void appendByMove(hkMemoryTrack* other);

    int m_sectorSize;
    int m_curOffset;
    void* m_unk08;
    hkArray<void*> m_sectors;
};

void hkMemoryTrack::appendByMove(hkMemoryTrack* other) {
    int numSectors = other->m_sectors.m_size;
    for (int i = 0; i < numSectors - 1; ++i) {
        void* sec = other->m_sectors.m_data[i];
        write(sec, other->m_sectorSize);
        int sectorSize = other->m_sectorSize;
        void** tls = (void**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ((hkMemoryAllocator*)tls[11])->blockFree(sec, sectorSize);
    }
    if (numSectors != 0) {
        void* lastSec = other->m_sectors.m_data[numSectors - 1];
        write(lastSec, other->m_curOffset);
        int sectorSize = other->m_sectorSize;
        void** tls = (void**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ((hkMemoryAllocator*)tls[11])->blockFree(lastSec, sectorSize);
    }
    other->m_sectors.clearAndDeallocate();
    other->clear();
}
}   // namespace ns_hkMemoryTrack_appendByMove

// @f4 0x1418e2ef0
namespace ns_hkMemoryTrack_read {
// Havok 2014.1 hkArrayStreamWriter.h
class hkMemoryTrack
{
public:
	void read(void* data, int numBytes);

	int m_numBytesPerSector;
	int m_numBytesLastSector;
	int m_numBytesRead;
	int m_numSectorsUnloaded;
	hkArray<hkUint8*> m_sectors;
};

void hkString_memCpy(void* dst, const void* src, int n);

// src: PC_PDB_2019 0x1418e2ef0
void hkMemoryTrack::read(void* data, int numBytes)
{
	int sectorIndex = m_numBytesRead / m_numBytesPerSector - m_numSectorsUnloaded;
	int offset = m_numBytesRead - (sectorIndex + m_numSectorsUnloaded) * m_numBytesPerSector;
	while (numBytes > 0)
	{
		int sectorSize = (sectorIndex < m_sectors.getSize() - 1) ? m_numBytesPerSector : m_numBytesLastSector;
		int numAvailable = sectorSize - offset;
		const hkUint8* src = m_sectors[sectorIndex] + offset;
		if (numBytes <= numAvailable)
		{
			hkString_memCpy(data, src, numBytes);
			m_numBytesRead += numBytes;
			return;
		}
		hkString_memCpy(data, src, numAvailable);
		m_numBytesRead += numAvailable;
		numBytes -= numAvailable;
		data = static_cast<hkUint8*>(data) + numAvailable;
		sectorIndex++;
		offset = 0;
	}
}
}   // namespace ns_hkMemoryTrack_read

// @f4 0x1418e2fb0
namespace ns_hkMemoryTrackStreamWriter_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkMemoryTrack_clear(void*);

void hkMemoryTrackStreamWriter_clear(Object* apArg1)
{
    hkMemoryTrack_clear(apArg1->m10);
}
}   // namespace ns_hkMemoryTrackStreamWriter_clear

// @f4 0x1418e2fc0
namespace ns_hkMemoryTrackStreamWriter_write {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkMemoryTrack_write(void*, void*, int);

int hkMemoryTrackStreamWriter_write(Object* apArg1, void* apArg2, int apArg3)
{
    hkMemoryTrack_write(apArg1->m10, apArg2, apArg3);
    return apArg3;
}
}   // namespace ns_hkMemoryTrackStreamWriter_write

// @f4 0x1418e2fe0
namespace ns_hkMemoryTrackStreamReader_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned int m18; // +0x18
    int m1c; // +0x1c
    unsigned char m20; // +0x20
};

extern unsigned char hkMemoryTrackStreamReader_vftable[];

Object* hkMemoryTrackStreamReader_ctor(Object* apArg1, void* apArg2, int apArg3, unsigned char apArg4)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m1c = apArg3;
    apArg1->m0 = hkMemoryTrackStreamReader_vftable;
    apArg1->m10 = apArg2;
    apArg1->m18 = 0xffffffff;
    apArg1->m20 = apArg4;
    return apArg1;
}
}   // namespace ns_hkMemoryTrackStreamReader_ctor
