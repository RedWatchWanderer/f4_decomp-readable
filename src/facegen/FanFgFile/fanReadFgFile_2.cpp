#include "f4_common.h"
#include <vector>
#include <new>
#include <string>
#include "MemoryManager.h"

void operator delete(void* p)
{
    MemoryManager::Instance().Deallocate(p, false);
}

class BinaryFile {
public:
    virtual ~BinaryFile();
    virtual bool openForRead(const std::string& name);
    virtual bool openForOverwrite(const std::string& name);
    virtual bool openForUpdate(const std::string& name);
    virtual bool openForAppend(const std::string& name);
    virtual bool writeHeader(const void* header, unsigned int size, unsigned int count);
    virtual bool readHeader(void* header, unsigned int size, unsigned int count);
    virtual bool write(const void* data, unsigned int size, unsigned int count);
    virtual bool read(void* data, unsigned int size, unsigned int count);
    virtual bool seek(long offset);
    virtual void close();
    virtual bool valid() const;
};

class _iobuf;
class FutBinaryFileC : public BinaryFile {
public:
    std::string m_fname;
    std::string fileId;
    _iobuf* fptr;
};

template <class T> class FR2MatrixVTC {
public:
    std::vector<T> data;
    unsigned int nrows;
    unsigned int ncols;

    void resize(int rows, int cols)
    {
        nrows = rows;
        ncols = cols;
        data.resize(rows * cols);
    }
    float lengthSqr() const;
    FR2MatrixVTC& operator=(const FR2MatrixVTC& o)
    {
        if (this != &o) {
            nrows = o.nrows;
            ncols = o.ncols;
            data.resize(nrows * ncols);
            memcpy(&data[0], &o.data[0], (nrows * ncols) * sizeof(T));
        }
        return *this;
    }
};

struct CoordMatrix : public FR2MatrixVTC<float>
{
};

bool readCoordData(BinaryFile& file, unsigned int& egmKey, unsigned int& egtKey, unsigned int& numResiduals, unsigned int& detailTexture, CoordMatrix& coord00, CoordMatrix& coord01, CoordMatrix& coord10, CoordMatrix& coord11);

struct FanFgResidualS {
    float resOffset;
    float resScale;
    FR2MatrixVTC<float> resMode[2][2];
};

struct FanFgFileDataS {
    unsigned int egmKey;
    unsigned int egtKey;
    CoordMatrix coord[2][2];
    std::vector<FanFgResidualS> residualCtrls;
    std::vector<unsigned char> detailTexJpeg;
};


// src: PC_PDB_2019 0x14292f560
bool fanReadFgFile(FutBinaryFileC& file, FanFgFileDataS& fgData)
{
    unsigned int detailTexture;
    unsigned int numResiduals;

    if (!readCoordData(file, fgData.egmKey, fgData.egtKey, numResiduals, detailTexture, fgData.coord[0][0], fgData.coord[0][1], fgData.coord[1][0], fgData.coord[1][1]))
        return false;

    std::vector<short> tmpVect;

    fgData.residualCtrls.clear();
    if (numResiduals != 0) {
        fgData.residualCtrls.resize(numResiduals);
        for (unsigned int ii = 0; ii < numResiduals; ++ii) {
            float lenSqrSum = 0.0f;
            for (int type = 0; type < 2; ++type) {
                for (int symm = 0; symm < 2; ++symm) {
                    unsigned int sz = fgData.coord[type][symm].nrows;
                    fgData.residualCtrls[ii].resMode[type][symm].resize(1, sz);
                    tmpVect.resize(sz);
                    if (!file.read(&tmpVect[0], sizeof(short), sz))
                        return false;
                    for (unsigned int pp = 0; pp < sz; ++pp)
                    {
                        short s = tmpVect[pp];
                        FanFgResidualS& r = fgData.residualCtrls[ii];
                        float& dst = r.resMode[type][symm].data[pp];
                        dst = (float)(s * 0.001);
                    }
                    const FR2MatrixVTC<float>& m = fgData.residualCtrls[ii].resMode[type][symm];
                    lenSqrSum += m.lengthSqr();
                }
            }
            fgData.residualCtrls[ii].resScale = 1.0f / lenSqrSum;
            if (!file.read(&fgData.residualCtrls[ii].resOffset, sizeof(float), 1))
                return false;
        }
    }

    fgData.detailTexJpeg.clear();
    if (detailTexture == 1) {
        unsigned int bufferSize;
        if (!file.read(&bufferSize, sizeof(float), 1))
            return false;
        fgData.detailTexJpeg.resize(bufferSize);
        if (!file.read(&fgData.detailTexJpeg[0], sizeof(unsigned char), bufferSize))
            return false;
    }
    return true;
}
