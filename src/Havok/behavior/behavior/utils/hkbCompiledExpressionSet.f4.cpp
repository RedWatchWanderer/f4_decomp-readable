// Functions of Havok/behavior/behavior/utils/hkbCompiledExpressionSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a64f10
namespace ns_hkbCompiledExpressionSet_getNextToken {
extern const char *OPERATORS_2, *NUMBERS_2;
extern hkError *hkSingleton_hkError_s_instance;
extern unsigned __int64 hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void *, unsigned __int64,
                                      unsigned __int64);
template <class T, class Allocator> class hkStringMap {
public:
  T getWithDefault(const char *key, T def) {
    return static_cast<T>(
        hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(this, reinterpret_cast<hkUlong>(key), def));
  }
};

class hkbCompiledExpressionSet {
public:
  struct Token {
    hkReal m_data;
    signed char m_type, m_operator;
  };
  enum { VARIABLE = 3, OPEN_PAREN, CLOSE_PAREN, COMMA, CHARACTER_PROPERTY };

private:
  typedef hkStringMap<int, hkContainerHeapAllocator> NameMap;
  bool getNextOperatorToken(const hkStringBuf &, Token &, int &, const Token &);
  bool getNextNumberToken(const hkStringBuf &, Token &, int &);
  bool getNextFunctionOperatorToken(const hkStringBuf &, Token &, int &);
  bool isNextCharacterOperand(const hkStringBuf &, int);
  bool getNextToken(const hkStringBuf &, Token &, int &, NameMap *, NameMap *,
                    const Token &);
};

// src: PC_PDB_2019 0x141a64f10
bool hkbCompiledExpressionSet::getNextToken(
    const hkStringBuf &expression, Token &token, int &currIndex,
    NameMap *varNameToIdMap, NameMap *characterPropertyNameToIdMap,
    const Token &previousToken) {
  while (currIndex < expression.getLength() && expression[currIndex] == ' ')
    ++currIndex;
  if (currIndex > expression.getLength() - 1)
    return false;
  char c[2] = {expression[currIndex], 0};
  if (c[0] == '(') {
    token.m_type = OPEN_PAREN;
    ++currIndex;
  } else if (c[0] == ')') {
    token.m_type = CLOSE_PAREN;
    ++currIndex;
  } else if (hkString::strStr(OPERATORS_2, c))
    return getNextOperatorToken(expression, token, currIndex, previousToken);
  else if (c[0] == ',') {
    token.m_type = COMMA;
    ++currIndex;
  } else if (hkString::strStr(NUMBERS_2, c))
    return getNextNumberToken(expression, token, currIndex);
  else if (!getNextFunctionOperatorToken(expression, token, currIndex)) {
    int scanned = 1, length = scanned;
    while (isNextCharacterOperand(expression, currIndex + scanned)) {
      if ((expression.cString() + currIndex)[scanned] != ' ')
        length = scanned + 1;
      ++scanned;
    }
    hkStringBuf name(expression.cString() + currIndex, length);
    if (varNameToIdMap) {
      int id = varNameToIdMap->getWithDefault(name.cString(), -1);
      if (id != -1) {
        token.m_data = static_cast<float>(id);
        token.m_type = VARIABLE;
      } else {
        id = characterPropertyNameToIdMap->getWithDefault(name.cString(), -1);
        if (id != -1) {
          token.m_data = static_cast<float>(id);
          token.m_type = CHARACTER_PROPERTY;
        } else {
          token.m_data = -1.0f;
          hkStringBuf message;
          message.printf("Invalid token (%s) in expression %s", name.cString(),
                         expression.cString());
          hkSingleton_hkError_s_instance->message(hkError::MESSAGE_WARNING, 0x6a4f2a8c,
                                 message.cString(),
                                 "Utils\\hkbCompiledExpressionSet.cpp", 939);
          return false;
        }
      }
    } else {
      token.m_data = -1.0f;
      token.m_type = VARIABLE;
    }
    currIndex += length;
  }
  return true;
}
}   // namespace ns_hkbCompiledExpressionSet_getNextToken

// @f4 0x141a655a0
namespace ns_hkbCompiledExpressionSet_getNextNumberToken {
extern const char *NUMBERS_2;
extern const char *OPERATORS_2;
extern hkContainerHeapAllocator::Allocator hkContainerTempAllocator_s_alloc;
inline hkMemoryAllocator &getTempAllocator() { return hkContainerTempAllocator_s_alloc; }

class NumberBuf;
extern void hkStringBuf_ctor_int(NumberBuf *self, const char *s, int len);
class NumberBuf {
public:
  NumberBuf(const char *s, int len) { hkStringBuf_ctor_int(this, s, len); }
  ~NumberBuf() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
      getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
  }
  const char *cString() const { return m_data; }
  char *m_data;
  int m_size;
  int m_capacityAndFlags;
  char m_inplace[128];
};

class hkbCompiledExpressionSet {
public:
  struct Token {
    hkReal m_data;
    signed char m_type;
    signed char m_operator;
  };
  enum { TOKEN_TYPE_NUMBER = 2 };

private:
  bool getNextNumberToken(const hkStringBuf &expression, Token &token, int &currIndex);
};

// src: PC_PDB_2019 0x141a655a0
bool hkbCompiledExpressionSet::getNextNumberToken(const hkStringBuf &expression, Token &token, int &currIndex) {
  int numChars = 1;
  char c[2];
  c[0] = expression[currIndex + numChars];
  c[1] = 0;
  while (currIndex + numChars <= expression.getLength() - 1) {
    if (!hkString::strStr(NUMBERS_2, c)) {
      break;
    }
    numChars++;
    c[0] = expression[currIndex + numChars];
  }
  if (c[0] == 32 || c[0] == 40 || c[0] == 41 || c[0] == 44 || hkString::strStr(OPERATORS_2, c)) {
    NumberBuf numberString(expression.cString() + currIndex, numChars);
    token.m_type = TOKEN_TYPE_NUMBER;
    token.m_data = hkString::atof(numberString.cString());
    currIndex += numChars;
    return true;
  }
  return false;
}
}   // namespace ns_hkbCompiledExpressionSet_getNextNumberToken
