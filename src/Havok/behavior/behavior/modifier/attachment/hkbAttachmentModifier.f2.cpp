// Functions of Havok/behavior/behavior/modifier/attachment/hkbAttachmentModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "fields/hkbAttachmentModifier.h"

// @f4 0x141ecb140  Havok/behavior/behavior/modifier/attachment/hkbAttachmentModifier.cpp:144
struct hkbAttachmentSetup
{
    char pad0[0x18];
    float m_gain; // +0x18
    char pad1C[0x4];
    float m_fixUpGain; // +0x20
    char pad24[0x8];
    char m_attachmentType; // +0x2C
};

extern uint64_t hkStringPtr_operator_assign_char(uint64_t, uint64_t);

uint8_t hkbAttachmentModifier_isValid(int64_t self,uint64_t character,uint64_t errorString)
{
  uint64_t value2;

  int64_t attachmentSetup_m_pntr = *(int64_t *)&((fields::hkbAttachmentModifier *)self)->m_attachmentSetup_m_pntr;
  hkbAttachmentSetup* pHkbAttachmentSetup = reinterpret_cast<hkbAttachmentSetup*>(attachmentSetup_m_pntr);
  if (attachmentSetup_m_pntr == 0) {
    value2 = hkStringPtr_operator_assign_char(errorString, (uint64_t)("You must provide an Attachment Setup"));
    return (uint8_t)(value2 & 0xffffffffffffff00);
  }
  if (((pHkbAttachmentSetup->m_attachmentType == '\x03') && (pHkbAttachmentSetup->m_gain == 0.0)) &&
     (pHkbAttachmentSetup->m_fixUpGain == 0.0)) {
    value2 = hkStringPtr_operator_assign_char(errorString, (uint64_t)("When using ATTACHMENT_TYPE_SET_WORLD_FROM_MODEL both the gain and fixUpGain cannot be zero."));
    return (uint8_t)(value2 & 0xffffffffffffff00);
  }
  return (1);
}
