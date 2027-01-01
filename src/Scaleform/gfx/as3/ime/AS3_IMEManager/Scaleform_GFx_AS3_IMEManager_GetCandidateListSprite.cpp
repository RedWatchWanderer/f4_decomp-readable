#include "f4_common.h"

// src: PC_PDB_2019 0x14241abc0

namespace Scaleform {
namespace GFx {

class Sprite;

class Value {
    char pad00[8];
public:
    unsigned int Type;   // +8
    char pad0c[0x18];
};

namespace AS3 {

class Value;
struct IMEManager;

class MovieRoot {
public:
    // ?GFxValue2ASValue@MovieRoot@AS3@GFx@Scaleform@@QEAAXAEBVValue@34@PEAV5234@@Z
    void GFxValue2ASValue(Scaleform::GFx::Value const& v, Value* out);
};

class Value {
public:
    int Flags;                 // +0x00
    char pad04[4];
    unsigned long long Bonus;  // +0x08
    void* m_obj;                // +0x10
    char pad18[8];
private:
    void ReleaseWeakRef();      // ?ReleaseWeakRef@Value@AS3@GFx@Scaleform@@AEAAXXZ
    friend struct ::Scaleform::GFx::AS3::IMEManager;
};

} // namespace AS3

namespace AS3 {

struct RootHolder {
    char pad00[0x18];
    MovieRoot* pASMovieRoot;             // +0x18
};

struct IMEManager {
    char pad00[0x20];
    RootHolder* pMovie;           // +0x20
    char pad28[0x78];                   // to 0xa0
    unsigned int UnsupportedIMEWindowsFlag;         // +0xa0
    char pad_a4[4];
    void* pLog;                       // +0xa8
    long long m_candidateListState;     // +0xb0 (8 bytes)
    ::Scaleform::GFx::Value m_candListVal;  // +0xb8
    char pad_d8[8];

    // src: PC_PDB_2019 0x14241abc0
    Sprite* GetCandidateListSprite();
};

} // namespace AS3

namespace AS3 {

struct ObjHolder {
    char pad00[0x28];
    void* m_dispObj;        // +0x28
    char pad30[0x30];       // to +0x60
    Sprite* m_sprite;       // +0x60
};

struct DispObj {
    char pad00[0x70];
    unsigned char m_flags;  // +0x70
    char pad71[7];
    unsigned int m_type;    // +0x78
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* obj);

// src: PC_PDB_2019 0x14241abc0
Scaleform::GFx::Sprite* Scaleform::GFx::AS3::IMEManager::GetCandidateListSprite()
{
    typedef Scaleform::GFx::AS3::Value ASValue;
    typedef Scaleform::GFx::AS3::ObjHolder ObjHolder;
    typedef Scaleform::GFx::AS3::DispObj DispObj;

    if ((m_candListVal.Type & 0x8f) == 1)
        return 0;

    Scaleform::GFx::AS3::MovieRoot* root = pMovie->pASMovieRoot;

    ASValue pdestVal;
    pdestVal.Flags = 0;
    pdestVal.Bonus = 0;
    root->GFxValue2ASValue(m_candListVal, &pdestVal);

    Sprite* result = 0;
    int type = pdestVal.Flags;
    unsigned int low = (unsigned int)type & 0x1f;
    switch (low) {
    case 12: case 13: case 14: case 15:
        {
            ObjHolder* holder = (ObjHolder*)pdestVal.m_obj;
            DispObj* disp = (DispObj*)holder->m_dispObj;
            unsigned int ot = disp->m_type - 0x11;
            if (ot < 0xc) {
                unsigned char f = disp->m_flags;
                f >>= 5;
                f = (unsigned char)~f;
                if (f & 1)
                    result = holder->m_sprite;
            }
        }
        break;
    default:
        break;
    }

    if ((int)low > 9) {
        unsigned int hi = (unsigned int)type >> 9;
        unsigned char bit = (unsigned char)(hi & 1);
        if (bit)
            pdestVal.ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&pdestVal);
    }
    return result;
}
