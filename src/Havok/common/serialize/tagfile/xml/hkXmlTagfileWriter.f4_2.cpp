// Functions of Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x1417f41e0
namespace ns_Context_writeFile {
class hkDataWorld;

struct hkDataObject_Handle
{
    void* uiUnknown00; // meaning unknown
    void* uiUnknown08; // meaning unknown
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    // @f4-second-body 0x141504b20
    void removeReference() const
    {
        if (--uiUnknown0C == 0)
        {
            delete this;
        }
    }

    // @f4-second-body 0x141504b00
    void removeExternalReference() const
    {
        --uiUnknown08;
        removeReference();
    }

    mutable hkUint16 uiUnknown08; // meaning unknown
    mutable int uiUnknown0C; // meaning unknown
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual hkDataWorld* UnknownVirtual08() const;
    virtual const char* getName() const;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual hkDataObject_Handle getHandle() const;
    virtual const hkDataClassImpl* getClass() const;
};

class hkDataClass
{
public:
    hkDataClassImpl* m_impl;
};

class hkDataObject
{
public:
    ~hkDataObject()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }

    // @f4-second-body 0x1415046e0
    const hkDataObject_Handle getHandle() const
    {
        const hkDataObject_Handle empty = { 0, 0 };
        return m_impl ? m_impl->getHandle() : empty;
    }

    hkDataObjectImpl* m_impl;
};

class hkDataWorld : public hkBaseObject
{
public:
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual hkDataObject findObject(const hkDataObject_Handle& handle) const;
};

class hkContentPredicate
{
public:
    enum PredicateIdEnum {};

    static hkContentPredicate* findPredicate(hkEnum<PredicateIdEnum, hkUint16> id);

    hkEnum<PredicateIdEnum, hkUint16> uiUnknown00; // meaning unknown

    const char* uiUnknown08; // meaning unknown
};

class hkTagfileWriter
{
public:
    class AddDataObjectListener;
    struct Options
    {
        hkBool uiUnknown00; // meaning unknown
        hkBool uiUnknown01; // meaning unknown
        hkArray<hkEnum<hkContentPredicate::PredicateIdEnum, hkUint16>> uiUnknown08; // meaning unknown
    };
};

struct hkStringMapOperations {};

template <typename Operations, typename Allocator>
class hkCachedHashMap
{
    void* uiUnknown00; // meaning unknown
    int uiUnknown08; // meaning unknown
    int uiUnknown0C; // meaning unknown
    Operations uiUnknown10; // meaning unknown
};

namespace
{
    struct HandleOps;

    struct Indenter
    {
        void push();
        // @f4-second-body 0x1417f31d0
        void pop()
        {
            m_buf[m_buf.getSize() - uiUnknown10] = 0;
            m_buf.setSize(m_buf.getSize() - uiUnknown10);
        }

        hkArray<char> m_buf; // meaning unknown
        int uiUnknown10; // meaning unknown
        char uiUnknown14; // meaning unknown
    };

    struct SeenObjects
    {
        hkMap<hkDataObject_Handle, int, HandleOps> uiUnknown00; // meaning unknown
        hkArray<hkDataObject_Handle> uiUnknown10; // meaning unknown
        hkTagfileWriter::AddDataObjectListener* uiUnknown20; // meaning unknown
        hkArray<hkDataObject> uiUnknown28; // meaning unknown
        hkArray<hkDataClass> uiUnknown38; // meaning unknown
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> uiUnknown48; // meaning unknown
    };

    class Context : public Indenter
    {
    public:
        void writeClass(const hkDataClass& klass, hkOstream& os);
        void writeObjectMembers(const hkDataObject& obj, hkOstream& os);
        void writeFile(const hkDataObject& topObj, hkStreamWriter* stream);

        SeenObjects uiUnknown18; // meaning unknown
        const hkTagfileWriter::Options* uiUnknown78; // meaning unknown
    };
}

// src: PC_PDB_2019 0x1417f41e0
void Context::writeFile(const hkDataObject& topObj, hkStreamWriter* stream)
{
    hkOstream os(stream);
    os.printf("<?xml version=\"1.0\" encoding=\"ascii\"?>");
    os.printf("\n<hktagfile version=\"%d\" sdkversion=\"%s\" maxpredicate=\"%d\" predicates=\"", 2, "hk_2014.1.0-r1", 21);
    for (const hkEnum<hkContentPredicate::PredicateIdEnum, hkUint16>* it = uiUnknown78->uiUnknown08.begin();
         it != uiUnknown78->uiUnknown08.end(); ++it)
    {
        os.printf("%d%s", int(*it), (it + 1 != uiUnknown78->uiUnknown08.end()) ? "," : "");
    }
    os.printf("\">\n");
    os.printf("<!-- ");
    for (const hkEnum<hkContentPredicate::PredicateIdEnum, hkUint16>* it = uiUnknown78->uiUnknown08.begin();
         it != uiUnknown78->uiUnknown08.end(); ++it)
    {
        os.printf("%s, ", hkContentPredicate::findPredicate(*it)->uiUnknown08);
    }
    os.printf("-->\n");

    push();
    for (int i = 0; i < uiUnknown18.uiUnknown38.getSize(); ++i)
    {
        writeClass(uiUnknown18.uiUnknown38[i], os);
    }

    hkDataWorld* world = topObj.m_impl->getClass()->UnknownVirtual08();
    for (int i = 1; i < uiUnknown18.uiUnknown10.getSize(); ++i)
    {
        hkDataObject obj = world->findObject(uiUnknown18.uiUnknown10[i]);
        const hkDataObject_Handle handle = obj.getHandle();
        struct ImplWrap { hkDataObjectImpl* p; } impl = { obj.m_impl };
        const int id = uiUnknown18.uiUnknown00.getWithDefault(handle, -1);
        const char* const className = impl.p->getClass()->getName();
        os.printf("\n%s<object id=\"#%04i\" type=\"%s\">", m_buf.begin(), id, className);
        writeObjectMembers(obj, os);
        os.printf("\n%s</object>", m_buf.begin());
    }
    pop();
    os.printf("\n</hktagfile>\n");
}
}   // namespace ns_Context_writeFile

// @f4 0x1417f4540
namespace ns_Context_writeFloat {
class hkFloatParseUtil { public: static void calcFloatTextWithPoint(float,hkStringBuf&); };
struct XmlWriterOptions { bool verbose,writeFloatsAsHex; };
class Context { public: void writeFloat(hkOstream&,float); };
// src: PC_PDB_2019 0x1417f4540
void Context::writeFloat(hkOstream& os,float r) {
    hkStringBuf s;
    const XmlWriterOptions*const* options=reinterpret_cast<const XmlWriterOptions*const*>(reinterpret_cast<const char*>(this)+0x78);
    if ((*options)->writeFloatsAsHex) {
        unsigned bits;
        memcpy(&bits,&r,sizeof(bits));
        s.printf("x%08x",bits);
        if ((*options)->verbose) {
            hkStringBuf b;
            hkFloatParseUtil::calcFloatTextWithPoint(r,b);
            s.append(" <!-- ");
            s.append(b.cString());
            s.append(" -->");
        }
    } else hkFloatParseUtil::calcFloatTextWithPoint(r,s);
    os.write(s.cString(),s.getLength());
}
}   // namespace ns_Context_writeFloat

// @f4 0x1417f4790
namespace ns_Context_writeObjectMembers {
class hkTypeManager {
public:
    struct Type {
        int m_subType;      // +0x00
        int m_pad4;
        Type* m_parent;     // +0x08
        int m_extra;        // +0x10
    };
};

class hkDataArrayImpl {
public:
    virtual ~hkDataArrayImpl();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int getSize() const; // +0x28

    hkUint16 m_externalCount; // +0x08
    hkUint16 m_padA;
    int m_count;              // +0x0c

    void addReference() { ++m_externalCount; ++m_count; }
    void removeReference() {
        --m_externalCount;
        if (--m_count == 0) {
            delete this;
        }
    }
};

class hkDataArray {
public:
    hkDataArrayImpl* m_impl;
    hkDataArray(hkDataArrayImpl* impl) : m_impl(impl) {
        if (m_impl) {
            m_impl->addReference();
        }
    }
    ~hkDataArray() {
        if (m_impl) {
            m_impl->removeReference();
        }
    }
    int getSize() const { return m_impl->getSize(); }
};

class hkDataObject_Value;

class hkDataObjectImpl {
public:
    virtual ~hkDataObjectImpl();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int getIterator() const;                  // +0x28
    virtual int isValid(int it) const;                // +0x30
    virtual int getNext(int it) const;                // +0x38
    virtual const char* getName(int it) const;        // +0x40
    virtual void getValue(hkDataObject_Value& out, int it) const; // +0x48
    virtual hkDataArrayImpl* asArray(void* handle) const; // +0x50
    virtual void* asObject(void* handle) const;       // +0x58
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;
};

class hkDataObject_Value {
public:
    hkDataObjectImpl* m_impl;
    void* m_handle;

    hkTypeManager::Type* getType() const;
    hkDataArray asArray() const { return hkDataArray(m_impl->asArray(m_handle)); }
    void* asObject() const { return m_impl->asObject(m_handle); }
};

extern "C" void Indenter_push(void* writer);
extern "C" int worthPrinting_hkDataObject_Value(const hkDataObject_Value* val);
extern "C" const char* nameFromType_hkXmlTagfileWriter(const hkTypeManager::Type* t);
extern "C" int hkTypeManager_Type_getTupleSize(const hkTypeManager::Type* t);
extern "C" void Context_writeValue_hkDataObject_Value(void* writer, const hkDataObject_Value* val, hkOstream* os);

class XmlWriter {
public:
    hkArray<char> m_indent; // +0x00
    int m_indentStep;       // +0x10

    void writeObjectFields(const hkDataObject& obj, hkOstream& os);
};

void XmlWriter::writeObjectFields(const hkDataObject& obj, hkOstream& os) {
    Indenter_push(this);

    int it = obj.m_impl->getIterator();
    while (obj.m_impl->isValid(it)) {
        hkDataObject_Value val;
        obj.m_impl->getValue(val, it);
        hkTypeManager::Type* type = val.getType();
        if (worthPrinting_hkDataObject_Value(&val)) {
            int subType = type->m_subType;
            bool isArrayOrTuple = (subType == 8) || (subType == 9 && (type->m_parent->m_subType != 3 || ((type->m_extra - 4) & 0xfffffff3) != 0));
            if (isArrayOrTuple) {
                const char* tagName = (subType == 9) ? "tuple" : "array";
                int size = (subType == 9) ? hkTypeManager_Type_getTupleSize(type) : val.asArray().getSize();
                const char* fieldName = obj.m_impl->getName(it);
                os.printf("\n%s<%s name=\"%s\" size=\"%i\">", m_indent.begin(), tagName, fieldName, size);
                Context_writeValue_hkDataObject_Value(this, &val, &os);
                os.printf("</%s>", tagName);
            } else {
                const char* tagName = nameFromType_hkXmlTagfileWriter(type);
                if (type->m_subType == 5 && val.asObject() == 0) {
                    const char* fieldName = obj.m_impl->getName(it);
                    os.printf("\n%s<null name=\"%s\"/>", m_indent.begin(), fieldName);
                } else {
                    const char* fieldName = obj.m_impl->getName(it);
                    os.printf("\n%s<%s name=\"%s\">", m_indent.begin(), tagName, fieldName);
                    Context_writeValue_hkDataObject_Value(this, &val, &os);
                    os.printf("</%s>", tagName);
                }
            }
        }
        it = obj.m_impl->getNext(it);
    }

    m_indent[m_indent.getSize() - m_indentStep] = 0;
    m_indent.setSize(m_indent.getSize() - m_indentStep);
}
}   // namespace ns_Context_writeObjectMembers

// @f4 0x1417f4a30
namespace ns_Context_writeReals {
class hkFloatParseUtil
{
public:
    static void calcFloatTextWithPoint(float value, hkStringBuf& text);
};

class hkTagfileWriter
{
public:
    class AddDataObjectListener;
    struct Options
    {
        hkBool m_useVerboseMode;
        hkBool m_writeFloatBits;
    };
};

struct hkDataObject_Handle;
class hkDataObject;
class hkDataClass;
struct hkStringMapOperations {};

template <typename Operations, typename Allocator>
class hkCachedHashMap
{
    struct Elem;
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_operations;
};

namespace
{
    struct HandleOps;
    struct Context
    {
        void writeReals(hkOstream& os, const float* ra, int nreal);

        // Member names inferred from indentation, object collection, and class lookup.
        hkArray<char> m_indent;
        int m_indentStep;
        char m_indentChar;
        hkMap<hkDataObject_Handle, int, HandleOps> m_objectIndex;
        hkArray<hkDataObject_Handle> m_handles;
        hkTagfileWriter::AddDataObjectListener* m_listener;
        hkArray<hkDataObject> m_objects;
        hkArray<hkDataClass> m_classes;
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_classIndex;
        const hkTagfileWriter::Options* m_options;
    };
}

// src: PC_PDB_2019 0x1417f4a30
void Context::writeReals(hkOstream& os, const float* ra, int nreal)
{
    for (int i = 0; i < nreal; ++i)
    {
        if (i)
            os.printf(" ");

        float value = ra[i];
        hkStringBuf text;
        if (m_options->m_writeFloatBits)
        {
            text.printf("x%08x", reinterpret_cast<const hkUint32&>(value));
            if (m_options->m_useVerboseMode)
            {
                hkStringBuf comment;
                hkFloatParseUtil::calcFloatTextWithPoint(value, comment);
                text.append(" <!-- ");
                text.append(comment);
                text.append(" -->");
            }
        }
        else
        {
            hkFloatParseUtil::calcFloatTextWithPoint(value, text);
        }
        os.write(text.cString(), text.getLength());
    }
}
}   // namespace ns_Context_writeReals
