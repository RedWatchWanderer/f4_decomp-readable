// Functions of bsscript/BSScriptStack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <stdlib.h>

// @f4 0x142701ff0
namespace ns_BSScript_StackFrame_PreSave {
class BSFixedString {
  const char *data;
};

namespace BSScript {
class Variable {
public:
  void PreSave(class IVMSaveLoadInterface &) const;
  unsigned long long data[2];
};
class IVirtualMachine;
class StackFrame;
class Stack;

namespace Internal {
class WritableStringTable {
public:
  void AddToStringTable(const BSFixedString &);
};
} // namespace Internal

namespace UnlinkedTypes {
class Function {
public:
  Function();
  ~Function();
  void AddToStringTable(Internal::WritableStringTable &) const;
  char data[0xf0];
};
} // namespace UnlinkedTypes

class IVMSaveLoadInterface {
public:
  virtual void s0() = 0;
  virtual void s1() = 0;
  virtual void s2() = 0;
  virtual void s3() = 0;
  virtual void s4() = 0;
  virtual void s5() = 0;
  virtual void s6() = 0;
  virtual void s7() = 0;
  virtual void s8() = 0;
  virtual void s9() = 0;
  virtual void s10() = 0;
  virtual void s11() = 0;
  virtual void s12() = 0;
  virtual void s13() = 0;
  virtual void s14() = 0;
  virtual void s15() = 0;
  virtual void s16() = 0;
  virtual void s17() = 0;
  virtual void s18() = 0;
  virtual void s19() = 0;
  virtual Internal::WritableStringTable &GetWritableStringTable() = 0;
};

class IFunction {
public:
  virtual ~IFunction() = 0;
  virtual const BSFixedString &GetName() const = 0;
  virtual const BSFixedString &GetObjectTypeName() const = 0;
  virtual const BSFixedString &GetStateName() const = 0;
  virtual void v4() = 0;
  virtual void v5() = 0;
  virtual void v6() = 0;
  virtual void v7() = 0;
  virtual void v8() = 0;
  virtual bool GetIsStatic() const = 0;
};

class ObjectTypeInfo {
public:
  void *pad0;
  void *pad1;
  BSFixedString name;
};

template <class T> struct BSTSmartPointer {
  T *ptr;
  T *operator->() const { return ptr; }
};

class MemoryPage {
public:
  unsigned size;
  char data[1];
};

struct MemoryPageData {
  MemoryPage *page;
  unsigned availableMemoryInBytes;
};

class StackFrame {
public:
  Stack &rkParent;
  StackFrame *pPreviousFrame;
  BSTSmartPointer<IFunction> pOwningFunction;
  BSTSmartPointer<ObjectTypeInfo> pOwningObjectType;
  unsigned uiIP;
  Variable kSelf;
  unsigned uiSize;
  bool bInstructionsValid;

  void PreSave(IVMSaveLoadInterface &, const IVirtualMachine &) const;
};

class Stack {
public:
  void *refs;
  void *policy;
  void *profilePolicy;
  unsigned capacity : 31;
  unsigned local : 1;
  unsigned pad;
  union {
    MemoryPageData *heap;
    MemoryPageData local[3];
  } data;
  unsigned size;
  unsigned frames;
  StackFrame *top;

  __forceinline MemoryPageData *pages() { return local ? data.local : data.heap; }
  static __forceinline bool Contains(const MemoryPage *p, const StackFrame *f) {
    return (const char *)f >= p->data && (const char *)f < p->data + p->size;
  }
  __forceinline unsigned GetPageForFrame(const StackFrame *frame) {
    unsigned i = 0;
    bool found = false;
    while (i < size && !found) {
      found = Contains(pages()[i].page, frame);
      if (!found)
        ++i;
    }
    return i;
  }
  __forceinline Variable &GetStackFrameVariable(const StackFrame *frame, unsigned index,
                                  unsigned pageHint) {
    unsigned page = pageHint;
    if (!(page < size && Contains(pages()[page].page, frame)))
      page = GetPageForFrame(frame);
    unsigned offset = (unsigned)(size_t)frame - (unsigned)(size_t)pages()[page].page - 4 + sizeof(StackFrame) + index * sizeof(Variable);
    while (offset + sizeof(Variable) > pages()[page].page->size) {
      unsigned sz = pages()[page].page->size;
      offset += pages()[page].availableMemoryInBytes - sz;
      ++page;
    }
    return *(Variable *)(pages()[page].page->data + offset);
  }
};
} // namespace BSScript

extern bool BSScript_BuildUnlinkedFunction(const void *apLinkedFunction, const void *apObjType,
                          const BSScript::IVirtualMachine &akVM,
                          BSScript::UnlinkedTypes::Function &arkUnlinkedFunction);

namespace BSScript {
// src: PC_PDB_2019 0x142701ff0
void StackFrame::PreSave(IVMSaveLoadInterface &akSaveLoadInterface,
                         const IVirtualMachine &akVM) const {
  Internal::WritableStringTable &table = akSaveLoadInterface.GetWritableStringTable();
  table.AddToStringTable(pOwningObjectType->name);
  table.AddToStringTable(pOwningFunction->GetObjectTypeName());
  table.AddToStringTable(pOwningFunction->GetName());
  if (!pOwningFunction->GetIsStatic())
    table.AddToStringTable(pOwningFunction->GetStateName());
  UnlinkedTypes::Function kunlinkedFunction;
  if (BSScript_BuildUnlinkedFunction(&pOwningFunction, &pOwningObjectType, akVM, kunlinkedFunction))
    kunlinkedFunction.AddToStringTable(table);
  kSelf.PreSave(akSaveLoadInterface);
  unsigned hint = rkParent.GetPageForFrame(this);
  for (unsigned i = 0; i < uiSize; ++i)
    rkParent.GetStackFrameVariable(this, i, hint).PreSave(akSaveLoadInterface);
}
} // namespace BSScript
}   // namespace ns_BSScript_StackFrame_PreSave

// @f4 0x142704120
namespace ns_BSScript_Stack_ConvertToStackTrace {
class BSFixedString {
  const char *data;

public:
  BSFixedString();
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
};
struct BSTObjectArenaScrapAlloc {
  void *heap;
  void *Allocate(unsigned) const;
};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
  struct Page {
    T entries[N];
    Page *next;
  };
  Page *head, **tailLink, *tail, *freePages;
  T *write, *read;
  unsigned count;
  void reset() {
    tailLink = &head;
    tail = 0;
    write = 0;
    read = 0;
  }
  void releasePage() {
    Page *page = head;
    Page *next = head->next;
    if (page == tail) {
      write = 0;
      read = 0;
      tailLink = &head;
      tail = 0;
    } else
      read = next->entries;
    head->next = freePages;
    freePages = head;
    head = next;
  }
  Page *acquirePage() {
    Page *page = freePages;
    if (page)
      freePages = page->next;
    else
      page = static_cast<Page *>(this->Allocate(sizeof(Page)));
    if (page) {
      page->next = 0;
      *tailLink = page;
      tailLink = &page->next;
      return page;
    }
    return 0;
  }

private:
  void *Reserve();

public:
  void append(const T &line) { new (Reserve()) T(line); }
  void popFront() {
    read->~T();
    if (++read >= head->entries + N)
      releasePage();
    --count;
  }
};

extern __declspec(thread) unsigned etMemContextS_2;
extern const BSFixedString sEmptyStackTraceC_BSScriptStack;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS_2) { etMemContextS_2 = 18; }
  ~MemoryContext() { etMemContextS_2 = previous; }
};
namespace BSScript {
class StackFrame {
public:
  void *owner;
  StackFrame *previous;
};
typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> StackTrace;
class Stack {
  char memoryPages[0x58];
  unsigned uiFrames;
  StackFrame *pTop;
  void TranslateStackFrame(const StackFrame &, BSFixedString &, bool) const;

public:
  void ConvertToStackTrace(StackTrace &) const;
};

// src: PC_PDB_2019 0x142704120
void Stack::ConvertToStackTrace(StackTrace &arkStackTrace) const {
  MemoryContext context;

  while (arkStackTrace.count)
    arkStackTrace.popFront();
  while (arkStackTrace.head)
    arkStackTrace.releasePage();
  arkStackTrace.reset();
  if (!uiFrames) {
    arkStackTrace.append(sEmptyStackTraceC_BSScriptStack);
  } else {
    StackFrame *frame = pTop;
    BSFixedString scurrentLine;
    for (; frame; frame = frame->previous) {
      TranslateStackFrame(*frame, scurrentLine, true);
      if (!arkStackTrace.tail ||
          arkStackTrace.write == arkStackTrace.tail->entries + 32) {
        StackTrace::Page *page = arkStackTrace.acquirePage();
        arkStackTrace.tail = page;
        arkStackTrace.write = page ? page->entries : 0;
        if (!arkStackTrace.read)
          arkStackTrace.read = arkStackTrace.write;
      }
      ++arkStackTrace.count;
      new (arkStackTrace.write++) BSFixedString(scurrentLine);
    }
  }
}
} // namespace BSScript
}   // namespace ns_BSScript_Stack_ConvertToStackTrace

// @f4 0x142704440
namespace ns_BSScript_Stack_PreSave {
struct RefObj
{
    virtual ~RefObj() {}
    volatile long refCount;   // 0x8
    uint32_t pad;
    uint8_t data[1];          // 0x10
};

struct Ref
{
    RefObj* ptr;
    Ref(RefObj* r) : ptr(0) { if (r) { ptr = r; _InterlockedIncrement(&ptr->refCount); } }
    ~Ref() throw() { if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) delete ptr; }
};

struct Inner
{
    uint64_t pad;
    RefObj* ref;              // 0x8
};

struct Visitor
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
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
    virtual void* Get();      // 0xa0
};

struct Node
{
    uint64_t pad;
    Node* next;               // 0x8
};

struct Owner
{
    uint8_t pad0[0x60];
    Node* head;               // 0x60
    uint8_t pad1[8];
    uint8_t lock[0x28];       // 0x70
    Inner* inner;             // 0x98
};

void BSScript_Variable_PreSave(void* a);
void BSScript_Internal_WritableStringTable_AddToStringTable(void* a, void* b);
void BSScript_StackFrame_PreSave(Node* n, Visitor* v, void* c);

void BSScript_Stack_PreSave(Owner* self, Visitor* v, void* c)
{
    BSScript_Variable_PreSave(self->lock);
    if (self->inner)
    {
        Ref p(self->inner->ref);
        BSScript_Internal_WritableStringTable_AddToStringTable(v->Get(), p.ptr->data);
    }
    for (Node* n = self->head; n; n = n->next)
        BSScript_StackFrame_PreSave(n, v, c);
}
}   // namespace ns_BSScript_Stack_PreSave

// @f4 0x142704a50
namespace ns_BSScript_Stack_SaveEmptyStack {
struct BSStorage {
  virtual ~BSStorage();
  virtual size_t getSize() const = 0;
  virtual size_t getPosition() const = 0;
  virtual int seek(size_t, int) const = 0;
  virtual int read(size_t, unsigned char *) const = 0;
  virtual int write(size_t, const unsigned char *) = 0;
  struct Buffer {
    size_t size;
    char *start;
    char *cursor;
  };
  unsigned references;
  unsigned char streamFlags[4];
  Buffer *buffer;
  bool buffered;
  int PrepareStreamBuffer(size_t);
  template <class T> int writeValue(T value) {
    if (!buffered || !buffer)
      return write(sizeof(T), reinterpret_cast<const unsigned char *>(&value));
    int result = PrepareStreamBuffer(sizeof(T));
    if (result)
      return result;
    Buffer &active = *buffer;
    *reinterpret_cast<T *>(active.cursor) = value;
    active.cursor += sizeof(T);
    return 0;
  }
  template <class T> int put(const T &value) { return writeValue(value); }
};
namespace BSScript {
struct Object;
struct IHandleReaderWriter;
struct IVMSaveLoadInterface {
  virtual ~IVMSaveLoadInterface();
  virtual bool SaveGame(BSStorage &, const IHandleReaderWriter &, bool) = 0;
  virtual bool LoadGame(const BSStorage &, const IHandleReaderWriter &, bool &,
                        bool &) = 0;
  virtual void MarkSaveInvalid(BSStorage &) = 0;
  virtual unsigned short GetSaveGameVersion() const = 0;
  virtual void CleanupSave() = 0;
  virtual void CleanupLoad() = 0;
  virtual void DropAllRunningData() = 0;
  virtual unsigned __int64 GetSaveHandleForObject(const Object *) const = 0;
};
struct Variable {
  union {
    unsigned __int64 raw;
    unsigned builtin;
  } type;
  unsigned __int64 data;
  Variable() {
    type.raw = 0;
    type.builtin = 0;
    data = 0;
  }
  bool WriteVariable(BSStorage &, IVMSaveLoadInterface &) const;
};
struct IStackCallbackFunctor {
  virtual ~IStackCallbackFunctor();
  long references;
};
struct CallbackPtr {
  IStackCallbackFunctor *value;
  CallbackPtr() : value(0) {}
  ~CallbackPtr() {
    IStackCallbackFunctor *object = value;
    if (object) {
      long count = _InterlockedExchangeAdd(&object->references, -1) - 1;
      if (!count)
        delete object;
    }
  }
};
struct IStackCallbackSaveInterface {
  virtual ~IStackCallbackSaveInterface();
  virtual bool SaveStackCallback(BSStorage &, const CallbackPtr &) const = 0;
};
} // namespace BSScript
extern unsigned BSScript_Variable_QNoneValue_local_static_guard;
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern void atexit_BSScript_Variable_QNoneValue_noneVar();
extern int atexit_atonexit(void (*)());
inline const BSScript::Variable &emptyValue() {
  if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
    unsigned initialized = BSScript_Variable_QNoneValue_local_static_guard | 1;
    new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable;
    BSScript_Variable_QNoneValue_local_static_guard = initialized;
    atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
  }
  return BSScript_Variable_QNoneValue_noneVar;
}
// src: Stack callback serialization and empty script variable initialization.
bool BSScript_Stack_SaveEmptyStack(BSStorage &stream, BSScript::IVMSaveLoadInterface &handles,
                   const BSScript::IStackCallbackSaveInterface &callbacks) {
  const bool metadataWritten =
      stream.put((unsigned char)0) == 0 && stream.put((unsigned char)0) == 0 &&
      emptyValue().WriteVariable(stream, handles) &&
      stream.put((unsigned char)0) == 0 && stream.put((unsigned char)0) == 0 &&
      callbacks.SaveStackCallback(stream, BSScript::CallbackPtr());
  if (metadataWritten && stream.put(handles.GetSaveHandleForObject(0)) == 0 &&
      stream.put(0u) == 0)
    return true;
  return false;
}
}   // namespace ns_BSScript_Stack_SaveEmptyStack

// @f4 0x142705790
namespace ns_BSScript_Stack_DumpDebugInfo_u_int_BSScript_ErrorLogger_bool {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern const char string_2[];

class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();

private:
    const char* data;
};

void BSFixedString_ctor_void(BSFixedString* string) throw();
void BSFixedString_dtor(BSFixedString* string) throw();

inline BSFixedString::BSFixedString() throw()
{
    BSFixedString_ctor_void(this);
}

inline BSFixedString::~BSFixedString() throw()
{
    BSFixedString_dtor(this);
}

namespace BSScript {

class StackFrame {
public:
    char pad[8];
    StackFrame* pNext;
};

class __declspec(novtable) ICachedErrorMessage {
public:
    ICachedErrorMessage() throw();
    virtual ~ICachedErrorMessage() throw();
    virtual const char* GetMessage() const = 0;
};

void BSScript_ICachedErrorMessage_ctor(ICachedErrorMessage* message) throw();
void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage* message) throw();

inline ICachedErrorMessage::ICachedErrorMessage() throw()
{
    BSScript_ICachedErrorMessage_ctor(this);
}

inline ICachedErrorMessage::~ICachedErrorMessage() throw()
{
    BSScript_ICachedErrorMessage_dtor(this);
}

namespace Internal {

template <class Message>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    explicit CachedErrorMessageImpl(Message message) throw() : text(message) {}
    virtual const char* GetMessage() const;

private:
    Message text;
    BSFixedString cachedMessage;
};

}

class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError, kFatal };

private:
    friend class Stack;
    void PostCachedError(const ICachedErrorMessage& message, Severity severity);
};

class Stack {

public:
    void DumpDebugInfo(unsigned int auiFrameOffset, ErrorLogger& arkErrorLogger, bool abVerbose) const;

private:
    void DumpFrameDebugInfo(const StackFrame& akFrame, const char* asPrefix, ErrorLogger& arkErrorLogger, bool abVerbose) const;

    char pad[0x60];
    StackFrame* pTop;
    char pad2[0x18];
    unsigned int uiStackID;
};

// src: PC_PDB_2019 0x142705790
void Stack::DumpDebugInfo(unsigned int auiFrameOffset, ErrorLogger& arkErrorLogger, bool abVerbose) const
{
    unsigned int index = 0;
    for (const StackFrame* frame = pTop; frame; frame = frame->pNext) {
        if (index == auiFrameOffset) {
            DumpFrameDebugInfo(*frame, string_2, arkErrorLogger, abVerbose);
            return;
        }
        ++index;
    }
    char sbuffer[1024];
    FormatTextBuffer(sbuffer, sizeof(sbuffer), "\tFrame %u does not exist on stack %u", auiFrameOffset, uiStackID);
    Internal::CachedErrorMessageImpl<char*> message(sbuffer);
    arkErrorLogger.PostCachedError(message, ErrorLogger::kInfo);
}

}
}   // namespace ns_BSScript_Stack_DumpDebugInfo_u_int_BSScript_ErrorLogger_bool

// @f4 0x1427062f0
namespace ns_BSScript_Stack_DumpBaseDebugInfo {
struct Scratch;
// src: symbol map
struct CachedErrorMessage;

void BSFixedString_ctor_void(Scratch* scratch);
void BSFixedString_dtor(Scratch* scratch);
void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(void* items, CachedErrorMessage* message, uint32_t count);

// The message's cached text: a string handle built and released around the report.
struct CachedText
{
    const char* entry;
    CachedText() { BSFixedString_ctor_void((Scratch*)this); }
    ~CachedText() { BSFixedString_dtor((Scratch*)this); }
};

namespace BSScript
{
class ICachedErrorMessage_1427062f0;
}

void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage_1427062f0* message);
void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage_1427062f0* message);

namespace BSScript
{
// src: RTTI BSScript::ICachedErrorMessage
class __declspec(novtable) ICachedErrorMessage_1427062f0
{
public:
    ICachedErrorMessage_1427062f0() { BSScript_ICachedErrorMessage_ctor(this); }
    virtual ~ICachedErrorMessage_1427062f0() { BSScript_ICachedErrorMessage_dtor(this); }
    virtual void unk08(CachedText& text) const = 0;
};

namespace Internal
{
// src: RTTI BSScript::Internal::CachedErrorMessageImpl
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage_1427062f0
{
    T message;
    CachedText cache;

public:
    explicit CachedErrorMessageImpl(T text) : message(text) {}
    virtual void unk08(CachedText& text) const;
};
} // namespace Internal
} // namespace BSScript

struct StackValue
{
    uint64_t type;
    uint64_t value;
};

// Field names follow the labels this function prints.
struct ScriptStack
{
    uint8_t unk00[0x50];
    uint32_t pageCount;              // 0x50
    uint32_t pad54;
    uint32_t frameCount;             // 0x58
    uint8_t unk5C[0x68 - 0x5C];
    uint32_t state;                  // 0x68
    uint32_t freezeState;            // 0x6C
    StackValue returnValue;// 0x70
    uint32_t stackID;                // 0x80
    uint32_t stackType;              // 0x84
    void* unk88;
    void* callback;                  // 0x90
    void* objectToUnbind;            // 0x98
};

int BSsprintf_char_u_int64_char(char* buffer, size_t size, const char* format, ...);
const char* BSScript_StackStateToString(uint32_t state);
void BSScript_Variable_CastToString(const StackValue* value, char* buffer, uint32_t size, bool first, bool second);
extern const char* sNormalC;
extern const char* sPropInitC;
extern const char* sInitEventC;
extern const char* sInvalidC;

static inline void Report(void* logger, const BSScript::ICachedErrorMessage_1427062f0& message)
{
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(logger, (CachedErrorMessage*)&message, 0);
}

// Writes a script stack's summary to the error logger, one line per property.
void BSScript_Stack_DumpBaseDebugInfo(const ScriptStack* stack, void* logger)
{
    using BSScript::Internal::CachedErrorMessageImpl;
    char text[1024];
    BSsprintf_char_u_int64_char(text, sizeof(text), "Dumping stack %u:", stack->stackID);
    Report(logger, CachedErrorMessageImpl<char*>(text));
    BSsprintf_char_u_int64_char(text, sizeof(text), "\tFrame count: %u (Page count: %u)", stack->frameCount, stack->pageCount);
    Report(logger, CachedErrorMessageImpl<char*>(text));

    const char* freeze = "<invalid freeze state>";
    switch (stack->freezeState)
    {
    case 0: freeze = "Unfrozen"; break;
    case 1: freeze = "Freezing"; break;
    case 2: freeze = "Frozen"; break;
    }
    BSsprintf_char_u_int64_char(text, sizeof(text), "\tState: %s (Freeze state: %s)", BSScript_StackStateToString(stack->state), freeze);
    Report(logger, CachedErrorMessageImpl<char*>(text));

    const char* type = sInvalidC;
    switch (stack->stackType)
    {
    case 0: type = sNormalC; break;
    case 1: type = sPropInitC; break;
    case 2: type = sInitEventC; break;
    }
    BSsprintf_char_u_int64_char(text, sizeof(text), "\tType: %s", type);
    Report(logger, CachedErrorMessageImpl<char*>(text));

    char value[1024];
    BSScript_Variable_CastToString(&stack->returnValue, value, sizeof(value), true, false);
    BSsprintf_char_u_int64_char(text, sizeof(text), "\tReturn register: %s", value);
    Report(logger, CachedErrorMessageImpl<char*>(text));
    BSsprintf_char_u_int64_char(text, sizeof(text), "\tHas stack callback: %s", stack->callback ? "Yes" : "No");
    Report(logger, CachedErrorMessageImpl<char*>(text));
    BSsprintf_char_u_int64_char(text, sizeof(text), "\tHas unbind object: %s", stack->objectToUnbind ? "Yes" : "No");
    Report(logger, CachedErrorMessageImpl<char*>(text));
    Report(logger, CachedErrorMessageImpl<const char*>("\tStack trace:"));
}
}   // namespace ns_BSScript_Stack_DumpBaseDebugInfo

// @f4 0x142706700
namespace ns_BSScript_Stack_DumpFrameDebugInfo {
// Papyrus stack: writes one stack frame (function, line and every local variable
// with its value) to a script error log.
// src: reasoned from the error log calls and the frame/page walks

class BSFixedString
{
public:
	~BSFixedString();
	const char* QString() const;

	void* data;
};

// Empty string, built by its own constructor.
class CachedString_BSFixedString_ctor_void : public BSFixedString
{
public:
	CachedString_BSFixedString_ctor_void();
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

namespace BSScript
{
	class ErrorMessageBase_BSScript_ICachedErrorMessage_dtor
	{
	public:
		virtual ~ErrorMessageBase_BSScript_ICachedErrorMessage_dtor();
	};

	class BSScript_ICachedErrorMessage_ctor_ : public ErrorMessageBase_BSScript_ICachedErrorMessage_dtor
	{
	public:
		BSScript_ICachedErrorMessage_ctor_();
	};

	namespace Internal
	{
		template <class T>
		class CachedErrorMessageImpl : public BSScript_ICachedErrorMessage_ctor_
		{
		public:
			CachedErrorMessageImpl(T value) : message(value) {}

			T message;
			CachedString_BSFixedString_ctor_void cached;
		};
	}
}

class ErrorLog
{
public:
	void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(const BSScript::BSScript_ICachedErrorMessage_ctor_& message, int severity);
};

// Script function (native or compiled), reference counted.
class IFunction
{
public:
	virtual ~IFunction();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual void Unk20();
	virtual void Unk28();
	virtual void Unk30();
	virtual void Unk38();
	virtual bool GetIsNative();
	virtual void Unk48();
	virtual bool GetIsStatic();
	virtual void Unk58();
	virtual void Unk60();
	virtual void Unk68();
	virtual void Unk70();
	virtual void Unk78();
	virtual void Unk80();
	virtual bool TranslateIPToLineNumber(uint32_t ip, uint32_t* line);
	virtual bool GetVarNameForStackIndex(uint32_t index, BSFixedString* name);

	uint32_t refCount;
};

struct FunctionCode
{
	uint32_t BSScript_ByteCode_PackedInstructionStream_GetInstructionNumberForOffset(uint32_t ip);
};

class ScriptFunction : public IFunction
{
public:
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	FunctionCode code;
};

template <class T>
class BSTSmartPointer
{
public:
	BSTSmartPointer(T* p) : ptr(0)
	{
		if (p)
		{
			ptr = p;
			_InterlockedIncrement((long*)&p->refCount);
		}
	}
	~BSTSmartPointer()
	{
		if (ptr && _InterlockedDecrement((long*)&ptr->refCount) == 0)
			delete ptr;
	}

	T* ptr;
};

struct Variable
{
	void* type;
	void* value;
};

struct StackFrame
{
	void* unk00;
	void* unk08;
	IFunction* owningFunction;
	void* unk18;
	uint32_t ip;
	uint32_t pad24;
	void* unk28;
	void* unk30;
	uint32_t size;
	uint32_t pad3c;
};

struct StackPage
{
	uint32_t size;
	char data[4];
};

struct PageEntry
{
	StackPage* page;
	uint32_t unk08;
	uint32_t pad0c;
};

void BSScript_Variable_CastToString(const Variable* var, char* out, uint32_t outSize, bool quoteStrings, bool flag);

static bool InPage(const StackPage* p, const StackFrame* frame)
{
	return (const char*)frame >= p->data && (const char*)frame < p->data + p->size;
}

class Stack
{
public:
	void TranslateStackFrame(StackFrame* frame, BSFixedString* name, bool full);
	void DumpFrameDebugInfo(StackFrame* frame, const char* prefix, ErrorLog* log, bool full);

	void* unk00;
	void* unk08;
	void* unk10;
	uint32_t capacity;
	uint32_t pad1c;
	union
	{
		PageEntry* heapPages;
		PageEntry inlinePages[3];
	};
	uint32_t pageCount;
};

extern "C" const char string_46[];
extern "C" const char string_3192[];
extern "C" const char string_3193[];
extern "C" const char string_3194[];
extern "C" const char string_3195[];
extern "C" const char string_3196[];

void Stack::DumpFrameDebugInfo(StackFrame* frame, const char* prefix, ErrorLog* log, bool full)
{
	char buffer[0x400];
	CachedString_BSFixedString_ctor_void name;
	TranslateStackFrame(frame, &name, full);
	FormatTextBuffer(buffer, 0x400, string_46, prefix, name.QString());
	log->BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(BSScript::Internal::CachedErrorMessageImpl<char*>(buffer), 0);

	BSTSmartPointer<IFunction> function(frame->owningFunction);
	if (full)
	{
		uint32_t ip = frame->ip;
		FormatTextBuffer(buffer, 0x400, string_3192, prefix, ip);
		if (!function.ptr->GetIsNative() && !function.ptr->GetIsStatic())
		{
			uint32_t line = static_cast<ScriptFunction*>(function.ptr)->code.BSScript_ByteCode_PackedInstructionStream_GetInstructionNumberForOffset(ip);
			uint32_t len = (uint32_t)strlen(buffer);
			FormatTextBuffer(buffer + len, sizeof(buffer) - len, string_3193, line);
		}
		uint32_t lineNumber = 0;
		if (function.ptr->TranslateIPToLineNumber(ip, &lineNumber))
		{
			uint32_t len = (uint32_t)strlen(buffer);
			FormatTextBuffer(buffer + len, sizeof(buffer) - len, string_3194, lineNumber);
		}
		log->BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(BSScript::Internal::CachedErrorMessageImpl<char*>(buffer), 0);
	}

	uint32_t count = frame->size;
	uint32_t page = 0;
	bool found = false;
	while (page < pageCount && !found)
	{
		StackPage* p = ((capacity >> 31) ? inlinePages : heapPages)[page].page;
		if ((const char*)frame >= p->data && (const char*)frame < p->data + p->size)
			found = true;
		else
		{
			found = false;
			++page;
		}
	}
	CachedString_BSFixedString_ctor_void varName;
	uint32_t i = 0;
	if (count)
	{
		uint32_t varOffset = 0;
		do
		{
			char valueText[0x3d8];
			uint32_t at = page;
			if (!(at < pageCount && InPage(((capacity >> 31) ? inlinePages : heapPages)[at].page, frame)))
			{
				at = 0;
				bool hit = false;
				while (at < pageCount && !hit)
				{
					StackPage* p = ((capacity >> 31) ? inlinePages : heapPages)[at].page;
					if ((const char*)frame >= p->data && (const char*)frame < p->data + p->size)
						hit = true;
					else
					{
						hit = false;
						++at;
					}
				}
			}
			uint32_t offset = (uint32_t)((const char*)frame - ((capacity >> 31) ? inlinePages : heapPages)[at].page->data) + sizeof(StackFrame) + varOffset;
			while (offset + sizeof(Variable) > ((capacity >> 31) ? inlinePages : heapPages)[at].page->size)
			{
				uint32_t used = ((capacity >> 31) ? inlinePages : heapPages)[at].page->size;
				offset += ((capacity >> 31) ? inlinePages : heapPages)[at].unk08 - used;
				++at;
			}
			BSScript_Variable_CastToString((Variable*)(((capacity >> 31) ? inlinePages : heapPages)[at].page->data + offset), valueText, 0x3d8, true, false);
			if (function.ptr && function.ptr->GetVarNameForStackIndex(i, &varName))
			{
				if (!full && strlen(valueText) > 2 && varName.QString()[0] == ':' && varName.QString()[1] == ':')
					continue;
				char shortName[0x1e];
				strncpy_s(shortName, varName.QString(), 0x1d);
				shortName[0x1d] = 0;
				FormatTextBuffer(buffer, 0x400, string_3195, prefix, shortName, valueText);
			}
			else
			{
				FormatTextBuffer(buffer, 0x400, string_3196, prefix, i, valueText);
			}
			log->BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(BSScript::Internal::CachedErrorMessageImpl<char*>(buffer), 0);
		} while (++i, varOffset += sizeof(Variable), i < count);
	}
}
}   // namespace ns_BSScript_Stack_DumpFrameDebugInfo

// @f4 0x1427074b0
namespace ns_BSScript_BuildUnlinkedFunction {
// The engine's interned string handle.  src: modding community
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);

    const char* data;
};

void BSTArrayBase_ctor(BSTArrayBase* base);   // BSTArrayBase constructor
void BSTArrayBase_dtor(BSTArrayBase* base);   // BSTArrayBase destructor

// BSScrapArray<BSFixedString>.
struct NameArray
{
    BSScrapArrayAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x18

    NameArray()
    {
        allocator.heap = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    ~NameArray()
    {
        BSFixedString* items = (BSFixedString*)allocator.data;
        if (items)
        {
            uint32_t count = base.size;
            if (count)
            {
                uint64_t n = count;
                do
                {
                    items->~BSFixedString();
                    ++items;
                } while (--n);
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

// A reference-counted list node with a name.
class Node
{
public:
    virtual ~Node();
    volatile long refCount;            // 0x08
    BSFixedString name;                // 0x10
    Node* next;              // 0x18
};

// Strong pointer to a node.
struct NodePtr
{
    Node* object;

    explicit NodePtr(Node* p) : object(p)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~NodePtr()
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
    NodePtr& operator=(Node* p)
    {
        if (p != object)
        {
            Node* old = object;
            object = p;
            if (p)
                _InterlockedIncrement(&p->refCount);
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
};

void BSScript_ObjectTypeInfo_GetVariableNameArray(Node* node, NameArray* names);

class Source
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual const BSFixedString& GetName();     // 0x10
    virtual void Unk03(); virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07();
    virtual void Unk08();
    virtual bool IsDefault();                   // 0x48
};

class Target
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
    virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19();
    virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24();
    virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28(); virtual void Unk29();
    virtual void Unk30(); virtual void Unk31(); virtual void Unk32(); virtual void Unk33(); virtual void Unk34();
    virtual void Unk35(); virtual void Unk36(); virtual void Unk37(); virtual void Unk38(); virtual void Unk39();
    virtual void Unk40(); virtual void Unk41(); virtual void Unk42(); virtual void Unk43(); virtual void Unk44();
    virtual void Unk45(); virtual void Unk46(); virtual void Unk47(); virtual void Unk48(); virtual void Unk49();
    virtual void* GetHandle();                  // 0x190
};

struct Binder;
struct Result;
void BSScript_UnlinkedTypes_Function_SetFromFunction(Result* result, Binder* binder, NameArray* names, void* handle);

struct Binder
{
    Source* source;          // 0x00

    bool BSScript_BuildUnlinkedFunction(Node** list, Target* target, Result* result_);
};

// Binds target: directly when the source is the default one, otherwise through the list node named like the source.
bool Binder::BSScript_BuildUnlinkedFunction(Node** list, Target* target, Result* result_)
{
    bool result = true;
    if (source->IsDefault())
    {
        BSScript_UnlinkedTypes_Function_SetFromFunction(result_, this, 0, target->GetHandle());
    }
    else
    {
        NodePtr node(*list);
        BSFixedString name(source->GetName());
        for (;;)
        {
            if (!node.object)
            {
                result = false;
                break;
            }
            if (node.object->name.data == name.data)
            {
                NameArray names;
                BSScript_ObjectTypeInfo_GetVariableNameArray(node.object, &names);
                BSScript_UnlinkedTypes_Function_SetFromFunction(result_, this, &names, target->GetHandle());
                break;
            }
            node = node.object->next;
        }
    }
    return result;
}
}   // namespace ns_BSScript_BuildUnlinkedFunction

// @f4 0x1427076c0
namespace ns_lambda_299489c7_operator_call {
namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41ca0, 0x141b41e60, 0x141b41e70, 0x141b41fe0; src: PDB 1.10.155 (its member)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSFixedString& operator<<(const char* apString);
    const char* QString() const;

    BSStringPool::Entry* pData;
};


// src: PDB 1.10.155 (class, the reference count, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct, Acquire and Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) static_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && static_cast<BSIntrusiveRefCounted*>(apPtr)->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, the constructors, the destructor and the members)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther);
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apRhs);

    void SetPtr(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            pPtr = apPtr;
            RefCountPolicy<T>::Acquire(apPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
    }

    T* GetPtr() const { return pPtr; }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (FixedLengthMemoryManagementPol: the member, the constructor, the destructor and Deallocate)
template <class T, int CAPACITY>
class FixedLengthMemoryManagementPol
{
protected:
    FixedLengthMemoryManagementPol() {}
    ~FixedLengthMemoryManagementPol() {}
    void Deallocate(T*& arpString) { arpString = 0; }

public:
    T pMemberString[CAPACITY];
};

// src: PDB 1.10.155 (BSStringT over its memory policy: the members, the constructor, the destructor and QString);
// src: PC_PDB_2019 0x140550b00 (SPrintF)
template <class T, int CAPACITY, template <class, int> class TMemoryPolicy>
class BSStringT : private TMemoryPolicy<T, CAPACITY>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT()
    {
        if (pString)
            TMemoryPolicy<T, CAPACITY>::Deallocate(pString);
    }

    const T* QString() const { return pString ? pString : ""; }
    int SPrintF(const char* apFormat, ...);

    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// src: PDB 1.10.155 (BSStaticStringT and its constructor)
template <unsigned int CAPACITY>
class BSStaticStringT : public BSStringT<char, CAPACITY, FixedLengthMemoryManagementPol>
{
public:
    BSStaticStringT() {}
};

namespace BSScript
{
    class ErrorLogger;
    class Stack;
    class StackFrame;
    class TypeInfo;

    namespace Internal
    {
        class VirtualMachine;
    }

    // src: PDB 1.10.155 (class, base, the destructor, virtual slots 0 to 20 and the size, 0x10)
    class IFunction : public BSIntrusiveRefCounted
    {
    public:
        enum CallResult;
        enum FunctionType;

        virtual ~IFunction();
        virtual const BSFixedString& GetName() const = 0;
        virtual const BSFixedString& GetObjectTypeName() const = 0;
        virtual const BSFixedString& GetStateName() const = 0;
        virtual TypeInfo GetReturnType() const = 0;
        virtual unsigned int GetParamCount() const = 0;
        virtual void GetParam(unsigned int, BSFixedString&, TypeInfo&) const = 0;
        virtual unsigned int GetStackFrameSize() const = 0;
        virtual bool GetIsNative() const = 0;
        virtual bool GetIsStatic() const = 0;
        virtual bool GetIsEmpty() const = 0;
        virtual FunctionType GetFunctionType() const = 0;
        virtual unsigned int GetUserFlags() const = 0;
        virtual const BSFixedString& GetDocString() const = 0;
        virtual void InsertLocals(StackFrame&) const = 0;
        virtual CallResult Call(const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>&, ErrorLogger&, Internal::VirtualMachine&,
                                bool) const = 0;
        virtual const BSFixedString& GetSourceFilename() const = 0;
        virtual bool TranslateIPToLineNumber(unsigned int, unsigned int&) const = 0;
        virtual bool GetVarNameForStackIndex(unsigned int, BSFixedString&) const = 0;
        virtual bool CanBeCalledFromTasklets() const = 0;
        virtual void SetCallableFromTasklets(bool) = 0;
    };

    // src: PDB 1.10.155 (class, base and the size, 0xa8; untouched ranges are gaps named by their offset)
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        uint8_t unknown004[0x4];
        uint8_t unknown008[0x78];
        unsigned int uiStackID;  // 80
        uint8_t unknown084[0x24];
    };

    // src: PDB 1.10.155 (class, members and the size, 0x40; untouched ranges are gaps named by their offset)
    class StackFrame
    {
    public:
        Stack& rkParent;       // 00
        StackFrame* pPreviousFrame;  // 08
        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> pOwningFunction;  // 10
        uint8_t unknown018[0x28];
    };
}

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is BSScript::Stack::DumpVarsPointingAtObjToLog.
// src: PDB 1.10.155 (the lambda type and its captures)
class lambda_299489c7fc39f925edd3aa5540d66d13
{
public:
    const char* apLinePrefix;
    unsigned int& curFrameIndex;
    int& curVarIndex;
    const BSScript::StackFrame*& pcurFrame;
    const BSScript::Stack* __this;

    void operator()(BSFixedString& arPrefix) const;
};

// src: PDB 1.10.155 0x1427076c0
void lambda_299489c7fc39f925edd3aa5540d66d13::operator()(BSFixedString& arPrefix) const
{
    // Q14: the counted copy of the frame's function, kept for the bytes (the PDB lists no such local)
    BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> spFunction;
    spFunction.SetPtr(pcurFrame->pOwningFunction.GetPtr());
    BSFixedString varName;
    if (curVarIndex == -1)
    {
        varName << "self";
    }
    else if (!spFunction->GetVarNameForStackIndex(curVarIndex, varName))
    {
        varName << "<unknown>";
    }

    BSStaticStringT<1024> buffer;
    buffer.SPrintF("%s[Stack %u frame %u] %s.%s.%s().%s", apLinePrefix, __this->uiStackID, curFrameIndex,
                   spFunction->GetObjectTypeName().QString(), spFunction->GetStateName().QString(),
                   spFunction->GetName().QString(), varName.QString());
    arPrefix << buffer.QString();
}
}   // namespace ns_lambda_299489c7_operator_call

// @f4 0x142709140
namespace ns_BSScript_StackFrame_Clear {
extern __declspec(thread) int etMemContextS_2;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS_2) { etMemContextS_2 = aiContext; }
    ~AutoMemContext() { etMemContextS_2 = iOld; }
    int iOld;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;   // 00
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
        {
            __assume(apObject != 0);   // project rules: __assume (drops the redundant null test of delete)
            delete apObject;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            T* pold = pObject;
            pObject = apObject;
            if (apObject)
                RefManager::Acquire(apObject);
            if (pold)
                RefManager::Release(pold);
        }
        return *this;
    }

    T* pObject;
};

// stand-in for BSTSmallArray<T, N> (heap allocator with an in-place buffer; the high capacity bit marks local storage)
template <class T, unsigned int N>
class BSTSmallArray_142709140
{
public:
    T* GetData() { return bLocal ? reinterpret_cast<T*>(kLocal) : pHeap; }
    const T* GetData() const { return bLocal ? reinterpret_cast<const T*>(kLocal) : pHeap; }
    const T& operator[](unsigned int auiIndex) const { return GetData()[auiIndex]; }
    unsigned int size() const { return uiSize; }

    unsigned int uiCapacity : 31;   // 00
    unsigned int bLocal : 1;
    union
    {
        T* pHeap;
        char kLocal[N * sizeof(T)];
    };                              // 08
    unsigned int uiSize;            // 08 + N * sizeof(T)
};

namespace BSScript
{
    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable();

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }

    private:
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };

    class IFunction : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IFunction();
    };

    class ObjectTypeInfo : public BSIntrusiveRefCounted
    {
    public:
        virtual ~ObjectTypeInfo();
    };

    class Stack;

    class StackFrame
    {
    public:
        void Clear();

        Stack& rkParent;                                   // 00
        StackFrame* pPreviousFrame;                        // 08
        BSTSmartPointer<IFunction> pOwningFunction;        // 10
        BSTSmartPointer<ObjectTypeInfo> pOwningObjectType; // 18
        unsigned int uiIP;                                 // 20
        Variable kSelf;                                    // 28
        unsigned int uiSize;                               // 38
        bool bInstructionsValid;                           // 3C
    };

    namespace Internal
    {
        class MemoryPage
        {
        public:
            unsigned int uiPageSize;   // 00
            char cMemory[4];           // 04
        };
    }

    struct StackMemoryPageData
    {
        Internal::MemoryPage* pPage;          // 00
        unsigned int uiAvailableMemoryInBytes; // 08
    };

    class Stack
    {
    public:
        unsigned int GetPageForFrame(const StackFrame* apFrame) const
        {
            unsigned int uiPage = 0;
            bool bFound = false;
            while (uiPage < kStackMemoryPages.size() && !bFound)
            {
                const Internal::MemoryPage* ppage = kStackMemoryPages[uiPage].pPage;
                if (reinterpret_cast<const char*>(apFrame) >= ppage->cMemory && reinterpret_cast<const char*>(apFrame) < ppage->cMemory + ppage->uiPageSize)
                    bFound = true;
                else
                {
                    bFound = false;
                    ++uiPage;
                }
            }
            return uiPage;
        }

        __forceinline void CalculateVariablePosition(const StackFrame* apFrame, unsigned int auiIndex, unsigned int& aruiPage, unsigned int& aruiOffset) const
        {
            const Internal::MemoryPage* ppage;
            if (aruiPage >= kStackMemoryPages.size() || reinterpret_cast<const char*>(apFrame) < (ppage = kStackMemoryPages[aruiPage].pPage)->cMemory || reinterpret_cast<const char*>(apFrame) >= ppage->cMemory + ppage->uiPageSize)
                aruiPage = GetPageForFrame(apFrame);
            aruiOffset = static_cast<unsigned int>(reinterpret_cast<const char*>(apFrame + 1) + auiIndex * sizeof(Variable) - kStackMemoryPages[aruiPage].pPage->cMemory);
            while (aruiOffset + sizeof(Variable) > kStackMemoryPages[aruiPage].pPage->uiPageSize)
            {
                unsigned int uiPageSize = kStackMemoryPages[aruiPage].pPage->uiPageSize;
                aruiOffset += kStackMemoryPages[aruiPage].uiAvailableMemoryInBytes - uiPageSize;
                ++aruiPage;
            }
        }

        __forceinline Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint)
        {
            unsigned int uiOffset = 0;
            CalculateVariablePosition(apFrame, auiIndex, auiPageHint, uiOffset);
            return *reinterpret_cast<Variable*>(kStackMemoryPages[auiPageHint].pPage->cMemory + uiOffset);
        }

        uint8_t pad00[0x18];
        BSTSmallArray_142709140<StackMemoryPageData, 3> kStackMemoryPages;   // 18
    };
}

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

// the inline accessor around the shared `static BSScript::Variable noneVar;`
inline const BSScript::Variable& NoneVar()
{
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        ::new (static_cast<void*>(&BSScript_Variable_QNoneValue_noneVar)) BSScript::Variable;
        atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

// src: PC_PDB_2019 0x142709140
void BSScript::StackFrame::Clear()
{
    AutoMemContext kContext(0x12);
    pOwningFunction = 0;
    pOwningObjectType = 0;
    kSelf = NoneVar();
    unsigned int uiPage = rkParent.GetPageForFrame(this);
    for (unsigned int i = 0; i < uiSize; ++i)
        rkParent.GetStackFrameVariable(this, i, uiPage) = NoneVar();
}
}   // namespace ns_BSScript_StackFrame_Clear
