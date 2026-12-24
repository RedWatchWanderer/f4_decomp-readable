// Functions of Havok/cloth/cloth/classes/reflections/hclBufferLayoutReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>

// @f4 0x141e070a0
namespace ns_finishLoadedObjecthclBufferLayoutBufferElement {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthclBufferLayoutBufferElement() {
}
}   // namespace ns_finishLoadedObjecthclBufferLayoutBufferElement

// @f4 0x141e070b0
namespace ns_cleanupLoadedObjecthclBufferLayoutBufferElement {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBufferLayoutBufferElement() {
}
}   // namespace ns_cleanupLoadedObjecthclBufferLayoutBufferElement

// @f4 0x141e070c0
namespace ns_finishLoadedObjecthclBufferLayoutSlot {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthclBufferLayoutSlot() {
}
}   // namespace ns_finishLoadedObjecthclBufferLayoutSlot

// @f4 0x141e070d0
namespace ns_cleanupLoadedObjecthclBufferLayoutSlot {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBufferLayoutSlot() {
}
}   // namespace ns_cleanupLoadedObjecthclBufferLayoutSlot

// @f4 0x141e070e0
namespace ns_finishLoadedObjecthclBufferLayout {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthclBufferLayout() {
}
}   // namespace ns_finishLoadedObjecthclBufferLayout

// @f4 0x141e070f0
namespace ns_cleanupLoadedObjecthclBufferLayout {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBufferLayout() {
}
}   // namespace ns_cleanupLoadedObjecthclBufferLayout

// @f4 0x141e07100
namespace ns_hclBufferLayout_BufferElement_ctor {
struct Obj
{
    void* hclBufferLayout_BufferElement_ctor();
};

void* Obj::hclBufferLayout_BufferElement_ctor()
{
    return this;
}
}   // namespace ns_hclBufferLayout_BufferElement_ctor

// @f4 0x141e07110
namespace ns_hclBufferLayout_Slot_ctor {
// src: PC_PDB_2019 0x141e07110
class hkFinishLoadedObjectFlag { public: int m_finishing; };
namespace hclBufferLayout {
class Slot {
public:
    Slot(class hkFinishLoadedObjectFlag);
};
}

hclBufferLayout::Slot::Slot(class hkFinishLoadedObjectFlag)
{
}
}   // namespace ns_hclBufferLayout_Slot_ctor

// @f4 0x141e07120
namespace ns_hclBufferLayout_BufferElement_operator_new {
// src: PC_PDB_2019 0x141e07120
class hclBufferLayout {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hclBufferLayout::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hclBufferLayout_BufferElement_operator_new

// @f4 0x141e07130
namespace ns_hclBufferLayout_Slot_operator_new {
// src: PC_PDB_2019 0x141e07130
namespace hclBufferLayout {
class Slot {
public:
    static void * operator new(unsigned __int64, void *);
};
}

void * hclBufferLayout::Slot::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hclBufferLayout_Slot_operator_new

// @f4 0x141e07140
namespace ns_hclBufferLayout_operator_new {
void* hclBufferLayout_operator_new(__int64, void* p)
{
    return p;
}
}   // namespace ns_hclBufferLayout_operator_new
