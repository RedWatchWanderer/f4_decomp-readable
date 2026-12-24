// Functions of Havok/common/serialize/copier/hkObjectCopier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x1419c8e00
namespace ns_hkObjectCopier_copyObject {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) throw()
      : m_initialCapacity(capacity) {
    this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() throw() {
    if (m_localMemory == this->m_data) {
      this->clear();
    }
    hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

class hkArrayStreamWriter : public hkStreamWriter {
public:
  hkArrayBase<char> *m_arr;
  hkMemoryAllocator &m_allocator;
  int m_offset, m_ownerShip;
  hkArrayStreamWriter(hkArray<char> &arr)
      : m_arr(&arr), m_allocator(hkContainerHeapAllocator::s_alloc),
        m_offset(arr.getSize()), m_ownerShip(1) {
    m_arr->_reserve(m_allocator, m_arr->getSize() + 1);
    m_arr->begin()[m_arr->getSize()] = 0;
  }
  ~hkArrayStreamWriter() {
    if (!m_ownerShip) {
      hkArrayBase<char> *owned = m_arr;
      if (owned)
        hkMemoryRouter::getInstance().heap().blockFree(owned, sizeof(*owned));
    }
  }
  virtual hkBool isOk() const;
  virtual int write(const void *, int);
  virtual void clear();
};
class hkOArchive {
public:
  hkOArchive(hkStreamWriter *, hkBool);
  virtual ~hkOArchive();
  hkBool isOk() const;
  hkStreamWriter *m_writer;
  char archiveState[32 - 16];
};
class hkRelocationInfo;
class hkObjectCopier {
public:
  virtual ~hkObjectCopier();
  char m_layouts[0x14];
  hkBool m_byteSwap;
  virtual hkResult copyObject(const void *, const hkClass &, hkStreamWriter *,
                              const hkClass &, hkRelocationInfo &);

private:
  void saveBody(const void *, const hkClass &, hkOArchive &, const hkClass &,
                hkLocalArray<char> &);
  void saveExtras(const void *, const hkClass &, hkOArchive &, const hkClass &,
                  int, int, hkRelocationInfo &, hkLocalArray<char> &, int);
};
extern void objectCopierPadUp(hkStreamWriter *, int);
// src: PC_PDB_2019 0x1419c8e00
hkResult hkObjectCopier::copyObject(const void *object, const hkClass &source,
                                    hkStreamWriter *writer,
                                    const hkClass &target,
                                    hkRelocationInfo &relocations) {
  hkLocalArray<char> bytes(1024), flags(16);
  hkArrayStreamWriter stream(bytes);
  hkOArchive archive(&stream, m_byteSwap);
  int bodyStart = writer->tell();
  saveBody(object, source, archive, target, flags);
  writer->write(bytes.begin(), bytes.getSize());
  objectCopierPadUp(writer, 16);
  stream.hkArrayStreamWriter::clear();
  int extrasStart = writer->tell();
  saveExtras(object, source, archive, target, bodyStart, extrasStart,
             relocations, flags, 0);
  writer->write(bytes.begin(), bytes.getSize());
  objectCopierPadUp(writer, 16);
  stream.hkArrayStreamWriter::clear();
  return archive.isOk() ? HK_SUCCESS : HK_FAILURE;
}
}   // namespace ns_hkObjectCopier_copyObject

// @f4 0x1419c9200
namespace ns_hkObjectCopier_writeZero {
// Havok 2014.1 hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		__forceinline hkLocalArray( int capacity )
			: m_initialCapacity(capacity)
		{
			this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
			this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
			m_localMemory = this->m_data;
		}

		__forceinline hkBool wasReallocated() const
		{
			return m_localMemory != this->m_data;
		}

		__forceinline ~hkLocalArray()
		{
			if( wasReallocated() != true )
			{
				hkArray<T>::clear();
			}
			hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
		}

		T* m_localMemory;
		int m_initialCapacity;
};

// Havok 2014.1 hkStructureLayout.h
class hkStructureLayout
{
public:
	struct LayoutRules
	{
		hkUint8 m_bytesInPointer;
		hkUint8 m_littleEndian;
		hkUint8 m_reusePaddingOptimization;
		hkUint8 m_emptyBaseClassOptimization;
	};

	const LayoutRules& getRules() const { return m_rules; }

protected:
	LayoutRules m_rules;
};

// Havok 2014.1 hkClass.h
class hkClass
{
public:
	int getObjectSize() const;
};

// Havok 2014.1 hkOArchive.h
class hkOArchive : public hkReferencedObject
{
public:
	int writeRaw(const void* buf, int nbytes);

protected:
	hkRefPtr<hkStreamWriter> m_writer;
	hkBool m_byteSwap;
};

// Havok 2014.1 hkObjectCopier.h
class hkObjectCopier : public hkReferencedObject
{
public:
	enum ObjectCopierFlagBits
	{
		FLAG_NONE = 0x0,
		FLAG_APPLY_DEFAULT_IF_SERIALIZE_IGNORED = 0x1,
		FLAG_RESPECT_SERIALIZE_IGNORED = 0x2,
	};
	typedef hkFlags<ObjectCopierFlagBits, hkUint32> ObjectCopierFlags;

	const hkStructureLayout& getLayoutOut() const { return m_layoutOut; }
	const hkStructureLayout& getLayoutIn() const { return m_layoutIn; }

private:
	void writeZero( hkOArchive& oa, const hkClassMember& member, hkLocalArray<char>& zeroArray );

protected:
	hkStructureLayout m_layoutIn;
	hkStructureLayout m_layoutOut;
	ObjectCopierFlags m_flags;
	hkBool m_byteSwap;
};

int objectCopier_calcCArraySize( const hkClassMember* member );

// hkOArchive::write32u (not in the shared map)
extern "C" void hkOArchive_write32u( hkOArchive* oa, hkUint32 u );
// hkClassMember::getStructClass (not in the shared map)
extern "C" const hkClass* hkClassMember_getStructClass( const hkClassMember* member );
// file-local zero writer of hkObjectCopier.cpp (not in the shared map)
extern "C" void writeZeros( hkOArchive* oa, int numBytes, hkLocalArray<char>* zeroArray );

// src: PC_PDB_2019 0x1419c9200
void hkObjectCopier::writeZero( hkOArchive& oa, const hkClassMember& member, hkLocalArray<char>& zeroArray )
{
	int size = 0;
	switch( member.getType() )
	{
		case hkClassMember::TYPE_BOOL:
		case hkClassMember::TYPE_CHAR:
		case hkClassMember::TYPE_INT8:
		case hkClassMember::TYPE_UINT8:
		case hkClassMember::TYPE_INT16:
		case hkClassMember::TYPE_UINT16:
		case hkClassMember::TYPE_INT32:
		case hkClassMember::TYPE_UINT32:
		case hkClassMember::TYPE_INT64:
		case hkClassMember::TYPE_UINT64:
		case hkClassMember::TYPE_REAL:
		case hkClassMember::TYPE_VECTOR4:
		case hkClassMember::TYPE_QUATERNION:
		case hkClassMember::TYPE_MATRIX3:
		case hkClassMember::TYPE_ROTATION:
		case hkClassMember::TYPE_QSTRANSFORM:
		case hkClassMember::TYPE_MATRIX4:
		case hkClassMember::TYPE_TRANSFORM:
		case hkClassMember::TYPE_ENUM:
		case hkClassMember::TYPE_FLAGS:
		case hkClassMember::TYPE_HALF:
		{
			size = member.getSizeInBytes();
			break;
		}
		case hkClassMember::TYPE_POINTER:
		case hkClassMember::TYPE_FUNCTIONPOINTER:
		case hkClassMember::TYPE_ULONG:
		case hkClassMember::TYPE_STRINGPTR:
		{
			size = objectCopier_calcCArraySize( &member ) * m_layoutOut.getRules().m_bytesInPointer;
			break;
		}
		case hkClassMember::TYPE_ARRAY:
		case hkClassMember::TYPE_INPLACEARRAY:
		case hkClassMember::TYPE_SIMPLEARRAY:
		case hkClassMember::TYPE_HOMOGENEOUSARRAY:
		{
			if( member.getType() == hkClassMember::TYPE_HOMOGENEOUSARRAY )
			{
				size = m_layoutOut.getRules().m_bytesInPointer;
			}
			size += m_layoutOut.getRules().m_bytesInPointer + 4;
			if( member.getType() == hkClassMember::TYPE_ARRAY )
			{
				char zero[12] = { 0 };
				oa.writeRaw( zero, size );
				hkOArchive_write32u( &oa, hkArray<char>::DONT_DEALLOCATE_FLAG );
				return;
			}
			break;
		}
		case hkClassMember::TYPE_STRUCT:
		{
			size = hkClassMember_getStructClass( &member )->getObjectSize() * objectCopier_calcCArraySize( &member );
			break;
		}
		case hkClassMember::TYPE_VARIANT:
		{
			size = objectCopier_calcCArraySize( &member ) * m_layoutOut.getRules().m_bytesInPointer * 2;
			break;
		}
		default:
		{
			char assertBuf[512];
			hkErrStream ostr( assertBuf, sizeof(assertBuf) );
			ostr << "Unknown class member type found!";
			if( hkError::messageError( 0x5ef4e5a4, assertBuf, "Copier\\hkObjectCopier.cpp", 178 ) )
			{
				__debugbreak();
			}
		}
	}
	writeZeros( &oa, size, &zeroArray );
}
}   // namespace ns_hkObjectCopier_writeZero

// @f4 0x1419caed0
namespace ns_objectCopierPadUp {
// src: Havok (hkLocalArray<T>, an hkArray whose buffer comes from the thread's LIFO stack)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x1419caed0
void objectCopierPadUp(hkStreamWriter* w, int pad)
{
    int o = w->tell();
    hkLocalArray<char> buf(pad);
    buf.setSize(pad, 0);
    if (o & (pad - 1))
    {
        w->write(buf.begin(), pad - (o & (pad - 1)));
    }
}
}   // namespace ns_objectCopierPadUp

// @f4 0x1419cb270
namespace ns_writePodArray {
class hkOArchive
{
public:
    void writeArrayGeneric(const void* data, int elemsize, int nelem);
};

// src: PC_PDB_2019 0x1419cb270
void writePodArray(hkOArchive& oa, hkClassMember::Type mtype, int elemsize,
                   int nelem, const void* startAddress)
{
    switch (mtype)
    {
    case hkClassMember::TYPE_VECTOR4:
    case hkClassMember::TYPE_QUATERNION:
    case hkClassMember::TYPE_MATRIX3:
    case hkClassMember::TYPE_ROTATION:
    case hkClassMember::TYPE_QSTRANSFORM:
    case hkClassMember::TYPE_MATRIX4:
    case hkClassMember::TYPE_TRANSFORM:
        nelem *= elemsize / sizeof(float);
        elemsize = sizeof(float);
        // Fall through to write the scalar elements.
    case hkClassMember::TYPE_BOOL:
    case hkClassMember::TYPE_CHAR:
    case hkClassMember::TYPE_INT8:
    case hkClassMember::TYPE_UINT8:
    case hkClassMember::TYPE_INT16:
    case hkClassMember::TYPE_UINT16:
    case hkClassMember::TYPE_INT32:
    case hkClassMember::TYPE_UINT32:
    case hkClassMember::TYPE_INT64:
    case hkClassMember::TYPE_UINT64:
    case hkClassMember::TYPE_REAL:
    case hkClassMember::TYPE_HALF:
        oa.writeArrayGeneric(startAddress, elemsize, nelem);
        return;

    case hkClassMember::TYPE_POINTER:
    case hkClassMember::TYPE_FUNCTIONPOINTER:
    case hkClassMember::TYPE_ARRAY:
    case hkClassMember::TYPE_INPLACEARRAY:
    case hkClassMember::TYPE_STRUCT:
    case hkClassMember::TYPE_SIMPLEARRAY:
    case hkClassMember::TYPE_HOMOGENEOUSARRAY:
    case hkClassMember::TYPE_VARIANT:
    case hkClassMember::TYPE_ULONG:
        ; // Fall through to the diagnostic for unsupported member types.
    default:
    {
        char assertBuf[512]; // Havok diagnostic text buffer.
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Unknown class member found during write of plain data array.";
        if (hkError::messageError(0x747e1e03, assertBuf, "Copier\\hkObjectCopier.cpp", 259))
            __debugbreak();
        break;
    }
    }
}
}   // namespace ns_writePodArray

// @f4 0x1419cb770
namespace ns_hkLocalArray_char_dtor_hkObjectCopier {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

class hkLifoAllocator : public hkMemoryAllocator
{
public:
    struct Implementation;

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 127) & ~127;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end)
        {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }

    __forceinline void fastBlockFree(void* p, int numBytes)
    {
        const int numBytesAligned = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && static_cast<char*>(p) + numBytesAligned == m_cur && m_firstNonLifoEnd != p)
        {
            m_cur = p;
        }
        else
        {
            slowBlockFree(p, numBytesAligned);
        }
    }

protected:
    void* allocateFromNewSlab(int nbytes);
    void slowBlockFree(void* p, int numBytes);

public:
    Implementation* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
    void* m_cachedEmptySlab;
    hkMemoryAllocator* m_slabAllocator;
    hkMemoryAllocator* m_largeAllocator;
    hkMemoryAllocator* m_internalAllocator;
};

// hkMemoryRouter::s_memoryRouter (the TLS slot of the thread's router)
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    static __forceinline hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;
};

template<typename T>
__forceinline T* hkAllocateStack(int n)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc(n * int(sizeof(T))));
}

template<typename T>
__forceinline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * int(sizeof(T)) + 127) & ~127);
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkArray() {}

    __forceinline ~hkArray() { releaseMemory(); }

    __forceinline void clear()
    {
        this->m_size = 0;
    }

    __forceinline void releaseMemory()
    {
        clear();
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get(this).bufFree(this->m_data, this->getCapacity() * int(sizeof(T)));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

template<typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    // Gives the lifo stack memory back (the elements too if they are still in it), then the heap buffer if it grew.
    // src: PC_PDB_2019 0x1419cb770
    ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

template hkLocalArray<char>::~hkLocalArray();
}   // namespace ns_hkLocalArray_char_dtor_hkObjectCopier
