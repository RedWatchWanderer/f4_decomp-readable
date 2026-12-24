// Functions of bsresource/BSResourceID in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <emmintrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <ctype.h>

// @f4 0x141b6ef50
namespace ns_BSResource_RemapTable_ctor {
// Builds the path-normalising table: lower case, '/' to '\\'.
char* BSResource_RemapTable_ctor(char* table) {
    char* entry = table;
    for (int32_t i = 0; static_cast<size_t>(i) < 256; ++i, ++entry) {
        if (i != '/') {
            if (i >= 'A' && i <= 'Z') {
                *entry = static_cast<char>(tolower(i));
            } else {
                *entry = static_cast<char>(i);
            }
        } else {
            *entry = '\\';
        }
    }
    return table;
}
}   // namespace ns_BSResource_RemapTable_ctor

// @f4 0x141b6efb0
namespace ns_BSResource_FileID_ctor_u_int_u_int {
// A pair of 32-bit values at +0x0 and +0x4.
struct IntPair
{
	int m_first;   // 00
	int m_second;  // 04

	IntPair* BSResource_FileID_ctor_u_int_u_int(int a_first, int a_second);
};

// Sets both values and returns the pair.
IntPair* IntPair::BSResource_FileID_ctor_u_int_u_int(int a_first, int a_second)
{
	m_first = a_first;
	m_second = a_second;
	return this;
}
}   // namespace ns_BSResource_FileID_ctor_u_int_u_int

// @f4 0x141b6efc0
namespace ns_BSResource_FileID_ctor_char {
// src: PC_PDB_2019 BSTSingletonImplicit<BSResource::RemapTable>::QInstance
template <class T>
class BSTSingletonImplicit
{
public:
	static T& QInstance();
};

// src: PC_PDB_2019 0x141b10450 BSCRC32::GetCRCTable
namespace BSCRC32
{
	void GetCRCTable(const unsigned int* __restrict& apCRCTable);
}

namespace BSResource
{
	// src: PC_PDB_2019 BSResource::RemapTable
	class RemapTable : public BSTSingletonImplicit<RemapTable>
	{
	public:
		RemapTable();

		char TableA[256];
	};

	// src: PC_PDB_2019 BSResource::FileID
	struct FileID
	{
		FileID(const char* apPath);

		unsigned int uiFile;
		unsigned int uiExt;
	};
}

// src: PC_PDB_2019 0x141b6efc0
BSResource::FileID::FileID(const char* apPath)
	: uiFile(0)
	, uiExt(0)
{
	const RemapTable& kTable = BSTSingletonImplicit<RemapTable>::QInstance();  // src: reasoned (remap table reference)
	const char* pCur = apPath;  // src: reasoned (scan position); Q14: own scan pointer copy, picks the register order
	const char* pStart = apPath;  // src: reasoned (start of the not yet hashed part)
	const unsigned int* __restrict puiCRCTable = 0;  // src: reasoned (CRC table pointer)
	unsigned int uiCRC = 0;  // src: reasoned (running file name CRC)
	unsigned int uiExtension = 0;  // src: reasoned (packed extension chars)
	BSCRC32::GetCRCTable(puiCRCTable);
	for (int iChar = *pCur; iChar; iChar = *++pCur)  // src: reasoned (current char)
	{
		if (iChar == '.')
		{
			while (pStart < pCur)
			{
				const int iRemap = kTable.TableA[*pStart++];  // src: reasoned (remapped char)
				uiCRC = (uiCRC >> 8) ^ puiCRCTable[(iRemap ^ uiCRC) & 0xFF];
			}
		}
	}
	uiFile = uiCRC;
	if (pStart < pCur)
	{
		const int iDot = *pStart++;  // src: reasoned (char after the file name)
		if (iDot == '.')
		{
			if (pStart < pCur)
			{
				uiExtension = kTable.TableA[*pStart++];
				if (pStart < pCur)
				{
					uiExtension |= kTable.TableA[*pStart++] << 8;
					if (pStart < pCur)
					{
						uiExtension |= kTable.TableA[*pStart++] << 16;
						if (pStart < pCur)
						{
							uiExtension |= kTable.TableA[*pStart] << 24;
						}
					}
				}
			}
		}
		uiExt = uiExtension;
	}
}
}   // namespace ns_BSResource_FileID_ctor_char
