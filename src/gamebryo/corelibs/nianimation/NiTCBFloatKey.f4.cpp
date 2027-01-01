// Functions of gamebryo/corelibs/nianimation/NiTCBFloatKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <type_traits>
#include <new>
#include "NiPoint3.h"
#include "shared/NiBinaryStream.h"

// @f4 0x141c52340  gamebryo/corelibs/nianimation/NiTCBFloatKey.cpp:206
namespace ns_NiTCBFloatKey_CreateFromStream {
// src: RTTI
class NiStream {
public:
    std::aligned_storage<0x398, 8>::type streamState;
    NiBinaryStream* m_pkIstr;

    void ReadFloat(float& value)
    {
        m_pkIstr->Read(&value, sizeof(value));
    }
};

// src: reasoned from the streamed value and the three interpolation parameters
struct TCBFloatKey {
    TCBFloatKey() throw() : time(-1.0f) {}
    ~TCBFloatKey() {}

    static void* operator new[](size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    static void operator delete[](void* memory, size_t size);

    float time;
    float value;
    float tension;
    float continuity;
    float bias;
    float incomingTangent;
    float outgoingTangent;
};

void NiFloatKey_LoadBinary(TCBFloatKey* key, NiStream* stream);

// src: reasoned as loading an array of interpolation keys
TCBFloatKey* NiTCBFloatKey_CreateFromStream(NiStream& stream, uint32_t uiNumKeys)
{
    TCBFloatKey* pkTCBFloatKeys = new TCBFloatKey[uiNumKeys];
    for (uint32_t index = 0; index < uiNumKeys; ++index) {
        TCBFloatKey& key = pkTCBFloatKeys[index];
        NiFloatKey_LoadBinary(&key, &stream);
        stream.ReadFloat(key.tension);
        stream.ReadFloat(key.continuity);
        stream.ReadFloat(key.bias);
    }
    return pkTCBFloatKeys;
}
}   // namespace ns_NiTCBFloatKey_CreateFromStream

// @f4 0x141c526a0  gamebryo/corelibs/nianimation/NiTCBFloatKey.cpp:81
// src: PDB 1.10.155 name NiTCBFloatKey::CreateArray.

struct Elem {
    void* operator new[](size_t bytes)
    {
        return MemoryManager::Instance().Allocate(bytes, 0, false);
    }

    void operator delete[](void*) {}

    uint32_t value;
    uint32_t pad[6];

    Elem() : value(0xbf800000U) {}
    ~Elem() {}
};

// Allocates an array of 28-byte elements initialized to -1.0f using MemoryManager.
Elem* NiTCBFloatKey_CreateArray(uint32_t count)
{
    return new Elem[count];
}
