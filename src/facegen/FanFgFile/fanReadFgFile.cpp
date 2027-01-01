#include "f4_common.h"
#include <string>
#include "MemoryManager.h"

typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > Str;

template <class T> class FR2MatrixVTC { char storage[32]; };

class FutBinaryFileC {
public:
    FutBinaryFileC(const Str&);
    virtual ~FutBinaryFileC();
    virtual bool openForRead(const Str&);
private:
    char m_data[72];
};

inline void operator delete(void* p) throw()
{
    MemoryManager::Instance().Deallocate(p, false);
}

extern "C" bool readCoordData(void*, unsigned int&, unsigned int&, unsigned int&, unsigned int&,
    FR2MatrixVTC<float>&, FR2MatrixVTC<float>&, FR2MatrixVTC<float>&, FR2MatrixVTC<float>&);

// src: PC_PDB_2019 0x14292f400
bool fanReadFgFile(const Str& fname, unsigned int& egmKey, unsigned int& egtKey, FR2MatrixVTC<float> (* const coord)[2])
{
    FutBinaryFileC bfile(Str("FRFG0001"));
    bool result;
    if (!bfile.openForRead(fname)) {
        result = false;
    } else {
        unsigned int dum1;
        unsigned int dum2;
        result = readCoordData(&bfile, egmKey, egtKey, dum1, dum2,
            coord[0][0], coord[0][1], coord[1][0], coord[1][1]);
    }
    return result;
}
