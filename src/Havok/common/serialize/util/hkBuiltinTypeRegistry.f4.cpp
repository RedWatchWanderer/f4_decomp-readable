// Functions of Havok/common/serialize/util/hkBuiltinTypeRegistry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"

// @f4 0x141505530
namespace ns_hkCreateBuiltInTypeRegistry {
extern void* hkSingleton_hkVtableClassRegistry_s_instance;
extern void* hkSingleton_hkDefaultClassNameRegistry_s_instance;
extern void* hkSingleton_hkTypeInfoRegistry_s_instance;

class hkDefaultBuiltinTypeRegistry : public hkReferencedObject {
public:
    hkDefaultBuiltinTypeRegistry() { init(); }
    virtual ~hkDefaultBuiltinTypeRegistry();

    void init();
};

// src: PC_PDB_2019 0x141505530
hkDefaultBuiltinTypeRegistry* hkCreateBuiltInTypeRegistry()
{
    if (hkSingleton_hkVtableClassRegistry_s_instance && hkSingleton_hkDefaultClassNameRegistry_s_instance && hkSingleton_hkTypeInfoRegistry_s_instance)
        return new hkDefaultBuiltinTypeRegistry();
    return 0;
}
}   // namespace ns_hkCreateBuiltInTypeRegistry
