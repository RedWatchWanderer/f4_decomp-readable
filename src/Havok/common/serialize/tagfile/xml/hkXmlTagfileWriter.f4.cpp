// Functions of Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x1417f0bb0
namespace ns_hkXmlTagfileWriter_save {
// src: PC_PDB_2019 0x1417f0bb0

class hkDataObjectImpl;

class hkDataObject
{
public:
    hkDataObjectImpl* m_impl;
};

class hkTagfileWriter : public hkReferencedObject
{
public:
    class AddDataObjectListener : public hkReferencedObject
    {
    };

    struct Options
    {
        hkBool m_verbose;
        hkBool m_exact;
        hkBool m_writeSerializeIgnored;
        hkArray<unsigned short, hkContainerHeapAllocator> m_truePredicates;
    };

    virtual hkResult save(hkDataObject const& obj, hkStreamWriter* stream, AddDataObjectListener* userListener, Options const& options) = 0;
};

class hkXmlTagfileWriter : public hkTagfileWriter
{
public:
    virtual hkResult save(hkDataObject const& obj, hkStreamWriter* stream, AddDataObjectListener* userListener, Options const& options);
};

namespace
{
    struct SeenObjects;
    struct Context;
}

extern "C" void SeenObjects_ctor(SeenObjects* self, hkTagfileWriter::AddDataObjectListener* userListener);
extern "C" void SeenObjects_dtor(SeenObjects* self);
extern "C" void SeenObjects_scanObject(SeenObjects* self, hkDataObject const& obj);
extern "C" void Context_writeFile(Context* self, hkDataObject const& obj, hkStreamWriter* stream);

namespace
{
    struct Indent
    {
        Indent() : m_step(2), m_char(' ')
        {
            m_buf.pushBack('\0');
            m_buf.popBack();
        }

        hkArray<char, hkContainerHeapAllocator> m_buf;
        int m_step;
        char m_char;
    };

    struct SeenObjects
    {
        SeenObjects(hkTagfileWriter::AddDataObjectListener* userListener)
        {
            SeenObjects_ctor(this, userListener);
        }
        ~SeenObjects()
        {
            SeenObjects_dtor(this);
        }

        void* m_handleElem;
        int m_handleNumElems;
        int m_handleHashMod;
        void* m_pendingData;
        int m_pendingSize;
        int m_pendingCap;
        hkTagfileWriter::AddDataObjectListener* m_userListener;
        void* m_objectsData;
        int m_objectsSize;
        int m_objectsCap;
        void* m_typesData;
        int m_typesSize;
        int m_typesCap;
        void* m_nameMapElem;
        int m_nameMapNumElems;
        int m_nameMapHashMod;
        bool m_nameMapOps;
    };

    struct Context
    {
        Context(hkTagfileWriter::AddDataObjectListener* userListener, hkTagfileWriter::Options const& options)
            : m_seen(userListener)
            , m_options(&options)
        {
        }

        void writeFile(hkDataObject const& obj, hkStreamWriter* stream)
        {
            Context_writeFile(this, obj, stream);
        }

        Indent m_indent;
        SeenObjects m_seen;
        hkTagfileWriter::Options const* m_options;
    };
}

hkResult hkXmlTagfileWriter::save(hkDataObject const& obj, hkStreamWriter* stream, hkTagfileWriter::AddDataObjectListener* userListener, hkTagfileWriter::Options const& options)
{
    Context context(userListener, options);
    SeenObjects_scanObject(&context.m_seen, obj);
    context.writeFile(obj, stream);
    stream->flush();
    return hkResult(stream->isOk() ? HK_SUCCESS : HK_FAILURE);
}
}   // namespace ns_hkXmlTagfileWriter_save

// @f4 0x1417f1d00
namespace ns_Context_ctor {
// src: PC_PDB_2019 0x1417f1d00
// `anonymous namespace'::Context::Context (Havok/Common/Serialize/Tagfile/Xml/hkXmlTagfileWriter.cpp): the XML tagfile
// writer's state: an empty, null-terminated indent prefix (two spaces per level), the seen-object tracker and the options.

// src: PC_PDB_2019 (hkTagfileWriter, reduced)
class hkTagfileWriter
{
public:
    class AddDataObjectListener;
    struct Options;
};

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::SeenObjects, built by its own constructor)
    struct SeenObjects
    {
        void* m_storage[12];   // 18..78
    };
}

// `anonymous namespace'::SeenObjects::SeenObjects(hkTagfileWriter::AddDataObjectListener* listener)
void SeenObjects_ctor(SeenObjects* seen, hkTagfileWriter::AddDataObjectListener* listener);

namespace
{
    class Context
    {
    public:
        Context(hkTagfileWriter::AddDataObjectListener* listener, const hkTagfileWriter::Options& options);

        hkArray<char> m_indent;                        // 00
        int m_indentStep;                              // 10
        char m_indentChar;                             // 14
        SeenObjects m_seen;                            // 18
        const hkTagfileWriter::Options* m_options;     // 78
    };

    Context::Context(hkTagfileWriter::AddDataObjectListener* listener, const hkTagfileWriter::Options& options)
        : m_indentStep(2), m_indentChar(' ')
    {
        m_indent.pushBack(0);
        m_indent.popBack();
        SeenObjects_ctor(&m_seen, listener);
        m_options = &options;
    }
}
}   // namespace ns_Context_ctor

// @f4 0x1417f1df0
namespace ns_SeenObjects_ctor {
class hkTagfileWriter
{
public:
    class AddDataObjectListener;
};

struct hkDataObject_Handle
{
    void* m_p0;
    void* m_p1;
};

struct hkDataObject;
class hkDataClass;
struct hkStringMapOperations {};

template <typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Operations ops);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_operations;
};

struct Handle
{
    void* m_p0;
    void* m_p1;
};
template <typename T> struct MapOperations {};

template <typename KEY, typename VAL, typename OPS>
class MapBase
{
public:
    MapBase() : m_elem(0), m_numElems(0), m_hashMod(-1) {}

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

unsigned int hkMapBase_hkDataObject_Handle_int_HandleOps_insert(MapBase<Handle, int, MapOperations<Handle> >*, hkMemoryAllocator&, Handle, int);

namespace
{
    struct SeenObjects
    {
        SeenObjects(hkTagfileWriter::AddDataObjectListener* listener);

        MapBase<Handle, int, MapOperations<Handle> > m_objectIndex;
        hkArray<Handle, hkContainerHeapAllocator> m_handles;
        hkTagfileWriter::AddDataObjectListener* m_listener;
        hkArray<hkDataObject*, hkContainerHeapAllocator> m_objects;
        hkArray<hkDataClass*, hkContainerHeapAllocator> m_classes;
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_classIndex;
    };
}

// src: PC_PDB_2019 0x1417f1df0
SeenObjects::SeenObjects(hkTagfileWriter::AddDataObjectListener* listener)
    : m_listener(listener), m_classIndex(hkStringMapOperations())
{
    Handle null = { 0, 0 };
    m_handles.pushBack(null);
    hkMapBase_hkDataObject_Handle_int_HandleOps_insert(&m_objectIndex, hkContainerHeapAllocator::s_alloc, null, 0);
}
}   // namespace ns_SeenObjects_ctor

// @f4 0x1417f2570
namespace ns_SeenObjects_addClass {
struct hkStringMapOperations {};

template <typename Ops, typename Alloc = hkContainerHeapAllocator>
class hkCachedHashMap {
public:
    hkUint8 m_pad[0x18];
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;
    void insert(hkUlong key, hkUlong val);
};

class hkTypeManager {
public:
    struct Type {
        int m_subType;
        Type* findTerminal();
    };
};

extern "C" const char* hkTypeManager_Type_getTypeName(hkTypeManager::Type* t);

struct hkDataClass_MemberInfo {
    const char* m_name;
    const char* m_owner;
    hkTypeManager::Type* m_type;
    const void* m_defaultVal;

    hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_defaultVal(0) {}
};

class hkDataClassImpl;

class hkDataWorld {
public:
    virtual ~hkDataWorld();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual hkDataClassImpl* findClass(const char* name); // +0x50
};

class hkDataClassImpl {
public:
    virtual ~hkDataClassImpl();
    virtual hkDataWorld* getWorld() const;         // +0x08
    virtual const char* getName() const;           // +0x10
    virtual int getVersion() const;                // +0x18
    virtual hkDataClassImpl* getParent() const;    // +0x20
    virtual void v5();
    virtual int getNumDeclaredMembers() const;     // +0x30
};

class hkDataClass {
public:
    hkDataClassImpl* m_impl;
    hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}
    void getAllDeclaredMemberInfo(hkArrayBase<hkDataClass_MemberInfo>& out) const;
};

class TagfileCollector {
public:
    hkUint8 m_pad0[0x38];
    hkArray<hkDataClass> m_classes; // +0x38
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_classMap; // +0x48

    void collectClass(const hkDataClass& klass);
};

void TagfileCollector::collectClass(const hkDataClass& klass) {
    if ((int)m_classMap.getWithDefault((hkUlong)klass.m_impl->getName(), (hkUlong)-1) != -1) {
        return;
    }

    if (klass.m_impl->getParent()) {
        hkDataClass parent(klass.m_impl->getParent());
        collectClass(parent);
    }

    m_classMap.insert((hkUlong)klass.m_impl->getName(), (hkUlong)m_classes.getSize());
    m_classes.pushBack(klass);

    hkArray<hkDataClass_MemberInfo, hkContainerTempAllocator> members;
    members.setSize(klass.m_impl->getNumDeclaredMembers());
    klass.getAllDeclaredMemberInfo(members);

    for (int i = 0; i < members.getSize(); ++i) {
        hkTypeManager::Type* term = members[i].m_type->findTerminal();
        if (term->m_subType == 6) {
            hkDataClass sub(klass.m_impl->getWorld()->findClass(hkTypeManager_Type_getTypeName(term)));
            collectClass(sub);
        }
    }
}
}   // namespace ns_SeenObjects_addClass

// @f4 0x1417f27a0
namespace ns_SeenObjects_callListenerAndCache {
// src: Havok SDK (hkDataObject.h): identifies a data object
struct hkDataObject_Handle {
    hkDataObject_Handle() : p0(0), p1(0) {}
    bool operator==(const hkDataObject_Handle& o) const { return o.p0 == p0 && o.p1 == p1; }
    bool operator!=(const hkDataObject_Handle& o) const { return !(*this == o); }

    void* p0;
    void* p1;
};

class hkDataClassImpl;

class hkDataClass {
public:
    hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}

    hkDataClassImpl* m_impl;
};

// src: Havok SDK (hkDataObjectImpl.h)
class hkDataRefCounted {
public:
    virtual ~hkDataRefCounted() {}

    void addReference() const { ++m_count; }
    void removeReference() const
    {
        if (--m_count == 0)
            delete this;
    }
    void addExternalReference() const
    {
        ++m_externalCount;
        addReference();
    }
    void removeExternalReference() const
    {
        --m_externalCount;
        removeReference();
    }

    mutable uint16_t m_externalCount;
    uint16_t m_memSize;
    mutable int m_count;
};

class hkDataObjectImpl : public hkDataRefCounted {
public:
    virtual hkDataObject_Handle getHandle() const = 0;
    virtual hkDataClassImpl* getClass() const = 0;
};

class hkDataObject {
public:
    hkDataObject(hkDataObjectImpl* impl = 0) : m_impl(impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }
    hkDataObject(const hkDataObject& o) : m_impl(o.m_impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }
    ~hkDataObject()
    {
        if (m_impl)
            m_impl->removeExternalReference();
    }
    hkDataObject& operator=(const hkDataObject& o)
    {
        if (o.m_impl)
            o.m_impl->addExternalReference();
        if (m_impl)
            m_impl->removeExternalReference();
        m_impl = o.m_impl;
        return *this;
    }
    bool isNull() const { return m_impl == 0; }
    hkDataObject_Handle getHandle() const
    {
        hkDataObject_Handle h;
        return m_impl ? m_impl->getHandle() : h;
    }
    hkDataObjectImpl* getImplementation() const { return m_impl; }
    hkDataClass getClass() const { return m_impl->getClass(); }

    hkDataObjectImpl* m_impl;
};

namespace {

struct HandleOps;

// src: Havok SDK (hkMapBase<hkDataObject_Handle, int, HandleOps>), the members this function needs
class HandleIndexMap {
public:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

class SeenObjects;

}  // namespace

// src: Havok SDK (hkTagfileWriter::AddDataObjectListener): lets the caller replace objects as they are written
class AddDataObjectListener {
public:
    virtual ~AddDataObjectListener();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual hkDataObject addDataObjectCallback(const hkDataObject& object) = 0;
};

namespace {

// Collects every object reachable from the root, with its index, before the XML is written.
class SeenObjects {
public:
    hkDataObject callListenerAndCache(const hkDataObject& object);

    HandleIndexMap m_indexFromHandle;
    hkArray<hkDataObject_Handle> m_objects;
    AddDataObjectListener* m_listener;
    hkArray<hkDataObject> m_cachedObjects;
};

// Lets the listener replace an object; a replacement is kept alive in m_cachedObjects.
// src: PC_PDB_2019 0x1417f27a0
hkDataObject SeenObjects::callListenerAndCache(const hkDataObject& object)
{
    if (m_listener) {
        hkDataObject obj = m_listener->addDataObjectCallback(object);
        if (object.getHandle() != obj.getHandle()) {
            m_cachedObjects.expandOne() = obj;
            return obj;
        }
    }
    return object;
}

}  // namespace
}   // namespace ns_SeenObjects_callListenerAndCache

// @f4 0x1417f38b0
namespace ns_SeenObjects_scanObjectMembers {
class hkTypeManager {
public:
    struct Type {
        int m_subType;
        int m_pad4;
        Type* m_parent;

        Type* findTerminal();
    };
};

class hkDataRefCounted {
public:
    virtual ~hkDataRefCounted();
    hkUint16 m_externalCount;
    hkUint16 m_padA;
    int m_count;

    __forceinline void addExternalReference() {
        ++m_externalCount;
        ++m_count;
    }

    __forceinline void removeExternalReference() {
        --m_externalCount;
        if (--m_count == 0) {
            delete this;
        }
    }
};

class hkDataObjectImpl;

class hkDataArrayImpl : public hkDataRefCounted {
public:
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int getSize() const;
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual hkDataObjectImpl* asObject(int idx) const;
};

class hkDataObject_Value;

class hkDataObjectImpl : public hkDataRefCounted {
public:
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int getMemberIterator() const;
    virtual int isValid(int it) const;
    virtual int getNextMember(int it) const;
    virtual void v8();
    virtual void getMemberValue(hkDataObject_Value& out, int it) const;
    virtual hkDataArrayImpl* asArray(void* handle) const;
    virtual void v11();
    virtual void v12();
    virtual hkDataObjectImpl* asObject(void* handle) const;
};

class hkDataObject_Value {
public:
    hkDataObjectImpl* m_impl;
    void* m_handle;

    hkTypeManager::Type* getType() const;
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;

    __forceinline hkDataObject(hkDataObjectImpl* impl) : m_impl(impl) {
        if (m_impl) {
            m_impl->addExternalReference();
        }
    }
    __forceinline ~hkDataObject() {
        if (m_impl) {
            m_impl->removeExternalReference();
        }
    }
};

class hkDataArray {
public:
    hkDataArrayImpl* m_impl;

    __forceinline hkDataArray(hkDataArrayImpl* impl) : m_impl(impl) {
        if (m_impl) {
            m_impl->addExternalReference();
        }
    }
    __forceinline ~hkDataArray() {
        if (m_impl) {
            m_impl->removeExternalReference();
        }
    }
};

extern "C" void SeenObjects_scanObject(void* self, const hkDataObject& obj);

struct XmlCollector {
    void collect(const hkDataObject& obj);
};

void XmlCollector::collect(const hkDataObject& obj) {
    for (int it = obj.m_impl->getMemberIterator();
         obj.m_impl->isValid(it);
         it = obj.m_impl->getNextMember(it))
    {
        hkDataObject_Value val;
        obj.m_impl->getMemberValue(val, it);
        hkTypeManager::Type* t = val.getType();
        if (t->findTerminal()->m_subType == 6) {
            switch (t->m_subType) {
                case 8:
                case 9: {
                    hkTypeManager::Type* elem = t->m_parent;
                    if (elem->m_subType == 7 && elem->m_parent->m_subType == 6) {
                        hkDataArray arr(val.m_impl->asArray(val.m_handle));
                        int n = arr.m_impl->getSize();
                        for (int i = 0; i < n; ++i) {
                            hkDataObject elemObj(arr.m_impl->asObject(i));
                            SeenObjects_scanObject(this, elemObj);
                        }
                    } else if (elem->m_subType == 6) {
                        hkDataArray arr(val.m_impl->asArray(val.m_handle));
                        int n = arr.m_impl->getSize();
                        for (int i = 0; i < n; ++i) {
                            hkDataObject elemObj(arr.m_impl->asObject(i));
                            collect(elemObj);
                        }
                    }
                    break;
                }
                case 7: {
                    hkDataObject subObj(val.m_impl->asObject(val.m_handle));
                    SeenObjects_scanObject(this, subObj);
                    break;
                }
                case 6: {
                    hkDataObject subObj(val.m_impl->asObject(val.m_handle));
                    collect(subObj);
                    break;
                }
            }
        }
    }
}
}   // namespace ns_SeenObjects_scanObjectMembers

// @f4 0x1417f3eb0
namespace ns_Context_writeClass {
struct Type {
  int subType;
  Type *parent;
  int tupleSize;
  bool isVector() const {
    return parent->subType == 3 && (tupleSize == 4 || tupleSize == 8 ||
                                    tupleSize == 12 || tupleSize == 16);
  }
  int getTupleSize();
  Type *findTerminal();
  const char *getTypeName();
};
extern const char *nameFromType_hkXmlTagfileWriter(Type *);
struct MemberInfo {
  const char *name;
  void *owner;
  Type *type;
  const void *value;
  MemberInfo() : name(0), owner(0), type(0), value(0) {}
};
class hkDataClass {
public:
  struct Impl {
    virtual ~Impl();
    virtual void removeReference();
    virtual const char *getName() const;
    virtual int getVersion() const;
    virtual Impl *getParent() const;
    virtual void getWorld() const;
    virtual int getNumDeclaredMembers() const;
  } *impl;
  void getAllDeclaredMemberInfo(hkArrayBase<MemberInfo> &) const;
};
struct Indenter {
  hkArray<char> text;
  int spaces;
  void push();
  void pop() {
    text[text.getSize() - spaces] = 0;
    text.setSize(text.getSize() - spaces);
  }
};
extern const char string_1499[], string_1500[], string_1501[];
void Context_writeClass(Indenter &indent, const hkDataClass &klass,
                   hkOstream &stream) {
  klass.impl->getVersion();
  int version = klass.impl->getVersion();
  const char *name = klass.impl->getName();
  stream.printf("%s<class name=\"%s\" version=\"%i\"", indent.text.begin(),
                name, version);
  if (klass.impl->getParent())
    stream.printf(" parent=\"%s\"", klass.impl->getParent()->getName());
  stream.printf(string_1499);
  indent.push();
  hkArray<MemberInfo, hkContainerTempAllocator> members;
  members.setSize(klass.impl->getNumDeclaredMembers());
  klass.getAllDeclaredMemberInfo(members);
  for (int i = 0; i < members.getSize(); ++i) {
    const MemberInfo &member = members[i];
    Type *type = member.type;
    hkBool array = false;
    int count = 0;
    if (type->subType == 8) {
      array = true;
      type = type->parent;
    } else if (type->subType == 9 && !type->isVector()) {
      count = type->getTupleSize();
      type = type->parent;
    }
    const char *prefix = indent.text.begin();
    const char *name = nameFromType_hkXmlTagfileWriter(type);
    stream.printf("%s<member name=\"%s\" type=\"%s\"", prefix, member.name,
                  name);
    if (array)
      stream.printf(" array=\"true\"");
    if (count)
      stream.printf(" count=\"%i\"", count);
    Type *terminal = type->findTerminal();
    if (terminal->subType == 6)
      stream.printf(" class=\"%s\"", terminal->getTypeName());
    stream.printf(string_1500);
  }
  indent.pop();
  stream.printf(string_1501, indent.text.begin());
}
}   // namespace ns_Context_writeClass
