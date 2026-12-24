// Functions of bsscript/BSScriptInternalCodeTasklet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <math.h>

// @f4 0x142770150
namespace ns_BSScript_Internal_CodeTasklet_HandleIMultiply {
// src: PC_PDB_2019 0x142770150

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

class BSBitReader;

template <class Sig>
class BSTThreadScrapFunction {
public:
    struct Impl {
        virtual void f0() = 0;
        virtual void f1() = 0;
        virtual void f2() = 0;
        virtual void f3() = 0;
        virtual void Destroy(bool freeHeap) = 0;
    };
    uint8_t storage[0x18];
    Impl* impl;

    BSTThreadScrapFunction() : impl(0) {}
    ~BSTThreadScrapFunction() {
        if (impl) {
            impl->Destroy(impl != reinterpret_cast<Impl*>(storage));
        }
    }
};

namespace BSScript {

class Stack;

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& out) const = 0;
};

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
    void PostError(char* msg, Severity severity);
private:
    void PostCachedError(const ICachedErrorMessage& msg, Severity severity);
};

void FormatError(Stack* stack, const char* msg, ErrorLogger::Severity severity, char* outBuf, uint32_t bufSize);

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union {
        uint64_t raw;
        RawType rawType;
    } data;

    TypeInfo() {
        data.raw = 0;
        data.rawType = kNone;
    }
    TypeInfo(RawType t) {
        data.raw = 0;
        data.rawType = t;
    }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& rhs) const {
        return data.raw == rhs.data.raw;
    }
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        float f;
        bool b;
        uint64_t u;
    } value;

    Variable() : varType(TypeInfo::kNone) {
        value.u = 0;
    }
    Variable(const TypeInfo& t) : varType(t) {
        value.u = 0;
    }
    ~Variable() {
        Cleanup();
    }

private:
    void Cleanup();
public:

    int32_t GetInt() const {
        return (varType.GetRawType() == TypeInfo::kInt) ? value.i : 0;
    }
    float GetFloat() const {
        return (varType.GetRawType() == TypeInfo::kFloat) ? value.f : 0.0f;
    }
    void SetFloat(float v) {
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.u = *reinterpret_cast<uint32_t*>(&v);
        }
    }
    void SetInt(int32_t v) {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.u = static_cast<uint32_t>(v);
        }
    }
};

namespace ByteCode {

class __declspec(align(4)) Argument {
public:
    uint32_t type;
    union {
        int32_t i;
        float f;
        bool b;
        uint32_t raw[2];
    };
    Argument() : type(0), i(0) {
        memset(raw, 0, sizeof(raw));
    }
    ~Argument() {
        if (type == 1 || type == 2 || type == 8) {
            reinterpret_cast<BSFixedString*>(raw)->~BSFixedString();
        }
    }
    static bool ReadBitStream(Argument& arg, BSBitReader& reader, uint32_t majorVer, uint32_t minorVer);
};
} // namespace ByteCode

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    T msg;
    BSFixedString cached;

    CachedErrorMessageImpl(T m) : msg(m) {}
    virtual void GetErrorMsg(BSFixedString&) const {}
};

class CodeTasklet {
public:
    uint8_t unk00[0x10];
    Stack* stack;
    uint8_t unk18[0x08];
    ErrorLogger* errorLogger;
    uint8_t unk28[0x15];
    uint8_t majorVer;
    uint8_t minorVer;

private:
    bool ConvertArgument(const ByteCode::Argument& arg, Variable& out) const;
    bool SetVariable(
        const ByteCode::Argument& dest,
        const Variable& val,
        bool unk = false,
        const BSTThreadScrapFunction<Variable*(Variable&)>& fn1 = BSTThreadScrapFunction<Variable*(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn2 = BSTThreadScrapFunction<void(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn3 = BSTThreadScrapFunction<void(Variable&)>());

    void HandleIMultiply(BSBitReader& reader);
};

static __forceinline Variable MakeIntVar(int32_t v) {
    Variable res((TypeInfo(TypeInfo::kInt)));
    res.SetInt(v);
    return res;
}

void CodeTasklet::HandleIMultiply(BSBitReader& reader)
{
    ByteCode::Argument dest;
    ByteCode::Argument arg1;
    ByteCode::Argument arg2;

    bool ok = true;
    ok = ByteCode::Argument::ReadBitStream(dest, reader, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(arg1, reader, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(arg2, reader, majorVer, minorVer) && ok;

    Variable var1;
    Variable var2;

    if (ok && ConvertArgument(arg1, var1) && ConvertArgument(arg2, var2)) {
        if (TypeInfo(TypeInfo::kInt) == var1.varType && TypeInfo(TypeInfo::kInt) == var2.varType) {
            int32_t a = var1.GetInt();
            int32_t b = var2.GetInt();
            SetVariable(dest, MakeIntVar(a * b));
        } else {
            char buf[1024];
            FormatError(stack, "Cannot do integer multiplication on non-integers", ErrorLogger::kError, buf, sizeof(buf));
            errorLogger->PostError(buf, ErrorLogger::kError);
        }
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleIMultiply

// @f4 0x142770490
namespace ns_BSScript_Internal_CodeTasklet_HandleFMultiply {
// src: PC_PDB_2019 0x142770490

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

class BSBitReader;

template <class Sig>
class BSTThreadScrapFunction {
public:
    struct Impl {
        virtual void f0() = 0;
        virtual void f1() = 0;
        virtual void f2() = 0;
        virtual void f3() = 0;
        virtual void Destroy(bool freeHeap) = 0;
    };
    uint8_t storage[0x18];
    Impl* impl;

    BSTThreadScrapFunction() : impl(0) {}
    ~BSTThreadScrapFunction() {
        if (impl) {
            impl->Destroy(impl != reinterpret_cast<Impl*>(storage));
        }
    }
};

namespace BSScript {

class Stack;

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& out) const = 0;
};

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
    void PostError(char* msg, Severity severity);
private:
    void PostCachedError(const ICachedErrorMessage& msg, Severity severity);
};

void FormatError(Stack* stack, const char* msg, ErrorLogger::Severity severity, char* outBuf, uint32_t bufSize);

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union {
        uint64_t raw;
        RawType rawType;
    } data;

    TypeInfo() {
        data.raw = 0;
        data.rawType = kNone;
    }
    TypeInfo(RawType t) {
        data.raw = 0;
        data.rawType = t;
    }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& rhs) const {
        return data.raw == rhs.data.raw;
    }
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        float f;
        bool b;
        uint64_t u;
    } value;

    Variable() : varType(TypeInfo::kNone) {
        value.u = 0;
    }
    Variable(const TypeInfo& t) : varType(t) {
        value.u = 0;
    }
    ~Variable() {
        Cleanup();
    }

private:
    void Cleanup();
public:

    int32_t GetInt() const {
        return (varType.GetRawType() == TypeInfo::kFloat) ? value.i : 0;
    }
    float GetFloat() const {
        return (varType.GetRawType() == TypeInfo::kFloat) ? value.f : 0.0f;
    }
    void SetFloat(float v) {
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.u = *reinterpret_cast<uint32_t*>(&v);
        }
    }
    void SetInt(int32_t v) {
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.u = static_cast<uint32_t>(v);
        }
    }
};

namespace ByteCode {

class __declspec(align(4)) Argument {
public:
    uint32_t type;
    union {
        int32_t i;
        float f;
        bool b;
        uint32_t raw[2];
    };
    Argument() : type(0), i(0) {
        memset(raw, 0, sizeof(raw));
    }
    ~Argument() {
        if (type == 1 || type == 2 || type == 8) {
            reinterpret_cast<BSFixedString*>(raw)->~BSFixedString();
        }
    }
    static bool ReadBitStream(Argument& arg, BSBitReader& reader, uint32_t majorVer, uint32_t minorVer);
};
} // namespace ByteCode

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    T msg;
    BSFixedString cached;

    CachedErrorMessageImpl(T m) : msg(m) {}
    virtual void GetErrorMsg(BSFixedString&) const {}
};

class CodeTasklet {
public:
    uint8_t unk00[0x10];
    Stack* stack;
    uint8_t unk18[0x08];
    ErrorLogger* errorLogger;
    uint8_t unk28[0x15];
    uint8_t majorVer;
    uint8_t minorVer;

private:
    bool ConvertArgument(const ByteCode::Argument& arg, Variable& out) const;
    bool SetVariable(
        const ByteCode::Argument& dest,
        const Variable& val,
        bool unk = false,
        const BSTThreadScrapFunction<Variable*(Variable&)>& fn1 = BSTThreadScrapFunction<Variable*(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn2 = BSTThreadScrapFunction<void(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn3 = BSTThreadScrapFunction<void(Variable&)>());

    void HandleFMultiply(BSBitReader& reader);
};

static __forceinline Variable MakeFloatVar(float v) {
    Variable res((TypeInfo(TypeInfo::kFloat)));
    res.SetFloat(v);
    return res;
}

void CodeTasklet::HandleFMultiply(BSBitReader& reader)
{
    ByteCode::Argument dest;
    ByteCode::Argument arg1;
    ByteCode::Argument arg2;

    bool ok = true;
    ok = ByteCode::Argument::ReadBitStream(dest, reader, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(arg1, reader, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(arg2, reader, majorVer, minorVer) && ok;

    Variable var1;
    Variable var2;

    if (ok && ConvertArgument(arg1, var1) && ConvertArgument(arg2, var2)) {
        if (TypeInfo(TypeInfo::kFloat) == var1.varType && TypeInfo(TypeInfo::kFloat) == var2.varType) {
            float a = var1.GetFloat();
            float b = var2.GetFloat();
            SetVariable(dest, MakeFloatVar(a * b));
        } else {
            char buf[1024];
            FormatError(stack, "Cannot do float multiplication on non-floats", ErrorLogger::kError, buf, sizeof(buf));
            errorLogger->PostError(buf, ErrorLogger::kError);
        }
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleFMultiply

// @f4 0x142770810
namespace ns_BSScript_Internal_CodeTasklet_HandleIDivide {
struct BSFixedString;
void BSFixedString_ctor_void(BSFixedString *);
void BSFixedString_dtor(BSFixedString *);

struct BSFixedString {
  const char *entry;
  BSFixedString() { BSFixedString_ctor_void(this); }
  ~BSFixedString() { BSFixedString_dtor(this); }
};

namespace BSScript {
class ICachedErrorMessage;

} // namespace BSScript

void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage *);
void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage *);
namespace BSScript {
class __declspec(novtable) ICachedErrorMessage {
public:
  ICachedErrorMessage() { BSScript_ICachedErrorMessage_ctor(this); }
  virtual ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};

namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
  T message;
  BSFixedString cache;

public:
  explicit CachedErrorMessageImpl(T text) : message(text) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
} // namespace BSScript

class BSBitReader;
namespace BSScript {
class Stack;
class StackFrame;
class ErrorLogger;
namespace ByteCode {
class Argument {
public:
  enum Type {
    None,
    Identifier,
    String,
    Integer,
    Float,
    Boolean,
    Local,
    Member,
    Property
  };
  Type kType;
  __declspec(align(4)) unsigned char cValBuffer[8];
  static bool ReadBitStream(Argument &, BSBitReader &, unsigned, unsigned);
  Argument() : kType(None) {
    memset(cValBuffer, 0, sizeof(cValBuffer));
    ::new (cValBuffer) int(0);
  }
  ~Argument() {
    if (kType == Identifier || kType == String || kType == Property)
      reinterpret_cast<BSFixedString __unaligned *>(cValBuffer)
          ->~BSFixedString();
  }
};
} // namespace ByteCode
class TypeInfo {
public:
  enum RawType { None, Integer = 3 };
  union {
    size_t bits;
    RawType raw;
  } uData;
  TypeInfo(RawType value = None) {
    uData.bits = 0;
    uData.raw = value;
  }
  bool operator==(const TypeInfo &other) const {
    return uData.bits == other.uData.bits;
  }
  RawType GetRawType() const;
};
class Variable {
public:
  TypeInfo VarType;
  size_t uiValue;
  Variable() : uiValue(0) {}
  Variable(const TypeInfo &type, int value) : VarType(type), uiValue(0) {
    if (VarType.GetRawType() == TypeInfo::Integer)
      uiValue = static_cast<unsigned>(value);
  }
  int GetInt() const {
    return VarType.GetRawType() == TypeInfo::Integer ? int(uiValue) : 0;
  }
  ~Variable();
};
} // namespace BSScript
extern void BSScript_Variable_Cleanup(BSScript::Variable *);
inline BSScript::Variable::~Variable() { BSScript_Variable_Cleanup(this); }
template <class Signature> class BSTThreadScrapFunction {
public:
  struct Callable {
    struct Methods {
      void *slots[4];
      void (*destroy)(Callable *, bool);
    } *methods;
  };
  void *storage[3];
  Callable *callable;
  BSTThreadScrapFunction() : callable(0) {}
  ~BSTThreadScrapFunction() {
    if (callable)
      callable->methods->destroy(
          callable, callable != reinterpret_cast<Callable *>(storage));
  }
};

extern void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(BSScript::Stack *, const char *, int, char *,
                          unsigned);
extern void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(BSScript::ErrorLogger *,
                          const BSScript::ICachedErrorMessage &, int);
namespace BSScript {
namespace Internal {
class VirtualMachine;
class CodeTasklet {
  void *queryState[2];
  Stack *pStack;
  VirtualMachine &rkVM;
  ErrorLogger &rkErrorLogger;
  unsigned eResumeReason;
  StackFrame *pTopFrame;
  unsigned uiFrameMemoryPage;
  unsigned char ubJumpBitCount, ubLocalVarBitCount, ubMemberVarBitCount;
  bool ConvertArgument(const ByteCode::Argument &, Variable &) const;
  typedef BSTThreadScrapFunction<Variable *(Variable &)> GetDestVar;
  typedef BSTThreadScrapFunction<void(Variable &)> LockFunc;
  bool SetVariable(const ByteCode::Argument &, const Variable &, bool,
                   const GetDestVar & = GetDestVar(),
                   const LockFunc & = LockFunc(),
                   const LockFunc & = LockFunc());
  void HandleIDivide(BSBitReader &);
};

// src: PC_PDB_2019 0x142770810
void CodeTasklet::HandleIDivide(BSBitReader &akArgStream) {
  ByteCode::Argument destArg, srcArg1, srcArg2;
  bool ok = true;
  ok = ByteCode::Argument::ReadBitStream(
           destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) &&
       ok;
  ok = ByteCode::Argument::ReadBitStream(
           srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) &&
       ok;
  ok = ByteCode::Argument::ReadBitStream(
           srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) &&
       ok;
  Variable ksource1, ksource2;
  if (ok && ConvertArgument(srcArg1, ksource1) &&
      ConvertArgument(srcArg2, ksource2)) {

    if (TypeInfo(TypeInfo::Integer) == ksource1.VarType &&
        TypeInfo(TypeInfo::Integer) == ksource2.VarType) {
      int dividend = ksource1.GetInt();
      int divisor = ksource2.GetInt();
      if (divisor) {
        SetVariable(destArg, Variable(TypeInfo::Integer, dividend / divisor),
                    false);
      } else {
        char serrorText[1024];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(pStack, "Cannot divide by zero", 2, serrorText,
                      sizeof(serrorText));
        ErrorLogger &logger = rkErrorLogger;
        BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(&logger, CachedErrorMessageImpl<char *>(serrorText), 2);
      }
    } else {
      char serrorText[1024];
      BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(pStack, "Cannot do integer division on non-integers", 2,
                    serrorText, sizeof(serrorText));
      ErrorLogger &logger = rkErrorLogger;
      BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(&logger, CachedErrorMessageImpl<char *>(serrorText), 2);
    }
  }
}
} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleIDivide

// @f4 0x142770b60
namespace ns_BSScript_Internal_CodeTasklet_HandleFDivide {
// src: PC_PDB_2019 0x142770b60

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

class BSBitReader;

template <class Sig>
class BSTThreadScrapFunction {
public:
    struct Impl {
        virtual void f0() = 0;
        virtual void f1() = 0;
        virtual void f2() = 0;
        virtual void f3() = 0;
        virtual void Destroy(bool freeHeap) = 0;
    };
    uint8_t storage[0x18];
    Impl* impl;

    BSTThreadScrapFunction() : impl(0) {}
    ~BSTThreadScrapFunction() {
        if (impl) {
            impl->Destroy(impl != reinterpret_cast<Impl*>(storage));
        }
    }
};

namespace BSScript {

class Stack;

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& out) const = 0;
};

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
    void PostError(char* msg, Severity severity);
private:
    void PostCachedError(const ICachedErrorMessage& msg, Severity severity);
};

void FormatError(Stack* stack, const char* msg, ErrorLogger::Severity severity, char* outBuf, uint32_t bufSize);

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union {
        uint64_t raw;
        RawType rawType;
    } data;

    TypeInfo() {
        data.raw = 0;
        data.rawType = kNone;
    }
    TypeInfo(RawType t) {
        data.raw = 0;
        data.rawType = t;
    }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& rhs) const {
        return data.raw == rhs.data.raw;
    }
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        float f;
        bool b;
        uint64_t u;
    } value;

    Variable() : varType(TypeInfo::kNone) {
        value.u = 0;
    }
    Variable(const TypeInfo& t) : varType(t) {
        value.u = 0;
    }
    ~Variable() {
        Cleanup();
    }

private:
    void Cleanup();
public:

    int32_t GetInt() const {
        return (varType.GetRawType() == TypeInfo::kFloat) ? value.i : 0;
    }
    float GetFloat() const {
        return (varType.GetRawType() == TypeInfo::kFloat) ? value.f : 0.0f;
    }
    void SetFloat(float v) {
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.u = *reinterpret_cast<uint32_t*>(&v);
        }
    }
    void SetInt(int32_t v) {
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.u = static_cast<uint32_t>(v);
        }
    }
};

namespace ByteCode {

class __declspec(align(4)) Argument {
public:
    uint32_t type;
    union {
        int32_t i;
        float f;
        bool b;
        uint32_t raw[2];
    };
    Argument() : type(0), i(0) {
        memset(raw, 0, sizeof(raw));
    }
    ~Argument() {
        if (type == 1 || type == 2 || type == 8) {
            reinterpret_cast<BSFixedString*>(raw)->~BSFixedString();
        }
    }
    static bool ReadBitStream(Argument& arg, BSBitReader& reader, uint32_t majorVer, uint32_t minorVer);
};
} // namespace ByteCode

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    T msg;
    BSFixedString cached;

    CachedErrorMessageImpl(T m) : msg(m) {}
    virtual void GetErrorMsg(BSFixedString&) const {}
};

class CodeTasklet {
public:
    uint8_t unk00[0x10];
    Stack* stack;
    uint8_t unk18[0x08];
    ErrorLogger* errorLogger;
    uint8_t unk28[0x15];
    uint8_t majorVer;
    uint8_t minorVer;

private:
    bool ConvertArgument(const ByteCode::Argument& arg, Variable& out) const;
    bool SetVariable(
        const ByteCode::Argument& dest,
        const Variable& val,
        bool unk = false,
        const BSTThreadScrapFunction<Variable*(Variable&)>& fn1 = BSTThreadScrapFunction<Variable*(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn2 = BSTThreadScrapFunction<void(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn3 = BSTThreadScrapFunction<void(Variable&)>());

    void HandleFDivide(BSBitReader& reader);
};

static __forceinline float abs_f(float x) {
    return _mm_cvtss_f32(_mm_and_ps(_mm_set_ss(x), _mm_castsi128_ps(_mm_set1_epi32(0x7fffffff))));
}

static __forceinline Variable MakeFloatVar(float v) {
    Variable res((TypeInfo(TypeInfo::kFloat)));
    res.SetFloat(v);
    return res;
}

void CodeTasklet::HandleFDivide(BSBitReader& reader)
{
    ByteCode::Argument dest;
    ByteCode::Argument arg1;
    ByteCode::Argument arg2;

    bool ok = true;
    ok = ByteCode::Argument::ReadBitStream(dest, reader, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(arg1, reader, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(arg2, reader, majorVer, minorVer) && ok;

    Variable var1;
    Variable var2;

    if (ok && ConvertArgument(arg1, var1) && ConvertArgument(arg2, var2)) {
        if (TypeInfo(TypeInfo::kFloat) == var1.varType && TypeInfo(TypeInfo::kFloat) == var2.varType) {
            float a = var1.GetFloat();
            float b = var2.GetFloat();
            if (!(abs_f(b) >= 0.0001f)) {
                char buf[1024];
                FormatError(stack, "Cannot divide by zero", ErrorLogger::kError, buf, sizeof(buf));
                errorLogger->PostError(buf, ErrorLogger::kError);
            } else {
                SetVariable(dest, MakeFloatVar(a / b));
            }
        } else {
            char buf[1024];
            FormatError(stack, "Cannot do float division on non-floats", ErrorLogger::kError, buf, sizeof(buf));
            errorLogger->PostError(buf, ErrorLogger::kError);
        }
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleFDivide

// @f4 0x142770f00
namespace ns_BSScript_Internal_CodeTasklet_HandleIMod {
struct BSFixedString;
void BSFixedString_ctor_void(BSFixedString *);
void BSFixedString_dtor(BSFixedString *);

struct BSFixedString {
  const char *entry;
  BSFixedString() { BSFixedString_ctor_void(this); }
  ~BSFixedString() { BSFixedString_dtor(this); }
};

namespace BSScript {
class ICachedErrorMessage;

} // namespace BSScript

void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage *);
void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage *);
namespace BSScript {
class __declspec(novtable) ICachedErrorMessage {
public:
  ICachedErrorMessage() { BSScript_ICachedErrorMessage_ctor(this); }
  virtual ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};

namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
  T message;
  BSFixedString cache;

public:
  explicit CachedErrorMessageImpl(T text) : message(text) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
} // namespace BSScript

class BSBitReader;
namespace BSScript {
class Stack;
class StackFrame;
class ErrorLogger;
namespace ByteCode {
class Argument {
public:
  enum Type {
    None,
    Identifier,
    String,
    Integer,
    Float,
    Boolean,
    Local,
    Member,
    Property
  };
  Type kType;
  __declspec(align(4)) unsigned char cValBuffer[8];
  static bool ReadBitStream(Argument &, BSBitReader &, unsigned, unsigned);
  Argument() : kType(None) {
    memset(cValBuffer, 0, sizeof(cValBuffer));
    ::new (cValBuffer) int(0);
  }
  ~Argument() {
    if (kType == Identifier || kType == String || kType == Property)
      reinterpret_cast<BSFixedString __unaligned *>(cValBuffer)
          ->~BSFixedString();
  }
};
} // namespace ByteCode
class TypeInfo {
public:
  enum RawType { None, Integer = 3 };
  union {
    size_t bits;
    RawType raw;
  } uData;
  TypeInfo(RawType value = None) {
    uData.bits = 0;
    uData.raw = value;
  }
  bool operator==(const TypeInfo &other) const {
    return uData.bits == other.uData.bits;
  }
  RawType GetRawType() const;
};
class Variable {
public:
  TypeInfo VarType;
  size_t uiValue;
  Variable() : uiValue(0) {}
  Variable(const TypeInfo &type, int value) : VarType(type), uiValue(0) {
    if (VarType.GetRawType() == TypeInfo::Integer)
      uiValue = static_cast<unsigned>(value);
  }
  int GetInt() const {
    return VarType.GetRawType() == TypeInfo::Integer ? int(uiValue) : 0;
  }
  ~Variable();
};
} // namespace BSScript
extern void BSScript_Variable_Cleanup(BSScript::Variable *);
inline BSScript::Variable::~Variable() { BSScript_Variable_Cleanup(this); }
template <class Signature> class BSTThreadScrapFunction {
public:
  struct Callable {
    struct Methods {
      void *slots[4];
      void (*destroy)(Callable *, bool);
    } *methods;
  };
  void *storage[3];
  Callable *callable;
  BSTThreadScrapFunction() : callable(0) {}
  ~BSTThreadScrapFunction() {
    if (callable)
      callable->methods->destroy(
          callable, callable != reinterpret_cast<Callable *>(storage));
  }
};

extern void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(BSScript::Stack *, const char *, int, char *,
                          unsigned);
extern void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(BSScript::ErrorLogger *,
                          const BSScript::ICachedErrorMessage &, int);
namespace BSScript {
namespace Internal {
class VirtualMachine;
class CodeTasklet {
  void *queryState[2];
  Stack *pStack;
  VirtualMachine &rkVM;
  ErrorLogger &rkErrorLogger;
  unsigned eResumeReason;
  StackFrame *pTopFrame;
  unsigned uiFrameMemoryPage;
  unsigned char ubJumpBitCount, ubLocalVarBitCount, ubMemberVarBitCount;
  bool ConvertArgument(const ByteCode::Argument &, Variable &) const;
  typedef BSTThreadScrapFunction<Variable *(Variable &)> GetDestVar;
  typedef BSTThreadScrapFunction<void(Variable &)> LockFunc;
  bool SetVariable(const ByteCode::Argument &, const Variable &, bool,
                   const GetDestVar & = GetDestVar(),
                   const LockFunc & = LockFunc(),
                   const LockFunc & = LockFunc());
  void HandleIMod(BSBitReader &);
};

// src: PC_PDB_2019 0x142770f00
void CodeTasklet::HandleIMod(BSBitReader &akArgStream) {
  ByteCode::Argument destArg, srcArg1, srcArg2;
  bool ok = true;
  ok = ByteCode::Argument::ReadBitStream(
           destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) &&
       ok;
  ok = ByteCode::Argument::ReadBitStream(
           srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) &&
       ok;
  ok = ByteCode::Argument::ReadBitStream(
           srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) &&
       ok;
  Variable ksource1, ksource2;
  if (ok && ConvertArgument(srcArg1, ksource1) &&
      ConvertArgument(srcArg2, ksource2)) {

    if (TypeInfo(TypeInfo::Integer) == ksource1.VarType &&
        TypeInfo(TypeInfo::Integer) == ksource2.VarType) {
      int dividend = ksource1.GetInt();
      int divisor = ksource2.GetInt();
      if (divisor) {
        SetVariable(destArg, Variable(TypeInfo::Integer, dividend % divisor),
                    false);
      } else {
        char serrorText[1024];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(pStack, "Cannot divide by zero", 2, serrorText,
                      sizeof(serrorText));
        ErrorLogger &logger = rkErrorLogger;
        BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(&logger, CachedErrorMessageImpl<char *>(serrorText), 2);
      }
    } else {
      char serrorText[1024];
      BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(pStack, "Cannot do integer division on non-integers", 2,
                    serrorText, sizeof(serrorText));
      ErrorLogger &logger = rkErrorLogger;
      BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(&logger, CachedErrorMessageImpl<char *>(serrorText), 2);
    }
  }
}
} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleIMod

// @f4 0x142779240
namespace ns_BSScript_Internal_CodeTasklet_GetVarForArgument {
class BSFixedString {
public:
  const char *entry;
  BSFixedString();
  ~BSFixedString();
};
namespace BSScript {
class ICachedErrorMessage;

} // namespace BSScript

namespace BSScript {
class __declspec(novtable) ICachedErrorMessage {
public:
  ICachedErrorMessage();
  virtual ~ICachedErrorMessage();
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};

namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
  T message;
  BSFixedString cache;

public:
  explicit CachedErrorMessageImpl(T text) : message(text) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
} // namespace BSScript

namespace BSScript {
class Variable {
public:
  size_t type, value;
};
class Object {
public:
  char objectData[48];
  Variable variables[1];
};
class ErrorLogger;
class Stack;
class StackFrame {
public:
  Stack *pStack;
  char frameState[32];
  Variable self;
};
namespace ByteCode {
class Argument {
public:
  enum Type { Identifier = 1, Local = 6, Member = 7 };
  Type kType;
};
} // namespace ByteCode
namespace Internal {
class CodeTasklet {
public:
  char queryState[16];
  Stack *pStack;
  void *rkVM;
  ErrorLogger &rkErrorLogger;
  unsigned eResumeReason;
  StackFrame *pTopFrame;
  unsigned uiFrameMemoryPage;
  bool GetVarForArgument(const ByteCode::Argument &akArg, bool &arbIsSelfVar,
                         bool &arbIsStateVar, Variable *&arpVariable) const;
};
} // namespace Internal
} // namespace BSScript
extern void BSScript_ByteCode_Argument_GetLocalVarIndex(const void *self, unsigned int &auiIndex);
extern void *BSScript_Stack_GetStackFrameVariable(void *self, void *apFrame, unsigned int auiIndex,
                           unsigned int auiPageHint);
extern void BSScript_ByteCode_Argument_GetMemberVarIndex(const void *self, unsigned int &auiIndex);
extern bool BSScript_TypeTraits_TypeMatches(void *akVar, void *arVM);
extern bool BSScript_Variable_IsNone(void *self);
extern void *BSScript_Variable_AsObjectReference(void *self);
extern void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void *apStack, char const *asText, int aeSeverity,
                          char *apOut, unsigned int auiStringSize);
extern void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(void *self,
                          const BSScript::ICachedErrorMessage &aErrorFunctor,
                          int aeSeverity);
extern void BSScript_ByteCode_Argument_GetVarName(const void *self, class BSFixedString &arsVar);
extern char const *BSFixedString_QString(BSFixedString const *self);
extern int BSsprintf_char_u_int64_char(char *apDest, unsigned __int64 auiSize,
                         char const *apFormat, ...);

namespace BSScript {
namespace Internal {
// src: PC_PDB_2019 0x142779240
bool CodeTasklet::GetVarForArgument(const ByteCode::Argument &akArg,
                                    bool &arbIsSelfVar, bool &arbIsStateVar,
                                    Variable *&arpVariable) const {
  bool success = false;
  arbIsSelfVar = false;
  arbIsStateVar = false;
  if (akArg.kType == ByteCode::Argument::Local) {
    unsigned uivarIndex = 0;
    BSScript_ByteCode_Argument_GetLocalVarIndex(&akArg, uivarIndex);
    arpVariable = static_cast<Variable *>(BSScript_Stack_GetStackFrameVariable(
        pTopFrame->pStack, pTopFrame, uivarIndex, uiFrameMemoryPage));
    success = true;
  } else if (akArg.kType == ByteCode::Argument::Member) {
    unsigned uivarIndex = 0;
    BSScript_ByteCode_Argument_GetMemberVarIndex(&akArg, uivarIndex);
    switch (uivarIndex) {
    case 0:
      arpVariable = &pTopFrame->self;
      arbIsSelfVar = true;
      success = true;
      break;
    case 1:
      if (*static_cast<Object **>(BSScript_Variable_AsObjectReference(&pTopFrame->self))) {
        arpVariable = 0;
        arbIsStateVar = true;
        success = true;
      } else {
        char serrorText[1024];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(pStack, "Static functions cannot set state", 2,
                      serrorText, sizeof serrorText);
        ErrorLogger &logger = rkErrorLogger;
        CachedErrorMessageImpl<char *> msg(serrorText);
        BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(&logger, msg, 2);
      }
      break;
    default:
      Variable &self = pTopFrame->self;
      if (BSScript_TypeTraits_TypeMatches(&self, rkVM) && !BSScript_Variable_IsNone(&self)) {
        Object *obj = *static_cast<Object **>(BSScript_Variable_AsObjectReference(&self));
        arpVariable = &obj->variables[uivarIndex - 2];
        success = true;
      } else {
        char serrorText[1024];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(pStack, "Static functions cannot set member variables", 2,
                      serrorText, sizeof serrorText);
        ErrorLogger &logger = rkErrorLogger;
        CachedErrorMessageImpl<char *> msg(serrorText);
        BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(&logger, msg, 2);
      }
      break;
    }
  } else if (akArg.kType == ByteCode::Argument::Identifier) {
    BSFixedString svarName;
    BSScript_ByteCode_Argument_GetVarName(&akArg, svarName);
    char serror[1024], serrorText[1024];
    BSsprintf_char_u_int64_char(serror, sizeof serror,
                  "Attempting to manipulate variable \"%s\" was not "
                  "successfully looked up",
                  BSFixedString_QString(&svarName));
    BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(pStack, serror, 2, serrorText, sizeof serrorText);
    ErrorLogger &logger = rkErrorLogger;
    CachedErrorMessageImpl<char *> msg(serrorText);
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(&logger, msg, 2);
  }
  return success;
}
} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_GetVarForArgument

// @f4 0x142779830
namespace ns_BSScript_Internal_CodeTasklet_GetStructVariable {
// BSScript::Internal::CodeTasklet::GetStructVariable: clears the out pointer, then, when the variable holds a
// struct that has a member named asVarName, points arpVariable at that member's Variable inside the struct and
// returns true. A variable that is not a struct, an unknown member name or a none struct posts an error (kError).
// No exception frame in the game: builds without /EHsc.
// Q14: CachedErrorMessageImpl<lambda_...>'s vtables cannot bind by name (VC2012 lambda hashes depend on the source
// path), so a novtable stand-in installs extern BSScript_Internal_CachedErrorMessageImpl_lambda_db105bbc_vftable / BSScript_Internal_CachedErrorMessageImpl_lambda_df72233b_vftable / BSScript_Internal_CachedErrorMessageImpl_lambda_55b0c554_vftable as the vptr
// (user OK 2026-12-03).

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

class BSIntrusiveRefCounted {
public:
    unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) {
        if (arOther.pPtr)
            arOther.pPtr->IncRef();
    }
    ~BSTSmartPointer() {
        T* pObject = pPtr;
        if (pObject && pObject->DecRef() == 0)
            delete pObject;
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

private:
    T* pPtr;
};

namespace BSScript {
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class __declspec(novtable) CachedErrorMessageVtable : public ICachedErrorMessage {
protected:
    // Q14: stand-in vptr store for the lambda-named vtable (see file header)
    CachedErrorMessageVtable() { *reinterpret_cast<const void* const**>(this) = T::Vtable(); }
};

template <class T>
class __declspec(novtable) CachedErrorMessageImpl : public CachedErrorMessageVtable<T> {
public:
    CachedErrorMessageImpl(const T& arFunctor) : rFunctor(arFunctor) {}
    virtual void GetErrorMessage(BSFixedString& arMessage) const;

    const T& rFunctor;                     // 08
    mutable BSFixedString sCachedMessage;  // 10
};
}

class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning, kError, kFatal };

    template <class T>
    void PostError(const T& arFunctor, Severity aeSeverity) {
        PostCachedError(Internal::CachedErrorMessageImpl<T>(arFunctor), aeSeverity);
    }

private:
    void PostCachedError(const ICachedErrorMessage& arError, Severity aeSeverity);
};

class StructTypeInfo {
public:
    unsigned int GetVariableIndex(const BSFixedString& asVarName) const;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject,
        kString,
        kInt,
        kFloat,
        kBool,
        kVar,
        kStruct
    };
    RawType GetRawType() const;
    StructTypeInfo* GetStructTypeInfo() const;

    unsigned __int64 uiData;
};

class Struct;

class Variable {
public:
    const BSTSmartPointer<Struct>& AsStructReference() const;

    TypeInfo VarType;           // 00
    unsigned __int64 uiValue;   // 08
};

class Struct : public BSIntrusiveRefCounted {
public:
    ~Struct();
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    BSSpinLock StructLock;                          // 04
    void* spType;                                   // 10
    bool bConstructed;                              // 18
    bool bValid;                                    // 19
    Variable Variables[1];                          // 20
};

class Stack;
class StackFrame;

namespace Internal {
class VirtualMachine;

class CodeTasklet {
public:
    virtual ~CodeTasklet();
private:
    bool GetStructVariable(Variable& arStructVar, const BSFixedString& asVarName, Variable*& arpVariable) const;

    unsigned int uiRefCount;               // 08
    Stack* pStack;                         // 10
    VirtualMachine& rkVM;                  // 18
    ErrorLogger& rkErrorLogger;            // 20
    unsigned int eResumeReason;            // 28
    StackFrame* pTopFrame;                 // 30
    unsigned int uiFrameMemoryPage;        // 38
    unsigned char ubJumpBitCount;          // 3c
    unsigned char ubLocalVarBitCount;      // 3d
    unsigned char ubMemberVarBitCount;     // 3e
    unsigned int uiInstructionDataBitCount;   // 40
    const void* pInstructionDataStart;     // 48
};
}
}

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_db105bbc_vftable[];   // vtable of CachedErrorMessageImpl<lambda_db105bbcf6b344a998e2a712c4aaf918>
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_df72233b_vftable[];   // vtable of CachedErrorMessageImpl<lambda_df72233bb555817fc5d61a5aef375967>
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_55b0c554_vftable[];   // vtable of CachedErrorMessageImpl<lambda_55b0c554b1350278029c169d86615681>

namespace BSScript {
namespace Internal {
// the none-struct lambda's closure: [this]
struct GetStructVariableNoneClosure {
    GetStructVariableNoneClosure(const CodeTasklet* apThis) : pThis(apThis) {}
    static const void* const* Vtable() { return BSScript_Internal_CachedErrorMessageImpl_lambda_db105bbc_vftable; }

    const CodeTasklet* pThis;
};

// the unknown-member lambda's closure: [&pstructTypeInfo, &asVarName, this]
struct GetStructVariableNameClosure {
    GetStructVariableNameClosure(StructTypeInfo*& arpstructTypeInfo, const BSFixedString& arVarName, const CodeTasklet* apThis)
        : pstructTypeInfo(arpstructTypeInfo), asVarName(arVarName), pThis(apThis) {}
    static const void* const* Vtable() { return BSScript_Internal_CachedErrorMessageImpl_lambda_df72233b_vftable; }

    StructTypeInfo*& pstructTypeInfo;
    const BSFixedString& asVarName;
    const CodeTasklet* pThis;
};

// the not-a-struct lambda's closure: [this]
struct GetStructVariableTypeClosure {
    GetStructVariableTypeClosure(const CodeTasklet* apThis) : pThis(apThis) {}
    static const void* const* Vtable() { return BSScript_Internal_CachedErrorMessageImpl_lambda_55b0c554_vftable; }

    const CodeTasklet* pThis;
};

// src: PC_PDB_2019 0x142779830
bool CodeTasklet::GetStructVariable(Variable& arStructVar, const BSFixedString& asVarName, Variable*& arpVariable) const {
    bool bResult = false;
    arpVariable = 0;
    if (arStructVar.VarType.GetRawType() == TypeInfo::kStruct) {
        StructTypeInfo* pstructTypeInfo = arStructVar.VarType.GetStructTypeInfo();
        unsigned int uiIndex = pstructTypeInfo->GetVariableIndex(asVarName);
        if (uiIndex != static_cast<unsigned int>(-1)) {
            BSTSmartPointer<Struct> spStruct(arStructVar.AsStructReference());
            if (spStruct) {
                arpVariable = &spStruct->Variables[uiIndex];
                bResult = true;
            } else {
                rkErrorLogger.PostError(GetStructVariableNoneClosure(this), ErrorLogger::kError);
            }
        } else {
            rkErrorLogger.PostError(GetStructVariableNameClosure(pstructTypeInfo, asVarName, this), ErrorLogger::kError);
        }
    } else {
        rkErrorLogger.PostError(GetStructVariableTypeClosure(this), ErrorLogger::kError);
    }
    return bResult;
}
}
}
}   // namespace ns_BSScript_Internal_CodeTasklet_GetStructVariable

// @f4 0x142779a30
namespace ns_BSScript_Internal_CodeTasklet_IsTrue {
// src: PC_PDB_2019 0x142779a30

class BSFixedString {
public:
    static const BSFixedString& QEmptyString();
    const char* data;
    bool operator!=(const BSFixedString& rhs) const { return data != rhs.data; }
};

class MemoryManager {
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* ptr, bool aligned);
protected:
    static void UpdateInitState(char* state, uint32_t* flag);
};

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

struct MemoryManagerHelper : public MemoryManager {
    static __forceinline void Free(void* p) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(p, false);
    }
};

struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript {

class Object;
class Struct;

class Array {
public:
    volatile long refCount;
    uint8_t unk04[0x0c];
    BSSpinLock elementsLock;
    void* elements;
    uint64_t unk20;
    uint32_t size;

    ~Array();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            this->~Array();
            MemoryManagerHelper::Free(this);
        }
    }
};

} // namespace BSScript

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer(const BSTSmartPointer& rhs) : ptr(rhs.ptr) {
        if (ptr) {
            ptr->IncRef();
        }
    }
    ~BSTSmartPointer() {
        if (ptr) {
            ptr->DecRef();
        }
    }
};

namespace BSScript {

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kStruct = 7
    };

    union {
        uint64_t raw;
        RawType rawType;
    } data;

    RawType GetRawType() const;
    bool IsArray() const {
        uint32_t t = static_cast<uint32_t>(data.rawType);
        return (t >= 11 && t <= 17) || (t >= 18 && (t & 1) != 0);
    }
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        float f;
        bool b;
        uint64_t u;
    } value;

    ~Variable() { Cleanup(); }

    const BSTSmartPointer<Object>& AsObjectReference() const;
    const BSTSmartPointer<Struct>& AsStructReference() const;
    const BSFixedString& AsStringReference() const;
    const BSTSmartPointer<Array>& AsArrayReference() const;
    Variable AsVar() const;

    __forceinline int32_t GetInt() const { return (varType.GetRawType() == TypeInfo::kInt) ? value.i : 0; }
    __forceinline float GetFloat() const { return (varType.GetRawType() == TypeInfo::kFloat) ? value.f : 0.0f; }
    __forceinline bool GetBool() const { return (varType.GetRawType() == TypeInfo::kBool) ? (value.u != 0) : false; }

private:
    void Cleanup();
};

namespace Internal {

static __forceinline float abs_f(float x) {
    return (x >= 0.0f) ? x : -x;
}

class CodeTasklet {
private:
    bool IsTrue(const Variable& var) const;
};

bool CodeTasklet::IsTrue(const Variable& var) const
{
    bool result = false;
    if (var.varType.IsArray()) {
        BSTSmartPointer<Array> arr(var.AsArrayReference());
        result = (arr.ptr != 0);
        if (result) {
            arr.ptr->elementsLock.Lock();
            result = (arr.ptr->size > 0);
            arr.ptr->elementsLock.Unlock();
        }
    } else {
    switch (var.varType.GetRawType()) {
    case TypeInfo::kObject:
        result = (var.AsObjectReference().ptr != 0);
        break;
    case TypeInfo::kStruct:
        result = (var.AsStructReference().ptr != 0);
        break;
    case TypeInfo::kString: {
        const BSFixedString& str = var.AsStringReference();
        result = (str != BSFixedString::QEmptyString());
        break;
    }
    case TypeInfo::kInt:
        result = (var.GetInt() != 0);
        break;
    case TypeInfo::kFloat: {
        float f = var.GetFloat();
        result = (abs_f(f) >= 0.0001f);
        break;
    }
    case TypeInfo::kBool:
        result = var.GetBool();
        break;
    case TypeInfo::kVar: {
        Variable inner = var.AsVar();
        result = IsTrue(inner);
        break;
    }
    default:
        break;
    }
    }
    return result;
}

} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_IsTrue
