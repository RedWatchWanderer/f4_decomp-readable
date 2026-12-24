// Functions of bspathfinding/MovementHandlerAgentStorePlannerOutput in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x1425509b0
namespace ns_MovementHandlerAgentStorePlannerOutput_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x8];
    float m30; // +0x30
    float m34; // +0x34
    float m38; // +0x38
    uint8_t pad3c[0x4];
    int m40; // +0x40
    uint8_t pad44[0xc];
    float m50; // +0x50
    float m54; // +0x54
    float m58; // +0x58
    uint8_t pad5c[0x4];
    void* m60; // +0x60
};

extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern unsigned char MovementHandlerAgentStorePlannerOutput_vftable[];
extern unsigned char MovementHandlerAgentStorePlannerOutput_vftable_2[];
extern unsigned char MovementHandlerAgentStorePlannerOutput_vftable_3[];
void MovementHandlerAgent_ctor(void*);

void* MovementHandlerAgentStorePlannerOutput_ctor(Object* apArg1)
{
    MovementHandlerAgent_ctor(apArg1);
    apArg1->m0 = MovementHandlerAgentStorePlannerOutput_vftable;
    apArg1->m18 = MovementHandlerAgentStorePlannerOutput_vftable_2;
    apArg1->m20 = MovementHandlerAgentStorePlannerOutput_vftable_3;
    apArg1->m30 = NiPoint3_ZERO_2;
    apArg1->m34 = NiPoint3_ZERO_y;
    apArg1->m38 = NiPoint3_ZERO_z;
    (&apArg1->m40)[0] = 0;
    apArg1->m50 = NiPoint3_ZERO_2;
    apArg1->m54 = NiPoint3_ZERO_y;
    (&apArg1->m58)[0] = NiPoint3_ZERO_z;
    apArg1->m60 = 0;
    return apArg1;
}
}   // namespace ns_MovementHandlerAgentStorePlannerOutput_ctor

// @f4 0x142550a50
namespace ns_MovementHandlerAgentStorePlannerOutput_QClassAgentType {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t S4_MovementHandlerAgentStorePlannerOutput;
extern FixedString typeString_MovementHandlerAgentStorePlannerOutput;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_MovementHandlerAgentStorePlannerOutput_QClassAgentType_typeString_address();

// The "Store Planner Output" name, built on first use and released at exit.
const FixedString* MovementHandlerAgentStorePlannerOutput_QClassAgentType()
{
    if (!(S4_MovementHandlerAgentStorePlannerOutput & 1))
    {
        S4_MovementHandlerAgentStorePlannerOutput |= 1;
        BSFixedString_ctor_char(&typeString_MovementHandlerAgentStorePlannerOutput, "Store Planner Output");
        atexit_atonexit(atexit_MovementHandlerAgentStorePlannerOutput_QClassAgentType_typeString_address);
    }
    return &typeString_MovementHandlerAgentStorePlannerOutput;
}
}   // namespace ns_MovementHandlerAgentStorePlannerOutput_QClassAgentType

// @f4 0x142550ac0
namespace ns_MovementHandlerAgentStorePlannerOutput_GetAgentType {
extern int S4_MovementHandlerAgentStorePlannerOutput;
extern unsigned char typeString_MovementHandlerAgentStorePlannerOutput[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentStorePlannerOutput_QClassAgentType_typeString();

void* MovementHandlerAgentStorePlannerOutput_GetAgentType()
{
    if ((S4_MovementHandlerAgentStorePlannerOutput & 1) == 0)
    {
        S4_MovementHandlerAgentStorePlannerOutput = S4_MovementHandlerAgentStorePlannerOutput | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentStorePlannerOutput, "Store Planner Output");
        atexit_atonexit(atexit_MovementHandlerAgentStorePlannerOutput_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentStorePlannerOutput;
}
}   // namespace ns_MovementHandlerAgentStorePlannerOutput_GetAgentType

// @f4 0x142550b20
namespace ns_MovementHandlerAgentStorePlannerOutput_GetAgentSaveType {
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentStorePlannerOutput_GetAgentSaveType() { return 21; }
}   // namespace ns_MovementHandlerAgentStorePlannerOutput_GetAgentSaveType

// @f4 0x142550b30
namespace ns_MovementHandlerAgentStorePlannerOutput_RegisterWithController {
class MovementHandlerAgentStorePlannerOutput;

extern const void* IMovementQueryDesiredDeltas_TypeString;  // an interface id

struct Registry {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementHandlerAgentStorePlannerOutput's vtable); the function's name is not known. Keeps the registry it is given at +0x60 and
// asks it (its second virtual function) for the interface IMovementQueryDesiredDeltas_TypeString, stored at +0x20.
void MovementHandlerAgentStorePlannerOutput_RegisterWithController(MovementHandlerAgentStorePlannerOutput* object, Registry* registry)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<Registry**>(bytes + 0x60) = registry;
    registry->Find(&IMovementQueryDesiredDeltas_TypeString, bytes + 0x20);
}
}   // namespace ns_MovementHandlerAgentStorePlannerOutput_RegisterWithController

// @f4 0x142550b60
namespace ns_MovementHandlerAgentStorePlannerOutput_UnregisterWithController {
class MovementHandlerAgentStorePlannerOutput;

extern const void* IMovementQueryDesiredDeltas_TypeString;

struct Registry {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 10 of MovementHandlerAgentStorePlannerOutput's vtable); the function's name is not known. Withdraws the interface IMovementQueryDesiredDeltas_TypeString from the
// registry kept at +0x60 (its fifth virtual function) and forgets the registry.
void MovementHandlerAgentStorePlannerOutput_UnregisterWithController(MovementHandlerAgentStorePlannerOutput* object)
{
    Registry*& registry = *reinterpret_cast<Registry**>(reinterpret_cast<char*>(object) + 0x60);
    if (registry) {
        registry->Remove(&IMovementQueryDesiredDeltas_TypeString);
        registry = 0;
    }
}
}   // namespace ns_MovementHandlerAgentStorePlannerOutput_UnregisterWithController

// @f4 0x142550ba0
namespace ns_MovementHandlerAgentStorePlannerOutput_UpdateSmallDelta {
// MovementHandlerAgentStorePlannerOutput::UpdateSmallDelta  // src: PC_PDB_2019 0x142550ba0


// Private stand-ins until include/ has these types: names and layouts from the PDB (src: PDB 1.10.155).
// src: PDB 1.10.155 (members, the copy constructor and assignment it declares, operator-)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (constructors, the conversion to __m128, operator-, operator=)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const NiPoint3& arRhs)
    {
        x = arRhs.x;
        y = arRhs.y;
        z = arRhs.z;
    }
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }

    const NiPoint3A& operator=(const NiPoint3& arRhs)
    {
        x = arRhs.x;
        y = arRhs.y;
        z = arRhs.z;
        return *this;
    }
};

// src: PDB 1.10.155 (members, QEulerAngles, QSpeed, SetEulerAnglesAndSpeed and its parameters)
class MovementVector
{
public:
    const NiPoint3A& QEulerAngles() const { return EulerAngles; }
    float QSpeed() const { return fSpeed; }
    void SetEulerAnglesAndSpeed(const NiPoint3& arEulerAngles, float afSpeed)
    {
        EulerAngles = arEulerAngles;
        fSpeed = afSpeed;
    }

    NiPoint3A EulerAngles;
    float fSpeed;
};

class BSPathingLocation;

// src: PDB 1.10.155 (virtual slots 0-4, GetEulerAngles and its parameter)
struct IMovementState
{
    void GetEulerAngles(NiPoint3& arRetEulerAngles) const { DoGetEulerAngles(arRetEulerAngles); }

    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID() const = 0;
    virtual void DoGetPathingLocation(BSPathingLocation&) const = 0;
    virtual void DoGetLocation(NiPoint3&) const = 0;
    virtual void DoGetEulerAngles(NiPoint3&) const = 0;
};

// src: PDB 1.10.155 (member)
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (base, member, destructor)
class MovementAgent : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementAgent();

    const IMovementState* pMovementState;
};

// src: PDB 1.10.155 (destructor)
struct IPipelineStageInterface
{
    virtual ~IPipelineStageInterface();
};

class BSFixedString;
struct MovementHandlerUpdateDataSmallDelta;
struct MovementHandlerOutputDataSmallDelta;

// src: PDB 1.10.155 (members)
struct MovementHandlerAgentUpdateDataSmallDelta
{
    MovementHandlerUpdateDataSmallDelta& rUpdateData;
    MovementHandlerOutputDataSmallDelta& rOutputDataSoFar;
};

struct MovementHandlerAgentUpdateDataLargeDelta;

// src: PDB 1.10.155 (base, virtual slots 1-3)
struct IMovementHandlerAgent : public IPipelineStageInterface
{
    virtual const BSFixedString& GetHandlerAgentType() const = 0;
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta&) = 0;
    virtual void UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta&) = 0;
};

// src: PDB 1.10.155 (bases)
class MovementHandlerAgent : public MovementAgent, public IMovementHandlerAgent
{
};

// src: PDB 1.10.155 (destructor)
struct IMovementInterface
{
    virtual ~IMovementInterface();
};

// src: PDB 1.10.155 (base)
class IMovementQueryDesiredDeltas : public IMovementInterface
{
};

// src: PDB 1.10.155 (members; the two arenas before Translation are one gap)
struct MovementHandlerUpdateDataSmallDelta
{
    uint8_t unknown000[0x80];
    MovementVector Translation;
    NiPoint3 Angle;
};

class IMovementControllerRegisterInterface;

// src: PDB 1.10.155 (bases, members, UpdateSmallDelta's access)
class MovementHandlerAgentStorePlannerOutput : public MovementHandlerAgent, public IMovementQueryDesiredDeltas
{
public:
    struct StateData
    {
        MovementVector Translation;
        NiPoint3 Angle;
    };

private:
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData);

public:
    StateData State;
    IMovementControllerRegisterInterface* pRegisterInterface;
};

void MovementHandlerAgentStorePlannerOutput::UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData)
{
    NiPoint3 eulerAngles;
    pMovementState->GetEulerAngles(eulerAngles);
    State.Angle = arUpdateData.rUpdateData.Angle - eulerAngles;
    State.Translation.SetEulerAnglesAndSpeed(arUpdateData.rUpdateData.Translation.QEulerAngles() - eulerAngles,
                                             arUpdateData.rUpdateData.Translation.QSpeed());
}
}   // namespace ns_MovementHandlerAgentStorePlannerOutput_UpdateSmallDelta

// @f4 0x142550c60
namespace ns_MovementHandlerAgentStorePlannerOutput_UpdateLargeDelta {
class MovementHandlerAgentStorePlannerOutput;

void MovementHandlerAgentStorePlannerOutput_UpdateLargeDelta(MovementHandlerAgentStorePlannerOutput*)
{
}
}   // namespace ns_MovementHandlerAgentStorePlannerOutput_UpdateLargeDelta

// @f4 0x142550c70
namespace ns_MovementHandlerAgentStorePlannerOutput_GetDesiredMovementSpeed {
struct Obj {
    char m_pad[0x20];
    float m_value;
};

float MovementHandlerAgentStorePlannerOutput_GetDesiredMovementSpeed(Obj* self) { return self->m_value; }
}   // namespace ns_MovementHandlerAgentStorePlannerOutput_GetDesiredMovementSpeed

// @f4 0x142550c80
namespace ns_MovementHandlerAgentStorePlannerOutput_GetDesiredMovementAngle {
struct MovementHandlerAgentStorePlannerOutput_GetDesiredMovementAngle_Sub {
    void* vtable;
};

struct MovementHandlerAgentStorePlannerOutput_GetDesiredMovementAngle_Out {
    uint32_t unk00;
    uint32_t unk04;
    float unk08;
};

extern "C" void MovementHandlerAgentStorePlannerOutput_GetDesiredMovementAngle(void* self, MovementHandlerAgentStorePlannerOutput_GetDesiredMovementAngle_Out* out)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    MovementHandlerAgentStorePlannerOutput_GetDesiredMovementAngle_Sub* sub = *reinterpret_cast<MovementHandlerAgentStorePlannerOutput_GetDesiredMovementAngle_Sub**>(base - 0x10);
    void** vtable = *reinterpret_cast<void***>(sub);
    typedef void (*VFunc)(MovementHandlerAgentStorePlannerOutput_GetDesiredMovementAngle_Sub*, void*);
    VFunc func = reinterpret_cast<VFunc>(vtable[4]);
    uint8_t local[8];
    func(sub, local);
    out->unk00 = *reinterpret_cast<uint32_t*>(base + 0x10);
    out->unk04 = *reinterpret_cast<uint32_t*>(base + 0x14);
    out->unk08 = *reinterpret_cast<float*>(base + 0x18) - *reinterpret_cast<float*>(local + 8);
}
}   // namespace ns_MovementHandlerAgentStorePlannerOutput_GetDesiredMovementAngle

// @f4 0x142550cd0
namespace ns_MovementHandlerAgentStorePlannerOutput_GetDesiredAngle {
struct Vec3 {
    float x;
    float y;
    float z;
};

struct Cls {
    uint8_t unk00[0x30];
    float f30;
    float f34;
    float f38;
};

extern "C" void MovementHandlerAgentStorePlannerOutput_GetDesiredAngle(Cls* self, Vec3* out)
{
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) - 0x10);
    void** vtable = *reinterpret_cast<void***>(obj);
    Vec3 tmp;
    reinterpret_cast<void(__fastcall*)(void*, Vec3*)>(vtable[4])(obj, &tmp);
    out->x = self->f30;
    out->y = self->f34;
    out->z = self->f38;
    out->x -= tmp.x;
    out->y -= tmp.y;
    out->z -= tmp.z;
}
}   // namespace ns_MovementHandlerAgentStorePlannerOutput_GetDesiredAngle

// @f4 0x142550d40
namespace ns_MovementHandlerAgentStorePlannerOutput_SaveGame {
class Writer {
public:
    virtual void Entry00();
    virtual void WriteFloat(float value);
};

struct Settings {
    uint8_t unk00[0x30];
    float value30;
    float value34;
    float value38;
    uint32_t unk3c;
    float value40;
    uint8_t unk44[0xc];
    float value50;
    float value54;
    float value58;
};

void MovementHandlerAgentStorePlannerOutput_SaveGame(Settings* self, Writer* writer)
{
    writer->WriteFloat(self->value30);
    writer->WriteFloat(self->value34);
    writer->WriteFloat(self->value38);
    writer->WriteFloat(self->value40);
    writer->WriteFloat(self->value50);
    writer->WriteFloat(self->value54);
    writer->WriteFloat(self->value58);
}
}   // namespace ns_MovementHandlerAgentStorePlannerOutput_SaveGame

// @f4 0x142550dd0
namespace ns_MovementHandlerAgentStorePlannerOutput_LoadGame {
class Stream
{
public:
    virtual void v00();
    virtual void Value(void* value);
};

struct Output
{
    char pad00[0x30];
    float a;            // 0x30
    float b;            // 0x34
    float c;            // 0x38
    char pad3c[4];
    float d;            // 0x40
    char pad44[0x50 - 0x44];
    uint32_t e;         // 0x50
    uint32_t f;         // 0x54
    uint32_t g;         // 0x58

    void MovementHandlerAgentStorePlannerOutput_LoadGame(Stream* stream);
};

void Output::MovementHandlerAgentStorePlannerOutput_LoadGame(Stream* stream)
{
    struct V3 { float x, y, z; } v; float w;
    stream->Value(&v.x);
    stream->Value(&v.y);
    stream->Value(&v.z);
    stream->Value(&w);
    a = v.x; b = v.y; c = v.z; d = w;
    stream->Value(&e);
    stream->Value(&f);
    stream->Value(&g);
}
}   // namespace ns_MovementHandlerAgentStorePlannerOutput_LoadGame

// @f4 0x142550e80
namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentStorePlannerOutput {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentStorePlannerOutput;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven()->creators.BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementHandlerAgentStorePlannerOutput, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerAgentStorePlannerOutput, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentStorePlannerOutput

// @f4 0x142550ed0
namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentStorePlannerOutput {
class BSFixedString;
class MovementAgent;
class MovementHandlerAgentStorePlannerOutput;

template <class Product, class Base>
struct BSTDerivedCreator {};

template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven();

    void* vtable;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const BSFixedString& key)
    {
        void* factory = this;
        Manager::BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven()->factories.BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(key, factory);
    }

    AutoRegisterFactory* AutoRegisterFactory_ctor_MovementHandlerAgentStorePlannerOutput(const BSFixedString& key);
};

typedef AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent>,
    BSTCreateFactoryManager<BSFixedString, MovementAgent, 64> > StorePlannerOutputFactory;

template <>
StorePlannerOutputFactory* StorePlannerOutputFactory::AutoRegisterFactory_ctor_MovementHandlerAgentStorePlannerOutput(const BSFixedString& key)
{
    this->AutoRegisterFactory::AutoRegisterFactory(key);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentStorePlannerOutput

// @f4 0x142550f20
namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentStorePlannerOutput {
struct BSFixedString;   // src: PDB 1.10.155

// BSTFactoryManager<BSFixedString,IBSTCreator<MovementAgent>,64,BSTSingletonImplicit> // src: PDB 1.10.155
struct FactoryManager
{
    void* singletonData;     // +0
    char factories[1];       // +8 scatter table
};

// AutoRegisterMovementAgentCreator<MovementHandlerAgentStorePlannerOutput> // src: PDB 1.10.155
struct AutoRegisterMovementAgentCreator
{
    AutoRegisterMovementAgentCreator* AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentStorePlannerOutput(const BSFixedString* arIdentifier, unsigned char aucSaveType);

    void* vftable;           // +0
};

// vftables of the base and derived AutoRegisterFactory/AutoRegisterMovementAgentCreator specializations.
extern char AutoRegisterFactory_vftable_597[];    // src: PDB 1.10.155 — AutoRegisterFactory vftable
extern char AutoRegisterMovementAgentCreator_vftable_25[];    // src: PDB 1.10.155 — AutoRegisterMovementAgentCreator vftable

extern "C" FactoryManager* BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven();                                   // src: PDB 1.10.155 — QInstance
extern "C" void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(void* table, const BSFixedString* id, AutoRegisterMovementAgentCreator** outCreator); // src: PDB 1.10.155 — SetAtImpl
extern "C" void MovementAgent_RegisterSaveType(unsigned char saveType, const BSFixedString* id); // src: PDB 1.10.155 — RegisterSaveType

// AutoRegisterMovementAgentCreator<MovementHandlerAgentStorePlannerOutput>::AutoRegisterMovementAgentCreator // src: PDB 1.10.155
AutoRegisterMovementAgentCreator* AutoRegisterMovementAgentCreator::AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentStorePlannerOutput(const BSFixedString* arIdentifier, unsigned char aucSaveType)
{
    AutoRegisterMovementAgentCreator* registeredCreator = this;
    this->vftable = &AutoRegisterFactory_vftable_597;

    FactoryManager* instance = BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven();
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(&instance->factories, arIdentifier, &registeredCreator);

    this->vftable = &AutoRegisterMovementAgentCreator_vftable_25;
    MovementAgent_RegisterSaveType(aucSaveType, arIdentifier);
    return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentStorePlannerOutput
