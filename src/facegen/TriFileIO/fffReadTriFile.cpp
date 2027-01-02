#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define _HAS_EXCEPTIONS 0   // the library functions of the game are the ones without exception handling
#include "shared/bs_containers.h"
#include "shared/bs_scrap_array.h"
#include "shared/fut_binary_file.h"
#include "BSFixedString.h"

#include <string.h>
#include "GameOperatorNew.h"

// The engine's name for memset.
inline void* ourMemset(void* apDest, int aiValue, size_t aCount)
{
    memset(apDest, aiValue, aCount);
    return apDest;
}

// src: PC_PDB_2019
enum FutErrorCodeE
{
    FUTERR_NONE = 0,
    FUTERR_FILE_CORRUPT = 1,
    FUTERR_FILE_INCORRECT_TYPE = 2,
    FUTERR_FILE_NOT_FOUND = 3,
    FUTERR_FILE_NOT_READABLE = 4,
    FUTERR_FILE_NOT_WRITEABLE = 5,
    FUTERR_FILE_WRITE_ERROR = 6,
    FUTERR_FILE_SEEK_ERROR = 7,
    FUTERR_OGL_INIT = 8,
    FUTERR_STATKEY_MISMATCH = 9,
    FUTERR_HEAP_NOALLOC = 10,
    FUTERR_SEE_TEXT = 11,
    FUTERR_IMAGE_NOT_POWER2 = 12,
    FUTERR_SIZE = 13,
};

void futSetLastError(FutErrorCodeE err, std::string msg);

template <class T> class FR2Vect2TC
{
public:
    FR2Vect2TC(T v) : x1(v), x2(v) {}

private:
    T x1;    // 0x0
    T x2;    // 0x4
};

template <class T> class FR2Vect3TC
{
public:
    FR2Vect3TC() : x1(0), x2(0), x3(0) {}
    FR2Vect3TC(T v) : x1(v), x2(v), x3(v) {}

private:
    T x1;    // 0x0
    T x2;    // 0x4
    T x3;    // 0x8
};

template <class T> class FutVect4TC
{
public:
    FutVect4TC(T v) : x1(v), x2(v), x3(v), x4(v) {}

private:
    T x1;    // 0x0
    T x2;    // 0x4
    T x3;    // 0x8
    T x4;    // 0xc
};

struct ShortVert
{
    short sX;    // 0x0
    short sY;    // 0x2
    short sZ;    // 0x4
};

// A store whose blocks can move: an Accessor holds one in place. In this build CSArray does not use it: it is an ordinary array.
class CompactingStore
{
public:
    struct StoreBlock;

    class Accessor
    {
    public:
        Accessor();
        ~Accessor();

    private:
        StoreBlock* pStoreBlock;    // 0x0
        void* pAddress;             // 0x8
    };
};

template <class T> class CSArray : public BSTArray<T, BSTArrayHeapAllocator>
{
public:
    const T* Access(CompactingStore::Accessor&) const { return QSize() ? &(*this)[0] : nullptr; }
};

// What the file begins with.
struct FffTriHeaderS
{
    FffTriHeaderS() { ourMemset(this, 0, sizeof(*this)); }

    unsigned int numVtx;             // 0x00
    unsigned int numTri;             // 0x04
    unsigned int numQuad;            // 0x08
    unsigned int numVtxLabel;        // 0x0c
    unsigned int numSurfLabel;       // 0x10
    unsigned int numTexPts;          // 0x14
    unsigned int extraInfo;          // 0x18
    unsigned int numDiffMorphs;      // 0x1c
    unsigned int numStatMorphs;      // 0x20
    unsigned int numStatMorphVtx;    // 0x24
    char reserve[16];                // 0x28
};

struct FffTriMorphS
{
    FffTriMorphS() : cType(2) {}

    BSFixedString label;    // 0x0
    unsigned char cType;    // 0x8
};

// A morph that moves vertices by a difference: uiVertCount packed vertices, then uiRunCount codes that say where they belong.
struct FffTriDiffMorphS : public FffTriMorphS
{
    FffTriDiffMorphS() { cType = 0; }

    unsigned int QVertexCount() const { return uiVertCount; }
    const short* AccessVertexBuffer(CompactingStore::Accessor& arAccessor) const { return vtxDelta.Access(arAccessor); }
    const char* AccessRunBuffer(CompactingStore::Accessor& arAccessor) const
    {
        const short* pdata = AccessVertexBuffer(arAccessor);
        return pdata ? reinterpret_cast<const char*>(pdata + 3 * QVertexCount()) : nullptr;
    }

    CSArray<short> vtxDelta;         // 0x10
    float fScale;                    // 0x28
    unsigned int uiVertCount;        // 0x2c
    unsigned int uiDestVertCount;    // 0x30
    unsigned int uiRunCount;         // 0x34
};

// A morph that puts additional vertices in the place of others.
struct FffTriStatMorphS : public FffTriMorphS
{
    FffTriStatMorphS() { cType = 1; }

    const unsigned int* AccessVertexBuffer(CompactingStore::Accessor& arAccessor) const { return vtxIdxList.Access(arAccessor); }

    unsigned int firstVtxOffset;         // 0x10
    CSArray<unsigned int> vtxIdxList;    // 0x18
};

struct FffTriFileDataS
{
    CSArray<FffTriDiffMorphS> diffMorphList;       // 0x00
    CSArray<FffTriStatMorphS> statMorphList;       // 0x18
    CSArray<FR2Vect3TC<float> > AdditionalVertA;    // 0x30
};

void RunLengthEncode(BSScrapArray<ShortVert>& arVertA, unsigned int auiDestVertCount, BSScrapArray<char>& arRunCodeA, unsigned int& aruiVertCount,
    unsigned int& aruiRunCount, float afScale);

// Reads the morphs of a head from a .tri file. The triangles, labels and texture coordinates in the file are skipped.
// auiBaseVerts: number of vertices of the model when it is known, otherwise 0.
// src: PC_PDB_2019 0x142934c40
bool fffReadTriFile(FutBinaryFileC& file, FffTriFileDataS& triData, unsigned int auiBaseVerts)
{
    FffTriHeaderS triHdr;
    if (!file.readHeader(&triHdr, 1, sizeof(triHdr)))
        return false;

    BSScrapArray<FR2Vect3TC<float> > vtxList;
    vtxList.SetSize(triHdr.numVtx + triHdr.numStatMorphVtx);
    triData.diffMorphList.SetSize(triHdr.numDiffMorphs);
    triData.statMorphList.SetSize(triHdr.numStatMorphs);
    if (triHdr.numVtx + triHdr.numStatMorphVtx && !file.read(&vtxList[0], sizeof(FR2Vect3TC<float>), triHdr.numVtx + triHdr.numStatMorphVtx))
        return false;

    if (triHdr.numTri)
    {
        FR2Vect3TC<int> tmp(0);
        for (unsigned int I = 0; I < triHdr.numTri; ++I)
        {
            if (!file.read(&tmp, sizeof(tmp), 1))
                return false;
        }
    }
    if (triHdr.numQuad)
    {
        FutVect4TC<int> tmp(0);
        for (unsigned int I = 0; I < triHdr.numQuad; ++I)
        {
            if (!file.read(&tmp, sizeof(tmp), 1))
                return false;
        }
    }

    char vec[260];
    for (unsigned int nn = 0; nn < triHdr.numVtxLabel; ++nn)
    {
        unsigned int index;
        unsigned int uitmp;
        if (!file.read(&index, sizeof(index), 1))
            return false;
        if (!file.read(&uitmp, sizeof(uitmp), 1))
            return false;
        if (uitmp && !file.read(vec, 1, uitmp))
            return false;
    }
    for (unsigned int nn = 0; nn < triHdr.numSurfLabel; ++nn)
    {
        unsigned int index;
        unsigned int uitmp;
        if (!file.read(&index, sizeof(index), 1))
            return false;
        FR2Vect3TC<float> tmp(0.0f);
        if (!file.read(&tmp, sizeof(tmp), 1))
            return false;
        if (!file.read(&uitmp, sizeof(uitmp), 1))
            return false;
        if (uitmp && !file.read(vec, 1, uitmp))
            return false;
    }

    if (triHdr.extraInfo & 1)
    {
        if (triHdr.numTexPts == 0)
        {
            FR2Vect2TC<float> tmp(0.0f);
            for (unsigned int I = 0; I < triHdr.numVtx; ++I)
            {
                if (!file.read(&tmp, sizeof(tmp), 1))
                    return false;
            }
        }
        else
        {
            FR2Vect2TC<float> tmp2(0.0f);
            for (unsigned int I = 0; I < triHdr.numTexPts; ++I)
            {
                if (!file.read(&tmp2, sizeof(tmp2), 1))
                    return false;
            }
            FR2Vect3TC<int> tmp3(0);
            for (unsigned int I = 0; I < triHdr.numTri; ++I)
            {
                if (!file.read(&tmp3, sizeof(tmp3), 1))
                    return false;
            }
            FutVect4TC<int> tmp4(0);
            for (unsigned int I = 0; I < triHdr.numQuad; ++I)
            {
                if (!file.read(&tmp4, sizeof(tmp4), 1))
                    return false;
            }
        }
    }

    if (triHdr.numDiffMorphs)
    {
        BSScrapArray<ShortVert> shortVertA(triHdr.numVtx, triHdr.numVtx);
        BSScrapArray<char> runCodeA(triHdr.numVtx, triHdr.numVtx);
        unsigned int uinumModel = triHdr.numVtx;
        if (auiBaseVerts && auiBaseVerts < uinumModel)
            uinumModel = auiBaseVerts;

        CompactingStore::Accessor dmAccessor;
        FffTriDiffMorphS* pmorphBase = const_cast<FffTriDiffMorphS*>(triData.diffMorphList.Access(dmAccessor));
        unsigned int uitmp;
        for (unsigned int nn = 0; nn < triHdr.numDiffMorphs; ++nn)
        {
            FffTriDiffMorphS& rmorph = pmorphBase[nn];
            rmorph.uiDestVertCount = uinumModel;
            if (!file.read(&uitmp, sizeof(uitmp), 1))
                return false;
            if (uitmp)
            {
                if (!file.read(vec, 1, uitmp))
                    return false;
                if (uitmp > 1)
                    rmorph.label = vec;
            }
            if (!file.read(&rmorph.fScale, sizeof(rmorph.fScale), 1))
                return false;
            if (!file.read(&shortVertA[0], sizeof(short), 3 * shortVertA.QSize()))
                return false;

            rmorph.uiVertCount = 0;
            rmorph.uiRunCount = 0;
            if (uinumModel)
            {
                unsigned int uivertCount, uirunCount;
                {
                    unsigned int vertCount = 0;
                    uirunCount = 0;
                    RunLengthEncode(shortVertA, uinumModel, runCodeA, vertCount, uirunCount, rmorph.fScale);
                    uivertCount = vertCount;
                }
                rmorph.uiVertCount = uivertCount;
                rmorph.uiRunCount = uirunCount;
                const size_t runBytes = uirunCount;

                // The codes follow the vertices, rounded up to a whole short.
                const unsigned int uinewSize = static_cast<unsigned int>(3 * uivertCount + (uirunCount + sizeof(short) - 1) / sizeof(short));
                rmorph.vtxDelta.SetSize(uinewSize);
                const unsigned int vertBytes = uivertCount * sizeof(ShortVert);
                if (vertBytes)
                {
                    CompactingStore::Accessor access;
                    short* pdest = const_cast<short*>(rmorph.AccessVertexBuffer(access));
                    memcpy_s(pdest, vertBytes, &shortVertA[0], vertBytes);
                }
                if (uirunCount)
                {
                    CompactingStore::Accessor access;
                    char* pdest = const_cast<char*>(rmorph.AccessRunBuffer(access));
                    memcpy_s(pdest, runBytes, &runCodeA[0], runBytes);
                }
            }
        }
    }

    unsigned int uiminimumModelVertex = static_cast<unsigned int>(-1);
    if (triHdr.numStatMorphs)
    {
        CompactingStore::Accessor smAccessor;
        FffTriStatMorphS* psmBase = const_cast<FffTriStatMorphS*>(triData.statMorphList.Access(smAccessor));
        unsigned int morphVtxOffset = triHdr.numVtx;
        for (unsigned int nn = 0; nn < triHdr.numStatMorphs; ++nn)
        {
            unsigned int uitmp;
            if (!file.read(&uitmp, sizeof(uitmp), 1))
                return false;
            if (uitmp)
            {
                if (!file.read(vec, 1, uitmp))
                    return false;
                if (uitmp > 1)
                    psmBase[nn].label = vec;
            }
            psmBase[nn].firstVtxOffset = morphVtxOffset;
            FffTriStatMorphS& rmorph = psmBase[nn];
            if (morphVtxOffset < uiminimumModelVertex)
                uiminimumModelVertex = morphVtxOffset;
            if (!file.read(&uitmp, sizeof(uitmp), 1))
                return false;
            rmorph.vtxIdxList.SetSize(uitmp);
            if (uitmp)
            {
                CompactingStore::Accessor access;
                unsigned int* pdest = const_cast<unsigned int*>(rmorph.AccessVertexBuffer(access));
                if (!file.read(pdest, sizeof(unsigned int), uitmp))
                    return false;
            }
            morphVtxOffset += uitmp;
        }
        if (morphVtxOffset != triHdr.numVtx + triHdr.numStatMorphVtx)
        {
            futSetLastError(FUTERR_FILE_CORRUPT, file.getFileName());
            return false;
        }
    }

    const unsigned int uinumVerts = vtxList.QSize();
    uiminimumModelVertex = BSMIN(uinumVerts, uiminimumModelVertex);
    const unsigned int uinumModel = auiBaseVerts ? auiBaseVerts : uiminimumModelVertex;
    if (uinumModel && uinumVerts > uinumModel && uinumModel == uiminimumModelVertex)
    {
        const unsigned int uifinalAdditionalVertexCount = uinumVerts - uinumModel;
        if (uifinalAdditionalVertexCount)
        {
            triData.AdditionalVertA.SetSize(uifinalAdditionalVertexCount);
            CompactingStore::Accessor access;
            FR2Vect3TC<float>* pdata = const_cast<FR2Vect3TC<float>*>(triData.AdditionalVertA.Access(access));
            for (unsigned int I = 0; I < triData.AdditionalVertA.QSize(); ++I, ++uiminimumModelVertex)
                pdata[I] = vtxList[uiminimumModelVertex];
        }
    }
    return true;
}
