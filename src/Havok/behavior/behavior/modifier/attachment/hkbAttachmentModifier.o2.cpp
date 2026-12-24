// Functions of Havok/behavior/behavior/modifier/attachment/hkbAttachmentModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141eca9c0
namespace ns_hkbAttachmentModifier_ctor_void {
// src: PC_PDB_2019 0x141eca9c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkbAttachmentInstance;
class hkbHandle;
enum hkbNodeType {};

class hkbNode
{
public:
    hkbNode(hkbNodeType);
    virtual ~hkbNode();
    uint8_t pad08[0x48];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkbNodeType c0) : hkbNode(c0), unk50((uint8_t)0x1) {}

    uint8_t unk50;   // 50
    uint8_t pad51[0x7];
};

struct hkbEventProperty
{
    hkbEventProperty() : unk00((uint32_t)0xffffffff), unk08(0) {}

    uint32_t unk00;   // 00
    uint8_t pad04[0x4];
    uint64_t unk08;   // 08
};

struct hkbEventProperty_68
{
    hkbEventProperty_68() : unk00((uint32_t)0xffffffff), unk08(0) {}

    uint32_t unk00;   // 00
    uint8_t pad04[0x4];
    uint64_t unk08;   // 08
};

struct hkbEventProperty_78
{
    hkbEventProperty_78() : unk00((uint32_t)0xffffffff), unk08(0) {}

    uint32_t unk00;   // 00
    uint8_t pad04[0x4];
    uint64_t unk08;   // 08
};

struct hkbEventProperty_88
{
    hkbEventProperty_88() : unk00((uint32_t)0xffffffff), unk08(0) {}

    uint32_t unk00;   // 00
    uint8_t pad04[0x4];
    uint64_t unk08;   // 08
};

struct hkRefPtr_hkbAttachmentSetup
{
    hkRefPtr_hkbAttachmentSetup() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkRefPtr_hkReferencedObject
{
    hkRefPtr_hkReferencedObject() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkEnum_enum_hkbRigidBodySetup_Type_unsigned_char
{
    hkEnum_enum_hkbRigidBodySetup_Type_unsigned_char() : unk00((uint8_t)0xff) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x3];
};

class hkbAttachmentModifier : public hkbModifier
{
public:
    hkbAttachmentModifier();

    hkbEventProperty m_sendToAttacherOnAttach;   // 58 hkbEventProperty
    hkbEventProperty_68 m_sendToAttacheeOnAttach;   // 68 hkbEventProperty
    hkbEventProperty_78 m_sendToAttacherOnDetach;   // 78 hkbEventProperty
    hkbEventProperty_88 m_sendToAttacheeOnDetach;   // 88 hkbEventProperty
    hkRefPtr_hkbAttachmentSetup m_attachmentSetup;   // 98 hkRefPtr<hkbAttachmentSetup>
    hkbHandle* m_attacherHandle;   // A0
    hkbHandle* m_attacheeHandle;   // A8
    int m_attacheeLayer;   // B0
    hkRefPtr_hkReferencedObject m_attacheeRB;   // B8 hkRefPtr<hkReferencedObject>
    hkEnum_enum_hkbRigidBodySetup_Type_unsigned_char m_oldMotionType;   // C0 hkEnum<enum hkbRigidBodySetup::Type,unsigned char>
    int m_oldFilterInfo;   // C4
    hkbAttachmentInstance* m_attachment;   // C8
};

hkbAttachmentModifier::hkbAttachmentModifier()
    : hkbModifier((hkbNodeType)0x40), m_sendToAttacherOnAttach(), m_sendToAttacheeOnAttach(), m_sendToAttacherOnDetach(), m_sendToAttacheeOnDetach(), m_attachmentSetup(), m_attacherHandle(0), m_attacheeHandle(0), m_attacheeLayer((int)0xffffffff), m_attacheeRB(), m_oldMotionType(), m_oldFilterInfo(0), m_attachment(0)
{
}
}   // namespace ns_hkbAttachmentModifier_ctor_void

// @f4 0x141ecaff0
namespace ns_hkbAttachmentModifier_activate {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
    uint8_t padc0[0x4];
    int mc4; // +0xc4
    void* mc8; // +0xc8
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

int hkbAttachmentModifier_activate(Object* apArg1)
{
    if (apArg1->mb8 != 0)
    {
        HkRemoveReference(apArg1->mb8);
    }
    apArg1->mb8 = 0;
    apArg1->mc4 = 0;
    apArg1->mc8 = 0;
    return 0;
}
}   // namespace ns_hkbAttachmentModifier_activate
