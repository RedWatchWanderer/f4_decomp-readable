// Functions of Scaleform/kernel/SF_SysFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14235a2a0
namespace f4m_14235a2a0 {
// src: expat 2.1.0 xmlparse.c (the version string "expat_2.1.0" is in the executable)

struct BLOCK;
struct ENCODING;
struct XML_Memory_Handling_Suite;

struct STRING_POOL {
  BLOCK *blocks;
  BLOCK *freeBlocks;
  const char *end;
  char *ptr;
  char *start;
  const XML_Memory_Handling_Suite *mem;
};

enum XML_Error {
  XML_ERROR_NONE = 0,
  XML_ERROR_NO_MEMORY = 1
};

unsigned int appendAttributeValue_2(void *parser, const ENCODING *enc, unsigned char isCdata, const char *ptr, const char *end, STRING_POOL *pool);
unsigned char poolGrow_2(STRING_POOL *pool);

int storeAttributeValue(void *parser, const ENCODING *enc, unsigned char isCdata, const char *ptr, const char *end, STRING_POOL *pool)
{
  XML_Error result = (XML_Error)appendAttributeValue_2(parser, enc, isCdata, ptr, end, pool);
  if (result)
    return result;
  if (!isCdata && pool->ptr - pool->start != 0 && pool->ptr[-1] == 0x20)
    --pool->ptr;
  if (pool->ptr == pool->end && !poolGrow_2(pool))
    return XML_ERROR_NO_MEMORY;
  *pool->ptr++ = 0;
  return XML_ERROR_NONE;
}
}   // namespace f4m_14235a2a0
