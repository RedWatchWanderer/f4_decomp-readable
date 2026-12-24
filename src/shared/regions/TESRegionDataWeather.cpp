// Functions of shared/regions/TESRegionDataWeather in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x140290900
namespace ns_TESRegionDataWeather_ctor_void {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
void TESRegionData_ctor_void(Object* apThis);
extern void* TESRegionDataWeather_vftable[];
void TESWeatherList_ctor(void* apThis);

Object* TESRegionDataWeather_ctor_void(Object* apThis)
{
	TESRegionData_ctor_void(apThis);
	apThis->pVtable = TESRegionDataWeather_vftable;
	TESWeatherList_ctor(&apThis->k10);
	return apThis;
}
}   // namespace ns_TESRegionDataWeather_ctor_void

// @f4 0x140290930
namespace ns_TESRegionDataWeather_ctor_TESRegionDataWeather {
struct WeatherList
{
    void* entries;
    uint32_t count;
    uint32_t capacity;
};

class RegionData;
void TESRegionData_ctor_TESRegionData(RegionData* data, const RegionData& source) throw();
void TESWeatherList_ctor(WeatherList* list) throw();
void TESWeatherList_CopyComponent(WeatherList* list, const WeatherList& source, uint32_t startIndex) throw();

class __declspec(novtable) RegionData
{
public:
    virtual ~RegionData();
    RegionData(const RegionData& source) throw() { TESRegionData_ctor_TESRegionData(this, source); }

    uint8_t flags;
    uint8_t priority;
    bool overrideData;
    uint32_t regionMask;
};

class TESRegionDataWeather : public RegionData
{
public:
    virtual ~TESRegionDataWeather();
    TESRegionDataWeather(const TESRegionDataWeather& source) throw() : RegionData(source)
    {
        TESWeatherList_ctor(&weather);
        TESWeatherList_CopyComponent(&weather, source.weather, 0);
    }

    TESRegionDataWeather* TESRegionDataWeather_ctor_TESRegionDataWeather(const TESRegionDataWeather& source);
    WeatherList weather;
};

TESRegionDataWeather* TESRegionDataWeather::TESRegionDataWeather_ctor_TESRegionDataWeather(const TESRegionDataWeather& source)
{
    this->TESRegionDataWeather::TESRegionDataWeather(source);
    return this;
}
}   // namespace ns_TESRegionDataWeather_ctor_TESRegionDataWeather

// @f4 0x140290990
namespace ns_TESRegionDataWeather_ctor_TESRegionData {
uint64_t TESRegionData_ctor_TESRegionData();
uint64_t TESWeatherList_ctor(uint64_t);
class DispatchInterface_41 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t TESWeatherList_CopyComponent(uint64_t, uint64_t, uint32_t);

extern unsigned char TESRegionDataWeather_vftable[];

uint64_t TESRegionDataWeather_ctor_TESRegionData(uint64_t arg1, uint64_t arg2)
{
    TESRegionData_ctor_TESRegionData();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(TESRegionDataWeather_vftable);
    TESWeatherList_ctor(arg1 + 0x10);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value4));
    const uint8_t value6 = *reinterpret_cast<const uint8_t*>(arg2 + 0xa);
    *reinterpret_cast<uint8_t*>(arg1 + 0xa) = static_cast<uint8_t>(static_cast<uint32_t>(value6));
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_41*>(arg2)->Invoke();
    if (static_cast<uint32_t>(callResult3) != 3) {
        return arg1;
    }
    TESWeatherList_CopyComponent(arg1 + 0x10, arg2 + 0x10, 0);
    return arg1;
}
}   // namespace ns_TESRegionDataWeather_ctor_TESRegionData

// @f4 0x140290a10
namespace ns_TESRegionDataWeather_LoadRegionDataWeather {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void TESWeatherList_LoadWeatherListChunk(void*);

void TESRegionDataWeather_LoadRegionDataWeather(Object* apArg1)
{
    TESWeatherList_LoadWeatherListChunk(&apArg1->m10);
}
}   // namespace ns_TESRegionDataWeather_LoadRegionDataWeather

// @f4 0x140290a20
namespace ns_TESRegionDataWeather_GetID {
class TESRegionDataWeather;

unsigned int TESRegionDataWeather_GetID(const TESRegionDataWeather*)
{
    return 0x3u;
}
}   // namespace ns_TESRegionDataWeather_GetID

// @f4 0x140290a30
namespace ns_TESRegionDataWeather_Copy {
struct Result1;
struct Object;

struct Member10_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	char pad08[0x8];
	Member10_Result1 k10;
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* TESRegionDataWeather_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void TESRegionData_ctor_TESRegionData(Result1*, Object*);
void TESWeatherList_ctor(void*);
void TESWeatherList_CopyComponent(void*, void*, unsigned int);

Result1* TESRegionDataWeather_Copy(Object* apThis)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x20, 0, false));
	if (r1)
	{
	TESRegionData_ctor_TESRegionData(r1, apThis);
	r1->pVtable = TESRegionDataWeather_vftable;
	TESWeatherList_ctor(&r1->k10);
	TESWeatherList_CopyComponent(&r1->k10, &apThis->k10, 0);
	return r1;
	}
	return r1;
}
}   // namespace ns_TESRegionDataWeather_Copy

// @f4 0x140290ad0
namespace ns_TESRegionDataWeather_Blend {
struct TESRegionDataGrass_Blend_Object;

typedef TESRegionDataGrass_Blend_Object* (*TESRegionDataGrass_Blend_Vfunc20)(TESRegionDataGrass_Blend_Object*);
typedef void (*TESRegionDataGrass_Blend_Vfunc30)(TESRegionDataGrass_Blend_Object*, void*, uint32_t);

struct TESRegionDataGrass_Blend_Vtable {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    TESRegionDataGrass_Blend_Vfunc20 func20;
    uint64_t unk28;
    TESRegionDataGrass_Blend_Vfunc30 func30;
};

struct TESRegionDataGrass_Blend_Object {
    TESRegionDataGrass_Blend_Vtable* vtable;
};

extern "C" TESRegionDataGrass_Blend_Object* TESRegionDataWeather_Blend(TESRegionDataGrass_Blend_Object* self, void* param)
{
    TESRegionDataGrass_Blend_Object* result = self->vtable->func20(self);
    TESRegionDataGrass_Blend_Vtable* vt = result->vtable;
    vt->func30(result, param, 2);
    return result;
}
}   // namespace ns_TESRegionDataWeather_Blend

// @f4 0x140290c70
namespace ns_TESRegionDataWeather_Validate {
struct S {
    char pad00[0x10];
    uint64_t a10;
    uint64_t a18;
};

bool TESRegionDataWeather_Validate(S* self)
{
    int empty = (self->a18 == 0) && (self->a10 == 0);
    return !((unsigned char)empty);
}
}   // namespace ns_TESRegionDataWeather_Validate

// @f4 0x140290c90
namespace ns_TESRegionDataWeather_dtor {
extern "C" {
    void TESWeatherList_dtor(void* param);
    void TESRegionData_dtor(void* param);
}

extern "C" {
    const void* TESRegionDataWeather_vftable[];
}

void TESRegionDataWeather_dtor(void* param) {
    *(const void**)param = TESRegionDataWeather_vftable;
    TESWeatherList_dtor((uint8_t*)param + 0x10);
    TESRegionData_dtor(param);
}
}   // namespace ns_TESRegionDataWeather_dtor

// @f4 0x140290cc0
namespace ns_TESRegionDataWeather_scalar_deleting_dtor {
class TESRegionDataWeather;
struct RegionWeatherList;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void TESWeatherList_dtor(RegionWeatherList* weather);
void TESRegionData_dtor(TESRegionDataWeather* regionData);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct RegionWeatherList
{
    void* first;
};

class TESRegionDataWeather
{
    void* regionDataState;
    RegionWeatherList weather;

public:
    virtual ~TESRegionDataWeather()
    {
        TESWeatherList_dtor(&weather);
        TESRegionData_dtor(this);
    }
};

TESRegionDataWeather* TESRegionDataWeather_scalar_deleting_dtor(TESRegionDataWeather* regionData, unsigned int flags)
{
    regionData->TESRegionDataWeather::~TESRegionDataWeather();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, regionData, false);
    }
    return regionData;
}
}   // namespace ns_TESRegionDataWeather_scalar_deleting_dtor
