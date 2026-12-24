// Functions of Havok/common/serialize/tagfile/xml/hkXmlTagfileReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>

// @f4 0x1417ed800
namespace ns_Reader_pushBlock {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkArrayUtil_reserveMore(void*, Object2*, int);
void* Reader_getString(void*, void*);
void* hkXmlStreamParser_getBlockName(void*, void*);

void* Reader_pushBlock(Object* apArg1)
{
    unsigned char tmp[16];
    void* result = hkXmlStreamParser_getBlockName(apArg1, tmp);
    void* result2 = Reader_getString(apArg1, result);
    Object2* sub = (Object2*)&apArg1->m100;
    if (sub->m8 == (sub->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, sub, 8);
    }
    void* value5 = sub->m0;
    ((void**)sub->m0)[(__int64)sub->m8] = result2;
    ++sub->m8;
    return value5;
}
}   // namespace ns_Reader_pushBlock

// @f4 0x1417ed870
namespace ns_Reader_popBlock {
struct SubString
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Parser
{
    int status;
    uint8_t unk04[0xfc];
    uint64_t* blocks;
    int blockCount;
};

int Reader_skipWhiteSpace(Parser* parser);
SubString* hkXmlStreamParser_getBlockName(Parser* parser, SubString* out);
uint64_t Reader_getString(Parser* parser, const SubString* name);
int hkXmlStreamParser_advance_hkXmlStreamParser(Parser* parser);

Parser* Reader_popBlock(Parser* parser, Parser* result)
{
    Reader_skipWhiteSpace(parser);

    SubString name;
    SubString* blockName = hkXmlStreamParser_getBlockName(parser, &name);
    uint64_t value = Reader_getString(parser, blockName);

    int* __restrict countPtr = &parser->blockCount;
    if (*countPtr <= 0)
    {
        result->status = 1;
        return result;
    }

    if (value != parser->blocks[parser->blockCount - 1])
    {
        result->status = 1;
        return result;
    }

    hkXmlStreamParser_advance_hkXmlStreamParser(parser);
    --parser->blockCount;
    result->status = 0;
    return result;
}
}   // namespace ns_Reader_popBlock

// @f4 0x1417eda70
namespace ns_Reader_getAttribute {
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkSubString {
    hkSubString() : m_start(0), m_end(0) {}
    int length() const { return int(m_end - m_start); }
    const char* m_start;
    const char* m_end;
};
class hkXmlStreamParser {
public:
    hkResult getValue(const char* key, hkSubString& valueOut) const;
};
struct Reader { hkXmlStreamParser m_parser; };
const char* Reader_getString(Reader* apReader, const hkSubString& arString);   // (anonymous namespace)::Reader::_getString

// (anonymous namespace)::Reader::_getAttribute(const char* key)
const char* Reader_getAttribute(Reader* apReader, const char* key) {
    hkSubString value;
    if (apReader->m_parser.getValue(key, value).m_enum == 0) {
        if (value.length() >= 2 && value.m_start[0] == '"' && value.m_end[-1] == '"') {
            value.m_start++;
            value.m_end--;
            return Reader_getString(apReader, value);
        }
    }
    return 0;
}
}   // namespace ns_Reader_getAttribute

// @f4 0x1417edaf0
namespace ns_Reader_skipWhiteSpace {
class hkXmlStreamParser {
public:
    enum Token {
        TOKEN_INVALID = 0,
        TOKEN_OPEN = 1,
        TOKEN_CLOSE = 2,
        TOKEN_NAME = 3,
        TOKEN_VALUE = 4,
        TOKEN_WHITESPACE = 5,
        TOKEN_END = 6
    };

    Token advance();
    Token _skipWhiteSpace();

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8;
    Token m_token;
};

// src: PC_PDB_2019 0x1417edaf0
hkXmlStreamParser::Token hkXmlStreamParser::_skipWhiteSpace()
{
    Token token = m_token;
    while (token == TOKEN_WHITESPACE)
        token = advance();
    return token;
}
}   // namespace ns_Reader_skipWhiteSpace

// @f4 0x1417edb20
namespace ns_Reader_getBoolAttribute {
struct hkSubString {
public:
 const char* m_start;const char* m_end;
 hkSubString():m_start(0),m_end(0){}
 hkBool operator==(const char*)const;
};
class hkXmlStreamParser {public:hkResult getValue(const char*,hkSubString&)const;};
class Reader {
 hkXmlStreamParser m_parser;
protected:hkBool _getBoolAttribute(const char*,hkBool);
};
// src: PC_PDB_2019 0x1417edb20
hkBool Reader::_getBoolAttribute(const char* key,hkBool defaultValue) {
 hkSubString value;
 if(m_parser.getValue(key,value)==HK_SUCCESS){
  if(value=="\"true\"")return true;
  if(value=="\"false\"")return false;
 }
 return defaultValue;
}
}   // namespace ns_Reader_getBoolAttribute

// @f4 0x1417ede90
namespace ns_Reader_getType {
namespace hkString
{
    int strCmp(const char* a, const char* b);  // src: PC_PDB_2019 0x141654840
    int strNcmp(const char* a, const char* b, int count);  // src: PC_PDB_2019 0x141654870
    int atoi(const char* text, int base);  // src: PC_PDB_2019 0x141654a60
}

// src: PC_PDB_2019 0x141936050
class hkTypeManager
{
public:
    // src: PC_PDB_2019 hkTypeManager::Type
    struct Type;

    Type* addClass(const char* className);  // src: PC_PDB_2019 0x141936050
    Type* makePointer(Type* type);  // src: PC_PDB_2019 0x1419368c0
    Type* makeTuple(Type* type, int count);  // src: PC_PDB_2019 0x141936920

    char pad0[0x18];
    Type* m_builtInTypes[10];
};

class Registry
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual hkTypeManager* unk60();
};

inline bool isNumber(const char* text)
{
    while (*text)
    {
        if (*text < '0' || *text > '9')
        {
            break;
        }
        ++text;
    }
    return *text == 0;
}

namespace
{
// src: PC_PDB_2019 0x1417ede90
class Reader
{
protected:
    hkTypeManager::Type* _getType(const char* name, const char* className);

public:
    char pad0[0xb8];
    Registry* unkB8;
};

// src: PC_PDB_2019 0x1417ede90
hkTypeManager::Type* Reader::_getType(const char* name, const char* className)
{
    hkTypeManager* manager = unkB8->unk60();
    switch (name[0])
    {
    case 'b':
        if (hkString::strCmp(name, "byte") == 0)
        {
            return manager->m_builtInTypes[2];
        }
        break;
    case 'i':
        if (hkString::strCmp(name, "int") == 0)
        {
            return manager->m_builtInTypes[4];
        }
        break;
    case 'r':
        if (hkString::strCmp(name, "real") == 0)
        {
            return manager->m_builtInTypes[3];
        }
        if (hkString::strCmp(name, "ref") == 0)
        {
            return manager->makePointer(manager->addClass(className));
        }
        break;
    case 's':
        if (hkString::strCmp(name, "string") == 0)
        {
            return manager->m_builtInTypes[5];
        }
        if (hkString::strCmp(name, "struct") == 0)
        {
            return manager->addClass(className);
        }
        break;
    case 'v':
        if (hkString::strCmp(name, "void") == 0)
        {
            return manager->m_builtInTypes[1];
        }
        if (hkString::strNcmp(name, "vec", 3) == 0)
        {
            if (isNumber(name + 3))
            {
                return manager->makeTuple(manager->m_builtInTypes[3], hkString::atoi(name + 3, 0));
            }
        }
        break;
    }
    return 0;
}
}
}   // namespace ns_Reader_getType

// @f4 0x1417ee5e0
namespace ns_Reader_parseInt {
struct Reader;
struct Object2;
struct Object3;

struct Reader
{
    uint8_t pad0[0xb0];
    int mb0;
};

struct Object2
{
    unsigned char m0;
};

struct Object3
{
    int m0;
};

extern "C" void* hkXmlStreamParser_getBlockName(Reader*, void*) throw();
extern "C" Object2* hkSubString_operator_eq_char(void*, void*, void*) throw();
extern "C" void* Reader_pushBlock(Reader*) throw();
extern "C" void* hkXmlStreamParser_advance_hkXmlStreamParser(Reader*) throw();
extern "C" int Reader_skipWhiteSpace(Reader*) throw();
extern "C" void* hkXmlStreamParser_getLexeme(Reader*, void*) throw();
extern "C" void* hkXmlStreamParser_parseInt(void*, void*, void*) throw();
extern "C" void* Reader_popBlock(Reader*, Object3*) throw();

void* Reader_parseInt(Reader* apThis, Object3* blockName, void* valueOut, void* apArg1)
{
    unsigned char tmp[24];
    char tmp2;
    int res;
    if (apThis->mb0 == 1)
    {
        void* result = hkXmlStreamParser_getBlockName(apThis, tmp);
        Object2* result2 = hkSubString_operator_eq_char(result, &tmp2, valueOut);
        if (result2->m0 != 0)
        {
            Reader_pushBlock(apThis);
            hkXmlStreamParser_advance_hkXmlStreamParser(apThis);
            int result5 = Reader_skipWhiteSpace(apThis);
            if (result5 == 4)
            {
                void* result6 = hkXmlStreamParser_getLexeme(apThis, tmp);
                hkXmlStreamParser_parseInt(&res, result6, apArg1);
                if (res != 0)
                {
                    blockName->m0 = res;
                    return blockName;
                }
                hkXmlStreamParser_advance_hkXmlStreamParser(apThis);
                Reader_popBlock(apThis, blockName);
                return blockName;
            }
        }
    }
    blockName->m0 = 1;
    return blockName;
}
}   // namespace ns_Reader_parseInt

// @f4 0x1417ee6b0
namespace ns_Reader_parseReal {
struct hkSubString
{
    const char* m_start;
    const char* m_end;
    class hkBool operator==(const char* s) const;
};

class hkBool
{
public:
    hkBool(bool b) : m_bool(b) {}
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

struct hkResult
{
    enum Enum { HK_SUCCESS = 0, HK_FAILURE = 1 };
    hkResult(Enum e) : m_enum(e) {}
    bool operator==(Enum e) const { return m_enum == e; }
    bool operator!=(Enum e) const { return m_enum != e; }
    Enum m_enum;
};

class hkXmlStreamParser
{
public:
    enum Token { TOKEN_NONE = 0, TOKEN_BLOCK_START = 1, TOKEN_TEXT = 4 };
    Token advance();
    hkSubString getBlockName() const;
    hkSubString getLexeme() const;
    static hkResult parseReal(const hkSubString& s, float& out);

    char pad00[0xb0];
    Token m_token;              // 0xb0
};

namespace {

class Reader : public hkXmlStreamParser
{
public:
    hkResult _parseReal(const char* blockName, float& valueOut);
    void Reader_pushBlock();                       // _pushBlock
    hkResult Reader_popBlock();                   // _popBlock
    Token Reader_skipWhiteSpace();                      // _skipWhiteSpace
};

// src: PC_PDB_2019 0x1417ee6b0
hkResult Reader::_parseReal(const char* blockName, float& valueOut)
{
    if (m_token != TOKEN_BLOCK_START || !(getBlockName() == blockName))
        return hkResult::HK_FAILURE;
    Reader_pushBlock();
    advance();
    if (Reader_skipWhiteSpace() != TOKEN_TEXT)
        return hkResult::HK_FAILURE;
    hkResult res = parseReal(getLexeme(), valueOut);
    if (res != hkResult::HK_SUCCESS)
        return res;
    advance();
    return Reader_popBlock();
}

}
}   // namespace ns_Reader_parseReal

// @f4 0x1417eeb40
namespace ns_Reader_parseRealVector {
struct Scratch
{
    uint64_t unk00;
    uint64_t unk08;
};

void Reader_pushBlock(void* object);
void hkXmlStreamParser_advance_hkXmlStreamParser(void* object);
int Reader_skipWhiteSpace(void* object);
void hkXmlStreamParser_getLexeme(void* object, uint64_t* value);
void hkXmlStreamParser_parseReal(int* result, uint64_t* value, uint64_t* input);
void Reader_popBlock(void* object, int* result);

int* Reader_parseRealVector(void* object, int* result, int* values, int count)
{
    Reader_pushBlock(object);
    hkXmlStreamParser_advance_hkXmlStreamParser(object);

    for (int index = 0; index < count; ++index)
    {
        if (Reader_skipWhiteSpace(object) != 4)
        {
            *result = 1;
            return result;
        }

        Scratch scratch;
        hkXmlStreamParser_getLexeme(object, (uint64_t*)&scratch);

        int status;
        hkXmlStreamParser_parseReal(&status, (uint64_t*)&scratch, (uint64_t*)&values[index]);
        if (status != 0)
        {
            *result = status;
            return result;
        }

        hkXmlStreamParser_advance_hkXmlStreamParser(object);
    }

    Reader_popBlock(object, result);
    return result;
}
}   // namespace ns_Reader_parseRealVector

// @f4 0x1417eeee0
namespace ns_Reader_parseAndCreateObject {
// src: reasoned names for the two reference counts and their operations
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw();

    void addReference() const
    {
        ++m_refCount;
    }

    void removeReference() const throw()
    {
        if (--m_refCount == 0) {
            delete this;
        }
    }

    void addExternalReference() const
    {
        ++m_externalCount;
        addReference();
    }

    void removeExternalReference() const throw()
    {
        --m_externalCount;
        removeReference();
    }

private:
    mutable uint16_t m_externalCount;
    mutable int m_refCount;
};

// src: PC_PDB_2019 0x1417eeee0
class hkDataClassImpl : public hkDataRefCounted
{
};

class hkDataObjectImpl : public hkDataRefCounted
{
};

// src: reasoned name for the class implementation handle
class hkDataClass
{
public:
    explicit hkDataClass(const hkDataClassImpl* impl) : m_impl(impl) {}

private:
    const hkDataClassImpl* m_impl;
};

// src: PC_PDB_2019 0x1417eeee0
class hkDataObject
{
public:
    explicit hkDataObject(hkDataObjectImpl* impl) : m_impl(impl) {}

    hkDataObjectImpl* m_impl;
};

// src: reasoned name for the local external reference held while parsing
class ScopedObjectReference
{
public:
    explicit ScopedObjectReference(hkDataObjectImpl* impl) : m_impl(impl)
    {
        if (m_impl) {
            m_impl->addExternalReference();
        }
    }

    ~ScopedObjectReference() throw()
    {
        if (m_impl) {
            m_impl->removeExternalReference();
        }
    }

private:
    hkDataObjectImpl* m_impl;
};

class hkTypeManager;

// src: reasoned declarations from the data world virtual interface
class hkDataWorld
{
public:
    virtual ~hkDataWorld();
    virtual int getType() const;
    virtual hkTypeManager& getTypeManager();
    virtual hkDataObject getContents() const;
    virtual hkDataClassImpl* newClass(const hkDataClass& klass);
    virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching) const;
    virtual void newArray();
    virtual hkDataClassImpl* copyClassFromWorld(const char* name, const hkDataWorld& world);
    virtual void findObject();
    virtual void findAllClasses();
    virtual hkDataClassImpl* findClass(const char* name) const;
};

extern const char string_558[]; // src: STRING "type"
extern const char string_557[];
extern "C" const char* Reader_getAttribute(void* reader, const char* name);
extern "C" hkResult* Reader_parseObject(void* reader, hkResult* result, const hkDataObject& obj);
extern "C" hkResult* Reader_setReferencedObject(void* reader, hkResult* result, const char* id, const hkDataObject& obj);

namespace
{
class Reader
{
public:
    hkResult _parseAndCreateObject(const hkDataClassImpl* klassImpl, hkDataObject& objOut);

private:
    // src: reasoned layout for the data world member
    uintptr_t m_unk00;
    uintptr_t m_unk08;
    uintptr_t m_unk10;
    uintptr_t m_unk18;
    uintptr_t m_unk20;
    uintptr_t m_unk28;
    uintptr_t m_unk30;
    uintptr_t m_unk38;
    uintptr_t m_unk40;
    uintptr_t m_unk48;
    uintptr_t m_unk50;
    uintptr_t m_unk58;
    uintptr_t m_unk60;
    uintptr_t m_unk68;
    uintptr_t m_unk70;
    uintptr_t m_unk78;
    uintptr_t m_unk80;
    uintptr_t m_unk88;
    uintptr_t m_unk90;
    uintptr_t m_unk98;
    uintptr_t m_unka0;
    uintptr_t m_unka8;
    uintptr_t m_unkb0;
    hkDataWorld* m_world;
};

// src: PC_PDB_2019 0x1417eeee0
hkResult Reader::_parseAndCreateObject(const hkDataClassImpl* klassImpl, hkDataObject& objOut)
{
    if (!klassImpl) {
        const char* type = Reader_getAttribute(this, string_558);
        if (!type) {
            return HK_FAILURE;
        }
        klassImpl = m_world->findClass(type);
        if (!klassImpl) {
            return HK_FAILURE;
        }
    }

    const char* id = Reader_getAttribute(this, string_557);
    hkDataClass klass(klassImpl);
    hkDataObjectImpl* impl = m_world->newObject(klass, false);
    const hkDataObject obj(impl);
    ScopedObjectReference reference(impl);

    hkResult res;
    Reader_parseObject(this, &res, obj);
    hkResult result = res;
    if (result != HK_SUCCESS) {
        return result;
    }
    if (id) {
        result = *Reader_setReferencedObject(this, &res, id, obj);
        if (result != HK_SUCCESS) {
            return result;
        }
    }

    if (impl) {
        impl->addExternalReference();
    }
    if (objOut.m_impl) {
        objOut.m_impl->removeExternalReference();
    }
    objOut.m_impl = impl;
    return HK_SUCCESS;
}
}
}   // namespace ns_Reader_parseAndCreateObject

// @f4 0x1417ef170
namespace ns_Reader_parseIntArray {
struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint32_t mode;
};

struct Target
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual int unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0(int index, void* value);
};

struct TempValue
{
    uint64_t unk00;
    uint64_t unk08;
};
int Reader_skipWhiteSpace(void*);
void Reader_parseInt(Context* self, int* status, void* tag, void** value);
void hkXmlStreamParser_getLexeme(void*,uint64_t*);
void hkXmlStreamParser_parseInt(int* status, TempValue* tmp, void** value);
void hkXmlStreamParser_advance_hkXmlStreamParser(void*);

int* Reader_parseIntArray(Context* self, int* result, void* tag, Target** target)
{
    int count = (*target)->unk28();
    int status;
    int status2;
    void* out;
    void* out2;
    TempValue tmp;

    for (int index = 0; index < count; ++index)
    {
        Reader_skipWhiteSpace((void*)self);
        if (self->mode == 1)
        {
            Reader_parseInt(self, &status, tag, &out);
            if (status != 0)
            {
                *result = status;
                return result;
            }
            (*target)->unka0(index, out);
        }
        else if (self->mode == 4)
        {
            hkXmlStreamParser_getLexeme((void*)self, (uint64_t*)&tmp);
            hkXmlStreamParser_parseInt(&status2, &tmp, &out2);
            if (status2 != 0)
            {
                *result = status2;
                return result;
            }
            (*target)->unka0(index, out2);
            hkXmlStreamParser_advance_hkXmlStreamParser((void*)self);
        }
        else
        {
            *result = 1;
            return result;
        }
    }

    *result = 0;
    return result;
}
}   // namespace ns_Reader_parseIntArray

// @f4 0x1417ef290
namespace ns_Reader_parseRealArray {
// Havok result code. The copy constructor keeps the type out of registers, as in the tagfile reader.
struct hkResult {
    enum Enum { HK_SUCCESS = 0, HK_FAILURE = 1 };
    Enum m_enum;
    hkResult(Enum value = HK_FAILURE) : m_enum(value) {}
    hkResult(const hkResult& other) : m_enum(other.m_enum) {}
};

struct hkSubString {
    const char* m_text;
    int m_length;
    hkSubString() : m_text(0), m_length(0) {}
    hkSubString(const hkSubString& other) : m_text(other.m_text), m_length(other.m_length) {}
};

struct hkXmlStreamParser {
    enum Token { TOKEN_END = 0, TOKEN_REAL = 1, TOKEN_STRING = 4 };
    Token _skipWhiteSpace();
    Token advance();
    hkSubString getLexeme() const;
    static hkResult parseReal(const hkSubString& text, float& value);

    char m_state[0xb0];
    Token m_token;
};

struct hkDataArrayImpl {
    virtual void reserved0() = 0;
    virtual void reserved1() = 0;
    virtual void reserved2() = 0;
    virtual void reserved3() = 0;
    virtual void reserved4() = 0;
    virtual int getSize() const = 0;
    virtual void reserved6() = 0;
    virtual void reserved7() = 0;
    virtual void reserved8() = 0;
    virtual void reserved9() = 0;
    virtual void reserved10() = 0;
    virtual void reserved11() = 0;
    virtual void reserved12() = 0;
    virtual void reserved13() = 0;
    virtual void reserved14() = 0;
    virtual void reserved15() = 0;
    virtual void setReal(int index, float value) = 0;
};

struct hkDataArray {
    hkDataArrayImpl* m_impl;
};

namespace {

class Reader : public hkXmlStreamParser {
public:
    hkResult _parseRealArray(const char* blockName, hkDataArray& arr);
    hkResult _parseReal(const char* blockName, float& value);
};

// src: PC_PDB_2019 0x1417ef290
hkResult Reader::_parseRealArray(const char* blockName, hkDataArray& arr) {
    const int count = arr.m_impl->getSize();
    for (int i = 0; i < count; ++i) {
        _skipWhiteSpace();
        if (m_token == TOKEN_REAL) {
            float value;
            hkResult res = _parseReal(blockName, value);
            if (res.m_enum != hkResult::HK_SUCCESS)
                return res;
            arr.m_impl->setReal(i, value);
        } else if (m_token == TOKEN_STRING) {
            float value;
            hkResult res = hkXmlStreamParser::parseReal(getLexeme(), value);
            if (res.m_enum != hkResult::HK_SUCCESS)
                return res;
            arr.m_impl->setReal(i, value);
            advance();
        } else {
            return hkResult(hkResult::HK_FAILURE);
        }
    }
    return hkResult(hkResult::HK_SUCCESS);
}

}  // namespace
}   // namespace ns_Reader_parseRealArray

// @f4 0x1417ef3c0
namespace ns_Reader_setReferencedObject {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

Object* Reader_requireReferenceInfo(void*, void*, void*, void*);

void* Reader_setReferencedObject(void* apArg1, Object2* apArg2, void* apArg3, Object3* apArg4)
{
    Object* result = Reader_requireReferenceInfo(apArg1, apArg3, apArg3, apArg4);
    if (result->m0 != 0)
    {
        apArg2->m0 = 1;
        return apArg2;
    }
    void* value2 = apArg4->m0;
    apArg2->m0 = 0;
    result->m0 = value2;
    return apArg2;
}
}   // namespace ns_Reader_setReferencedObject

// @f4 0x1417ef420
namespace ns_Reader_requireReferenceInfo {
struct A0xfc38c227__ReferenceInfo
{
    uint64_t field00;
    uint64_t field08;
    uint32_t field10;
    uint32_t field14;
    uint64_t field18;
    uint32_t field20;
    uint32_t field24;
};

struct hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator
{
    uint8_t pad0[0x110];
};

struct hkContainerHeapAllocatorVTable
{
    uint8_t pad0[8];
    void* allocate;
};

struct hkContainerHeapAllocatorHolder
{
    hkContainerHeapAllocatorVTable* vtable;
};

struct ThreadHeap
{
    uint8_t pad0[0x58];
    hkContainerHeapAllocatorHolder* allocator;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern void* imp_TlsGetValue;

extern "C" uint64_t hkCachedHashMap_getWithDefault_hkStringMap(const hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator* map, uint64_t key, uint64_t defaultValue);
extern "C" void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator* map, uint64_t key, A0xfc38c227__ReferenceInfo* value);

namespace
{
struct Reader
{
    A0xfc38c227__ReferenceInfo* _requireReferenceInfo(const char* key);
};
}

// src: PC_PDB_2019 0x1417ef420
A0xfc38c227__ReferenceInfo* Reader::_requireReferenceInfo(const char* key)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator* map = (hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator*)((uint8_t*)this + 0x110);
    uint64_t hashedKey = (uint64_t)key;
    A0xfc38c227__ReferenceInfo* info = (A0xfc38c227__ReferenceInfo*)hkCachedHashMap_getWithDefault_hkStringMap(map, hashedKey, 0);
    if (info != 0)
        return info;

    ThreadHeap* heap = (ThreadHeap*)((void* (__stdcall*)(unsigned long))imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
    info = (A0xfc38c227__ReferenceInfo*)((void* (__stdcall*)(void*, size_t))heap->allocator->vtable->allocate)(heap->allocator, 0x28);
    if (info != 0)
    {
        info->field00 = 0;
        (&info->field08)[0] = 0;
        info->field10 = 0;
        info->field14 = 0x80000000;
        info->field18 = 0;
        info->field20 = 0;
        info->field24 = 0x80000000;
    }
    else
    {
        info = 0;
    }
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(map, hashedKey, info);
    return info;
}
}   // namespace ns_Reader_requireReferenceInfo

// @f4 0x1417ef610
namespace ns_Reader_parseObjectReferenceImpl_hkDataArray_Value {
// src: PC_PDB_2019 (hkSubString)
struct hkSubString
{
    hkBool operator==(const char* rhs) const;
    const char* m_start;
    const char* m_end;
};

// src: PC_PDB_2019 (hkXmlStreamParser)
class hkXmlStreamParser
{
public:
    enum Token
    {
        TOKEN_ERROR,
        TOKEN_BLOCK_START,
        TOKEN_BLOCK_START_END,
        TOKEN_BLOCK_END,
        TOKEN_TEXT
    };

    Token advance();
    Token _skipWhiteSpace();
    hkSubString getBlockName() const;
    hkSubString getLexeme() const;
    Token getToken() const { return *(const Token*)((const char*)this + 0xb0); }
};

class hkDataArrayImpl
{
public:
    virtual ~hkDataArrayImpl();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void setObject(int index, void* obj);
};

// src: PC_PDB_2019 (hkDataArray_Value)
struct hkDataArray_Value
{
    hkDataArrayImpl* m_impl;
    int m_index;

    void setNull() { m_impl->setObject(m_index, 0); }
};

struct ReferenceInfo
{
    void* m_object;
    hkArray<hkDataArray_Value> m_arrayRefs;
};

extern const char str_Actor[16];
extern const char str_null_at_10[16];

// The tagfile XML reader.  src: PC_PDB_2019 (`anonymous namespace'::Reader)
class Reader
{
public:
    hkResult _parseObjectReferenceImpl(hkDataArray_Value& valueOut);

    void _pushBlock();
    hkResult _popBlock();
    const char* _getString(const hkSubString& str);
    ReferenceInfo& Reader_requireReferenceInfo(const char* id);
    const char* GetNullId() const { return *(const char* const*)((const char*)this + 0x138); }

    hkXmlStreamParser m_parser;
};

// src: PC_PDB_2019 0x1417ef610
hkResult Reader::_parseObjectReferenceImpl(hkDataArray_Value& valueOut)
{
    m_parser._skipWhiteSpace();
    hkXmlStreamParser::Token tok = m_parser.getToken();
    if (tok == hkXmlStreamParser::TOKEN_BLOCK_START)
    {
        if (m_parser.getBlockName() == str_Actor + 0x10)
        {
            _pushBlock();
            m_parser.advance();
            if (m_parser._skipWhiteSpace() == hkXmlStreamParser::TOKEN_TEXT)
            {
                const char* id = _getString(m_parser.getLexeme());
                if (id == GetNullId())
                    valueOut.setNull();
                else
                {
                    ReferenceInfo& info = Reader_requireReferenceInfo(id);
                    union { hkDataArray_Value v; __m128 m; } copy;
                    copy.v = valueOut;
                    info.m_arrayRefs.pushBack(copy.v);
                }
                m_parser.advance();
                m_parser._skipWhiteSpace();
                return _popBlock();
            }
        }
    }
    else if (tok == hkXmlStreamParser::TOKEN_BLOCK_START_END)
    {
        if (m_parser.getBlockName() == str_null_at_10 + 0x10)
        {
            valueOut.setNull();
            return HK_SUCCESS;
        }
    }
    return HK_FAILURE;
}
}   // namespace ns_Reader_parseObjectReferenceImpl_hkDataArray_Value

// @f4 0x1417ef7b0
namespace ns_Reader_parseObjectReferenceImpl_hkDataObject_Value {
// src: PC_PDB_2019 (hkSubString)
struct hkSubString
{
    hkBool operator==(const char* rhs) const;
    const char* m_start;
    const char* m_end;
};

// src: PC_PDB_2019 (hkXmlStreamParser)
class hkXmlStreamParser
{
public:
    enum Token
    {
        TOKEN_ERROR,
        TOKEN_BLOCK_START,
        TOKEN_BLOCK_START_END,
        TOKEN_BLOCK_END,
        TOKEN_TEXT
    };

    Token advance();
    Token _skipWhiteSpace();
    hkSubString getBlockName() const;
    hkSubString getLexeme() const;
    Token getToken() const { return *(const Token*)((const char*)this + 0xb0); }
};

class hkDataArrayImpl
{
public:
    virtual ~hkDataArrayImpl();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void setHandle(const void* handle, void* obj);
};

// src: PC_PDB_2019 (hkDataObject_Value)
struct hkDataObject_Value
{
    hkDataArrayImpl* m_impl;
    const void* m_handle;

    void setNull() { m_impl->setHandle(m_handle, 0); }
};

struct ReferenceInfo
{
    char m_padding[0x18];
    hkArray<hkDataObject_Value> m_arrayRefs;
};

extern const char str_Actor[16];
extern const char str_null_at_10[16];

// The tagfile XML reader.  src: PC_PDB_2019 (`anonymous namespace'::Reader)
class Reader
{
public:
    hkResult _parseObjectReferenceImpl(hkDataObject_Value& valueOut);

    void _pushBlock();
    hkResult _popBlock();
    const char* _getString(const hkSubString& str);
    ReferenceInfo& Reader_requireReferenceInfo(const char* id);
    const char* GetNullId() const { return *(const char* const*)((const char*)this + 0x138); }

    hkXmlStreamParser m_parser;
};

// src: PC_PDB_2019 0x1417ef7b0
hkResult Reader::_parseObjectReferenceImpl(hkDataObject_Value& valueOut)
{
    m_parser._skipWhiteSpace();
    hkXmlStreamParser::Token tok = m_parser.getToken();
    if (tok == hkXmlStreamParser::TOKEN_BLOCK_START)
    {
        if (m_parser.getBlockName() == str_Actor + 0x10)
        {
            _pushBlock();
            m_parser.advance();
            if (m_parser._skipWhiteSpace() == hkXmlStreamParser::TOKEN_TEXT)
            {
                const char* id = _getString(m_parser.getLexeme());
                if (id == GetNullId())
                    valueOut.setNull();
                else
                {
                    ReferenceInfo& info = Reader_requireReferenceInfo(id);
                    union { hkDataObject_Value v; __m128 m; } copy;
                    copy.v = valueOut;
                    info.m_arrayRefs.pushBack(copy.v);
                }
                m_parser.advance();
                m_parser._skipWhiteSpace();
                return _popBlock();
            }
        }
    }
    else if (tok == hkXmlStreamParser::TOKEN_BLOCK_START_END)
    {
        if (m_parser.getBlockName() == str_null_at_10 + 0x10)
        {
            valueOut.setNull();
            return HK_SUCCESS;
        }
    }
    return HK_FAILURE;
}
}   // namespace ns_Reader_parseObjectReferenceImpl_hkDataObject_Value

// @f4 0x1417ef990
namespace ns_hkArrayUtil_destruct_hkDataObject {
struct RefCounted
{
    virtual void unk00(int flags) = 0;

    uint16_t counter;
    int32_t refCount;
};

void hkArrayUtil_destruct_hkDataObject(RefCounted** items, uint32_t count)
{
    int64_t index = (int64_t)((int32_t)count - 1);
    if (index >= 0) {
        for (;;) {
            RefCounted* item = items[index];
            if (item != 0) {
                item->counter = (uint16_t)(item->counter - 1);
                int32_t remaining = item->refCount - 1;
                item->refCount = remaining;
                if (remaining == 0)
                    item->unk00(1);
            }
            --index;
            if (index < 0)
                break;
        }
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkDataObject

// @f4 0x1417ef9f0
namespace ns_hkXmlStreamParser_getIntListAttribute_unsigned_short {
struct hkSubString {
    const char* m_start;
    const char* m_end;
};

class hkXmlStreamParser {
public:
    hkResult getValue(const char* name, hkSubString& out) const;
    static hkResult parseInt(const hkSubString& s, hkInt64& out);

    hkResult getIntListAttribute(const char* name, hkArray<hkUint16>& out) const;
};

hkResult hkXmlStreamParser::getIntListAttribute(const char* name, hkArray<hkUint16>& out) const {
    hkSubString sub;
    sub.m_start = 0;
    sub.m_end = 0;
    if (getValue(name, sub) != HK_SUCCESS) {
        return HK_FAILURE;
    }
    if (*sub.m_start != '"' || *(sub.m_end - 1) != '"') {
        return HK_FAILURE;
    }
    sub.m_start++;
    sub.m_end--;
    const char* cur = sub.m_start;
    while (cur < sub.m_end) {
        const char* end = cur;
        while (end != sub.m_end && *end != ',') {
            ++end;
        }
        hkSubString tok;
        tok.m_start = cur;
        tok.m_end = end;
        hkInt64 val;
        if (parseInt(tok, val) == HK_FAILURE) {
            return HK_FAILURE;
        }
        out.pushBack((hkUint16)val);
        cur = end + 1;
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkXmlStreamParser_getIntListAttribute_unsigned_short

// @f4 0x1417efbd0
namespace ns_hkStorageStringMap_int_hkContainerHeapAllocator_ctor {
// src: REASONED - default constructor of hkStringMap<ReferenceInfo*, hkContainerHeapAllocator>,
// whose element type lives in an anonymous namespace and therefore has no shareable name.

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkReferenceInfo
{
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap();
};

template<class T, class Alloc>
hkStringMap<T, Alloc>::hkStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStringMap<hkReferenceInfo *, hkContainerHeapAllocator>;
}   // namespace ns_hkStorageStringMap_int_hkContainerHeapAllocator_ctor

// @f4 0x1417efbf0
namespace ns_hkStringMap_ReferenceInfo_hkContainerHeapAllocator_ctor {
class hkStringMapOperations
{
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void* pThis, hkStringMapOperations operations);

void* hkStringMap_ReferenceInfo_hkContainerHeapAllocator_ctor(void* pThis)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(pThis, hkStringMapOperations());
    return pThis;
}
}   // namespace ns_hkStringMap_ReferenceInfo_hkContainerHeapAllocator_ctor

// @f4 0x1417efc60
namespace ns_hkSubString_ctor {
struct Range {
    const uint8_t* begin;
    const uint8_t* end;
};

int hkString_strLen(const uint8_t* data);

Range* hkSubString_ctor(Range* range, const uint8_t* data)
{
    range->begin = data;
    int length = hkString_strLen(data);
    range->end = data + length;
    return range;
}
}   // namespace ns_hkSubString_ctor

// @f4 0x1417efcd0
namespace ns_hkArray_char_hkContainerHeapAllocator_dtor_hkXmlTagfileReader {
// src: PC_PDB_2019 0x140060630 (twin 0x1417efcd0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_char_hkContainerHeapAllocator_dtor_hkXmlTagfileReader

// @f4 0x1417efd30
namespace ns_hkArray_hkXmlStreamParser_SubString_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417efd30)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkXmlStreamParser_SubString_hkContainerHeapAllocator_dtor

// @f4 0x1417efd90
namespace ns_hkArray_hkDataObject_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1417efd90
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

class DataObject
{
public:
	virtual void DeleteThis(int aFlags);

	unsigned short m_refCount;
	unsigned short m_refPad;
	int m_uiCount;
};

class RefPtr
{
public:
	DataObject* m_p;

	~RefPtr()
	{
		DataObject* p = m_p;
		if (p != 0)
		{
			--p->m_refCount;
			if (--p->m_uiCount == 0)
				p->DeleteThis(1);
		}
	}
};

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x1417efd90
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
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
template hkArrayOut<RefPtr, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_hkDataObject_hkContainerHeapAllocator_dtor

// @f4 0x1417efe50
namespace ns_hkInplaceArray_char_128_hkContainerHeapAllocator_dtor {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct ByteBuffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkInplaceArray_char_128_hkContainerHeapAllocator_dtor(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkInplaceArray_char_128_hkContainerHeapAllocator_dtor

// @f4 0x1417efeb0
namespace ns_hkInplaceArray_float_16_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417efeb0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_float_16_hkContainerHeapAllocator_dtor

// @f4 0x1417eff10
namespace ns_hkStorageStringMap_int_hkContainerHeapAllocator_dtor {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);
void hkStorageStringMap_int_hkContainerHeapAllocator_clear(void*);

void hkStorageStringMap_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkStorageStringMap_int_hkContainerHeapAllocator_clear(apArg1);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(apArg1);
}
}   // namespace ns_hkStorageStringMap_int_hkContainerHeapAllocator_dtor

// @f4 0x1417eff40
namespace ns_ReferenceInfo_dtor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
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

void ReferenceInfo_dtor(Object* apArg1)
{
    int value = apArg1->m24;
    apArg1->m20 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m18, (value & 0x3fffffff) * 0x10);
    }
    apArg1->m18 = 0;
    apArg1->m24 = 0x80000000;
    int value2 = (&apArg1->m14)[0];
    apArg1->m10 = 0;
    if (value2 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m8, (value2 & 0x3fffffff) * 0x10);
    }
    (&apArg1->m14)[0] = 0x80000000;
    apArg1->m8 = 0;
}
}   // namespace ns_ReferenceInfo_dtor

// @f4 0x1417effd0
namespace ns_hkXmlLexAnalyzer_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char hkBaseObject_vftable[];
void hkParserBuffer_dtor(void*);

void* hkXmlLexAnalyzer_dtor(Object* apArg1)
{
    hkParserBuffer_dtor(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkXmlLexAnalyzer_dtor
