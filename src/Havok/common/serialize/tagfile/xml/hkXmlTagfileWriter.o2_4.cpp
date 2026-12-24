// Functions of Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417f46c0
namespace ns_Context_writeObject {
// src: PC_PDB_2019 hkDataObject_Handle
struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

// src: RTTI
class hkDataClassImpl
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual const char* unk10() const;
};

// src: RTTI
class hkDataObjectImpl
{
public:
    virtual void unk00();
    virtual hkDataObject_Handle unk08() const;
    virtual hkDataClassImpl* unk10() const;
};

// src: PC_PDB_2019 hkDataObject
class hkDataObject
{
public:
    hkDataObjectImpl* m_impl;
};

// src: RTTI
class hkOstream;

void hkOstream_printf(void*,const char*,...);

extern const char str_s_object_id_04i_type_s[];
extern const char str_s_object[];

struct HandleMap
{
    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

int hkMapBase_hkDataObject_Handle_int_HandleOps_getWithDefault(const HandleMap* map, hkDataObject_Handle key, int def);

namespace
{
    // src: PC_PDB_2019 0x1417f46c0
    struct Context
    {
        void writeObject(const hkDataObject& obj, hkOstream& os);

        const char* unk00;
        void* unk08;
        void* unk10;
        HandleMap unk18;
    };
}

void Context_writeObjectMembers(Context* ctx, const hkDataObject& obj, hkOstream& os);

// src: PC_PDB_2019 0x1417f46c0
void Context::writeObject(const hkDataObject& obj, hkOstream& os)
{
    hkDataObject_Handle nullHandle = { 0, 0 };
    int id = hkMapBase_hkDataObject_Handle_int_HandleOps_getWithDefault(&unk18, obj.m_impl ? obj.m_impl->unk08() : nullHandle, -1);
    hkOstream_printf(&os, str_s_object_id_04i_type_s, unk00, id, obj.m_impl->unk10()->unk10());
    Context_writeObjectMembers(this, obj, os);
    hkOstream_printf(&os, str_s_object, unk00);
}
}   // namespace ns_Context_writeObject
