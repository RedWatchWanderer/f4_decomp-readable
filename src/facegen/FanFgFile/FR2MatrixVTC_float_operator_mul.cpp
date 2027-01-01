// permuter: matched under flags: /O2 /GS- /MD /EHsc /GR /fp:fast
// src: PC_PDB_2019 0x142932f40
#include "MemoryManager.h"
#include <vector>
#include <string.h>

extern __declspec(thread) unsigned int etMemContextS;

void fr2Assert(const char* __restrict file, int line);

inline void operator delete(void* memory)
{
    if (memory != 0)
        MemoryManager::Instance().Deallocate(memory, false);
}

struct FR2AllocTagScope {
    unsigned int prev;
    FR2AllocTagScope(unsigned int tag)
    {
        prev = etMemContextS;
        etMemContextS = tag;
    }
    ~FR2AllocTagScope()
    {
        etMemContextS = prev;
    }
};

template <class T>
class FR2MatrixVTC {
public:
    std::vector<T> data;
    unsigned int nrows;
    unsigned int ncols;

    FR2MatrixVTC() : data(), nrows(0), ncols(0) {}

    FR2MatrixVTC(unsigned int rows, unsigned int cols)
        : data(), nrows(rows), ncols(cols)
    {
        data.resize(nrows * ncols);
    }

    FR2MatrixVTC(const FR2MatrixVTC& other)
        : data(), nrows(other.nrows), ncols(other.ncols)
    {
        FR2AllocTagScope tag(0x4d);
        data.resize(nrows * ncols);
        if (data.size() != 0 && other.data.size() != 0)
            memcpy(&data[0], &other.data[0], ncols * nrows * sizeof(T));
    }

    ~FR2MatrixVTC() {}

    T* rowPtr(unsigned int row) { return &data[(size_t)row * ncols]; }
    const T* rowPtr(unsigned int row) const { return &data[(size_t)row * ncols]; }

    FR2MatrixVTC<T> operator*(const FR2MatrixVTC<T>& m) const;
};

template <class T>
FR2MatrixVTC<T> FR2MatrixVTC<T>::operator*(const FR2MatrixVTC<T>& m) const
{
    if (ncols != m.nrows)
        fr2Assert("g:\\_f4\\code\\gamesln\\facegen\\matrixVT.hpp", 0x11a);
    FR2MatrixVTC<T> newMat(nrows, m.ncols);
    for (unsigned int ii = 0; ii < nrows; ++ii) {
        for (unsigned int jj = 0; jj < m.ncols; ++jj) {
            T* out = newMat.rowPtr(ii);
            out[jj] = 0;
            unsigned int kk = 0;
            if (kk < ncols) {
                do {
                    const T* rA = rowPtr(ii);
                    const T* rB = m.rowPtr(kk);
                    // Q14: const-ref alias orders commutative mulss to match rB[jj] * rA[kk]
                    const T& a = rA[kk];
                    T& cell = out[jj];
                    cell += *(rB + jj) * a;
                    ++kk;
                } while (kk < ncols);
            }
        }
    }
    return newMat;
}

template class FR2MatrixVTC<float>;
