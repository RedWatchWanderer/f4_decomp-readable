#include "shared/bs_operator_new.h"
#include "shared/fut_binary_file.h"

#include <vector>

template <class T> struct FR2MatrixVTC
{
    std::vector<T> data;    // 0x00
    unsigned int nrows;     // 0x18
    unsigned int ncols;     // 0x1c
};

bool readCoordData(FutBinaryFileC& bfile, unsigned int& egmKey, unsigned int& egtKey, unsigned int& numResiduals, unsigned int& detailTexture,
    FR2MatrixVTC<float>& coordGs, FR2MatrixVTC<float>& coordGa, FR2MatrixVTC<float>& coordTs, FR2MatrixVTC<float>& coordTa);

// Reads only the coordinates of a face from the .fg file fname: of the shape (G) and of the texture (T), symmetric (s) and asymmetric (a).
// src: PC_PDB_2019 0x14292f2a0
bool fanReadFgFile(const std::string& fname, unsigned int& egmKey, unsigned int& egtKey, FR2MatrixVTC<float>& coordGs, FR2MatrixVTC<float>& coordGa,
    FR2MatrixVTC<float>& coordTs, FR2MatrixVTC<float>& coordTa)
{
    FutBinaryFileC bfile("FRFG0001");
    if (!bfile.openForRead(fname))
        return false;

    unsigned int dum1;
    unsigned int dum2;
    return readCoordData(bfile, egmKey, egtKey, dum1, dum2, coordGs, coordGa, coordTs, coordTa);
}
