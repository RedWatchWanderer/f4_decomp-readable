// Functions of Scaleform/gfx/GFx_AS3Support in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x1422ed8f0
namespace ns_Scaleform_GFx_AS3Support_ctor {
extern void* Scaleform_GFx_AS3Support_vftable;

namespace Scaleform {

// src: PC_PDB_2019
class RefCountImplCore
{
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore() {}

    volatile int RefCount;
};

namespace GFx {

class LoadProcess;
struct TagInfo;

// src: PC_PDB_2019 0x1421369a0
bool RegisterTagLoader(unsigned tagType, void (*loader)(LoadProcess*, const TagInfo&));

namespace AS3 {
// src: PC_PDB_2019 0x1422eed60
void SymbolClassLoader(LoadProcess* p, const TagInfo& tag);
// src: PC_PDB_2019 0x1422ee9b0
void DoAbcLoader(LoadProcess* p, const TagInfo& tag);
}

// Support state shared by the script back ends; the state type lives after the count.
// src: PC_PDB_2019
class ASSupport : public RefCountImplCore
{
public:
    int SType;
};

// src: PC_PDB_2019
class AS3Support : public ASSupport
{
public:
    AS3Support();
};

// src: PC_PDB_2019 0x1422ed8f0
AS3Support::AS3Support()
{
    SType = 0x27;
    *reinterpret_cast<void**>(this) = &Scaleform_GFx_AS3Support_vftable;
    RegisterTagLoader(76, AS3::SymbolClassLoader);
    RegisterTagLoader(82, AS3::DoAbcLoader);
}

}
}
}   // namespace ns_Scaleform_GFx_AS3Support_ctor

// @f4 0x1422ed980
namespace ns_Scaleform_GFx_AS3_AbcDataBuffer_ctor {
extern void* Scaleform_GFx_AS3_AbcDataBuffer_vftable[];
void Scaleform_String_ctor_Scaleform_String(void*, void*, int, int);
void Scaleform_StringLH_ctor_void(void*);

namespace Scaleform {
class RefCountImplCore {
public:
    volatile int RefCount;
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();
};
}

struct Object_2ed980 : public Scaleform::RefCountImplCore
{
    unsigned char m10;
    uint8_t pad11[0x7];
    int m18;
    unsigned char m1c;
    uint8_t pad1d[0x3];
    unsigned char m20;
    Object_2ed980(void* apArg2, int apArg3, int apArg4);
};
Object_2ed980::Object_2ed980(void* apArg2, int apArg3, int apArg4)
{
        *(void***)this = Scaleform_GFx_AS3_AbcDataBuffer_vftable;
        Scaleform_String_ctor_Scaleform_String(&m10, apArg2, apArg3, apArg4);
        m18 = apArg4;
        m1c = (unsigned char)apArg3;
        Scaleform_StringLH_ctor_void(&m20);
}
}   // namespace ns_Scaleform_GFx_AS3_AbcDataBuffer_ctor
