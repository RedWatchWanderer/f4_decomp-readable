// Functions of bscompanion/BSCompanionDirectListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141b0cb00
namespace ns_BSCompanionDirectListener_ctor {
class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    const char* data;
};
extern const void* BSCompanionDirectListener_vftable[];
extern const char string_1905[];
extern unsigned int iSocketAcceptTimeoutMs_uValue_str;
extern unsigned int iSocketSendTimeoutMs_uValue_str;
extern unsigned int iSocketReceiveTimeoutMs_uValue_str;
extern void BSListenSocket_ctor_BSFixedString_u_short_int_int_int(void* listener, const BSFixedString& name, unsigned short port,
    unsigned int options, unsigned int bufferSize, unsigned int timeout);
// src: RTTI and executable string BSCompanionDirectListener identify the constructor.
void* ConstructCompanionDirectListener(void* listener)
{
    *static_cast<const void**>(listener) = BSCompanionDirectListener_vftable;

    BSListenSocket_ctor_BSFixedString_u_short_int_int_int(static_cast<char*>(listener) + 8, BSFixedString(string_1905), 0x6978,
        iSocketAcceptTimeoutMs_uValue_str, iSocketSendTimeoutMs_uValue_str, iSocketReceiveTimeoutMs_uValue_str);
    return listener;
}
}   // namespace ns_BSCompanionDirectListener_ctor
