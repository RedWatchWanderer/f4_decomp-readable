// Functions of bnet/ConnectionInfo/Server in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <utility>
#include <windows.h>
#include <winhttp.h>
#include <memory>
#include <vector>
#include <assert.h>
#include <string.h>
#include <stddef.h>

// @f4 0x142620150
namespace ns_bnet_ConnectionInfo_Server_GetUrl {
void* bnet_ConnectionInfo_Server_GetUrl(void* value)
{
    return value;
}
}   // namespace ns_bnet_ConnectionInfo_Server_GetUrl

// @f4 0x142620180
namespace ns_bnet_ConnectionInfo_Server_IsSecure {
uint32_t bnet_ConnectionInfo_Server_IsSecure(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x242);
}
}   // namespace ns_bnet_ConnectionInfo_Server_IsSecure

// @f4 0x142643f80
namespace ns_bnet_ConnectionInfo_Server_ctor {
// FixedString: bnet's string with a 0x800-character inline buffer (0x142644e60 is its Append).
// The heap block of a string, freed when anything after it fails.
struct CharBlock
{
    char* pFirst;
    char* pLast;
    char* pEnd;

    CharBlock() : pFirst(0), pLast(0), pEnd(0) {}
    ~CharBlock();
};

class FixedString
{
	public:
		FixedString( const FixedString& arOther ) : uiLength( 0 )
		{
			acBuffer[ 0 ] = 0;
			kHeap.pLast = kHeap.pFirst;
			size_t uiOther = arOther.uiLength;
			Append( arOther.c_str(), uiOther );
		}
		~FixedString();

		const char* c_str() const { return kHeap.pEnd == kHeap.pFirst ? acBuffer : kHeap.pFirst; }
		void Append( const char* apText, size_t auiLength );

		CharBlock kHeap;
		volatile size_t uiLength;
		char acBuffer[0x80];
};

namespace bnet
{
	struct FixedStringW128
	{
		FixedStringW128( FixedStringW128&& arOther );
		~FixedStringW128();

		uint8_t unk000[0x120];   // 000
	};
}

// A wide name whose constructor forwards to bnet::FixedStringW128's move constructor.
struct LabelT : bnet::FixedStringW128
{
	LabelT( bnet::FixedStringW128&& arOther )
		: bnet::FixedStringW128( static_cast<bnet::FixedStringW128&&>( arOther ) )
	{
	}
	~LabelT();
};

// A record of two wide names, three small values and a narrow string (0x142643f80 is its move constructor).
// src: reasoned name: the struct whose copy constructor the map binds at 0x142644040
struct IdentityRecord
{
	IdentityRecord( IdentityRecord&& arOther );

	bnet::FixedStringW128 Name;        // 000
	LabelT Label;                      // 120
	uint16_t usValue;                  // 240
	uint8_t ucValue;                   // 242
	uint32_t uiValue;                  // 244
	FixedString Text;                  // 248
};

// src: map size match 0x142643f80
IdentityRecord::IdentityRecord( IdentityRecord&& arOther )
	: Name( static_cast<bnet::FixedStringW128&&>( arOther.Name ) )
	, Label( static_cast<bnet::FixedStringW128&&>( arOther.Label ) )
	, usValue( arOther.usValue )
	, ucValue( arOther.ucValue )
	, uiValue( arOther.uiValue )
	, Text( arOther.Text )
{
}
}   // namespace ns_bnet_ConnectionInfo_Server_ctor
