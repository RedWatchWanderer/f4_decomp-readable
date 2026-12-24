// Functions of Havok/common/serialize/data/dict/hkDataObjectDict in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <new>

// @f4 0x1417d1ea0
namespace ns_VariableIntArrayImplementation_asInt64 {
struct View {
    char unk00[0x18];
    int kind;           // 18
    int unk1c;          // 1c
    int* small;         // 20
    void* unk28;        // 28
    long long* large;   // 30
};

// src: reasoned; element i of the 32-bit table (kind 0, widened) or the 64-bit table (kind 1), else 0. Name unknown.
long long VariableIntArrayImplementation_asInt64(const View* view, int i)
{
    switch (view->kind) {
    case 0:
        return view->small[i];
    case 1:
        return view->large[i];
    }
    return 0;
}
}   // namespace ns_VariableIntArrayImplementation_asInt64

// @f4 0x1417d1f50
namespace ns_VariableIntArrayImplementation_asInt {
struct View {
    char unk00[0x18];
    int kind;           // 18
    int unk1c;          // 1c
    int* small;         // 20
    void* unk28;        // 28
    long long* large;   // 30
};

// src: reasoned; element i as 32 bits from the 32-bit table (kind 0) or the 64-bit table (kind 1), else 0. Name unknown.
int VariableIntArrayImplementation_asInt(const View* view, int i)
{
    switch (view->kind) {
    case 0:
        return view->small[i];
    case 1:
        return (int)view->large[i];
    }
    return 0;
}
}   // namespace ns_VariableIntArrayImplementation_asInt
