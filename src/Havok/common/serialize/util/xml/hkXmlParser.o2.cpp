// Functions of Havok/common/serialize/util/xml/hkXmlParser in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141943cb0
namespace ns_hkXmlParser_StartElement_getAttribute {
struct Slot {
    uint64_t key;
    uint64_t value;
};

struct SlotArray {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Slot* items;
    int32_t unk28;
    uint32_t unk2c;
};

int hkString_strCmp(uint64_t key, void* context);

void* hkXmlParser_StartElement_getAttribute(SlotArray* array, void* context, void* defaultValue)
{
    for (int index = 0; index < array->unk28; ++index)
    {
        uint64_t key = array->items[index].key & ~(uint64_t)1;
        int result;
        if (key != 0)
        {
            if (context == 0)
                continue;
            result = hkString_strCmp(key, context);
        }
        else
        {
            result = context ? -1 : 0;
        }
        if (result == 0)
            return (void*)(array->items[index].value & ~(uint64_t)1);
    }
    return defaultValue;
}
}   // namespace ns_hkXmlParser_StartElement_getAttribute

// @f4 0x141943e40
namespace ns_hkXmlParser_ctor {
extern const char hkXmlParser_vftable;

struct XmlParserSubObject {
    uint8_t unk00;
};

struct XmlParserObject {
    const void* vtable;
    uint32_t flags;
    uint8_t unk0c[4];
    uint64_t* pointer10;
    uint32_t words[2];
    XmlParserSubObject subObject;
};

void hkStringPtr_ctor_void(XmlParserSubObject* subObject);

static inline void ClearWord(uint32_t* word, uint32_t value)
{
    *word = value;
}

XmlParserObject* hkXmlParser_ctor(XmlParserObject* object)
{
    object->flags = 0xffff0001u;
    const void** vtableSlot = &object->vtable;
    *vtableSlot = (const void*)&hkXmlParser_vftable;
    ClearWord(&object->words[1], 0x80000000u);
    object->pointer10 = 0;
    ClearWord(&object->words[0], 0);
    hkStringPtr_ctor_void(&object->subObject);
    return object;
}
}   // namespace ns_hkXmlParser_ctor

// @f4 0x1419445b0
namespace ns_hkXmlParser_putBack {
struct PointerArray {
    void** data;
    uint32_t unk08;
    uint32_t unk0c;
};

struct Object {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t capacityBits;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, PointerArray* array, uint32_t allocatorTag);

void hkXmlParser_putBack(Object* owner, void* value)
{
    PointerArray* array = (PointerArray*)&owner->unk10;

    if (array->unk08 == (owner->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    array->data[(int64_t)(int32_t)array->unk08] = value;
    array->unk08++;
}
}   // namespace ns_hkXmlParser_putBack

// @f4 0x1419449f0
namespace ns_hkXmlParser_parse {
struct hkResult
{
    hkResult(int e = 0) throw() : m_enum(e) {}
    int m_enum;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    int memSizeAndRefs;
    int pad;
};

class hkStreamReader : public hkReferencedObject
{
public:
};

class hkStringPtr
{
public:
    void printf(const char* fmt, ...) throw();
    const char* m_stringAndFlag;
};

template <class T> struct hkRefPtr { T* m_pntr; };
template <class T> struct hkTree { void* m_root; };

class hkXmlParser : public hkReferencedObject
{
public:
    struct Node
    {
        char pad00[0x10];
        int m_type;     // 0x10
    };

    hkResult parse(hkTree<hkRefPtr<Node> >& tree, hkStreamReader* reader);

    virtual void Slot3();
    virtual hkResult nextNode(Node*& node);
    virtual void Slot5();
    virtual hkResult parseNode(Node* node, hkTree<hkRefPtr<Node> >& tree, hkStreamReader* reader);

    char pad10[0x20 - 0x10];
    hkStringPtr m_lastError;    // 0x20
};

// src: PC_PDB_2019 0x1419449f0
hkResult hkXmlParser::parse(hkTree<hkRefPtr<Node> >& tree, hkStreamReader* reader)
{
    Node* n;
    if (nextNode(n).m_enum != 0)
        return hkResult(1);
    if (!n)
        return hkResult(0);
    if (n->m_type != 1)
    {
        m_lastError.printf("Document does not start with an element.");
        return hkResult(1);
    }
    return parseNode(n, tree, reader);
}
}   // namespace ns_hkXmlParser_parse

// @f4 0x141944a90
namespace ns_hkXmlParser_translateEntities {
// hkXmlParser.h
class hkXmlParser
{
	public:
			/// Replace xml entities with their ascii equivalents.
		static int translateEntities(char* dst, const char* src);
};

// src: PC_PDB_2019 0x141944a90
int hkXmlParser::translateEntities(char* dst, const char* src)
{
	char* d = dst;
	// Q14: a separate read cursor; the game re-reads the source char each pass.
	const char* s = src;
	while( *s )
	{
		char c = *s++;
		if( c == '&' )
		{
			const char* start = s;
			while( *s != ';' )
			{
				if( *s == 0 )
				{
					return -1;
				}
				s++;
			}
			s++;
			if( *start == '#' )
			{
				int len = int(s - start) - 2;
				if( len >= 10 )
				{
					return -1;
				}
				char buf[16];
				hkString::strNcpy(buf, start + 1, len);
				buf[len] = 0;
				*d++ = char(hkString::atoi(buf));
			}
			else
			{
				const char* entities[] = { "<lt", ">gt", "&amp", "\"quot", "'apos", 0 };
				int i;
				for( i = 0; entities[i]; ++i )
				{
					char ch = entities[i][0];
					const char* name = entities[i] + 1;
					if( hkString::strNcmp(start, name, hkString::strLen(name)) == 0 )
					{
						*d++ = ch;
						break;
					}
				}
				if( entities[i] == 0 )
				{
					return -1;
				}
			}
		}
		else
		{
			*d++ = c;
		}
	}
	*d = 0;
	return int(d - dst);
}
}   // namespace ns_hkXmlParser_translateEntities

// @f4 0x141944c40
namespace ns_hkXmlParser_canonicalize {
class hkXmlParser
{
	public:
			/// Replace "spaceChars" with a single space then remove duplicate whitespace.
		static int canonicalize(char* dst, const char* src, const char* spaceChars);
};

static inline bool isSpaceChar(char c, const char* spaceChars)
{
	switch( c )
	{
		case ' ':
		case '\t':
		case '\n':
		case '\r':
			return true;
	}
	const char* s = spaceChars;
	if( s )
	{
		while( *s )
		{
			if( c == *s++ )
			{
				return true;
			}
		}
	}
	return false;
}

// src: PC_PDB_2019 0x141944c40
int hkXmlParser::canonicalize(char* dst, const char* src, const char* spaceChars)
{
	char* d = dst;
	hkBool lastWasSpace = true;
	for( int i = 0; src[i]; )
	{
		char c = src[i++];
		if( isSpaceChar(c, spaceChars) )
		{
			if( lastWasSpace )
			{
				continue;
			}
			*d = ' ';
			lastWasSpace = true;
		}
		else
		{
			lastWasSpace = false;
			*d = c;
		}
		d++;
	}
	if( d != dst && lastWasSpace )
	{
		d[-1] = 0;
		return int(d - dst);
	}
	*d = 0;
	return int(d - dst);
}
}   // namespace ns_hkXmlParser_canonicalize

// @f4 0x141944d50
namespace ns_eatWhite {
// src: PC_PDB_2019 0x141944d50
const char* eatWhite(const char* p)
{
    while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r')
        ++p;
    return p;
}
}   // namespace ns_eatWhite
