// Functions of shared/tesforms/gameplay/Expression in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <stdlib.h>
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "types/ExpressionOperand.h"
#include "enums/EXPRESSION_OPERATORS.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/HandleListHead_HandleList.h"

// @f4 0x1404c4980  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* Expression_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}

// @f4 0x1404c49a0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool Expression_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* arEntry);
};

bool HolderStub::Expression_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* arEntry)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (arEntry->hHandle.pEntry == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = reinterpret_cast<void**>(arEntry);

    return *this->slot == 0;
}

// @f4 0x1404c49e0  shared/tesforms/gameplay/expression.cpp:183
struct IntField
{
    int m_ExpressionError;
};

// Stores a new value in the field this object starts with.
void CExpression_SetError(IntField* self, int errorCode)
{
    self->m_ExpressionError = errorCode;
}

// @f4 0x1404c49f0  shared/tesforms/gameplay/expression.cpp:167
struct Object
{
	volatile unsigned int m_ExpressionError;
	char pad04[0x500];
	volatile unsigned int m_charStack_top;
	char pad508[0x100];
	volatile unsigned int m_operandStack_top;
};


Object* CExpression_ctor(Object* apThis)
{
	apThis->m_charStack_top = 0xffffffff;
	apThis->m_operandStack_top = 0xffffffff;
	apThis->m_ExpressionError = 0;
	return apThis;
}

// @f4 0x1404c4a20  shared/tesforms/gameplay/expression.cpp:175
// Does nothing (an empty override or callback).
void CExpression_dtor()
{
}

// @f4 0x1404c4a30  shared/tesforms/gameplay/expression.cpp:203
namespace ns_CExpression_InfixToPostfix {
enum EXPRESSION_OPERATORS {
  EXP_LEFTPAREN, EXP_RIGHTPAREN, EXP_AND, EXP_OR, EXP_LESSEQUAL, EXP_LESS, EXP_GREATEREQUAL,
  EXP_GREATER, EXP_EQUAL, EXP_NOTEQUAL, EXP_SUBTRACT, EXP_ADD, EXP_MULTIPLY, EXP_DIVIDE, EXP_MODULUS, EXP_UNARYMINUS,
  EXP_COUNT
};

struct ExpressionOperator {
  EXPRESSION_OPERATORS token;
  signed char precedence;
  char spelling[3];
};

extern ExpressionOperator scriptOperators[];


template <class T, unsigned Capacity> struct Stack {
  T items[Capacity];
  int top;
  void clear() { top = -1; }
  bool empty() const { return top == -1; }
  bool full() const { return top + 1 == Capacity; }
  T pop() { return items[top--]; }
  void push(T value) { items[++top] = value; }
};

enum EXPRESSION_ERROR { ERROR_EXPRESSION_NOERROR = 0, ERROR_EXPRESSION_STACKOVERFLOW = 2, ERROR_EXPRESSION_SYNTAX = 5 };

class CExpression {
public:
  char *InfixToPostfix(char *apInfix, unsigned &auiSize);
  EXPRESSION_ERROR m_ExpressionError;
  char m_Infix[512], m_Postfix[512];
  Stack<EXPRESSION_OPERATORS, 64> m_charStack;
  Stack<ExpressionOperand, 32> m_operandStack;
};

extern unsigned int CExpression_GetNextToken(CExpression *self, char **appInput, char *apToken,
                                    EXPRESSION_OPERATORS &aeOperator, bool abEndian,
                                    char **apScriptData);

// src: PC_PDB_2019 0x1404c4a30
char *CExpression::InfixToPostfix(char *apInfix, unsigned &auiSize) {
  m_charStack.clear();
  m_operandStack.clear();
  m_ExpressionError = ERROR_EXPRESSION_NOERROR;
  char *start = m_Infix;
  *start = '(';
  char *input = start + 1;
  memcpy(input, apInfix, auiSize);
  input += auiSize;
  char *ifptr = m_Infix;
  *input++ = ')';
  *input = 0;
  char *pfptr = m_Postfix;
  *pfptr = 0;
  bool bPrevWasValue = false;

  unsigned count;
  do {
    char token[64];
    EXPRESSION_OPERATORS eNewOperator = EXP_COUNT;
    count = CExpression_GetNextToken(this, &ifptr, token, eNewOperator, false, 0);
    EXPRESSION_OPERATORS current;
    if (count) {
      current = eNewOperator;
      if (current < EXP_COUNT) {
        switch (current) {
        case EXP_LEFTPAREN:
          if (m_charStack.full()) {
            m_ExpressionError = ERROR_EXPRESSION_STACKOVERFLOW;
            return 0;
          }
          m_charStack.push(EXP_LEFTPAREN);
          break;
        case EXP_RIGHTPAREN: {
          if (m_charStack.empty()) {
            m_ExpressionError = ERROR_EXPRESSION_SYNTAX;
            return 0;
          }
          EXPRESSION_OPERATORS eOperator = m_charStack.pop();
          while (eOperator != EXP_LEFTPAREN) {
            *pfptr++ = ' ';
            const char *op = scriptOperators[eOperator].spelling;
            size_t iLen = strlen(op);
            memcpy(pfptr, op, iLen);
            pfptr += iLen;
            eOperator = m_charStack.pop();
          }
          break;
        }
        case EXP_SUBTRACT:
          if (!bPrevWasValue)
            current = EXP_UNARYMINUS;
          // Fall through to place the operator on the stack.
        default:
          if (!m_charStack.empty()) {
            const EXPRESSION_OPERATORS incoming = current;
            while (!m_charStack.empty()) {
              EXPRESSION_OPERATORS eOperator = m_charStack.pop();
              if (scriptOperators[eOperator].precedence <
                  scriptOperators[incoming].precedence) {
                m_charStack.push(eOperator);
                break;
              }
              *pfptr++ = ' ';
              const char *op = scriptOperators[eOperator].spelling;
              size_t iLen = strlen(op);
              memcpy(pfptr, op, iLen);
              pfptr += iLen;
            }
          }
          if (m_charStack.full()) {
            m_ExpressionError = ERROR_EXPRESSION_STACKOVERFLOW;
            return 0;
          }
          m_charStack.push(current);
          break;
        }
      } else {
        *pfptr++ = ' ';
        memcpy(pfptr, token, count);
        pfptr += count;
      }
    } else {
      current = eNewOperator;
    }
    if (current == EXP_COUNT)
      bPrevWasValue = true;
    else if (current >= EXP_AND && current <= EXP_UNARYMINUS)
      bPrevWasValue = false;
  } while (count);
  *pfptr = 0;
  if (!m_charStack.empty()) {
    m_ExpressionError = ERROR_EXPRESSION_SYNTAX;
    return 0;
  }
  auiSize = static_cast<unsigned>(pfptr - m_Postfix);
  return m_Postfix;
}
}   // namespace ns_CExpression_InfixToPostfix

// @f4 0x1404c4d40  shared/tesforms/gameplay/expression.cpp:369
namespace ns_CExpression_GetNextToken {
enum EXPRESSION_OPERATORS : int
{
    EXP_LEFTPAREN,
    EXP_RIGHTPAREN,
    EXP_AND,
    EXP_OR,
    EXP_LESSEQUAL,
    EXP_LESS,
    EXP_GREATEREQUAL,
    EXP_GREATER,
    EXP_EQUAL,
    EXP_NOTEQUAL,
    EXP_SUBTRACT,
    EXP_ADD,
    EXP_MULTIPLY,
    EXP_DIVIDE,
    EXP_MODULUS,
    EXP_UNARYMINUS,
    EO_OPERAND,
    EO_COUNT = EO_OPERAND
};

enum EXPRESSION_ERROR : int
{
    EE_NONE = 0,
    EE_STACK_OVERFLOW = 2,
    EE_BAD_OPERATOR = 5
};

struct ExpressionOperator
{
    EXPRESSION_OPERATORS eOperator;
    signed char cPrecedence;
    char pSpelling[3];
};

extern ExpressionOperator scriptOperators[EO_COUNT];


template <class T, unsigned int Capacity>
struct Stack
{
    T Items[Capacity];
    int iTop;
};

class CExpression
{
public:
    unsigned int GetNextToken(char** appInput, char* apToken, EXPRESSION_OPERATORS& aeOperator, bool abEndian, char** apScriptData);

private:
    EXPRESSION_ERROR m_ExpressionError;
    char m_Infix[512];
    char m_Postfix[512];
    Stack<EXPRESSION_OPERATORS, 64> m_charStack;
    Stack<ExpressionOperand, 32> m_operandStack;
};

// src: PC_PDB_2019 0x1404c4d40
unsigned int CExpression::GetNextToken(char** appInput, char* apToken, EXPRESSION_OPERATORS& aeOperator, bool abEndian, char** apScriptData)
{
    char* tmp = *appInput;
    char* tok = apToken;
    bool bOperatorAllowed = true;
    aeOperator = EO_OPERAND;

    while (*tmp && *tmp < '!')
    {
        ++tmp;
        if (abEndian && apScriptData)
            ++*apScriptData;
    }

    while (*tmp)
    {
        char ch = *tmp;
        short stmp1Endian = *reinterpret_cast<const unsigned short*>(tmp + 1);
        if (ch == 'X' && ((stmp1Endian >= 0x1000 && stmp1Endian <= 0x1331) || (stmp1Endian >= 0x100 && stmp1Endian <= 0x308)))
        {
            short sSize = *reinterpret_cast<const short*>(tmp + 3) + 5;
            memcpy(tok, tmp, sSize);
            tok += sSize;
            tmp += sSize;
            break;
        }
        else if (ch == 'G' || ch == 'Z' || ch == 'f' || ch == 'l' || ch == 'r' || ch == 's')
        {
            for (unsigned int i = 0; i < 3; ++i)
                tok[i] = tmp[i];
            tok += 3;
            tmp += 3;
            if (ch != 'r')
                break;
            bOperatorAllowed = false;
        }
        else if (ch == 'n')
        {
            // Q14: this 5-byte copy is written out; the indexed loop used for the other copies gives other byte registers here.
            *tok++ = *tmp++;
            *tok++ = *tmp++;
            *tok++ = *tmp++;
            *tok++ = *tmp++;
            *tok++ = *tmp++;
            break;
        }
        else if (ch == 'z')
        {
            for (unsigned int i = 0; i < 9; ++i)
                tok[i] = tmp[i];
            tok += 9;
            tmp += 9;
            break;
        }
        else if (ch == '"')
        {
            ++tmp;
            *tok++ = '"';
            while (*tmp && *tmp != '"')
                *tok++ = *tmp++;
            if (*tmp == '"')
                *tok++ = *tmp++;
            break;
        }
        else if (ch == ' ' || ch == '\t')
        {
            break;
        }
        else
        {
            bool bPartial = false;
            bool bMatch = true;
            unsigned int n = 0;
            for (; n < EO_COUNT; ++n)
            {
                const char* pop = scriptOperators[n].pSpelling;
                bMatch = true;
                for (unsigned int j = 0; *pop; ++j)
                {
                    if (*pop != tmp[j])
                    {
                        bMatch = false;
                        break;
                    }
                    ++pop;
                    bPartial = true;
                }
                if (bMatch)
                    break;
            }
            aeOperator = (EXPRESSION_OPERATORS)n;
            if (bMatch)
            {
                if (bOperatorAllowed)
                {
                    for (const char* pop = scriptOperators[aeOperator].pSpelling; *pop; ++pop)
                    {
                        *tok++ = *pop;
                        ++tmp;
                    }
                }
                else
                {
                    aeOperator = EO_OPERAND;
                }
                break;
            }
            if (bPartial)
                m_ExpressionError = EE_BAD_OPERATOR;
            *tok++ = ch;
            bOperatorAllowed = false;
            ++tmp;
        }
    }

    *tok = '\0';
    *appInput = tmp;
    return (unsigned int)(tok - apToken);
}
}   // namespace ns_CExpression_GetNextToken

// @f4 0x1404c5090  shared/tesforms/gameplay/expression.cpp:580
extern "C" char scriptOperators_0_pOperator_0[16][8];
extern "C" int (__cdecl* imp_strncmp)(const char*, const char*, size_t);

int CExpression_GetOperator(void* unused, const char* apOperator)
{
    size_t iLen = strlen(apOperator);
    for (int i = 0; i < 16; ++i) {
        if (imp_strncmp(scriptOperators_0_pOperator_0[i], apOperator, iLen) == 0)
            return i;
    }
    return EXP_COUNT;
}

// @f4 0x1404c5cc0  shared/tesforms/gameplay/expression.cpp:73
namespace ns_TESScript_IsAnInteger {
// src: PC_PDB_2019 0x1404c5cc0
namespace TESScript
{
    bool IsAnInteger(char* apStr)
    {
        bool bresult = false;
        if (apStr)
        {
            const char first = *apStr++;
            if ((first >= '0' && first <= '9') || first == '-')
            {
                char ch = *apStr;
                if (ch || first != '-')
                {
                    ++apStr;
                    bresult = true;
                    while (bresult && ch)
                    {
                        if (ch < '0' || ch > '9')
                            bresult = false;
                        ch = *apStr++;
                    }
                }
            }
        }
        return bresult;
    }
}
}   // namespace ns_TESScript_IsAnInteger

// @f4 0x1404c5d20  shared/tesforms/gameplay/expression.cpp:118
namespace ns_TESScript_IsAFloat {
namespace TESScript
{
// src: PC_PDB_2019 0x1404c5d20
bool IsAFloat(char* apStr)
{
    bool bresult = false;
    if (apStr && ((*apStr >= '0' && *apStr <= '9') || *apStr == '-' || *apStr == '.') &&
        (apStr[1] || (*apStr != '-' && *apStr != '.'))) {
        bresult = true;
        bool dot = *apStr == '.';
        char current = apStr[1];
        apStr += 2;
        while (current && bresult) {
            if ((current >= '0' && current <= '9') || (current == '.' && !dot)) {
                dot = current == '.';
                current = *apStr++;
            } else {
                bresult = false;
            }
        }
    }
    return bresult;
}
}
}   // namespace ns_TESScript_IsAFloat

// @f4 0x1404c5da0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* Expression_lambda_32e4c7b1_ctor(unsigned int* self, const unsigned int* _AeNewPriority)
{
    *self = *_AeNewPriority;
    return self;
}

// @f4 0x1404c5db0  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool Expression_lambda_32e4c7b1_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}

// @f4 0x1404c5e30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Expression_lambda_1b4be2d0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool Expression_lambda_1b4be2d0_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_Expression_lambda_1b4be2d0_operator_call

// @f4 0x1404c5ec0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Expression_lambda_28ce16ee_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool Expression_lambda_28ce16ee_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_Expression_lambda_28ce16ee_operator_call

// @f4 0x1404c5f10  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Expression_lambda_28ce16ee_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1404c5f90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Expression_lambda_3e4351c0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool Expression_lambda_3e4351c0_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Expression_lambda_3e4351c0_operator_call

// @f4 0x1404c5fb0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool Expression_lambda_3e4351c0_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x1429d0bf0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Expression {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Expression();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Expression()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Expression);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Expression

// @f4 0x1429d0c00  bsresource/bsresourcestreamer.h:162
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Expression();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Expression()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Expression);
}

// @f4 0x1429d0c10  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_Expression[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Expression()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Expression, 0);
}

// @f4 0x142b6c100
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Expression()
{
}

// @f4 0x142b6c110
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Expression {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Expression()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Expression
