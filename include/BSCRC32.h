// BSCRC32.h: the engine's CRC-32 hash functions. Names and parameters from PC_PDB_2019.
// CRC<T> hashes a whole value; its third parameter selects the version for the value's size.
#pragma once
#include "f4_common.h"
#include "enums/BSCRC32.h"
#include "shared/BSIntToType.h"

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);                                // 0x141b107a0
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 aulData, unsigned int auiSeed);                            // 0x141b10830
    void GenerateCRC(unsigned int& auiCRC, const void* __restrict apData, unsigned int auiSize, unsigned int auiSeed); // 0x141b10740
    unsigned int GenerateCRC(unsigned int& auiCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);  // 0x141b10470, a string without its end
    inline unsigned int GenerateCRC(unsigned int& auiCRC, const char* __restrict apString, ForceCaseMode aeMode) { return GenerateCRC(auiCRC, apString, aeMode, 0); }

    inline unsigned int CRC(const char* apString, unsigned int auiSeed)                                                 // 0x14086bf20
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, apString, FORCE_CASE_NONE, auiSeed);
        return uiCRC;
    }
    inline unsigned int CRC(const char* apString) { return CRC(apString, 0); }                                          // 0x14086bf00
    template<class T, class Size> unsigned int CRC(const T& aData, unsigned int auiSeed, Size)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, &aData, sizeof(T), auiSeed);
        return uiCRC;
    }
    template<class T> unsigned int CRC(const T& aData, unsigned int auiSeed, BSIntToType<2>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, static_cast<unsigned int>(reinterpret_cast<const unsigned short&>(aData)), auiSeed);
        return uiCRC;
    }
    template<class T> unsigned int CRC(const T& aData, unsigned int auiSeed, BSIntToType<4>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, reinterpret_cast<const unsigned int&>(aData), auiSeed);
        return uiCRC;
    }
    template<class T> unsigned int CRC(const T& aData, unsigned int auiSeed, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, reinterpret_cast<const unsigned __int64&>(aData), auiSeed);
        return uiCRC;
    }
    template<class T> unsigned int CRC(const T& aData, unsigned int auiSeed)
    {
        return CRC(aData, auiSeed, BSIntToType<sizeof(T)>());
    }
}
