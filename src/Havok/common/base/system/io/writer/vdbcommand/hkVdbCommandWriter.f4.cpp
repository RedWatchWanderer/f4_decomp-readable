// Functions of Havok/common/base/system/io/writer/vdbcommand/hkVdbCommandWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141a9df50
namespace ns_hkVdbCommandWriter_ctor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);

    template <typename TYPE>
    TYPE* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * int(sizeof(TYPE));
        void* p = bufAlloc(n);
        reqNumInOut = n / int(sizeof(TYPE));
        return static_cast<TYPE*>(p);
    }
};

extern hkMemoryAllocator hkContainerDebugAllocator_s_alloc;

struct hkContainerDebugAllocator
{
    static hkMemoryAllocator& get() { return hkContainerDebugAllocator_s_alloc; }
};

template <typename T>
class hkArrayBase
{
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    explicit hkArray(int n)
    {
        int size = n;
        this->m_data = n ? Allocator::get()._bufAlloc<T>(n) : 0;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkReferencedObject
{
public:
    hkReferencedObject() { m_refAndSize = 0xffff0001; }
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();

    long m_refAndSize;
};

class hkStreamWriter : public hkReferencedObject
{
public:
    hkStreamWriter() {}
    virtual ~hkStreamWriter();
};

class hkVdbCommandWriter : public hkStreamWriter
{
public:
    hkVdbCommandWriter(hkStreamWriter* writer, unsigned char command, unsigned int size);
    virtual ~hkVdbCommandWriter();

    hkArray<char, hkContainerDebugAllocator> m_buffer;
    hkStreamWriter* m_writer;
    int m_writePos;
    unsigned char m_command;
};

// src: PC_PDB_2019 0x141a9df50
hkVdbCommandWriter::hkVdbCommandWriter(hkStreamWriter* writer, unsigned char command, unsigned int size)
    : m_buffer(size), m_writer(writer), m_writePos(0), m_command(command)
{
}
}   // namespace ns_hkVdbCommandWriter_ctor

// @f4 0x141a9e170
namespace ns_hkVdbCommandWriter_writeCommand {
// src: PC_PDB_2019 0x141a9e170
// Minimal stand-ins for the Havok types used by hkVdbCommandWriter::writeCommand.
class hkBool {
public:
    hkBool() : m_bool(0) {}
    operator unsigned char() const { return m_bool != 0; }
    char m_bool;
};

class hkStreamWriter {
public:
    virtual ~hkStreamWriter() {}
    virtual void hkUnused0() {}
    virtual void hkUnused1() {}
    virtual void hkUnused2() {}
    virtual void hkUnused4() {}
    virtual int write(const void* buffer, int length) { (void)buffer; return length; }
    virtual void hkUnused3() {}
    int m_refCount;
};

class hkOArchive {
public:
    hkOArchive(hkStreamWriter* writer, hkBool byteSwap);
    virtual ~hkOArchive();
    char m_reserved[0x18];
};

// src: PC_PDB_2019 0x141a9e170
void hkOArchive_write8u(hkOArchive* archive, unsigned char value);
// src: PC_PDB_2019 0x141a9e170
void hkOArchive_write32u(hkOArchive* archive, unsigned int value);

class hkArrayChar {
public:
    char* m_data;
    int m_size;
    int m_capacity;
};

class hkVdbCommandWriter : public hkStreamWriter {
public:
    hkArrayChar m_buffer;
    hkStreamWriter* m_writer;
    int m_writePos;
    unsigned char m_command;
protected:
    // src: PC_PDB_2019 0x141a9e170
    void writeCommand(hkBool final);
};

void hkVdbCommandWriter::writeCommand(hkBool final)
{
    {
        hkOArchive os(m_writer, hkBool());
        hkOArchive_write32u(&os, static_cast<unsigned int>(m_writePos + 2));
        hkOArchive_write8u(&os, m_command);
        hkOArchive_write8u(&os, final);
    }
    m_writer->write(m_buffer.m_data, m_writePos);
    m_writePos = 0;
}
}   // namespace ns_hkVdbCommandWriter_writeCommand
