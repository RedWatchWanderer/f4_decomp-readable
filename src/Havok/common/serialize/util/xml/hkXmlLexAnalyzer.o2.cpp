// Functions of Havok/common/serialize/util/xml/hkXmlLexAnalyzer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>

// @f4 0x1419ec040
namespace ns_hkXmlLexAnalyzer_handleError {
// _handleError reports a lexical error token to the caller.
int hkXmlLexAnalyzer_handleError(char const* desc) {
    return 12;
}
}   // namespace ns_hkXmlLexAnalyzer_handleError

// @f4 0x1419ec050
namespace ns_hkXmlLexAnalyzer_lexIdentifier {
// Havok 2014.1 hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
	public:

		__forceinline char nextChar()
		{
			if (m_pos >= m_buffer.end())
			{
				// Try reading
				read(MIN_READ_SIZE);
				if (m_pos >= m_buffer.end())
				{
					return 0;
				}
			}
			return *m_pos++;
		}

		inline char getChar();

		int read(int size);

	protected:

		enum { MIN_READ_SIZE = 256 };

		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
};

// Havok 2014.1 hkParserBuffer.inl
inline char hkParserBuffer::getChar()
{
	char c = *m_pos;
	if (c == 0)
	{
		read(MIN_READ_SIZE);
		c = *m_pos;
	}
	return c;
}

// Havok 2014.1 hkXmlLexAnalyzer.h
class hkXmlLexAnalyzer : public hkReferencedObject
{
	public:

		enum Token
		{
			TOKEN_START_BLOCK = 0,
			TOKEN_START_QBLOCK,
			TOKEN_TEXT,
			TOKEN_WHITESPACE,
			TOKEN_COMMENT,
			TOKEN_EOF,
			TOKEN_END_BLOCK,
			TOKEN_END_QBLOCK,
			TOKEN_IDENTIFIER,
			TOKEN_EQUALS,
			TOKEN_QUOTED_STRING,
			TOKEN_SLASH,
			TOKEN_ERROR,
			TOKEN_COUNT_OF,
		};

		__forceinline static hkBool __cdecl isLetter(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
		__forceinline static hkBool __cdecl isDigit(char c) { return c >= '0' && c <= '9'; }
		__forceinline static hkBool __cdecl isAlphaNumeric(char c) { return isLetter(c) || isDigit(c); }

	protected:

		Token _lexIdentifier();

		hkParserBuffer m_buffer;
		int m_state;
};

// src: PC_PDB_2019 0x1419ec050
hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::_lexIdentifier()
{
	for (;;)
	{
		const char c = m_buffer.getChar();
		if (isAlphaNumeric(c) || c == '_' || c == ':')
		{
			m_buffer.nextChar();
		}
		else
		{
			return TOKEN_IDENTIFIER;
		}
	}
}
}   // namespace ns_hkXmlLexAnalyzer_lexIdentifier

// @f4 0x1419ec0e0
namespace ns_hkXmlLexAnalyzer_lexWhiteSpace {
// Havok 2014.1 hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
	public:

		__forceinline char nextChar()
		{
			if (m_pos >= m_buffer.end())
			{
				// Try reading
				read(MIN_READ_SIZE);
				if (m_pos >= m_buffer.end())
				{
					return 0;
				}
			}
			return *m_pos++;
		}

		inline char getChar();

		int read(int size);

	protected:

		enum { MIN_READ_SIZE = 256 };

		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
};

// Havok 2014.1 hkParserBuffer.inl
inline char hkParserBuffer::getChar()
{
	char c = *m_pos;
	if (c == 0)
	{
		read(MIN_READ_SIZE);
		c = *m_pos;
	}
	return c;
}

// Havok 2014.1 hkXmlLexAnalyzer.h
class hkXmlLexAnalyzer : public hkReferencedObject
{
	public:

		enum Token
		{
			TOKEN_START_BLOCK = 0,
			TOKEN_START_QBLOCK,
			TOKEN_TEXT,
			TOKEN_WHITESPACE,
			TOKEN_COMMENT,
			TOKEN_EOF,
			TOKEN_END_BLOCK,
			TOKEN_END_QBLOCK,
			TOKEN_IDENTIFIER,
			TOKEN_EQUALS,
			TOKEN_QUOTED_STRING,
			TOKEN_SLASH,
			TOKEN_ERROR,
			TOKEN_COUNT_OF,
		};

		__forceinline static hkBool __cdecl isLetter(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
		__forceinline static hkBool __cdecl isDigit(char c) { return c >= '0' && c <= '9'; }
		__forceinline static hkBool __cdecl isAlphaNumeric(char c) { return isLetter(c) || isDigit(c); }

	protected:

		Token _lexWhiteSpace();

		hkParserBuffer m_buffer;
		int m_state;
};

// src: PC_PDB_2019 0x1419ec0e0
hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::_lexWhiteSpace()
{
	for (;;)
	{
		const char c = m_buffer.getChar();
		if (c == ' ' || c == '\t' || c == '\n' || c == '\r')
		{
			m_buffer.nextChar();
		}
		else
		{
			return TOKEN_WHITESPACE;
		}
	}
}
}   // namespace ns_hkXmlLexAnalyzer_lexWhiteSpace

// @f4 0x1419ec170
namespace ns_hkXmlLexAnalyzer_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkXmlLexAnalyzer_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkXmlLexAnalyzer_operator_delete

// @f4 0x1419ec1c0
namespace ns_hkXmlLexAnalyzer_scalar_deleting_dtor {
void hkParserBuffer_dtor(void* self);

extern char hkBaseObject_vftable;
extern DWORD hkMemoryRouter_s_memoryRouter;

struct Allocator {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* ptr, uint32_t size);
};

struct TlsBlock {
    char pad00[0x58];
    Allocator* allocator;
};

struct Object {
    void* vtable;
    char pad08[0x2];
    uint16_t size0a;
};

Object* hkXmlLexAnalyzer_scalar_deleting_dtor(Object* self, int flags)
{
    hkParserBuffer_dtor((char*)self + 0x10);
    self->vtable = &hkBaseObject_vftable;

    if (flags & 1)
    {
        uint32_t size = 0x58;
        if (self->size0a != 0xffff)
            size = self->size0a;

        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator* allocator = tls->allocator;
        allocator->unk10(self, size);
    }

    return self;
}
}   // namespace ns_hkXmlLexAnalyzer_scalar_deleting_dtor

// @f4 0x1419ec240
namespace ns_hkParserBuffer_getChar {
extern void hkParserBuffer_read(uint64_t, uint64_t);

char hkParserBuffer_getChar(int64_t argument1)
{
  char value1;

  value1 = **(char **)(argument1 + 0x18);
  if (value1 == '\0') {
    hkParserBuffer_read((uint64_t)(argument1), (uint64_t)(0x100));
    value1 = **(char **)(argument1 + 0x18);
  }
  return value1;
}
}   // namespace ns_hkParserBuffer_getChar

// @f4 0x1419ec2c0
namespace ns_hkParserBuffer_nextChar {
struct Reader {
    uint8_t unk00[0x18];
    const uint8_t* cursor;
    uint8_t* base;
    int32_t length;
};

void hkParserBuffer_read(Reader* reader, int32_t count);

uint8_t hkParserBuffer_nextChar(Reader* reader)
{
    if (reader->cursor >= reader->base + reader->length)
    {
        hkParserBuffer_read(reader, 0x100);
        if (reader->cursor >= reader->base + reader->length)
            return 0;
    }

    uint8_t value = *reader->cursor;
    reader->cursor++;
    return value;
}
}   // namespace ns_hkParserBuffer_nextChar
