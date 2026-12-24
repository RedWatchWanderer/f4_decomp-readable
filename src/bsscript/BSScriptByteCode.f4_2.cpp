// Functions of bsscript/BSScriptByteCode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x142789120
namespace ns_BSScript_ByteCode_Argument_ReadBitStream {
typedef unsigned __int64 BitWord;
class BSBitReader {
public:
  const BitWord *words;
  size_t bitOffset;
  BitWord Read(unsigned width) {
    const size_t end = bitOffset + width;
    BitWord value = words[0] >> bitOffset;
    if (end > 64)
      value += words[1] << (64 - bitOffset);
    bitOffset = end & 63;
    words += end >> 6;
    return value & ((BitWord(1) << width) - 1);
  }
  BitWord BSBitReader_Read(size_t width);
  unsigned BSBitReader_Read32();
};
class BSFixedString {
public:
  const char *entry;
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  BSFixedString &BSFixedString_operator_assign_BSFixedString(const BSFixedString &);
};
namespace BSScript {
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
  char cValBuffer[8];
  static bool IsString(Type type) {
    return type == Identifier || type == String || type == Property;
  }
  static bool ReadBitStream(Argument &, BSBitReader &, unsigned, unsigned);
};
} // namespace ByteCode
} // namespace BSScript
// src: PC_PDB_2019 0x142789120
bool BSScript::ByteCode::Argument::ReadBitStream(Argument &arOutArgument,
                                                 BSBitReader &arSource,
                                                 unsigned auiLocalVarBits,
                                                 unsigned auiMemberVarBits) {
  bool success = true;
  Type type = static_cast<Type>(arSource.Read(4));
  Type previous = arOutArgument.kType;
  arOutArgument.kType = type;

  if (IsString(type)) {
    BitWord uitempFixedStringStorage = arSource.Read(62) << 2;
    const BSFixedString &value =
        reinterpret_cast<const BSFixedString &>(uitempFixedStringStorage);
    if (IsString(previous))
      reinterpret_cast<BSFixedString *>(arOutArgument.cValBuffer)
          ->BSFixedString_operator_assign_BSFixedString(value);
    else
      ::new (arOutArgument.cValBuffer) BSFixedString(value);
  } else {
    if (IsString(previous))
      reinterpret_cast<BSFixedString *>(arOutArgument.cValBuffer)
          ->~BSFixedString();
    unsigned &value = *reinterpret_cast<unsigned *>(arOutArgument.cValBuffer);
    switch (type) {
    case None:
      break;
    case Integer: {
      unsigned magnitude = static_cast<unsigned>(arSource.BSBitReader_Read(6));
      if (!(magnitude & 32)) {
        magnitude += static_cast<unsigned>(arSource.BSBitReader_Read(9) << 5);
        if (!(magnitude & 8192))
          magnitude += static_cast<unsigned>(arSource.BSBitReader_Read(19) << 13);
        else
          magnitude &= 8191;
      } else
        magnitude &= 31;
      int result;
      if (magnitude & 1)
        result = -1 - ((unsigned)magnitude >> 1);
      else
        result = (unsigned)magnitude >> 1;
      value = result;
      break;
    }
    case Float:
      value = arSource.BSBitReader_Read32();
      break;
    case Boolean:
      value = static_cast<unsigned>(arSource.BSBitReader_Read(1));
      break;
    case Local:
      value = static_cast<unsigned>(arSource.BSBitReader_Read(auiLocalVarBits));
      break;
    case Member:
      value = static_cast<unsigned>(arSource.BSBitReader_Read(auiMemberVarBits));
      break;
    default:
      success = false;
    }
  }
  return success;
}
}   // namespace ns_BSScript_ByteCode_Argument_ReadBitStream
