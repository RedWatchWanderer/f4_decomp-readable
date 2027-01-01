// Functions of shared/formcomponents/BGSMod_Filter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <limits.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "BaseFormComponent.h"
#include "shared/ManagedObject.h"
#include "enums/BGSMod_Filter.h"

// @f4 0x14004ec50  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSMod_Filter_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x14004eca0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSMod_Filter_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x14004ecf0  shared/formcomponents/BGSMod_Filter.cpp:38
namespace ns_BGSMod_Filter_Data_CreateAndLoad {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// A buffer prefixed with its size.
struct Data {
    explicit Data(uint32_t size) : uiLen(size) {}

    uint32_t uiLen;
    char data[4];
};

struct TESFile {
    uint8_t unk00[0x2b8];
    uint32_t m_actualChunkSize;
};

void TESFile_GetChunkData_char(TESFile* source, void* data);

// Allocates a size-prefixed copy buffer for the source and fills it.
Data* BGSMod_Filter_Data_CreateAndLoad(TESFile* apFile) {
    uint32_t uisize = apFile->m_actualChunkSize;
    void* memory = GetMemoryManager().Allocate(static_cast<size_t>(uisize) + 4, 0, false);
    Data* buffer = memory ? new (memory) Data(uisize) : 0;
    TESFile_GetChunkData_char(apFile, buffer->data);
    return buffer;
}
}   // namespace ns_BGSMod_Filter_Data_CreateAndLoad

// @f4 0x14004edf0  shared/formcomponents/BGSMod_Filter.cpp:1208
// Runs the query over the scratch record.  src: reasoned name
extern "C" int BGSMod_Filter_Compiler_2048_Run(void* aRecord, void* aObject);

// The scratch record.  src: reasoned name
struct Scratch
{
    char pBuffer[0x800];
    unsigned int uiLength;  // 0x800
};

// Runs the query when the object is present.
// src: reasoned name
int BGSMod_Filter_Compile(void* apSource)
{
    if (apSource != NULL)
    {
        Scratch scratch;
        scratch.uiLength = 0;
        return BGSMod_Filter_Compiler_2048_Run(&scratch, apSource);
    }
    return 0;
}

// @f4 0x14004ee30  shared/formcomponents/BGSMod_Filter.cpp:1220
extern "C" void BGSMod_Filter_Tester_Run(void* a);

struct EE_S { uint64_t a; uint32_t b; uint32_t c; void* d; };

void BGSMod_Filter_Test(void* arData)
{
    EE_S test;
    test.a = 0;
    test.b = 0;
    test.d = arData;
    BGSMod_Filter_Tester_Run(&test);
}

// @f4 0x14004f010  bscore/bststaticprimitivearray.h:45
namespace ns_BSTStaticPrimitiveArray_char_Create {
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state
void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// A byte buffer prefixed with its length.
struct BSTStaticPrimitiveArray_char {
    BSTStaticPrimitiveArray_char(uint32_t size) : uiLen(size) {}

    uint32_t uiLen;
    uint8_t BufferA[1];
};

// src: reasoned name (allocates a length-prefixed buffer and copies the source bytes into it)
BSTStaticPrimitiveArray_char* CreateSizedBuffer(uint32_t auiSize, const void* apSource)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, auiSize + sizeof(uint32_t), 0, false);
    BSTStaticPrimitiveArray_char* parray = new (memory) BSTStaticPrimitiveArray_char(auiSize);
    if (apSource)
        memcpy_s(parray->BufferA, parray->uiLen, apSource, parray->uiLen);
    return parray;
}
}   // namespace ns_BSTStaticPrimitiveArray_char_Create

// @f4 0x14004f1e0  shared/formcomponents/BGSMod_Filter.cpp:792
// An optional count together with the bound it is measured against. The count is held by
// reference and may be absent, in which case there is nothing to measure.
namespace BGSMod {
namespace Filter {
struct Reader {
    uint32_t* pData;   // +0x00  the counted value, or nothing
    uint32_t uiDataPos;    // +0x08  what the value is measured against
};
}
}

// Whether the held count exceeds the bound. Counts are unsigned, so a count above the bound is
// "over" and one at or below it is not. Without a count there is nothing to exceed the bound,
// so the answer is no rather than a read of a value that is not there.
bool BGSMod_Filter_Reader_HasData(BGSMod::Filter::Reader* self)
{
    return self->pData != 0 ? self->uiDataPos < *self->pData : false;
}

// @f4 0x14004f200  shared/formcomponents/BGSMod_Filter.cpp:800
struct Object
{
	void* pData;
	unsigned int uiDataPos;
};

void BGSMod_Filter_Reader_Init(Object* apThis, void* apData)
{
	apThis->pData = apData;
	apThis->uiDataPos = 0;
}

// @f4 0x14004f210  shared/formcomponents/BGSMod_Filter.cpp:78
struct StackItem {
    __forceinline StackItem() : id(0xff), value(0) {}

    uint32_t id;
    uint32_t pad04;
    uint64_t value;
};

struct ItemStack {
    StackItem BGSMod_Filter_Stack_BGSMod_Filter_Value_4_Pop();

    uint32_t uiCount;
    uint32_t pad04;
    StackItem items[1];
};

// Pops the top item (or an empty one).
StackItem ItemStack::BGSMod_Filter_Stack_BGSMod_Filter_Value_4_Pop() {
    return uiCount ? items[--uiCount] : StackItem();
}

// @f4 0x14004f340  shared/formcomponents/BGSMod_Filter.cpp:1199
namespace ns_BGSMod_Filter_Tester_PopProperty {
// addr: 0x14004f340
// src: reasoned

struct BridgeI {
    virtual void Slot0() = 0;
    virtual uint32_t GetPropertyIndex(const char* pName) = 0;
};

struct BGSMod_Filter_TestInput {
    uint8_t m_pad000[8];
    BridgeI* pBridge;
};

struct BGSMod_Filter_Data {
    uint32_t uiLen;
    char BufferA[1];
};

struct Tester {
    BGSMod_Filter_Data* pData;
    uint32_t uiDataPos;
    uint8_t m_pad00c[4];
    BGSMod_Filter_TestInput* rInput;
    uint32_t PopProperty();
};

uint32_t Tester::PopProperty()
{
    int16_t len = 0;
    if (uiDataPos < pData->uiLen) {
        const char* pLen = pData->BufferA + uiDataPos;
        uiDataPos += 2;
        len = *(const int16_t*)pLen;
    }
    const char* pName = pData->BufferA + uiDataPos;
    uiDataPos += len;
    return rInput->pBridge->GetPropertyIndex(pName);
}
}   // namespace ns_BGSMod_Filter_Tester_PopProperty

// @f4 0x14004f380  shared/formcomponents/BGSMod_Filter.cpp:837
namespace ns_BGSMod_Filter_Reader_PopPropertyI {
namespace BGSMod { namespace Filter {
class Data {
public:
    uint32_t size;

    const char* Bytes() const { return reinterpret_cast<const char*>(this + 1); }
};

class Reader {
protected:
    template <class T>
    T Pop()
    {
        const Data* source = data;
        T value = T();
        if (position < source->size) {
            const char* bytes = source->Bytes() + position;
            position += sizeof(T);
            memcpy(&value, bytes, sizeof(T));
        }
        return value;
    }

    const char* PopBytes(int16_t length)
    {
        const char* bytes = data->Bytes() + position;
        position += length;
        return bytes;
    }

    unsigned int PopPropertyI();

    const Data* data;
    uint32_t position;
};

// src: PC_PDB_2019 0x14004f380
unsigned int Reader::PopPropertyI()
{
    const char* bytes = PopBytes(static_cast<int16_t>(Pop<uint16_t>()));
    return bytes ? *reinterpret_cast<const uint16_t*>(bytes) : static_cast<unsigned int>(-1);
}
} }
}   // namespace ns_BGSMod_Filter_Reader_PopPropertyI

// @f4 0x14004f3c0  shared/formcomponents/BGSMod_Filter.cpp:826
namespace ns_BGSMod_Filter_Reader_PopString {
namespace BGSMod { namespace Filter {
class Data {
public:
    uint32_t size;

    const char* Bytes() const { return reinterpret_cast<const char*>(this + 1); }
};

class Reader {
protected:
    template <class T>
    T Pop()
    {
        const Data* source = data;
        T value = T();
        if (position < source->size) {
            const char* bytes = source->Bytes() + position;
            position += sizeof(T);
            memcpy(&value, bytes, sizeof(T));
        }
        return value;
    }

    const char* PopBytes(int16_t length)
    {
        const char* bytes = data->Bytes() + position;
        position += length;
        return bytes;
    }

    const char* PopString();

    const Data* data;
    uint32_t position;
};

// src: PC_PDB_2019 0x14004f3c0
const char* Reader::PopString()
{
    return PopBytes(static_cast<int16_t>(Pop<uint16_t>()));
}
} }
}   // namespace ns_BGSMod_Filter_Reader_PopString

// @f4 0x14004f400  shared/formcomponents/BGSMod_Filter.cpp:302
struct F4Buffer400 {
    char pBuffer[0x800];
    uint32_t uiLength;
};

void BGSMod_Filter_Compiler_2048_Push_OP(F4Buffer400* self, uint16_t aeValue) {
    if (self->uiLength < 0x800) {
        *(uint16_t*)(self->pBuffer + self->uiLength) = aeValue;
        self->uiLength += 2;
    }
}

// @f4 0x14004f420  shared/formcomponents/BGSMod_Filter.cpp:376
namespace ns_BGSMod_Filter_Compiler_2048_Push_int {
struct BGSMod_Filter_Compiler_2048 {
    char pBuffer[0x800];
    uint32_t uiLength;
};

bool BGSMod_Filter_Compiler_2048_Push_int(BGSMod_Filter_Compiler_2048* self, uint32_t aiValue) {
    bool ok = true;
    if ((uint32_t)(aiValue + 0xffff) > 0x1fffe)
        ok = false;
    if (self->uiLength < 0x800) {
        *(uint16_t*)(self->pBuffer + self->uiLength) = 1;
        self->uiLength += 2;
    }
    if (self->uiLength < 0x800) {
        *(uint16_t*)(self->pBuffer + self->uiLength) = (uint16_t)aiValue;
        self->uiLength += 2;
    }
    return ok;
}
}   // namespace ns_BGSMod_Filter_Compiler_2048_Push_int

// @f4 0x14004f480  shared/formcomponents/BGSMod_Filter.cpp:350
namespace ns_BGSMod_Filter_Compiler_2048_Push_float {
// addr: 0x14004f480
// src: reasoned from disassembly
struct Compiler { char pBuffer[2048]; uint32_t uiLength; };
bool BGSMod_Filter_Compiler_2048_Push_float(Compiler* self, float afValue) {
    afValue *= 100.0f;
    bool bres = true;
    if (afValue > 65535.0f || !(afValue >= -65535.0f)) bres = false;
    if (self->uiLength < 0x800) {
        *(int16_t*)(self->pBuffer + self->uiLength) = 0;
        self->uiLength += 2;
    }
    if (self->uiLength < 0x800) {
        *(int16_t*)(self->pBuffer + self->uiLength) = (int16_t)afValue;
        self->uiLength += 2;
    }
    return bres;
}
}   // namespace ns_BGSMod_Filter_Compiler_2048_Push_float

// @f4 0x14004f4e0  shared/formcomponents/BGSMod_Filter.cpp:312
namespace ns_BGSMod_Filter_Compiler_2048_Push_char {
struct BGSMod_Filter_Compiler_2048
{
    char pBuffer[2048];
    uint32_t uiLength;

    void WriteWord(uint16_t value)
    {
        if (uiLength < sizeof(pBuffer))
        {
            *reinterpret_cast<uint16_t*>(pBuffer + uiLength) = value;
            uiLength += sizeof(value);
        }
    }

    char* Reserve(uint32_t count)
    {
        char* destination = pBuffer + uiLength;
        if (uiLength >= sizeof(pBuffer) || uiLength + count > sizeof(pBuffer))
            return 0;

        uiLength += count;
        return destination;
    }
};

bool BGSMod_Filter_Compiler_2048_Push_char(BGSMod_Filter_Compiler_2048* buffer, const char* apValue)
{
    bool fitsLength = true;
    buffer->WriteWord(2);
    const uint32_t uilen = (static_cast<uint32_t>(strlen(apValue)) + 2) & ~1u;
    if (uilen > UINT16_MAX)
        fitsLength = false;

    buffer->WriteWord(static_cast<uint16_t>(uilen));
    char* destination = buffer->Reserve(uilen);
    if (!destination)
        return false;

    strcpy_s(destination, uilen, apValue);
    return fitsLength;
}
}   // namespace ns_BGSMod_Filter_Compiler_2048_Push_char

// @f4 0x14004f590  shared/formcomponents/BGSMod_Filter.cpp:261

void BGSMod_Filter_Compiler_2048_Push_char(void* target, const char* str);
void BGSMod_Filter_Compiler_2048_Push_int(void* target, int value);
void BGSMod_Filter_Compiler_2048_Push_float(void* target, float value);

bool BGSMod_Filter_Compiler_2048_Push_OP_char(void* target, int aeType, const char* apValue)
{
    bool ok = false;
    switch (aeType)
    {
    case BGSMod::Filter::OP_STRING:
        BGSMod_Filter_Compiler_2048_Push_char(target, apValue);
        ok = true;
        break;
    case BGSMod::Filter::OP_INT:
    {
        int value;
        if (sscanf_s(apValue, "%d", &value) == 1)
        {
            BGSMod_Filter_Compiler_2048_Push_int(target, value);
            ok = true;
        }
        break;
    }
    case BGSMod::Filter::OP_FLOAT:
    {
        float value;
        if (sscanf_s(apValue, "%f", &value) == 1)
        {
            BGSMod_Filter_Compiler_2048_Push_float(target, value);
            ok = true;
        }
        break;
    }
    }
    return ok;
}

// @f4 0x14004fc60  shared/formcomponents/BGSMod_Filter.cpp:1050
namespace ns_BGSMod_Filter_Tester_Run {
class TBO_InstanceData;
template <class T> class BSTStaticPrimitiveArray {
public:
  unsigned uiLen;
  T BufferA[1];
};
namespace BGSMod {
namespace Filter {
enum OP {
  FloatLiteral = 0,
  IntLiteral,
  StringLiteral,
  PropertyName = 4,
  PropertyIndex,
  And = 64,
  Or,
  Not,
  Equal = 128,
  NotEqual,
  Less,
  LessEqual,
  Greater,
  GreaterEqual,
  End = 255
};
union TypeUnion {
  const char *c;
  float f;
  int i;
};
class Value {
public:
  OP eOP;
  TypeUnion uValue;
  Value() : eOP(End) { uValue.c = 0; }
};
} // namespace Filter
namespace Property {
class BridgeI {
public:
  virtual ~BridgeI();
  virtual unsigned GetPropertyIndex(const char *) const;
  bool Compare(unsigned, const TBO_InstanceData *, const Filter::Value *) const;
};
} // namespace Property
namespace Filter {
class Data : public BSTStaticPrimitiveArray<char> {};
struct TestInput {
  const Data *pFilter;
  const Property::BridgeI *pBridge;
  const TBO_InstanceData *pInstanceMin;
  void *pItem;
};
class Reader {
public:
  const Data *pData;
  unsigned uiDataPos;
  bool HasData() const;

protected:
  short PopShort() {
    short result = 0;
    if (uiDataPos < pData->uiLen) {
      const char *p = &pData->BufferA[uiDataPos];
      uiDataPos += 2;
      memcpy(&result, p, sizeof(result));
    }
    return result;
  }
  const char *PopString();
  unsigned PopPropertyI();
};
template <class T, unsigned N> class Stack {
public:
  unsigned uiCount;
  T StackA[N];
  Stack() : uiCount(0) {}
  void Push(const T &v) {
    StackA[uiCount] = v;
    ++uiCount;
  }
  T Pop() { return uiCount ? StackA[--uiCount] : T(); }
};
class Tester : public Reader {
public:
  const TestInput &rInput;
  bool Run();

private:
  unsigned PopProperty();
};
// src: PC_PDB_2019 0x14004fc60
bool Tester::Run() {
  if (!rInput.pFilter || !rInput.pBridge || !rInput.pInstanceMin ||
      !rInput.pItem)
    return false;
  Value items[3];
  Stack<Value, 4> valueStack;
  Stack<bool, 64> resultStack;
  pData = rInput.pFilter;
  uiDataPos = 0;
  bool done = false;
  while (!done && HasData()) {
    Value v;
    v.eOP = static_cast<OP>(PopShort());
    switch (v.eOP) {
    case FloatLiteral:
      v.uValue.f = PopShort() * 0.01f;
      valueStack.Push(v);
      break;
    case IntLiteral:
      v.uValue.i = PopShort();
      valueStack.Push(v);
      break;
    case StringLiteral:
      v.uValue.c = PopString();
      valueStack.Push(v);
      break;
    case PropertyName:
      v.uValue.i = PopProperty();
      v.eOP = PropertyIndex;
      valueStack.Push(v);
    case PropertyIndex:
      v.uValue.i = PopPropertyI();
      valueStack.Push(v);
      break;
    case And: {
      bool rhs = resultStack.Pop();
      resultStack.Push(resultStack.Pop() & rhs);
      break;
    }
    case Or: {
      bool rhs = resultStack.Pop();
      resultStack.Push(resultStack.Pop() | rhs);
      break;
    }
    case Not: {
      bool popped = resultStack.Pop();
      resultStack.StackA[resultStack.uiCount] = !popped;
    }
    advance:
      ++resultStack.uiCount;
      break;
    case ::BGSMod::Filter::OP_WITHIN:
      items[2] = valueStack.Pop();
    case ::BGSMod::Filter::OP_EQ:
    case ::BGSMod::Filter::OP_NE:
    case ::BGSMod::Filter::OP_LT:
    case LessEqual:
    case ::BGSMod::Filter::OP_GT:
    case ::BGSMod::Filter::OP_GE: {
      items[1] = v;
      items[0] = valueStack.Pop();
      Value property = valueStack.Pop();
      unsigned index;
      if (property.eOP == PropertyIndex)
        index = property.uValue.i;
      else {
        const unsigned found = rInput.pBridge->GetPropertyIndex(property.uValue.c);
        if (!(found < ~0u))
          // A failed property lookup joins the invalid-opcode exit.
          goto invalid;
        index = found;
      }
      resultStack.StackA[resultStack.uiCount] =
          rInput.pBridge->Compare(index, rInput.pInstanceMin, items);
      // The comparison rejoins the loop after the same count update as NOT.
      goto advance;
    }
    default:
    invalid:
      resultStack.Push(false);
    case ::BGSMod::Filter::OP_NONE:
      done = true;
      break;
    }
  }
  bool result = resultStack.Pop();
  return result;
}
} // namespace Filter
} // namespace BGSMod
}   // namespace ns_BGSMod_Filter_Tester_Run

// @f4 0x1400501b0  shared/formcomponents/BGSMod_Filter.cpp:445
// src: PC_PDB_2019 0x1400501b0

const char* __fastcall BGSMod_Filter_Compiler_ScanAndType(
    void* unused,
    const char* apString,
    char* apDest,
    int32_t* arType) {
    bool bdone = false;
    bool bquote = false;
    *arType = 0xFF;
    do {
        char c = *apString++;
        switch (*arType) {
        case 0:
            if (c == '\0') {
                apString = nullptr;
                bdone = true;
            } else if (c == ',') {
                c = '\0';
                bdone = true;
            } else if ((uint8_t)(c - '0') > 9) {
                *arType = 0xFF;
                c = '\0';
                bdone = true;
            }
            break;
        case 1:
            if (c == '\0') {
                apString = nullptr;
                bdone = true;
            } else if (c == ',') {
                c = '\0';
                bdone = true;
            } else if (c == '.') {
                *arType = 0;
            } else if ((uint8_t)(c - '0') > 9) {
                *arType = 0xFF;
                c = '\0';
                bdone = true;
            }
            break;
        case 2:
            if (bquote) {
                if (c == '\0') {
                    *arType = 0xFF;
                    bdone = true;
                } else if (c == '"') {
                    bquote = false;
                    c = '\0';
                    bdone = true;
                }
            } else if (c == '\0') {
                apString = nullptr;
                bdone = true;
            }
            break;
        case 0xFF:
            if (c == '\0') {
                apString = nullptr;
                bdone = true;
            } else if (c == ',') {
                c = '\0';
                bdone = true;
            } else if (c == '-') {
                *arType = 1;
            } else if ((uint8_t)(c - '0') <= 9) {
                *arType = 1;
            } else if (c == '"') {
                *arType = 2;
                bquote = true;
                continue;
            } else if ((c == 'T' || c == 't') && _strnicmp(apString, "rue", 3) == 0) {
                c = '1';
                *arType = 1;
                apString += 3;
            } else if ((c == 'F' || c == 'f') && _strnicmp(apString, "alse", 4) == 0) {
                c = '0';
                *arType = 1;
                apString += 4;
            } else {
                *arType = 2;
            }
            break;
        }
        *apDest++ = c;
    } while (!bdone);
    return (*arType == 0xFF) ? nullptr : apString;
}
