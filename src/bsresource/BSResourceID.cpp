// Functions of bsresource/BSResourceID in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141b6f0e0
namespace ns_BSResource_ID_ctor_char {
namespace BSResource // src: PDB 1.10.155
{
struct ID // src: PDB 1.10.155
{
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;
    ID(const char* apPath);
};
}

extern "C" void BSResource_ID_GenerateFromPath(BSResource::ID* id, const char* apPath);

BSResource::ID::ID(const char* apPath) // src: PDB 1.10.155
{
    uiFile = 0;
    uiExt = 0;
    uiDir = 0;
    if (apPath != nullptr)
        BSResource_ID_GenerateFromPath(this, apPath);
}
}   // namespace ns_BSResource_ID_ctor_char

// @f4 0x141b6f110
namespace ns_BSResource_ID_ctor_char_char {
struct StringPool;
struct PathKey
{
	uint32_t m_lo;  // 00
	uint32_t m_hi;  // 04
};

StringPool* BSTSingletonImplicit_BSResource_RemapTable_QInstance();
void BSCRC32_GenerateCRC_u_int_char_u_int64_char_u_int(uint32_t* a_handle, const char* a_text, uint32_t a_length, StringPool* a_pool, uint32_t a_flags);
PathKey* BSResource_FileID_ctor_char(PathKey* a_result, const char* a_text);

// A path entry: a key and the pooled text of a directory path without its trailing separator.
struct PathEntry
{
	PathEntry* BSResource_ID_ctor_char_char(const char* a_path, const char* a_keyText);

	PathKey m_key;      // 00
	uint32_t m_handle;  // 08
};

PathEntry* PathEntry::BSResource_ID_ctor_char_char(const char* a_path, const char* a_keyText)
{
	m_key.m_lo = 0;
	m_key.m_hi = 0;
	m_handle = 0;
	if (a_path) {
		const char* scan = a_path;
		int last = 0;
		int c = *scan;
		while (c) {
			++scan;
			last = c;
			c = *scan;
		}
		bool separator = last == '\\' || last == '/';
		BSCRC32_GenerateCRC_u_int_char_u_int64_char_u_int(&m_handle, a_path, static_cast<uint32_t>((separator ? ((scan - 1 == a_path) ? scan : scan - 1) : scan) - a_path), BSTSingletonImplicit_BSResource_RemapTable_QInstance(), 0);
	}
	if (a_keyText) {
		PathKey key;
		const PathKey& result = *BSResource_FileID_ctor_char(&key, a_keyText);
		m_key.m_lo = result.m_lo;
		m_key.m_hi = result.m_hi;
	}
	return this;
}
}   // namespace ns_BSResource_ID_ctor_char_char

// @f4 0x141b6f1e0
namespace ns_BSResource_ID_GenerateFromPath {
struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID : FileID {
    uint32_t uiDir;
};

const char* BSTSingletonImplicit_BSResource_RemapTable_QInstance();
uint32_t BSCRC32_GenerateCRC_u_int_char_u_int64_char_u_int(uint32_t& value, const char* __restrict path, uint64_t length, const char* __restrict remap, uint32_t flags);

void BSResource_ID_GenerateFromPath(ID& aResult, const char* __restrict apPath)
{
    int c = static_cast<signed char>(*apPath);
    const char* pFile = apPath;
    const char* pSeparator = apPath;
    const char* pExtension = apPath;

    if ((&c)[0] != 0) {
        do {
            switch (c) {
            case '.':
                pExtension = pFile;
                break;
            case '/':
            case '\\':
                pSeparator = pFile;
                break;
            }
            c = static_cast<signed char>(pFile[1]);
            ++pFile;
        } while (c != 0);

        if (pFile > apPath) {
            uint32_t uifile = 0;
            uint32_t uiExt = 0;
            const char* remap = BSTSingletonImplicit_BSResource_RemapTable_QInstance();

            c = static_cast<signed char>(*pSeparator);
            if (c == '\\' || c == '/') {
                BSCRC32_GenerateCRC_u_int_char_u_int64_char_u_int(aResult.uiDir, apPath, static_cast<uint32_t>(pSeparator - apPath), remap, 0);
                c = static_cast<signed char>(pSeparator[1]);
                ++pSeparator;
            }

            if (c != '.' && c != 0) {
                uint32_t end = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pFile));
                if (pExtension > pSeparator) {
                    end = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pExtension));
                }
                BSCRC32_GenerateCRC_u_int_char_u_int64_char_u_int(uifile, pSeparator,
                    static_cast<uint32_t>(end - static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pSeparator))),
                    remap, 0);
            }

            c = static_cast<signed char>(*pExtension);
            ++pExtension;
            if (c == '.' && pExtension < pFile) {
                uiExt = static_cast<uint32_t>(static_cast<int32_t>(
                    static_cast<signed char>(remap[static_cast<signed char>(*pExtension)])));
                ++pExtension;
                if (pExtension < pFile) {
                    uiExt |= static_cast<uint32_t>(static_cast<int32_t>(
                        static_cast<signed char>(remap[static_cast<signed char>(*pExtension)]))) << 8;
                    ++pExtension;
                    if (pExtension < pFile) {
                        uiExt |= static_cast<uint32_t>(static_cast<int32_t>(
                            static_cast<signed char>(remap[static_cast<signed char>(*pExtension)]))) << 16;
                        ++pExtension;
                        if (pExtension < pFile) {
                            uiExt |= static_cast<uint32_t>(static_cast<int32_t>(
                                static_cast<signed char>(remap[static_cast<signed char>(*pExtension)]))) << 24;
                        }
                    }
                }
            }

            aResult.uiExt = uiExt;
            aResult.uiFile = uifile;
        }
    }
}
}   // namespace ns_BSResource_ID_GenerateFromPath

// @f4 0x141b6f360
namespace ns_BSCRC32_GenerateCRC_u_int_char_u_int64_char {
void* BSCRC32_GenerateCRC_u_int_char_u_int64_char_u_int(void* a, void* b, void* c, void* d, unsigned int e);

// src: reasoned; BSCRC32_GenerateCRC_u_int_char_u_int64_char_u_int with a zero fifth argument. Name unknown.
void* BSCRC32_GenerateCRC_u_int_char_u_int64_char(void* a, void* b, void* c, void* d)
{
    return BSCRC32_GenerateCRC_u_int_char_u_int64_char_u_int(a, b, c, d, 0);
}
}   // namespace ns_BSCRC32_GenerateCRC_u_int_char_u_int64_char
