// Functions of Havok/common/serialize/util/xml/hkXmlParser in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "havok_base.h"

// @f4 0x141943d50
namespace ns_hkXmlParser_Characters_canonicalize {
// hkXmlParser::Characters::canonicalize
// src: PC_PDB_2019 0x141943d50

class hkXmlParser {
public:
    enum NodeType { START_ELEMENT, END_ELEMENT, CHARACTERS };

    struct Node : public hkReferencedObject {
        NodeType type;  // 10
    };

    struct Characters : public Node {
        hkResult canonicalize(const char* killChars = 0);

        hkStringPtr text;  // 18
    };

    // Collapses whitespace from src into dst and returns the new length, or -1 on failure.
    static int __cdecl canonicalize(char* dst, const char* src, const char* killChars);
};

hkResult hkXmlParser::Characters::canonicalize(const char* killChars)
{
    hkArray<char>::Temp buf;
    buf.setSize(text.getLength() + 1);
    int n = hkXmlParser::canonicalize(buf.begin(), text.cString(), killChars);
    if (n != -1) {
        text = buf.begin();
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}
}   // namespace ns_hkXmlParser_Characters_canonicalize

// @f4 0x141943e90
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkXmlParser_dtor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// Havok's stack-like allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator : public hkMemoryAllocator {
protected:
    // src: PC_PDB_2019 (bound name)
    void* allocateFromNewSlab(int nbytes);
    // src: PC_PDB_2019 (bound name)
    void slowBlockFree(void* p, int nbytes);
public:

    // Takes the next block of the current slab when it fits.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
    // Gives back the top block of the current slab by moving the top back.  src: modding community (Havok headers)
    HK_FORCE_INLINE void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;               // +08
    int m_slabSize;             // +10
    void* m_cur;                // +18
    void* m_end;                // +20
    void* m_firstNonLifoEnd;    // +28
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkMemoryAllocator& heap() { return *m_heap; }
    hkLifoAllocator m_stack;    // +00
    // The temp and solver allocators before the heap.  src: reasoned
    unsigned char pad30[0x28];
    hkMemoryAllocator* m_heap;  // +58
};
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// The root of Havok's classes with virtual functions.  src: modding community (Buffout 4 PDB)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject : public hkBaseObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject() {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};


// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
// Type tags that choose plain copies or constructor calls.  src: modding community (Havok headers)
struct hkTypeIsPod {};
struct hkTypeIsClass {};
template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };

// A typed integer id with a reserved invalid value.  src: modding community (Havok headers)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    HK_FORCE_INLINE bool isValid() const { return m_value != INVALID_VALUE; }
    TYPE m_value;
};
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// src: modding community (Havok headers)
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    HK_FORCE_INLINE ~hkArray() { clearAndDeallocate(); }
    HK_FORCE_INLINE int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    // Destroys the elements, last first.  src: modding community (Havok headers)
    HK_FORCE_INLINE void clear()
    {
        destruct(m_data, m_size);
        m_size = 0;
    }
    // Destroys n elements, last first.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    HK_FORCE_INLINE void clearAndDeallocate()
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE int getSize() const { return m_size; }
    HK_FORCE_INLINE T* begin() { return m_data; }
    HK_FORCE_INLINE const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE T& operator[](int i) { return m_data[i]; }
    // Adds an element without growing.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBackUnchecked(const T& t)
    {
        constructWithCopy(m_data + m_size, 1, t, typename hkIsPodType<T>::type());
        m_size++;
    }
    // Copies t into n places.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsPod)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T(t);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};

// A counted reference to any Havok object.  src: modding community (Buffout 4 PDB)
class hkRefVariant : public hkRefPtr<hkReferencedObject> {
};

// An enum kept in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};

// Havok's one-byte bool.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE hkBool& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// Reads XML.  src: PC_PDB_2019 0x141943e90 (class, field names and types)
class hkXmlParser : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hkXmlParser();

    // One parsed node.  src: modding community (Buffout 4 PDB); fields not needed here
    struct Node {
        virtual ~Node();
    };

    hkArray<Node*> m_pendingNodes;    // +10
    hkStringPtr m_lastError;          // +20
};

// Deletes the nodes not yet handed out.  src: PC_PDB_2019 0x141943e90
hkXmlParser::~hkXmlParser()
{
    for (int i = 0; i < m_pendingNodes.getSize(); i++) {
        delete m_pendingNodes[i];
    }
}
}   // namespace ns_hkXmlParser_dtor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141944610
namespace ns_hkXmlParser_expandNode {
class hkStreamReader;
class hkIstream : public hkReferencedObject {
public:
  hkIstream(hkStreamReader *);
  virtual ~hkIstream();
  hkStreamReader *m_reader;
  char m_readState[8];
};
template <class T> class hkTree {
public:
  struct Node {
    Node *firstChild, *nextSibling, *parent;
    T value;
    Node(const T &v) : firstChild(0), nextSibling(0), parent(0), value(v) {}
  };
  Node *root;
  void remove(Node *);
  Node *appendChild(Node *parent, const T &v) {
    void *memory =
        hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Node));
    Node *child = new (reinterpret_cast<hkPlacementNewArg *>(memory)) Node(v);
    child->parent = parent;
    if (parent) {
      if (parent->firstChild) {
        Node *last = parent->firstChild;
        while (last->nextSibling)
          last = last->nextSibling;
        last->nextSibling = child;
      } else
        parent->firstChild = child;
    } else {
      if (root) {
        Node *last = root;
        while (last->nextSibling)
          last = last->nextSibling;
        last->nextSibling = child;
      } else
        root = child;
    }
    return child;
  }
  void clear() {
    if (root) {
      remove(root);
      root = 0;
    }
  }
};
class hkXmlParser : public hkReferencedObject {
public:
  struct Node : hkReferencedObject {
    enum Type { START = 1, END = 2, TEXT = 3 };
    Type type;
  };
  struct StartElement : Node {
    hkStringPtr name;
  };
  struct EndElement : Node {
    hkStringPtr name;
  };
  typedef hkTree<hkRefPtr<Node>> Tree;
  virtual hkResult nextNode(Node **, hkStreamReader *);
  virtual hkResult expandNode(StartElement *, Tree &, hkStreamReader *);
  char parserState[0x10];
  hkStringPtr error;
};
// src: PC_PDB_2019 0x141944610
hkResult hkXmlParser::expandNode(StartElement *start, Tree &tree,
                                 hkStreamReader *reader) {
  hkIstream input(reader);
  tree.clear();
  Tree::Node *parent = tree.appendChild(0, start);
  Node *node = 0;
  while (nextNode(&node, reader) == HK_SUCCESS) {
    if (!node)
      return HK_SUCCESS;
    switch (node->type) {
    case Node::START:
      parent = tree.appendChild(parent, node);
      node->removeReference();
      node = 0;
      break;
    case Node::END: {
      Node *opening = parent->value.val();
      EndElement *closing = static_cast<EndElement *>(node);
      if (opening->type == Node::START) {
        StartElement *element = static_cast<StartElement *>(opening);
        if (element->name != closing->name.cString()) {
          error.printf("Expected tag to end '%s' but got '%s'",
                       element->name.cString(), closing->name.cString());
          return HK_FAILURE;
        }
      }
      if (opening->type != Node::START) {
        error.printf("Unexpected end tag '%s'", closing->name.cString());
        return HK_FAILURE;
      }
      parent = parent->parent;
      delete node;
      if (!parent)
        return HK_SUCCESS;
      break;
    }
    case Node::TEXT:
      tree.appendChild(parent, node);
      node->removeReference();
      node = 0;
      break;
    }
  }
  if (parent) {
    Node *opening = parent->value.val();
    StartElement *element =
        opening->type == Node::START ? static_cast<StartElement *>(opening) : 0;
    error.printf("Missing closing tag of '%s'", element->name.cString());
  }
  return HK_FAILURE;
}
}   // namespace ns_hkXmlParser_expandNode

// @f4 0x141944d80
namespace ns_extractAttributes {
const char* eatWhite(const char* s);

struct AttrPair {
    hkStringPtr m_name;
    hkStringPtr m_value;
};

static inline bool isWhite(char c) {
    return (c == ' ') || (c == '\t') || (c == '\n') || (c == '\r');
}

hkResult parseAttributes(const char* s, hkArray<AttrPair>& attrs) {
    for (s = eatWhite(s); *s != '\0'; s = eatWhite(s + 1)) {
        AttrPair attr;
        const char* nameStart = s;
        while (!isWhite(*s) && *s != '=') {
            if (*s++ == '\0') {
                return HK_FAILURE;
            }
        }
        attr.m_name.set(nameStart, (int)(s - nameStart));
        s = eatWhite(s);
        if (*s != '=') {
            return HK_FAILURE;
        }
        s = eatWhite(s + 1);
        if (*s != '"') {
            return HK_FAILURE;
        }
        s++;
        const char* valStart = s;
        while (*s != '"') {
            if (*s++ == '\0') {
                return HK_FAILURE;
            }
        }
        attr.m_value.set(valStart, (int)(s - valStart));
        attrs.pushBack(attr);
    }
    return HK_SUCCESS;
}
}   // namespace ns_extractAttributes

// @f4 0x141945570
namespace ns_hkArray_hkXmlParser_Attribute_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141945570
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkXmlParser
{
	struct Attribute
	{
	public:
		hkStringPtr m_name;
		hkStringPtr m_value;

		~Attribute() {}
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141945570
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141945570
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hkXmlParser::Attribute, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkXmlParser_Attribute_hkContainerHeapAllocator_dtor

// @f4 0x141945e80
namespace ns_hkArrayBase_hkXmlParser_Attribute_clearAndDeallocate {
// src: PC_PDB_2019 0x141945e80
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkXmlParser
{
	struct Attribute
	{
		hkStringPtr m_name;
		hkStringPtr m_value;

		~Attribute() {}
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141945e80
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkXmlParser::Attribute>;
}   // namespace ns_hkArrayBase_hkXmlParser_Attribute_clearAndDeallocate

// @f4 0x141946120
namespace ns_hkArrayBase_hkXmlParser_Attribute_clear {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141946120
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkXmlParser { struct Attribute
{
    hkStringPtr m_string00;
    hkStringPtr m_string08;
};
}

template void hkArrayBase<hkXmlParser::Attribute>::clear();
}   // namespace ns_hkArrayBase_hkXmlParser_Attribute_clear

// @f4 0x141946210
namespace ns_hkArray_clearAndDeallocate_hkXmlParser {
// src: PC_PDB_2019 0x141946210
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkXmlParser
{
	struct Attribute
	{
	public:
		hkStringPtr m_name;
		hkStringPtr m_value;

		~Attribute() {}
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141946210
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141946210
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hkXmlParser::Attribute, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hkXmlParser

// @f4 0x141946390
namespace ns_hkArray_hkXmlParser_Attribute_hkContainerHeapAllocator_pushBack {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

class hkStringPtr {
public:
    hkStringPtr(const hkStringPtr& other);
    const char* m_stringAndFlag;
};

struct hkContainerHeapAllocator {};

struct hkXmlParser {
    struct Attribute {
        static void* operator new(size_t, void* p) { return p; }
        static void operator delete(void*, void*) {}
        Attribute(const Attribute& o) : name(o.name), value(o.value) {}
        hkStringPtr name;
        hkStringPtr value;
    };
};

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename A>
class hkArray : public hkArrayBase<T> {
public:
    void pushBack(const T& e);
};

// src: PC_PDB_2019 0x141946390
template <>
void hkArray<hkXmlParser::Attribute, hkContainerHeapAllocator>::pushBack(const hkXmlParser::Attribute& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkXmlParser::Attribute));
    new (m_data + m_size) hkXmlParser::Attribute(e);
    m_size++;
}
}   // namespace ns_hkArray_hkXmlParser_Attribute_hkContainerHeapAllocator_pushBack
