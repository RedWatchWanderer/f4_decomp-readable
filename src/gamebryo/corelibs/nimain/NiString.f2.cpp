// Functions of gamebryo/corelibs/nimain/NiString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <stdlib.h>
#include "NiPoint3.h"
#include <intrin.h>
#include "shared/NiColor.h"
#include "shared/NiColorA.h"

// @f4 0x142973890  gamebryo/corelibs/nimain/NiString.cpp:763
namespace ns_NiString_ToFloat {

class NiString {
public:
    static const unsigned int INVALID_INDEX = (unsigned int)-1;

    unsigned int FindOneOf(const char* pcSet, unsigned int uiStart = 0) const {
        if (!m_kHandle)
            return INVALID_INDEX;
        const char* pcFound = strpbrk(m_kHandle + uiStart, pcSet);
        if (!pcFound)
            return INVALID_INDEX;
        int iIndex = (int)(pcFound - m_kHandle);
        if (iIndex < 0)
            return INVALID_INDEX;
        return (unsigned int)iIndex;
    }

    bool ToFloat(float& f);

    char* m_kHandle;
};

// src: PC_PDB_2019 0x142973890
bool NiString::ToFloat(float& f)
{
    const char* pcString = m_kHandle;
    if (pcString == 0)
        return false;

    f = (float)atof(pcString);
    if (f == 0.0f) {
        if (FindOneOf("-0") == INVALID_INDEX)
            return false;
    }
    return true;
}
}   // namespace ns_NiString_ToFloat

// @f4 0x142973980  gamebryo/corelibs/nimain/NiString.cpp:802
namespace ns_NiString_ToPoint3 {
struct StringHeader {
  size_t capacity;
  __int64 references;
  size_t length;
};

extern char *NiString_AllocateAndCopy(const char *) throw();
extern char *NiString_AllocateAndCopyHandle(const char *);
extern void NiFree_NiMemoryDefines(void *) throw();

class NiString {
  char *m_kHandle;
  StringHeader *header() const {
    return reinterpret_cast<StringHeader *>(m_kHandle) - 1;
  }

public:
  NiString(const char *text) : m_kHandle(NiString_AllocateAndCopy(text)) {
    if (m_kHandle)
      header()->length = strlen(m_kHandle);
  }
  static void freeBuffer(char *&data) {
    if (data) {
      NiFree_NiMemoryDefines(reinterpret_cast<StringHeader *>(data) - 1);
      data = 0;
    }
  }
  static void release(char *&data) {
    if (data) {
      StringHeader *info = reinterpret_cast<StringHeader *>(data) - 1;
      _InterlockedDecrement64(&info->references);
      if (info->references == 0)
        freeBuffer(data);
      data = 0;
    }
  }
  ~NiString() { release(m_kHandle); }
  unsigned findOneOf(const char *chars) const {
    if (!chars || !*chars || !m_kHandle)
      return ~0u;
    const char *found = strpbrk(m_kHandle, chars);
    if (found) {
      int index = static_cast<int>(found - m_kHandle);
      if (index >= 0)
        return index;
    }
    return ~0u;
  }
  bool ToFloat(float &result) const {
    if (!m_kHandle)
      return false;
    result = static_cast<float>(atof(m_kHandle));
    if (result == 0.0f && findOneOf("-0") == ~0u)
      return false;
    return true;
  }
  bool ToPoint3(NiPoint3 &kPoint);
};

// src: NiString conversion family and three consecutive coordinate outputs
bool NiString::ToPoint3(NiPoint3 &kPoint) {
  char acSeps[sizeof(" \t(,)")];
  memcpy(acSeps, " \t(,)", sizeof(acSeps));
  char *buffer = NiString_AllocateAndCopyHandle(m_kHandle);
  char *pcContext;
  NiString kString(strtok_s(buffer, acSeps, &pcContext));
  if (!kString.ToFloat(kPoint.x)) {
    freeBuffer(buffer);
    return false;
  }
  NiString kString2(strtok_s(0, acSeps, &pcContext));
  if (!kString2.ToFloat(kPoint.y)) {
    freeBuffer(buffer);
    return false;
  }
  NiString kString3(strtok_s(0, acSeps, &pcContext));
  if (!kString3.ToFloat(kPoint.z)) {
    freeBuffer(buffer);
    return false;
  }
  freeBuffer(buffer);
  return true;
}
}   // namespace ns_NiString_ToPoint3

// @f4 0x142973c40  gamebryo/corelibs/nimain/NiString.cpp:833
namespace ns_NiString_ToRGB {
struct StringHeader {
  size_t capacity;
  __int64 references;
  size_t length;
};

extern char *NiString_AllocateAndCopy(const char *) throw();
extern char *NiString_AllocateAndCopyHandle(const char *);
extern void NiFree_NiMemoryDefines(void *) throw();


class NiString {
  char *m_kHandle;
  StringHeader *header() const {
    return reinterpret_cast<StringHeader *>(m_kHandle) - 1;
  }

public:
  NiString(const char *text) : m_kHandle(NiString_AllocateAndCopy(text)) {
    if (m_kHandle)
      header()->length = strlen(m_kHandle);
  }
  static void freeBuffer(char *&data) {
    if (data) {
      NiFree_NiMemoryDefines(reinterpret_cast<StringHeader *>(data) - 1);
      data = 0;
    }
  }
  static void release(char *&data) {
    if (data) {
      StringHeader *info = reinterpret_cast<StringHeader *>(data) - 1;
      _InterlockedDecrement64(&info->references);
      if (info->references == 0)
        freeBuffer(data);
      data = 0;
    }
  }
  ~NiString() { release(m_kHandle); }
  size_t length() const { if (!m_kHandle) return 0; return header()->length;
  }
  int compare(const char *text) const {
    if (!text)
      return m_kHandle ? *m_kHandle : 0;
    if (!m_kHandle)
      return -(*text);
    return strcmp(m_kHandle, text);
  }
  bool equals(const char *text) const {
    if (!text)
      return m_kHandle == 0;
    if (static_cast<unsigned>(length()) != strlen(text))
      return false;
    return compare(text) == 0;
  }
  unsigned findOneOf(const char *chars) const {
    if (!chars || !*chars || !m_kHandle)
      return ~0u;
    const char *found = strpbrk(m_kHandle, chars);
    if (found) {
      int index = static_cast<int>(found - m_kHandle);
      if (index >= 0)
        return index;
    }
    return ~0u;
  }
  bool ToFloat(float &result) const {
    if (!m_kHandle)
      return false;
    result = static_cast<float>(atof(m_kHandle));
    if (result == 0.0f && findOneOf("-0") == ~0u)
      return false;
    return true;
  }
  bool ToRGB(NiColor &color);
};

// src: NiString conversion family and the RGB token
bool NiString::ToRGB(NiColor &kColor) {
  char acSeps[sizeof(" \t(,)")];
  memcpy(acSeps, " \t(,)", sizeof(acSeps));
  char *buffer = NiString_AllocateAndCopyHandle(m_kHandle);
  char *pcContext;
  NiString kColorString(strtok_s(buffer, acSeps, &pcContext));
  if (!kColorString.equals("#RGB")) {
    freeBuffer(buffer);
    return false;
  }
  NiString kString(strtok_s(0, acSeps, &pcContext));
  if (!kString.ToFloat(kColor.r) || kColor.r < 0.0f || kColor.r > 1.0f) {
    freeBuffer(buffer);
    return false;
  }
  NiString kString2(strtok_s(0, acSeps, &pcContext));
  if (!kString2.ToFloat(kColor.g) || kColor.g < 0.0f || kColor.g > 1.0f) {
    freeBuffer(buffer);
    return false;
  }
  NiString kString3(strtok_s(0, acSeps, &pcContext));
  if (!kString3.ToFloat(kColor.b)) {
    freeBuffer(buffer);
    return false;
  }
  if (kColor.b < 0.0f || kColor.b > 1.0f) {
    freeBuffer(buffer);
    return false;
  }
  freeBuffer(buffer);
  return true;
}
}   // namespace ns_NiString_ToRGB

// @f4 0x142973fd0  gamebryo/corelibs/nimain/NiString.cpp:889
namespace ns_NiString_ToRGBA {
struct StringHeader {
  size_t capacity;
  __int64 references;
  size_t length;
};

extern char *NiString_AllocateAndCopy(const char *) throw();
extern char *NiString_AllocateAndCopyHandle(const char *);
extern void NiFree_NiMemoryDefines(void *) throw();


class NiString {
  char *m_kHandle;
  StringHeader *header() const {
    return reinterpret_cast<StringHeader *>(m_kHandle) - 1;
  }

public:
  NiString(const char *text) : m_kHandle(NiString_AllocateAndCopy(text)) {
    if (m_kHandle)
      header()->length = strlen(m_kHandle);
  }
  static void freeBuffer(char *&data) {
    if (data) {
      NiFree_NiMemoryDefines(reinterpret_cast<StringHeader *>(data) - 1);
      data = 0;
    }
  }
  static void release(char *&data) {
    if (data) {
      StringHeader *info = reinterpret_cast<StringHeader *>(data) - 1;
      _InterlockedDecrement64(&info->references);
      if (info->references == 0)
        freeBuffer(data);
      data = 0;
    }
  }
  ~NiString() { release(m_kHandle); }
  size_t length() const { if (!m_kHandle) return 0; return header()->length;
  }
  int compare(const char *text) const {
    if (!text)
      return m_kHandle ? *m_kHandle : 0;
    if (!m_kHandle)
      return -(*text);
    return strcmp(m_kHandle, text);
  }
  bool equals(const char *text) const {
    if (!text)
      return m_kHandle == 0;
    if (static_cast<unsigned>(length()) != strlen(text))
      return false;
    return compare(text) == 0;
  }
  unsigned findOneOf(const char *chars) const {
    if (!chars || !*chars || !m_kHandle)
      return ~0u;
    const char *found = strpbrk(m_kHandle, chars);
    if (found) {
      int index = static_cast<int>(found - m_kHandle);
      if (index >= 0)
        return index;
    }
    return ~0u;
  }
  bool ToFloat(float &result) const {
    if (!m_kHandle)
      return false;
    result = static_cast<float>(atof(m_kHandle));
    if (result == 0.0f && findOneOf("-0") == ~0u)
      return false;
    return true;
  }
  bool ToRGBA(NiColorA &color);
};

// src: twin of NiString::ToRGB (0x142973c40), "#RGBA" token
bool NiString::ToRGBA(NiColorA &kColor) {
  char acSeps[sizeof(" \t(,)")];
  memcpy(acSeps, " \t(,)", sizeof(acSeps));
  char *buffer = NiString_AllocateAndCopyHandle(m_kHandle);
  char *pcContext;
  NiString kColorString(strtok_s(buffer, acSeps, &pcContext));
  if (!kColorString.equals("#RGBA")) {
    freeBuffer(buffer);
    return false;
  }
  NiString kString(strtok_s(0, acSeps, &pcContext));
  if (!kString.ToFloat(kColor.r) || kColor.r < 0.0f || kColor.r > 1.0f) {
    freeBuffer(buffer);
    return false;
  }
  NiString kString2(strtok_s(0, acSeps, &pcContext));
  if (!kString2.ToFloat(kColor.g) || kColor.g < 0.0f || kColor.g > 1.0f) {
    freeBuffer(buffer);
    return false;
  }
  NiString kString3(strtok_s(0, acSeps, &pcContext));
  if (!kString3.ToFloat(kColor.b) || kColor.b < 0.0f || kColor.b > 1.0f) {
    freeBuffer(buffer);
    return false;
  }
  NiString kString4(strtok_s(0, acSeps, &pcContext));
  if (!kString4.ToFloat(kColor.a) || kColor.a < 0.0f || kColor.a > 1.0f) {
    freeBuffer(buffer);
    return false;
  }
  freeBuffer(buffer);
  return true;
}
}   // namespace ns_NiString_ToRGBA
