// Functions of bsscript/BSScriptByteCode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <stdlib.h>

// @f4 0x1427898e0  bsscript/BSScriptByteCode.cpp:702
namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
struct StreamBuffer {
  size_t Capacity;
  MemoryManager::AutoScrapBuffer Buffer;
  unsigned char *pHead;
};
} // namespace BSStorageDefs

class BSStorage {
public:
  virtual ~BSStorage();
  virtual unsigned __int64 GetSize() const = 0;
  virtual unsigned __int64 GetPosition() const = 0;
  virtual int Seek(unsigned __int64, int) const = 0;
  virtual int Read(unsigned __int64, unsigned char *) const = 0;
  virtual int Write(unsigned __int64, const unsigned char *) = 0;
  unsigned uiRefCount;

  BSStorageDefs::StreamBuffer *upStreamBuffer;
  bool UseStreamBuffer;

protected:
  BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 aSize);

public:
  template <class T> BSStorageDefs::ErrorCode Write(T akValue);
  template <class T> int WriteData(T value) {
    int error;
    if (UseStreamBuffer && upStreamBuffer) {
      error = PrepareStreamBuffer(sizeof(T));
      if (!error) {
        BSStorageDefs::StreamBuffer *active = upStreamBuffer;
        *reinterpret_cast<T *>(active->pHead) = value;
        active->pHead += sizeof(T);
      }
    } else {
      error = Write(sizeof(T), reinterpret_cast<const unsigned char *>(&value));
    }
    return error;
  }
};

namespace BSScript {
namespace Internal {
class WritableStringTable {
public:
  bool WriteString(BSStorage &arOutput, const BSFixedString &aString) const;
};
} // namespace Internal

} // namespace BSScript

extern void BSFixedString_ctor(BSFixedString *);
extern void BSFixedString_ctor_char(BSFixedString *, const char *);
extern void BSFixedString_dtor(BSFixedString *);
extern BSFixedString &BSFixedString_operator_assign(BSFixedString *, const BSFixedString &);
extern void atexit_BSFixedString_QEmptyString_empty();
extern unsigned BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;

namespace BSScript {
namespace ByteCode {
struct ScopedString : BSFixedString {
  ScopedString() { BSFixedString_ctor(this); }
  ~ScopedString() { BSFixedString_dtor(this); }
};

class Argument {
  enum Type {
    None,
    Var,
    StringLit,
    IntLit,
    Float,
    BoolLit,
    LocalVar,
    MemberVar,
    TypeName
  };
  Type kType;
  char cValBuffer[8];
  template <Type T> __forceinline void GetString(BSFixedString &out) const {
    if (kType != T) {
      if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit(atexit_BSFixedString_QEmptyString_empty);
      }
      BSFixedString_operator_assign(&out, BSFixedString_QEmptyString_empty);
    } else
      BSFixedString_operator_assign(&out, *reinterpret_cast<const BSFixedString *>(cValBuffer));
  }

public:
  bool WriteToStorage(const Internal::WritableStringTable &, BSStorage &) const
      throw(); // Q14: serialization has no unwind frame
};

// src: PC_PDB_2019 0x1427898e0
bool Argument::WriteToStorage(
    const Internal::WritableStringTable &akStringTable,
    BSStorage &arkOutput) const throw() {
  bool bargValid = arkOutput.WriteData(static_cast<unsigned char>(kType)) == 0;
  switch (kType) {
  case None:
    break;
  case Var: {
    ScopedString sstring;
    GetString<Var>(sstring);
    bargValid = bargValid && akStringTable.WriteString(arkOutput, sstring);
    break;
  }
  case StringLit: {
    ScopedString sstring;
    GetString<StringLit>(sstring);
    bargValid = bargValid && akStringTable.WriteString(arkOutput, sstring);
    break;
  }
  case TypeName: {
    ScopedString sstring;
    GetString<TypeName>(sstring);
    bargValid = bargValid && akStringTable.WriteString(arkOutput, sstring);
    break;
  }
  case IntLit:
    bargValid =
        bargValid && !arkOutput.Write(*reinterpret_cast<const int *>(cValBuffer));
    break;
  case Float:
    bargValid = bargValid &&
              !arkOutput.Write(*reinterpret_cast<const float *>(cValBuffer));
    break;
  case BoolLit: {
    bool bvalue = *reinterpret_cast<const int *>(cValBuffer) != 0;
    bargValid =
        bargValid && !arkOutput.Write(static_cast<unsigned char>(bvalue ? 1 : 0));
    break;
  }
  default:
    bargValid = false;
  }
  return bargValid;
}
} // namespace ByteCode
} // namespace BSScript
