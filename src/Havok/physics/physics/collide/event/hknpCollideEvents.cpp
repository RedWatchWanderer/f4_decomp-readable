// Functions of Havok/physics/physics/collide/event/hknpCollideEvents in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141739a00
namespace ns_hknpReserved0Event_printCommand {
void hkOstream_operator_shl_hkOStream_2(void*, const char*, void*);

void hknpReserved0Event_printCommand(void* apArg1, void* apArg2, void* apArg3)
{
    hkOstream_operator_shl_hkOStream_2(apArg3, "Reserved", apArg3);
}
}   // namespace ns_hknpReserved0Event_printCommand

// @f4 0x141739a20
namespace ns_hknpReserved1Event_printCommand {
void hkOstream_operator_shl_hkOStream_2(void*, const char*, void*);

void hknpReserved1Event_printCommand(void* apArg1, void* apArg2, void* apArg3)
{
    hkOstream_operator_shl_hkOStream_2(apArg3, "Reserved", apArg3);
}
}   // namespace ns_hknpReserved1Event_printCommand

// @f4 0x141739a40
namespace ns_hknpReserved2Event_printCommand {
void hkOstream_operator_shl_hkOStream_2(void*, const char*, void*);

void hknpReserved2Event_printCommand(void* apArg1, void* apArg2, void* apArg3)
{
    hkOstream_operator_shl_hkOStream_2(apArg3, "Reserved", apArg3);
}
}   // namespace ns_hknpReserved2Event_printCommand

// @f4 0x141739a60
namespace ns_hknpReserved3Event_printCommand {
void hkOstream_operator_shl_hkOStream_2(void*, const char*, void*);

void hknpReserved3Event_printCommand(void* apArg1, void* apArg2, void* apArg3)
{
    hkOstream_operator_shl_hkOStream_2(apArg3, "Reserved", apArg3);
}
}   // namespace ns_hknpReserved3Event_printCommand

// @f4 0x141739a80
namespace ns_hknpManifoldStatusEvent_getStatusAsString {
extern void* text_hknpCollideEvents[];

// src: reasoned layout: a type byte at +0x18
struct Typed {
    char unk00[0x18];
    unsigned char type;  // 18
};

// src: reasoned; the global table entry for the object's type byte. Name unknown.
void* hknpManifoldStatusEvent_getStatusAsString(const Typed* object)
{
    return text_hknpCollideEvents[object->type];
}
}   // namespace ns_hknpManifoldStatusEvent_getStatusAsString

// @f4 0x141739aa0
namespace ns_hknpManifoldStatusEvent_printCommand {
extern "C" void* hknpManifoldStatusEvent_getStatusAsString(void* self);
extern "C" void* hkOstream_operator_shl_hkOStream_2(void* self, const char* str);
extern "C" void* hkOstream_operator_shl_u_int(void* self, uint32_t value);
extern "C" const char string_60[];

struct Cls {
    uint8_t unk00[8];
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" void* hknpManifoldStatusEvent_printCommand(Cls* self, void* a2, void* a3)
{
    uint32_t v0c = self->unk0c;
    uint32_t v08 = self->unk08;
    void* rbx = hknpManifoldStatusEvent_getStatusAsString(self);
    void* r = hkOstream_operator_shl_hkOStream_2(a3, "hknpManifoldStatusEvent ");
    r = hkOstream_operator_shl_hkOStream_2(r, static_cast<const char*>(rbx));
    r = hkOstream_operator_shl_hkOStream_2(r, " bodyIds=");
    r = hkOstream_operator_shl_u_int(r, v08);
    r = hkOstream_operator_shl_hkOStream_2(r, string_60);
    return hkOstream_operator_shl_u_int(r, v0c);
}
}   // namespace ns_hknpManifoldStatusEvent_printCommand

// @f4 0x141739d60
namespace ns_hknpManifoldProcessedEvent_printCommand {
// src: PC_PDB_2019 0x141739d60  hknpManifoldProcessedEvent::printCommand (Havok 2014.1, hknpEvents.cpp)

class hknpWorld;

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
    __forceinline hkUint32 value() const { return m_serialAndIndex; }
};

struct hkcdManifold4
{
    int m_numPoints;
    hkReal m_minimumDistance;
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    __declspec(align(16)) hkReal m_distances[4];
    hkVector4f m_positions[4];
};

class hknpManifoldProcessedEvent
{
public:
    void printCommand(hknpWorld* world, hkOstream& out) const;

    hkUint8 m_header[0x8];
    hknpBodyId m_bodyIds[2];
    hkUint8 m_pad10[0x30 - 0x10];
    hkcdManifold4 m_manifold;
};

void hknpManifoldProcessedEvent::printCommand(hknpWorld* world, hkOstream& out) const
{
    out << "hknpManifoldProcessedEvent bodyIds=" << m_bodyIds[0].value() << "," << m_bodyIds[1].value() << " normal=" << m_manifold.m_normal;
    if (m_manifold.m_numPoints != -1)
    {
        for (int i = 0; i < m_manifold.m_numPoints; i++)
        {
            hkSimdFloat32 dist; dist.load<1>(&m_manifold.m_distances[i]);
            out << "\n\t\tpos=" << m_manifold.m_positions[i] << " dist=" << dist.getReal();
        }
    }
    else
    {
        out << "\n Reused Jacobian.";
    }
}
}   // namespace ns_hknpManifoldProcessedEvent_printCommand

// @f4 0x141739e80
namespace ns_hknpTriggerEvent_printCommand {
extern char string_60[];
extern char string_1426[];
extern char string_1427[];
extern char string_1428[];

struct TriggerEvent
{
    uint8_t unk00[8];
    uint32_t enterId;
    uint32_t exitId;
    uint8_t unk10;
    uint8_t entered;
};

extern "C" void* hkOstream_operator_shl_hkOStream_2(void* stream, const char* text);
extern "C" void* hkOstream_operator_shl_u_int(void* stream, uint32_t value);

void hknpTriggerEvent_printCommand(TriggerEvent* event, void* unused, void* stream)
{
    uint32_t exitId = event->exitId;
    uint32_t enterId = event->enterId;
    void* result = hkOstream_operator_shl_hkOStream_2(stream, string_1426);
    result = hkOstream_operator_shl_u_int(result, enterId);
    result = hkOstream_operator_shl_hkOStream_2(result, string_60);
    result = hkOstream_operator_shl_u_int(result, exitId);
    if (event->entered == 0)
        hkOstream_operator_shl_hkOStream_2(stream, string_1427);
    else
        hkOstream_operator_shl_hkOStream_2(stream, string_1428);
}
}   // namespace ns_hknpTriggerEvent_printCommand
