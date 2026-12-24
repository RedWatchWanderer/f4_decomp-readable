// Functions of Scaleform/gfx/as3/obj/net/as3_obj_net_socket in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdarg.h>
#include <intrin.h>
#include <string.h>
#include <stdint.h>

// @f4 0x1421cb5d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_writeBoolean {
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeBoolean()
{
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_writeBoolean

// @f4 0x1421cb5e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_writeByte {
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeByte()
{
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_writeByte

// @f4 0x1421cb5f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_writeBytes {
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeBytes()
{
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_writeBytes

// @f4 0x1421cb600
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_writeDouble {
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeDouble()
{
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_writeDouble

// @f4 0x1421cb610
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_writeFloat {
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeFloat()
{
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_writeFloat

// @f4 0x1421cb620
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_writeInt {
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeInt()
{
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_writeInt

// @f4 0x1421cb630
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_writeMultiByte {
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeMultiByte()
{
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_writeMultiByte

// @f4 0x1421cb640
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_writeObject {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class Socket
{
public:
    void writeObject(const Value& result, const Value&);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::Socket::writeObject() is not implemented"
void Socket::writeObject(const Value&, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::Socket::writeObject() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_writeObject

// @f4 0x1421cb670
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_writeShort {
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeShort()
{
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_writeShort

// @f4 0x1421cb680
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_writeUTF {
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeUTF()
{
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_writeUTF

// @f4 0x1421cb690
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_writeUTFBytes {
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeUTFBytes()
{
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_writeUTFBytes

// @f4 0x1421cb6a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_writeUnsignedInt {
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeUnsignedInt()
{
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_writeUnsignedInt

// @f4 0x142b19ab0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_AS3_Obj_Net_All {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_AS3_Obj_Net_All()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_AS3_Obj_Net_All

// @f4 0x142b19af0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_connectedGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_115)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_115 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_connectedGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All

// @f4 0x142b19b20
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_2 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_connectedProxyTypeGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_116)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_2() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_116 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_connectedProxyTypeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_2

// @f4 0x142b19b50
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_3 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_objectEncodingGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_117)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_3() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_117 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_objectEncodingGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_3

// @f4 0x142b19b80
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_4 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_proxyTypeGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_118)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_4() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_118 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_proxyTypeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_4

// @f4 0x142b19bb0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_5 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_uriGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_119)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_5() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_119 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_uriGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_5

// @f4 0x142b19be0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_6 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_usingTLSGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_120)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_6() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_120 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_usingTLSGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_6

// @f4 0x142b19c10
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_7 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_clientGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_114)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_7() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_114 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_clientGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_7

// @f4 0x142b19c40
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_8 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_close(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_121)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_8() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_121 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_close;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_8

// @f4 0x142b19c70
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_9 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_dataGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_123)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_9()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_123 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_dataGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_9

// @f4 0x142b19ca0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_10 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_objectEncodingGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_124)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_10() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_124 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_objectEncodingGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_10

// @f4 0x142b19cd0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_11 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_sizeGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_125)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_11() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_125 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_sizeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_11

// @f4 0x142b19d00
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_12 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_clear(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_126)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_12() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_126 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_clear;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_12

// @f4 0x142b19d30
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_13 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_close(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_127)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_13() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_127 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_close;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_13

// @f4 0x142b19d60
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_14 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_clientGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_122)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_14() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_122 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_clientGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_14

// @f4 0x142b19d90
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_15 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_bytesPendingGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_129)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_15() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_129 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_bytesPendingGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_15

// @f4 0x142b19dc0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_16 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_connectedGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_130)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_16() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_130 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_connectedGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_16

// @f4 0x142b19df0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_17 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_endianGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_131)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_17() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_131 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_endianGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_17

// @f4 0x142b19e20
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_18 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_localAddressGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_132)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_18() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_132 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_localAddressGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_18

// @f4 0x142b19e50
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_19 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_localPortGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_133)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_19() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_133 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_localPortGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_19

// @f4 0x142b19e80
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_20 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_objectEncodingGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_134)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_20() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_134 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_objectEncodingGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_20

// @f4 0x142b19eb0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_21 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_remoteAddressGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_135)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_21() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_135 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_remoteAddressGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_21

// @f4 0x142b19ee0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_22 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_remotePortGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_136)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_22() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_136 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_remotePortGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_22

// @f4 0x142b19f10
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_23 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_bytesAvailableGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_128)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_23() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_128 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_bytesAvailableGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_23

// @f4 0x142b19f40
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_24 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readBoolean(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_140)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_24() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_140 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readBoolean;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_24

// @f4 0x142b19f70
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_25 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readByte(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_141)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_25() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_141 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readByte;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_25

// @f4 0x142b19fa0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_26 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readDouble(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_142)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_26() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_142 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readDouble;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_26

// @f4 0x142b19fd0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_27 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readFloat(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_143)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_27() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_143 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readFloat;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_27

// @f4 0x142b1a000
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_28 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readInt(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_144)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_28() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_144 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readInt;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_28

// @f4 0x142b1a030
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_29 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readObject(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_145)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_29() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_145 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readObject;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_29

// @f4 0x142b1a060
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_30 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readShort(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_146)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_30() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_146 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readShort;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_30

// @f4 0x142b1a090
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_31 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readUnsignedByte(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_147)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_31() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_147 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readUnsignedByte;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_31

// @f4 0x142b1a0c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_32 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readUnsignedInt(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_148)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_32() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_148 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readUnsignedInt;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_32

// @f4 0x142b1a0f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_33 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readUnsignedShort(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_149)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_33() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_149 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readUnsignedShort;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_33

// @f4 0x142b1a120
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_34 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readUTF(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_150)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_34() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_150 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readUTF;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_34

// @f4 0x142b1a150
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_35 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_timeoutGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_137)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_35() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_137 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_timeoutGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_35

// @f4 0x142b1a180
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_36 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_close(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_138)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_36() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_138 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_close;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_36

// @f4 0x142b1a1b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_37 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_flush();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_139)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_37()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_139 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_Socket_flush;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_37

// @f4 0x142b1a1e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_38 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLLoader_close(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_151)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_38() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_151 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLLoader_close;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_38

// @f4 0x142b1a210
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_39 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_cacheResponseGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_153)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_39() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_153 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_cacheResponseGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_39

// @f4 0x142b1a240
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_40 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_contentTypeGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_154)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_40()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_154 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_contentTypeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_40

// @f4 0x142b1a270
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_41 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_dataGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_155)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_41() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_155 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_dataGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_41

// @f4 0x142b1a2a0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_42 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_digestGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_156)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_42() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_156 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_digestGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_42

// @f4 0x142b1a2d0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_43 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_followRedirectsGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_157)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_43()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_157 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_followRedirectsGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_43

// @f4 0x142b1a300
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_44 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_authenticateGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_152)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_44() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_152 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_authenticateGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_44

// @f4 0x142b1a330
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_45 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_requestHeadersGet_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_160)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_45()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_160 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_requestHeadersGet_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_45

// @f4 0x142b1a360
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_46 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_urlGet_Scaleform_GFx_ASString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_161)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_46()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_161 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_urlGet_Scaleform_GFx_ASString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_46

// @f4 0x142b1a390
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_47 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_useCacheGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_162)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_47() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_162 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_useCacheGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_47

// @f4 0x142b1a3c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_48 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_userAgentGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_163)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_48() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_163 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_userAgentGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_48

// @f4 0x142b1a3f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_49 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_manageCookiesGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_158)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_49() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_158 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_manageCookiesGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_49

// @f4 0x142b1a420
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_50 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_methodGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_159)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_50()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_159 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_methodGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_50

// @f4 0x142b1a450
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_51 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLVariables_toString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_164)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_51()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_164 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_URLVariables_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Net_All_51

// @f4 0x142b1a480
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_clientSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_81)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_81 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_clientSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All

// @f4 0x142b1a4b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_2 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_defaultObjectEncodingSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_82)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_2() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_82 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_defaultObjectEncodingSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_2

// @f4 0x142b1a4e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_3 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_objectEncodingSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_83)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_3() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_83 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_objectEncodingSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_3

// @f4 0x142b1a510
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_4 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_proxyTypeSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_84)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_4() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_84 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_proxyTypeSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_4

// @f4 0x142b1a540
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_5 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_clientSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_85)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_5() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_85 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_clientSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_5

// @f4 0x142b1a570
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_6 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_defaultObjectEncodingSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_86)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_6() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_86 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_defaultObjectEncodingSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_6

// @f4 0x142b1a5a0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_7 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_fpsSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_87)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_7()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_87 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_fpsSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_7

// @f4 0x142b1a5d0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_8 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_objectEncodingSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_88)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_8() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_88 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_objectEncodingSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_8

// @f4 0x142b1a600
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_9 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_flush();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_89)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_9()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_89 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_flush;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_9

// @f4 0x142b1a630
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_10 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_setDirty(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_90)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_10() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_90 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_setDirty;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_10

// @f4 0x142b1a660
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_11 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_endianSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_91)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_11()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_91 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_Socket_endianSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_11

// @f4 0x142b1a690
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_12 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_objectEncodingSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_92)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_12() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_92 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_objectEncodingSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_12

// @f4 0x142b1a6c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_13 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readUTFBytes(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_94)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_13() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_94 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readUTFBytes;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_13

// @f4 0x142b1a6f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_14 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeBoolean(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_95)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_14() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_95 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_writeBoolean;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_14

// @f4 0x142b1a720
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_15 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeByte(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_96)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_15() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_96 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_writeByte;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_15

// @f4 0x142b1a750
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_16 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeDouble(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_97)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_16() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_97 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_writeDouble;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_16

// @f4 0x142b1a780
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_17 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeFloat(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_98)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_17() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_98 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_writeFloat;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_17

// @f4 0x142b1a7b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_18 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeInt(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_99)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_18() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_99 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_writeInt;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_18

// @f4 0x142b1a7e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_19 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeObject(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_100)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_19() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_100 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_writeObject;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_19

// @f4 0x142b1a810
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_20 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeShort(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_101)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_20() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_101 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_writeShort;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_20

// @f4 0x142b1a840
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_21 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeUnsignedInt(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_102)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_21() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_102 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_writeUnsignedInt;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_21

// @f4 0x142b1a870
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_22 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeUTF(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_103)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_22() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_103 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_writeUTF;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_22

// @f4 0x142b1a8a0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_23 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeUTFBytes(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_104)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_23() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_104 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_writeUTFBytes;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_23

// @f4 0x142b1a8d0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_24 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_timeoutSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_93)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_24() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_93 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_timeoutSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_24

// @f4 0x142b1a900
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_25 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLLoader_load();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_105)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_25()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_105 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_URLLoader_load;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_25

// @f4 0x142b1a930
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_26 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_authenticateSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_106)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_26() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_106 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_authenticateSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_26

// @f4 0x142b1a960
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_27 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_cacheResponseSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_107)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_27() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_107 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_cacheResponseSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_27

// @f4 0x142b1a990
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_28 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_contentTypeSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_108)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_28()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_108 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_contentTypeSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_28

// @f4 0x142b1a9c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_29 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_dataSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_109)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_29() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_109 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_dataSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_29

// @f4 0x142b1a9f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_30 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_digestSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_110)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_30() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_110 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_digestSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_30

// @f4 0x142b1aa20
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_31 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_requestHeadersSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_114)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_31()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_114 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_requestHeadersSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_31

// @f4 0x142b1aa50
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_32 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_urlSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_115)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_32()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_115 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_urlSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_32

// @f4 0x142b1aa80
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_33 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_useCacheSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_116)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_33() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_116 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_useCacheSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_33

// @f4 0x142b1aab0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_34 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_userAgentSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_117)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_34() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_117 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_userAgentSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_34

// @f4 0x142b1aae0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_35 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_followRedirectsSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_111)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_35()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_111 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_followRedirectsSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_35

// @f4 0x142b1ab10
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_36 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_manageCookiesSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_112)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_36() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_112 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_manageCookiesSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_36

// @f4 0x142b1ab40
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_37 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_methodSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_113)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_37()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_113 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_methodSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_37

// @f4 0x142b1ab70
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_38 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLVariables_decode();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_118)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_38()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_118 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_URLVariables_decode;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Net_All_38

// @f4 0x142b1aba0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Net_All {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_call(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc2_Method_65)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Net_All() {
    Scaleform_GFx_AS3_ThunkFunc2_Method_65 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_call;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Net_All

// @f4 0x142b1abd0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Net_All_2 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_connect(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc2_Method_66)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Net_All_2() {
    Scaleform_GFx_AS3_ThunkFunc2_Method_66 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_connect;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Net_All_2

// @f4 0x142b1ac00
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Net_All_3 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_connect(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc2_Method_67)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Net_All_3() {
    Scaleform_GFx_AS3_ThunkFunc2_Method_67 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_connect;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Net_All_3

// @f4 0x142b1ac30
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Net_All_4 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_send(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc2_Method_68)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Net_All_4() {
    Scaleform_GFx_AS3_ThunkFunc2_Method_68 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_send;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Net_All_4

// @f4 0x142b1ac60
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Net_All_5 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_setProperty(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc2_Method_69)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Net_All_5() {
    Scaleform_GFx_AS3_ThunkFunc2_Method_69 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_setProperty;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Net_All_5

// @f4 0x142b1ac90
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Net_All_6 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readMultiByte(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc2_Method_70)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Net_All_6() {
    Scaleform_GFx_AS3_ThunkFunc2_Method_70 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readMultiByte;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Net_All_6

// @f4 0x142b1acc0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Net_All_7 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeMultiByte(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc2_Method_71)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Net_All_7() {
    Scaleform_GFx_AS3_ThunkFunc2_Method_71 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_writeMultiByte;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Net_All_7

// @f4 0x142b1acf0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Net_All_8 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_connect(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc2_Method_Scaleform_GFx_AS3_Value_Scaleform_GFx_ASString_long)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Net_All_8() {
    Scaleform_GFx_AS3_ThunkFunc2_Method_Scaleform_GFx_AS3_Value_Scaleform_GFx_ASString_long = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_connect;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Net_All_8

// @f4 0x142b1ad20
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_AS3_Obj_Net_All {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_addHeader(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc3_Method)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc3_Method_AS3_Obj_Net_All() {
    Scaleform_GFx_AS3_ThunkFunc3_Method = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_addHeader;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_AS3_Obj_Net_All

// @f4 0x142b1ad50
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_AS3_Obj_Net_All_2 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Classes_fl_net_SharedObject_getLocal();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc3_Method_2)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc3_Method_AS3_Obj_Net_All_2()
{
    Scaleform_GFx_AS3_ThunkFunc3_Method_2 = &PmfOwner::Scaleform_GFx_AS3_Classes_fl_net_SharedObject_getLocal;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_AS3_Obj_Net_All_2

// @f4 0x142b1ad80
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_AS3_Obj_Net_All_3 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readBytes(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc3_Method_3)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc3_Method_AS3_Obj_Net_All_3() {
    Scaleform_GFx_AS3_ThunkFunc3_Method_3 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readBytes;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_AS3_Obj_Net_All_3

// @f4 0x142b1adb0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_AS3_Obj_Net_All_4 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeBytes(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc3_Method_4)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc3_Method_AS3_Obj_Net_All_4() {
    Scaleform_GFx_AS3_ThunkFunc3_Method_4 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_writeBytes;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_AS3_Obj_Net_All_4

// @f4 0x142b1ade0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc4_Method_AS3_Obj_Net_All {
// A class with two bases, so its member pointers carry an adjustment.
struct BaseA {
    int a;
};
struct BaseB {
    int b;
};
struct Handler : BaseA, BaseB {
    void Scaleform_GFx_AS3_Classes_fl_net_SharedObject_getRemote();
};

// The global member-function pointer.
extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc4_Method)();

// Static initializer: point the global member-function pointer at Scaleform_GFx_AS3_Classes_fl_net_SharedObject_getRemote.
void init_Scaleform_GFx_AS3_ThunkFunc4_Method_AS3_Obj_Net_All()
{
    Scaleform_GFx_AS3_ThunkFunc4_Method = &Handler::Scaleform_GFx_AS3_Classes_fl_net_SharedObject_getRemote;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc4_Method_AS3_Obj_Net_All

// @f4 0x142b1ae10
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc5_Method_AS3_Obj_Net_All {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLLoader_addEventListener();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc5_Method)();

void init_Scaleform_GFx_AS3_ThunkFunc5_Method_AS3_Obj_Net_All()
{
    Scaleform_GFx_AS3_ThunkFunc5_Method = &Handler::Scaleform_GFx_AS3_Instances_fl_net_URLLoader_addEventListener;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc5_Method_AS3_Obj_Net_All
