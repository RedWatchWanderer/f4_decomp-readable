// bscoremath.h: the small number helpers of the engine (in the original: bscore/bscoremath.inl): BSMIN, BSMAX, BSClamp, BSWrap.
// Names and parameters are those of the original records; the bodies compile to the game's own copies where it has one
// (the address behind each).
#pragma once
#include <math.h>

// The float forms are written as the game's code tests them: the order matters when a value is not a number.
inline float BSMIN(float afA, float afB) { return afA >= afB ? afB : afA; }                                  // 0x14000a880
inline int BSMIN(int aiA, int aiB) { return aiA < aiB ? aiA : aiB; }                                         // 0x1400223a0
inline unsigned int BSMIN(unsigned int auiA, unsigned int auiB) { return auiA < auiB ? auiA : auiB; }        // 0x1400223b0
inline unsigned __int64 BSMIN(unsigned __int64 auiA, unsigned __int64 auiB) { return auiA < auiB ? auiA : auiB; } // 0x140039e80

inline float BSMAX(float afA, float afB) { return afA > afB ? afA : afB; }                                   // 0x14000c460
inline int BSMAX(int aiA, int aiB) { return aiA > aiB ? aiA : aiB; }                                         // 0x14007af60
inline unsigned int BSMAX(unsigned int auiA, unsigned int auiB) { return auiA > auiB ? auiA : auiB; }        // 0x140014400
inline unsigned __int64 BSMAX(unsigned __int64 auiA, unsigned __int64 auiB) { return auiA > auiB ? auiA : auiB; } // 0x140039e70

// keeps a value inside [aMin, aMax]
template<class T> inline void BSClamp(T& arVal, T aMin, T aMax)                                              // 0x14001c210 (float)
{
    if (arVal > aMax)
        arVal = aMax;
    else if (!(arVal >= aMin))
        arVal = aMin;
}

// brings a value back into [aMin, aMax] by whole turns
inline void BSWrap(float& arVal, const float afMin, const float afMax)                                       // 0x1400d8970
{
    if (afMin > afMax)
        return;
    if (arVal > afMax)
        arVal = fmodf(arVal - afMin, afMax - afMin) + afMin;
    else if (!(arVal >= afMin))
        arVal = fmodf(arVal - afMin, afMax - afMin) + afMax;
}
inline void BSWrap(int& arVal, const int aiMin, const int aiMax)                                             // 0x140be5d50
{
    if (aiMin >= aiMax)
        return;
    if (arVal < aiMin)
        arVal = aiMax - (aiMin - arVal - 1) % (aiMax - aiMin) - 1;
    else if (arVal >= aiMax)
        arVal = (arVal - aiMin) % (aiMax - aiMin) + aiMin;
}
inline void BSWrap(unsigned int& arVal, const unsigned int auiMin, const unsigned int auiMax)                // 0x140d6bd00
{
    if (auiMin >= auiMax)
        return;
    if (arVal < auiMin)
        arVal = auiMax - (auiMin - arVal - 1) % (auiMax - auiMin) - 1;
    else if (arVal >= auiMax)
        arVal = (arVal - auiMin) % (auiMax - auiMin) + auiMin;
}
