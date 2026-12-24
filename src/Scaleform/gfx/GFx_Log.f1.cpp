// Functions of Scaleform/gfx/GFx_Log in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142129e50
namespace ns_Scaleform_GFx_Format_char_u_int64_Scaleform_Render_Color {
namespace Scaleform {

namespace Render {
class Color {
public:
    uint8_t Blue;
    uint8_t Green;
    uint8_t Red;
    uint8_t Alpha;
};
}

class MsgFormat {
public:
    class Sink {
    public:
        int Kind;
        char* pBuffer;
        uint64_t BufferSize;
    };

    MsgFormat(const Sink& sink) throw();
    virtual ~MsgFormat() throw();
    void Parse(const char* fmt) throw();
    template <class T> void FormatD1(const T& v) throw();
    void FinishFormatD() throw();

private:
    char data[0x3f8];
};

namespace GFx {

extern const char string_2450[];

// src: PC_PDB_2019 0x142129e50
char* Format(char* buf, uint64_t bufSize, const Render::Color& color)
{
    MsgFormat::Sink sink;
    sink.Kind = 2;
    sink.pBuffer = buf;
    sink.BufferSize = bufSize;
    int a = color.Alpha;
    int b = color.Blue;
    int g = color.Green;
    int r = color.Red;
    MsgFormat f(sink);
    f.Parse(string_2450);
    f.FormatD1(r);
    f.FormatD1(g);
    f.FormatD1(b);
    f.FormatD1(a);
    f.FinishFormatD();
    return buf;
}

}
}
}   // namespace ns_Scaleform_GFx_Format_char_u_int64_Scaleform_Render_Color
