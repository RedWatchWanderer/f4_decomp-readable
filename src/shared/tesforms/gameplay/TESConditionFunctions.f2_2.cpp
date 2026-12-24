// Functions of shared/tesforms/gameplay/TESConditionFunctions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <math.h>
#include <stdint.h>

// @f4 0x1404cb940
namespace ns_Script_GetHeadingAngleConditionFunction {
class Actor;

float NiPoint3_GetZAngleFromVector(const NiPoint3& direction);     // the heading of a direction vector (radians)

// stand-in: TESObjectREFR (virtuals up to the heading getter)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf008(); virtual void vf010(); virtual void vf018(); virtual void vf020();
    virtual void vf028(); virtual void vf030(); virtual void vf038(); virtual void vf040();
    virtual void vf048(); virtual void vf050(); virtual void vf058(); virtual void vf060();
    virtual void vf068(); virtual void vf070(); virtual void vf078(); virtual void vf080();
    virtual void vf088(); virtual void vf090(); virtual void vf098(); virtual void vf0A0();
    virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8(); virtual void vf0C0();
    virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8(); virtual void vf0E0();
    virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8(); virtual void vf100();
    virtual void vf108(); virtual void vf110(); virtual void vf118(); virtual void vf120();
    virtual void vf128(); virtual void vf130(); virtual void vf138(); virtual void vf140();
    virtual void vf148(); virtual void vf150(); virtual void vf158(); virtual void vf160();
    virtual void vf168(); virtual void vf170(); virtual void vf178(); virtual void vf180();
    virtual void vf188(); virtual void vf190(); virtual void vf198(); virtual void vf1A0();
    virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8(); virtual void vf1C0();
    virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8(); virtual void vf1E0();
    virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8(); virtual void vf200();
    virtual void vf208(); virtual void vf210(); virtual void vf218(); virtual void vf220();
    virtual void vf228(); virtual void vf230(); virtual void vf238(); virtual void vf240();
    virtual void vf248(); virtual void vf250(); virtual void vf258(); virtual void vf260();
    virtual void vf268(); virtual void vf270(); virtual void vf278(); virtual void vf280();
    virtual void vf288(); virtual void vf290(); virtual void vf298(); virtual void vf2A0();
    virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8(); virtual void vf2C0();
    virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8(); virtual void vf2E0();
    virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8(); virtual void vf300();
    virtual void vf308(); virtual void vf310(); virtual void vf318(); virtual void vf320();
    virtual void vf328(); virtual void vf330(); virtual void vf338(); virtual void vf340();
    virtual void vf348(); virtual void vf350(); virtual void vf358(); virtual void vf360();
    virtual void vf368(); virtual void vf370(); virtual void vf378(); virtual void vf380();
    virtual void vf388(); virtual void vf390(); virtual void vf398(); virtual void vf3A0();
    virtual void vf3A8(); virtual void vf3B0(); virtual void vf3B8(); virtual void vf3C0();
    virtual void vf3C8(); virtual void vf3D0(); virtual void vf3D8(); virtual void vf3E0();
    virtual void vf3E8(); virtual void vf3F0(); virtual void vf3F8(); virtual void vf400();
    virtual void vf408(); virtual void vf410(); virtual void vf418(); virtual void vf420();
    virtual void vf428(); virtual void vf430(); virtual void vf438(); virtual void vf440();
    virtual void vf448(); virtual void vf450(); virtual void vf458(); virtual void vf460();
    virtual void vf468(); virtual void vf470(); virtual void vf478(); virtual void vf480();
    virtual void vf488(); virtual void vf490(); virtual void vf498(); virtual void vf4A0();
    virtual void vf4A8(); virtual void vf4B0(); virtual void vf4B8(); virtual void vf4C0();
    virtual void vf4C8(); virtual void vf4D0(); virtual void vf4D8(); virtual void vf4E0();
    virtual void vf4E8(); virtual void vf4F0(); virtual void vf4F8(); virtual void vf500();
    virtual void vf508(); virtual void vf510(); virtual void vf518(); virtual void vf520();
    virtual void vf528(); virtual void vf530(); virtual void vf538(); virtual void vf540();
    virtual void vf548(); virtual void vf550(); virtual void vf558(); virtual void vf560();
    virtual void vf568(); virtual void vf570(); virtual void vf578(); virtual void vf580();
    virtual void vf588(); virtual void vf590(); virtual void vf598(); virtual void vf5A0();
    virtual void vf5A8(); virtual void vf5B0(); virtual void vf5B8(); virtual void vf5C0();
    virtual void vf5C8(); virtual void vf5D0(); virtual void vf5D8(); virtual void vf5E0();
    virtual void vf5E8(); virtual void vf5F0(); virtual void vf5F8(); virtual void vf600();
    virtual void vf608(); virtual void vf610(); virtual void vf618(); virtual void vf620();
    virtual void vf628(); virtual void vf630();
    virtual float GetHeading();         // 638

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xd0 - 0x1b];
    __m128 m_position;                  // d0 (x, y, z and padding)
};

class Actor : public TESObjectREFR {};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_54;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread
extern float DEG_180_TESConditionFunctions;             // pi
extern float DEG_360_TESConditionFunctions;             // 2 pi
extern float RAD_TO_DEG_TESConditionFunctions;             // degrees per radian

// src: string in the executable (console command table: GetHeadingAngle, condition function)
bool Cmd_GetHeadingAngle_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        TESObjectREFR* target = (TESObjectREFR*)param1;
        if (actor && target) {
            const __m128 d = _mm_sub_ps(target->m_position, actor->m_position);
            NiPoint3 delta;
            delta.x = _mm_cvtss_f32(d);
            delta.y = _mm_cvtss_f32(_mm_shuffle_ps(d, d, 0x55));
            delta.z = _mm_cvtss_f32(_mm_shuffle_ps(d, d, 0xaa));
            if (delta.x != 0.0f || delta.y != 0.0f) {
                const float angle = NiPoint3_GetZAngleFromVector(delta) - actor->GetHeading();
                const float pi = DEG_180_TESConditionFunctions;
                const float twoPi = DEG_360_TESConditionFunctions;
                result = angle;
                while (!(result >= -pi))
                    result += twoPi;
                while (result > pi)
                    result -= twoPi;
                result = RAD_TO_DEG_TESConditionFunctions * result;
            }
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_54->PrintLine("Heading Angle: %0.2f", result);
    return true;
}
}   // namespace ns_Script_GetHeadingAngleConditionFunction

// @f4 0x1404d52d0
namespace ns_Script_GetPathingTargetSpeedConditionFunction {
// src: PC_PDB_2019 0x1404d52d0

class Actor;

class AIProcess {
public:
    const NiPoint3& AIProcess_QPathingDesiredMovementSpeed();
};

class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;
};

class Actor : public TESObjectREFR {
public:
    int32_t Actor_GetProcessLevel();

    uint8_t pad20[0x300 - 0x20];
    AIProcess* m_currentProcess;
};

struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;
};

class ConsoleLog {
public:
    void PrintLine(const char* format, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_54;
extern const char string_204[];
extern const char string_205[];
extern const char string_206[];
extern const char string_207[];

struct TlsFlagBlock {
    uint8_t logFlag;
};
extern __declspec(thread) TlsFlagBlock Script_m_bSystemOutput;

class Script {
public:
    static bool GetPathingTargetSpeedConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

bool Script::GetPathingTargetSpeedConditionFunction(ConditionCheckParams& arData, void*, void*, float& afReturnValue)
{
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            AIProcess* process = actor->m_currentProcess;
            if (actor->Actor_GetProcessLevel() == 0) {
                const NiPoint3& nv = process->AIProcess_QPathingDesiredMovementSpeed();
                afReturnValue = sqrtf(nv.x*nv.x + nv.y*nv.y + nv.z*nv.z);
                if (Script_m_bSystemOutput.logFlag)
                    BSTSingletonSDMBase_pinstanceS_54->PrintLine(string_204, afReturnValue);
            } else {
                BSTSingletonSDMBase_pinstanceS_54->PrintLine(string_205);
            }
        } else {
            BSTSingletonSDMBase_pinstanceS_54->PrintLine(string_206);
        }
    } else {
        BSTSingletonSDMBase_pinstanceS_54->PrintLine(string_207);
    }
    return true;
}
}   // namespace ns_Script_GetPathingTargetSpeedConditionFunction

// @f4 0x1404d53e0
namespace ns_Script_GetPathingTargetSpeedAngleConditionFunction {
// src: strings in the executable ("GetPathingTargetSpeedAngle: ...")

struct PathPoint2
{
	float x;
	float y;
};

struct PathPoint3
{
	float x;
	float y;
	float z;
};

struct PathingForm
{
	char unk000[0x1A];
	uint8_t formType;
	char unk01B[0x300 - 0x1B];
	void* middleProcess;
};

extern __declspec(thread) bool Script_m_bSystemOutput;
extern void* BSTSingletonSDMBase_pinstanceS_54;
extern const float RAD_TO_DEG_TESConditionFunctions;

void ConsoleLog_PrintLine(void* log, const char* format, ...);
int Actor_GetProcessLevel(PathingForm* actor);
const PathPoint2* AIProcess_QPathingCurrentMovementSpeed(void* process);
const PathPoint3* AIProcess_QPathingDesiredMovementSpeed(void* process);
float NiPoint3_GetZAngleFromVector(const PathPoint2* point);

extern const float real_bf800000;
extern const float real_3f800000;
extern const float real_40490fdb;
extern const char string_212[];
extern const char string_211[];
extern const char string_210[];
extern const char string_208[];
extern const char string_209[];
extern const float real_43b40000;

static float SafeAcos(float value)
{
	if (value > real_bf800000)
	{
		if (value < real_3f800000)
			return acosf(value);
		return 0.0f;
	}
	return real_40490fdb;
}
bool Script_GetPathingTargetSpeedAngleConditionFunction(PathingForm** reference, size_t axis, void* unused, float* result)
{
	PathingForm* form = *reference;
	if (form)
	{
		PathingForm* actor = form->formType == 0x41 ? form : 0;
		if (actor)
		{
		if (Actor_GetProcessLevel(actor) == 0)
		{
		void* process = actor->middleProcess;
		float value;
		switch ((int)axis)
		{
		case 'X':
			{
				const PathPoint3* v = AIProcess_QPathingDesiredMovementSpeed(process);
				float z = v->z;
				float flat = v->x * v->x + v->y * v->y;
				float angle = SafeAcos(sqrtf(flat) / sqrtf(z * z + flat));
				if (z > 0.0f)
					angle = -angle;
				value = RAD_TO_DEG_TESConditionFunctions * angle;
			}
			break;
		case 'Z':
			{
				const PathPoint2* v = AIProcess_QPathingCurrentMovementSpeed(process);
				if (v->x == 0.0f && v->y == 0.0f)
				{
					value = 0.0f;
					goto store;
				}
				value = NiPoint3_GetZAngleFromVector(AIProcess_QPathingCurrentMovementSpeed(process)) * RAD_TO_DEG_TESConditionFunctions;
			}
			break;
		default:
			ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_54, string_208);
		case 'Y':
			value = 0.0f;
			goto store;
		}
		if (value > real_43b40000)
			value = fmodf(value, real_43b40000);
		else if (value < 0.0f)
			value = fmodf(value, real_43b40000) + real_43b40000;
	store:
		*result = value;
		if (Script_m_bSystemOutput)
			ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_54, string_209, (int)axis, (double)value);
		return true;
		}
		ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_54, string_210);
		return true;
		}
		ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_54, string_211);
		return true;
	}
	ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_54, string_212);
	return true;
}
}   // namespace ns_Script_GetPathingTargetSpeedAngleConditionFunction

// @f4 0x1404d5600
namespace ns_Script_GetPathingCurrentSpeedConditionFunction {
struct ConsoleLog;

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_54;

void ConsoleLog_PrintLine(ConsoleLog* log, const char* format, ...);

extern __declspec(thread) bool Script_m_bSystemOutput; // set while console functions should echo their results

struct Point
{
    float x, y, z;
};

struct Process_1404d5600
{
    const Point* AIProcess_QPathingCurrentMovementSpeed(); // the pathing velocity
};

struct Reference_1404d5600
{
    uint32_t Actor_GetProcessLevel(); // nonzero when the actor is not in high process

    uint8_t            unk00[0x1A];
    uint8_t            formType; // 0x1A
    uint8_t            unk1B[0x2E5];
    Process_1404d5600* process;  // 0x300
};

struct Arguments
{
    Reference_1404d5600* reference; // 0x00
};

// Console function GetPathingCurrentSpeed: the length of the actor's pathing velocity.
bool Script_GetPathingCurrentSpeedConditionFunction(Arguments* arguments, void* unk2, void* unk3, float* result)
{
    Reference_1404d5600* reference = arguments->reference;
    if (reference)
    {
        Reference_1404d5600* actor = reference->formType == 0x41 ? reference : NULL;
        if (actor)
        {
            if (!actor->Actor_GetProcessLevel())
            {
                const Point* velocity = actor->process->AIProcess_QPathingCurrentMovementSpeed();
                *result = sqrtf(velocity->x * velocity->x + velocity->y * velocity->y + velocity->z * velocity->z);
                if (Script_m_bSystemOutput)
                {
                    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_54, "GetPathingCurrentSpeed >> %0.2f", *result);
                }
            }
            else
            {
                ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_54, "GetPathingCurrentSpeed: actor is not in High Process");
            }
        }
        else
        {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_54, "GetPathingCurrentSpeed: Reference is not an actor");
        }
    }
    else
    {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_54, "GetPathingCurrentSpeed: No reference passed in");
    }
    return true;
}
}   // namespace ns_Script_GetPathingCurrentSpeedConditionFunction

// @f4 0x1404d5700
namespace ns_Script_GetPathingCurrentSpeedAngleConditionFunction {
struct Velocity {
  float x, y, z;
  float NiPoint3_GetZAngleFromVector() const;
};
struct AIProcess;
struct Actor {
  char formHeader[0x1a];
  unsigned char formType;
  char referenceData[0x2e5];
  AIProcess *currentProcess;
  bool isActor() const { return formType == 0x41; }
  Actor *asActor() { return isActor() ? this : 0; }
};
struct ConditionContext {
  Actor *reference;
};
struct Console;
extern Console *BSTSingletonSDMBase_pinstanceS_54;
extern __declspec(thread) bool Script_m_bSystemOutput;
extern const float RAD_TO_DEG_TESConditionFunctions;
extern void ConsoleLog_PrintLine(Console *, const char *, ...);
extern int Actor_GetProcessLevel(Actor *);
extern const Velocity &AIProcess_QPathingCurrentMovementSpeed(AIProcess *);
// src: console command name and axis diagnostics
bool GetPathingCurrentSpeedAngle_Condition(ConditionContext *context,
                                           uintptr_t axis, void *,
                                           float &result) {
  if (context->reference) {
    Actor *actor = context->reference->asActor();
    if (actor) {
      if (Actor_GetProcessLevel(actor) == 0) {
        AIProcess *process = actor->currentProcess;
        float degrees = 0.0f;
        switch (static_cast<int>(axis)) {
        case 'X': {
          const Velocity &v = AIProcess_QPathingCurrentMovementSpeed(process);
          float horizontal = v.x * v.x + v.y * v.y;
          float cosine = sqrtf(horizontal) / sqrtf(horizontal + v.z * v.z);
          float angle = cosine > -1.0f ? (cosine < 1.0f ? acosf(cosine) : 0.0f)
                                       : 3.14159265f;
          if (v.z > 0.0f)
            angle = -angle;
          degrees = RAD_TO_DEG_TESConditionFunctions * angle;
          break;
        }
        case 'Y':
          degrees = 0.0f;
          break;
        case 'Z': {
          const Velocity &velocity = AIProcess_QPathingCurrentMovementSpeed(process);
          if (velocity.x != 0.0f || velocity.y != 0.0f)
            degrees = AIProcess_QPathingCurrentMovementSpeed(process).NiPoint3_GetZAngleFromVector() * RAD_TO_DEG_TESConditionFunctions;
          break;
        }
        default:
          ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_54,
                        "GetPathingCurrentSpeedAngle: Wrong axis value");
          degrees = 0.0f;
          break;
        }
        if (degrees > 360.0f)
          degrees = fmodf(degrees, 360.0f);
        else if (degrees < 0.0f)
          degrees = fmodf(degrees, 360.0f) + 360.0f;
        result = degrees;
        if (Script_m_bSystemOutput)
          ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_54,
                        "GetPathingCurrentSpeedAngle: %c >> %0.2f",
                        static_cast<int>(axis), degrees);
      } else
        ConsoleLog_PrintLine(
            BSTSingletonSDMBase_pinstanceS_54,
            "GetPathingCurrentSpeedAngle: actor is not in High Process");
    } else
      ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_54,
                    "GetPathingCurrentSpeedAngle: Reference is not an actor");
  } else
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_54,
                  "GetPathingCurrentSpeedAngle: No reference passed in");
  return true;
}
}   // namespace ns_Script_GetPathingCurrentSpeedAngleConditionFunction

// @f4 0x1404d5d90
namespace ns_Script_GetLastBumpDirectionConditionFunction {
class Actor;

// stand-in: AIProcess (only the bump query is used here)
class AIProcess {
public:
    float GetLastBumpDirection();              // the direction of the last bump, in radians
};

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the process is used here)
class Actor : public TESObjectREFR {
public:
    uint8_t pad20[0x300 - 0x20];
    AIProcess* m_currentProcess;        // 300
};

extern float RAD_TO_DEG_TESConditionFunctions;                         // degrees per radian (180 / pi)

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_54;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetLastBumpDirection, condition function)
bool Cmd_GetLastBumpDirection_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            if (actor->m_currentProcess) {
                float direction = actor->m_currentProcess->GetLastBumpDirection() * RAD_TO_DEG_TESConditionFunctions;
                if (direction > 360.0f)
                    direction = fmodf(direction, 360.0f);
                else if (direction < 0)
                    direction = fmodf(direction, 360.0f) + 360.0f;
                result = direction;
                if (Script_m_bSystemOutput)
                    BSTSingletonSDMBase_pinstanceS_54->ConsoleLog_PrintLine("GetLastBumpDirection >> %0.2f", direction);
            } else {
                BSTSingletonSDMBase_pinstanceS_54->ConsoleLog_PrintLine("GetLastBumpDirection: actor does not have a process");
            }
        } else {
            BSTSingletonSDMBase_pinstanceS_54->ConsoleLog_PrintLine("GetLastBumpDirection: Reference is not an actor");
        }
    } else {
        BSTSingletonSDMBase_pinstanceS_54->ConsoleLog_PrintLine("GetLastBumpDirection: No reference passed in");
    }
    return true;
}
}   // namespace ns_Script_GetLastBumpDirectionConditionFunction
