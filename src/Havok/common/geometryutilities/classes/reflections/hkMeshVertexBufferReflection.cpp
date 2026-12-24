// Functions of Havok/common/geometryutilities/classes/reflections/hkMeshVertexBufferReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>

// @f4 0x141ac1b10
namespace ns_cleanupLoadedObjecthkVertexFormatElement {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkVertexFormatElement() {
}
}   // namespace ns_cleanupLoadedObjecthkVertexFormatElement

// @f4 0x141ac1b20
namespace ns_finishLoadedObjecthkVertexFormat {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkVertexFormat() {
}
}   // namespace ns_finishLoadedObjecthkVertexFormat

// @f4 0x141ac1b30
namespace ns_cleanupLoadedObjecthkVertexFormat {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkVertexFormat() {
}
}   // namespace ns_cleanupLoadedObjecthkVertexFormat

// @f4 0x141ac1b40
namespace ns_hkEnum_hkVertexFormat_ComponentType_unsigned_char_ctor {
// src: PC_PDB_2019 0x141ac1b40  hkFlags<hkVertexFormat::HintFlags,unsigned char>::hkFlags<hkVertexFormat::HintFlags,unsigned char>()
struct hkEnum_hkVertexFormat_ComponentType_unsigned_char_ctor
{
    hkEnum_hkVertexFormat_ComponentType_unsigned_char_ctor();
};

hkEnum_hkVertexFormat_ComponentType_unsigned_char_ctor::hkEnum_hkVertexFormat_ComponentType_unsigned_char_ctor()
{
}
}   // namespace ns_hkEnum_hkVertexFormat_ComponentType_unsigned_char_ctor

// @f4 0x141ac1b50
namespace ns_hkEnum_hkVertexFormat_ComponentUsage_unsigned_char_ctor {
// src: PC_PDB_2019 0x141ac1b50  hkEnum<hkVertexFormat::ComponentUsage,unsigned char>::hkEnum<hkVertexFormat::ComponentUsage,unsigned char>()
struct hkEnum_hkVertexFormat_ComponentUsage_unsigned_char_ctor
{
    hkEnum_hkVertexFormat_ComponentUsage_unsigned_char_ctor();
};

hkEnum_hkVertexFormat_ComponentUsage_unsigned_char_ctor::hkEnum_hkVertexFormat_ComponentUsage_unsigned_char_ctor()
{
}
}   // namespace ns_hkEnum_hkVertexFormat_ComponentUsage_unsigned_char_ctor

// @f4 0x141ac1b60
namespace ns_hkFlags_hkVertexFormat_HintFlags_unsigned_char_ctor {
// src: PC_PDB_2019 0x141ac1b60  hkVertexFormat::hkVertexFormat(hkFinishLoadedObjectFlag flag)
struct hkFlags_hkVertexFormat_HintFlags_unsigned_char_ctor
{
    hkFlags_hkVertexFormat_HintFlags_unsigned_char_ctor();
};

hkFlags_hkVertexFormat_HintFlags_unsigned_char_ctor::hkFlags_hkVertexFormat_HintFlags_unsigned_char_ctor()
{
}
}   // namespace ns_hkFlags_hkVertexFormat_HintFlags_unsigned_char_ctor

// @f4 0x141ac1b70
namespace ns_hkVertexFormat_Element_ctor {
// src: PC_PDB_2019 0x141ac1b70  hkVertexFormat::Element::Element()
struct hkVertexFormat_Element_ctor
{
    hkVertexFormat_Element_ctor();
};

hkVertexFormat_Element_ctor::hkVertexFormat_Element_ctor()
{
}
}   // namespace ns_hkVertexFormat_Element_ctor

// @f4 0x141ac1b80
namespace ns_hkVertexFormat_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141ac1b80
struct hkVertexFormat_ctor_hkFinishLoadedObjectFlag
{
    hkVertexFormat_ctor_hkFinishLoadedObjectFlag();
};

hkVertexFormat_ctor_hkFinishLoadedObjectFlag::hkVertexFormat_ctor_hkFinishLoadedObjectFlag()
{
}
}   // namespace ns_hkVertexFormat_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ac1b90
namespace ns_hkVertexFormat_dtor {
// Empty stub: returns immediately without touching any state.
void hkVertexFormat_dtor() {
}
}   // namespace ns_hkVertexFormat_dtor

// @f4 0x141ac1ba0
namespace ns_hkVertexFormat_operator_new {
// src: PC_PDB_2019 0x141ac1ba0  static void* hkVertexFormat::operator new(unsigned __int64, void* p)
void* hkVertexFormat_operator_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkVertexFormat_operator_new

// @f4 0x141ac1bb0
namespace ns_hkVertexFormat_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct TaskContext
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* task, uint32_t size);
    void* unk08Data;
    void* field10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* taskQueue;
};

void hkVertexFormat_operator_delete(void* task)
{
    if (task)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        TaskContext* context = *(TaskContext**)((uint8_t*)tls + 0x58);
        context->unk10(task, 0x104);
    }
}
}   // namespace ns_hkVertexFormat_operator_delete

// @f4 0x141ac1bf0
namespace ns_hkVertexFormat_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

int64_t hkVertexFormat_scalar_deleting_dtor(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  if (((argument2 & 1) != 0) && (argument1 != 0)) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x104));
  }
  return argument1;
}
}   // namespace ns_hkVertexFormat_scalar_deleting_dtor
