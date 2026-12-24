// Functions of bnet/ConfigurationEntry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <algorithm>
#include <cstring>
#include <atomic>
#include <vector>
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <assert.h>

// @f4 0x1425e8f80
namespace ns_bnet_ConfigurationEntry_ctor {
namespace bnet {

class ConfigurationEntryBase_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor
{
public:
    ConfigurationEntryBase_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor() throw();
    virtual ~ConfigurationEntryBase_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor();

    char pad08[0x78];
};

class ConfigurationEntry : public ConfigurationEntryBase_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor
{
public:
    ConfigurationEntry(uint64_t first, uint64_t second) throw();
    virtual ~ConfigurationEntry();

    uint64_t first;     // 0x80
    uint64_t second;    // 0x88
};

ConfigurationEntry::ConfigurationEntry(uint64_t first, uint64_t second) throw()
    : first(first), second(second)
{
}

}
}   // namespace ns_bnet_ConfigurationEntry_ctor

// @f4 0x1425e9660
namespace ns_bnet_ConfigurationEntry_dtor {
struct DispatchObject { const void* dispatch; };
extern const char bnet_ConfigurationEntry_vftable[];
void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor(DispatchObject* self);

void bnet_ConfigurationEntry_dtor(DispatchObject* self)
{
    self->dispatch = bnet_ConfigurationEntry_vftable;
    bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor(self);
}
}   // namespace ns_bnet_ConfigurationEntry_dtor

// @f4 0x1425ea400
namespace ns_bnet_ConfigurationEntry_GetBooleanValue {
char bnet_ConfigurationEntry_GetBooleanValue(void* self, char* out) { *out = 0; return 0; }
}   // namespace ns_bnet_ConfigurationEntry_GetBooleanValue

// @f4 0x1425ea420
namespace ns_bnet_ConfigurationEntry_GetDeleter {
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void* bnet_ConfigurationEntry_GetDeleter(Obj* self) { return self->m_value; }
}   // namespace ns_bnet_ConfigurationEntry_GetDeleter

// @f4 0x1425ea450
namespace ns_bnet_ConfigurationEntry_GetFloatValue {
float bnet_ConfigurationEntry_GetFloatValue(const void* context, unsigned char* value)
{
    *value = 0x0u;
    return 0.0f;
}
}   // namespace ns_bnet_ConfigurationEntry_GetFloatValue

// @f4 0x1425ea4d0
namespace ns_bnet_ConfigurationEntry_GetIntegerValue {
int bnet_ConfigurationEntry_GetIntegerValue(void* self, char* out) { *out = 0; return 0; }
}   // namespace ns_bnet_ConfigurationEntry_GetIntegerValue

// @f4 0x1425ea510
namespace ns_bnet_ConfigurationEntry_GetLongValue {
int bnet_ConfigurationEntry_GetLongValue(void* self, char* out) { *out = 0; return 0; }
}   // namespace ns_bnet_ConfigurationEntry_GetLongValue

// @f4 0x1425ea550
namespace ns_bnet_ConfigurationEntry_GetName {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* bnet_ConfigurationEntry_GetName(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_ConfigurationEntry_GetName

// @f4 0x1425ea5a0
namespace ns_bnet_ConfigurationEntry_GetStringValue {
extern const char str_empty[]; // ""

// Reasoned: a name provider with no name: empties the buffer and returns "".
struct bnet_ConfigurationEntry_GetStringValue_Provider
{
    const char* bnet_ConfigurationEntry_GetStringValue(char* buffer) const;
};

const char* bnet_ConfigurationEntry_GetStringValue_Provider::bnet_ConfigurationEntry_GetStringValue(char* buffer) const
{
    buffer[0] = 0;
    return str_empty;
}
}   // namespace ns_bnet_ConfigurationEntry_GetStringValue

// @f4 0x1425eaac0
namespace ns_bnet_ConfigurationEntry_SetValue_int {
// Always false (a trivial override).
bool bnet_ConfigurationEntry_SetValue_int()
{
    return false;
}
}   // namespace ns_bnet_ConfigurationEntry_SetValue_int

// @f4 0x1425eaad0
namespace ns_bnet_ConfigurationEntry_SetValue_float {
// Always false (a trivial override).
bool bnet_ConfigurationEntry_SetValue_float()
{
    return false;
}
}   // namespace ns_bnet_ConfigurationEntry_SetValue_float

// @f4 0x1425eaae0
namespace ns_bnet_ConfigurationEntry_SetValue_char {
// Always false (a trivial override).
bool bnet_ConfigurationEntry_SetValue_char()
{
    return false;
}
}   // namespace ns_bnet_ConfigurationEntry_SetValue_char

// @f4 0x1425eaaf0
namespace ns_bnet_ConfigurationEntry_SetValue_int64 {
// Always false (a trivial override).
bool bnet_ConfigurationEntry_SetValue_int64()
{
    return false;
}
}   // namespace ns_bnet_ConfigurationEntry_SetValue_int64

// @f4 0x1425eab00
namespace ns_bnet_ConfigurationEntry_SetValue_bool {
// Always false (a trivial override).
bool bnet_ConfigurationEntry_SetValue_bool()
{
    return false;
}
}   // namespace ns_bnet_ConfigurationEntry_SetValue_bool
