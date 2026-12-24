// Functions of game/interface/PipboyRadioData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>

// @f4 0x140c4b8a0
namespace ns_PipboyRadioData_ctor {
struct PipboyObject;
struct PipboyDataGroupArg_PipboyDataGroup_ctor;

class PipboyDataGroup {
public:
    PipboyDataGroup(PipboyDataGroupArg_PipboyDataGroup_ctor* manager, PipboyObject* parent);
    virtual ~PipboyDataGroup();
    char groupData[0x90];
};

template <class Event> struct BSTEventSource;
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source);
};

struct RadioManager { struct PipboyFrequencyDetectionEvent; struct PipboyRadioTuningEvent; };

// src: RTTI (PipboyRadioData and its event sink vtable)
class PipboyRadioData : public PipboyDataGroup,
                          public BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>,
                         public BSTEventSink<RadioManager::PipboyRadioTuningEvent> {
public:
    PipboyRadioData(PipboyDataGroupArg_PipboyDataGroup_ctor* manager, PipboyObject* parent);
    virtual ~PipboyRadioData();
    PipboyObject* radioObject;
};

PipboyRadioData::PipboyRadioData(PipboyDataGroupArg_PipboyDataGroup_ctor* manager, PipboyObject* parent)
    : PipboyDataGroup(manager, parent), radioObject(parent)
{
}
}   // namespace ns_PipboyRadioData_ctor

// @f4 0x140c4b900
namespace ns_PipboyRadioData_Populate {
struct ScatterEntry { float freq; uint64_t state; };
struct ScatterTable {
    uint32_t field0; uint32_t count; uint32_t field2; uint32_t field3;
    const void* sentinel; uint8_t pad18[8]; ScatterEntry* entries;
};
struct BSTScatterTableDefaultHashPolicy {};
template <class T, class P> class BSTSet {
public:
    uint64_t header; ScatterTable table;
};
struct PipboyArray { public: void Clear(); };
namespace RadioManager {
void EnumeratePlayerDiscoveredStations(BSTSet<float, BSTScatterTableDefaultHashPolicy>&);
}
extern uint8_t BSTScatterTableKernel_deadbeef_205[];
void RadioManager_RegisterPipboyFrequencyDetectionSink(void*);
void RadioManager_RegisterPipboyRadioTuningSink(void*);
void BSTScatterTableBase_dtor_PipboyRadioData(void*);

class PipboyRadioData {
public:
    uint8_t base[0x98]; uint8_t sink1[8]; uint8_t sink2[8]; PipboyArray& rRadioStations;
private:
    void AddStation(float);
public:
    friend void PipboyRadioData_Populate(PipboyRadioData*, bool);
};

void PipboyRadioData_Populate(PipboyRadioData* radio, bool)
{
    RadioManager_RegisterPipboyFrequencyDetectionSink(radio ? (void*)((char*)radio + 0x98) : nullptr);
    RadioManager_RegisterPipboyRadioTuningSink(radio ? (void*)((char*)radio + 0xa0) : nullptr);
    radio->rRadioStations.Clear();

    BSTSet<float, BSTScatterTableDefaultHashPolicy> radioStations;
    radioStations.table.sentinel = BSTScatterTableKernel_deadbeef_205;
    radioStations.table.count = 0;
    radioStations.table.field2 = 0;
    radioStations.table.field3 = 0;
    radioStations.table.entries = 0;

    RadioManager::EnumeratePlayerDiscoveredStations(radioStations);

    ScatterEntry* block = radioStations.table.entries;
    ScatterEntry* cur = nullptr;
    ScatterEntry* last = nullptr;
    if (block != nullptr) {
        uint32_t count = radioStations.table.count;
        cur = block;
        last = block + count;
        while (block != nullptr) {
            if (cur >= last)
                break;
            if (cur->state != 0)
                break;
            ++cur;
        }
    }

    ScatterEntry* limit = nullptr;
    if (block != nullptr) {
        limit = block + radioStations.table.count;
    }
    if (cur == limit)
        goto done;

    for (;;) {
        radio->AddStation(cur->freq);
        do {
            ++cur;
        } while (cur < last && cur->state == 0);
        if (cur == limit)
            break;
    }

done:
    BSTScatterTableBase_dtor_PipboyRadioData(&radioStations.table);
}
}   // namespace ns_PipboyRadioData_Populate

// @f4 0x140c4ba10
namespace ns_PipboyRadioData_DoClearData {
// PipboyRadioData_DoClearData: passes the call on to the object held at +0xA8.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void PipboyArray_Clear();
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    Inner* inner;  // A8

    void PipboyRadioData_DoClearData();
};

void Object::PipboyRadioData_DoClearData()
{
    inner->PipboyArray_Clear();
}
}   // namespace ns_PipboyRadioData_DoClearData

// @f4 0x140c4ba30
namespace ns_PipboyRadioData_DoClearSink {
extern "C" void RadioManager_UnregisterPipboyFrequencyDetectionSink(void* self);
extern "C" void RadioManager_UnregisterPipboyRadioTuningSink(void* self);

extern "C" void PipboyRadioData_DoClearSink(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* first = (p != nullptr) ? p + 0x98 : (uint8_t*)nullptr;
    RadioManager_UnregisterPipboyFrequencyDetectionSink(first);
    void* second = (p != nullptr) ? p + 0xA0 : (uint8_t*)nullptr;
    RadioManager_UnregisterPipboyRadioTuningSink(second);
}
}   // namespace ns_PipboyRadioData_DoClearSink

// @f4 0x140c4ba80
namespace ns_PipboyRadioData_GetRadioStation {
struct ObjectWithValue28;
struct ArrayHolder {
    uint8_t pad0[0x18];
    void** items;
};
struct Owner {
    uint8_t pad0[0xa8];
    ArrayHolder* holder;
};

uint32_t ReadValue28(const ObjectWithValue28* obj);
uint32_t PipboyValue_GetId(void* item);

void* PipboyRadioData_GetRadioStation(Owner* self, uint32_t key)
{
    void* result = 0;
    uint32_t i = 0;
    if (ReadValue28((const ObjectWithValue28*)self->holder) != 0)
    {
        do
        {
            void* item = self->holder->items[i];
            uint32_t v = PipboyValue_GetId(item);
            if (v == key)
            {
                result = item;
            }
            ++i;
        } while (i < ReadValue28((const ObjectWithValue28*)self->holder));
    }
    return result;
}
}   // namespace ns_PipboyRadioData_GetRadioStation

// @f4 0x142a93e30
namespace ns_init_PipboyRadioData_StationActiveKeySC {
class BSFixedString;

extern BSFixedString PipboyRadioData_StationActiveKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyRadioData_StationActiveKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyRadioData_StationActiveKeySC()
{
    BSFixedString_ctor_char(&PipboyRadioData_StationActiveKeySC, "active");
    atexit_atonexit(atexit_PipboyRadioData_StationActiveKeySC);
}
}   // namespace ns_init_PipboyRadioData_StationActiveKeySC

// @f4 0x142a93e60
namespace ns_init_PipboyRadioData_StationFrequencyKeySC {
class BSFixedString;

extern BSFixedString PipboyRadioData_StationFrequencyKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyRadioData_StationFrequencyKeySC();

// src: The initializer's string literal supplies the name.
void InitializeFrequencyFixedString()
{
    BSFixedString_ctor_char(&PipboyRadioData_StationFrequencyKeySC, "frequency");
    atexit_atonexit(atexit_PipboyRadioData_StationFrequencyKeySC);
}
}   // namespace ns_init_PipboyRadioData_StationFrequencyKeySC

// @f4 0x142a93e90
namespace ns_init_PipboyRadioData_StationInRangeKeySC {
class BSFixedString;

extern BSFixedString PipboyRadioData_StationInRangeKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyRadioData_StationInRangeKeySC();

// src: The initializer's string literal supplies the name.
void InitializeInRangeFixedString()
{
    BSFixedString_ctor_char(&PipboyRadioData_StationInRangeKeySC, "inRange");
    atexit_atonexit(atexit_PipboyRadioData_StationInRangeKeySC);
}
}   // namespace ns_init_PipboyRadioData_StationInRangeKeySC

// @f4 0x142a93ec0
namespace ns_init_PipboyRadioData_StationNameKeySC {
class BSFixedString;

extern BSFixedString PipboyRadioData_StationNameKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyRadioData_StationNameKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyRadioData_StationNameKeySC()
{
    BSFixedString_ctor_char(&PipboyRadioData_StationNameKeySC, "text");
    atexit_atonexit(atexit_PipboyRadioData_StationNameKeySC);
}
}   // namespace ns_init_PipboyRadioData_StationNameKeySC

// @f4 0x142bd4620
namespace ns_atexit_PipboyRadioData_StationActiveKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyRadioData_StationActiveKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyRadioData_StationActiveKeySC() { BSFixedString_dtor(&PipboyRadioData_StationActiveKeySC); }
}   // namespace ns_atexit_PipboyRadioData_StationActiveKeySC

// @f4 0x142bd4630
namespace ns_atexit_PipboyRadioData_StationFrequencyKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyRadioData_StationFrequencyKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyRadioData_StationFrequencyKeySC() { BSFixedString_dtor(&PipboyRadioData_StationFrequencyKeySC); }
}   // namespace ns_atexit_PipboyRadioData_StationFrequencyKeySC

// @f4 0x142bd4640
namespace ns_atexit_PipboyRadioData_StationInRangeKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyRadioData_StationInRangeKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyRadioData_StationInRangeKeySC() { BSFixedString_dtor(&PipboyRadioData_StationInRangeKeySC); }
}   // namespace ns_atexit_PipboyRadioData_StationInRangeKeySC

// @f4 0x142bd4650
namespace ns_atexit_PipboyRadioData_StationNameKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyRadioData_StationNameKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyRadioData_StationNameKeySC() { BSFixedString_dtor(&PipboyRadioData_StationNameKeySC); }
}   // namespace ns_atexit_PipboyRadioData_StationNameKeySC
