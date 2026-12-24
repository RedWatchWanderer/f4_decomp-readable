// Functions of game/interface/menus/WorkshopMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "Setting.h"

// @f4 0x140bf1b20
namespace ns_WorkshopMenu_CacheShaderFXQuadsForRenderer_Impl {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct Arr {
    void* data;
    uint64_t cap;
    uint32_t size;
    uint32_t unk14;
};

struct Sub1E0 {
    virtual void v00();
    virtual void v08(Arr* a1, Arr* a2);
};

struct Sub438 {
    uint8_t unk00[0x1e0];
    Sub1E0* ptr1e0;
};

struct Obj {
    uint8_t unk00[0x178];
    Arr arr178;
    Arr arr190;
    BSReadWriteLock lock1a8;
    uint8_t unk1b0[0x288];
    Sub438* ptr438;
};

extern "C" {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(Arr* arr);
void GameMenuBase_CacheShaderFXQuadsForRenderer_Impl(Obj* self);
}

void WorkshopMenu_CacheShaderFXQuadsForRenderer_Impl(Obj* self) {
    if (self->ptr438) {
        AutoWriteLock guard(&self->lock1a8);
        if (self->arr178.data) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(&self->arr178);
            self->arr178.size = 0;
        }
        if (self->arr190.data) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(&self->arr190);
            self->arr190.size = 0;
        }
        self->ptr438->ptr1e0->v08(&self->arr178, &self->arr190);
    }
    GameMenuBase_CacheShaderFXQuadsForRenderer_Impl(self);
}
}   // namespace ns_WorkshopMenu_CacheShaderFXQuadsForRenderer_Impl

// @f4 0x140bf1ee0
namespace ns_WorkshopMenu_DPadDown {
namespace Scaleform {
namespace GFx {

class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8F
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* data);
        bool SetMember(void* data, const char* name, const Value& val, bool isDisplayObj);
    };

    Value(uint32_t val) : pObjectInterface(0), Type(VT_UInt) {
        mValue.UIValue = val;
    }

    ~Value() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const {
        return (Type & VTC_ManagedBit) != 0;
    }

    bool IsDisplayObject() const {
        return (Type & VTC_TypeMask) == VT_DisplayObject;
    }

    void ReleaseManagedValue() {
        pObjectInterface->ObjectRelease(this, mValue.pData);
    }

    bool SetMember(const char* name, const Value& val) {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}
}

class BSFixedString {
public:
    BSFixedString(const char* str);
    ~BSFixedString();

    const char* data;
};

class Actor;

class IAnimationGraphManagerHolder {
public:
    bool SetGraphVariable(const BSFixedString& name, float value);
};

class WorkshopMenuGeometry : public IAnimationGraphManagerHolder {
};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    T* operator->() const { return ptr; }
};

namespace Workshop {

struct ContextData {
    ContextData(const Actor& actor);
    uint8_t contextFields[0x30];
};

bool CanNavigate();
bool QNewItemMode();
void ToggleEditMode(const ContextData& context);
bool HasActiveEditItem();
void CancelActiveEdit(const ContextData& context);

}

namespace UIUtils {
void PlayMenuSound(const char* soundName);
}

struct EaseOutInterpolator {};
struct GetCurrentPositionFunctor {};

template <class T, class Interp, class Functor>
struct BSTInterpolator {
    uint32_t interpolationState;
    T start;
    T end;
    float duration;
    float startTime;
    bool finished;

    void Start(T a_start, T a_end, float a_duration, float a_offset);
    void StartImmediate(T a_start, T a_end);
};

extern uint16_t Workshop_uiCurrentRow;
extern uint64_t appTimer_uiLastTime;
extern const char* pAnimVarNames_2[4];
extern Actor* pPlayer_2;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern uint8_t Workshop_bMenuModeFlag;
extern uint32_t Workshop_hPlacementItem;
extern SettingT<INISettingCollection> fWorkshopAnimTime;

template <class T, class Interp, class Functor>
inline void BSTInterpolator<T, Interp, Functor>::Start(T a_start, T a_end, float a_duration, float a_offset) {
    start = a_start;
    end = a_end;
    const float currentTime = static_cast<float>(appTimer_uiLastTime);
    duration = a_duration;
    finished = false;
    // STEERING (not queueable): the natural "currentTime - a_duration * a_offset" keeps 0.0f in xmm7 for the whole
    // function (55 rows); this intrinsic form only stops that constant sharing.
    startTime = currentTime - _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(a_duration), _mm_set_ss(a_offset)));
}

template <class T, class Interp, class Functor>
inline void BSTInterpolator<T, Interp, Functor>::StartImmediate(T a_start, T a_end) {
    start = a_start;
    end = a_end;
    startTime = static_cast<float>(appTimer_uiLastTime);
    duration = 0.0f;
    finished = false;
}

class WorkshopMenu {
protected:
    void LoadDisplay3D(bool reload, bool preserveSelection);
    void UpdateRequirements(bool force);

public:
    void UpdateDisplayName();
    void DPadDown();  // src: PC_PDB_2019 0x140bf1ee0

    uint8_t menuBase[0x20];
    Scaleform::GFx::Value menuObj;
    uint8_t menuData[0x308 - 0x38];
    BSTInterpolator<float, EaseOutInterpolator, GetCurrentPositionFunctor> UpDownGlassAnimationInterpolator;
    BSTInterpolator<float, EaseOutInterpolator, GetCurrentPositionFunctor> LeftRightGlassAnimationInterpolator[4];
    BSTSmartPointer<WorkshopMenuGeometry> spDisplayGeometry;
    uint8_t pad388[0x42E - 0x388];
    bool bInEditMode;
};

void WorkshopMenu::DPadDown() {
    if (!Workshop::CanNavigate()) {
        return;
    }

    if (Workshop_uiCurrentRow != 0) {
        Workshop_uiCurrentRow--;
        UpDownGlassAnimationInterpolator.Start(1.0f, 0.0f, fWorkshopAnimTime.uValue.f, 0.0f);
        menuObj.SetMember("filter", Scaleform::GFx::Value(1u));
    }

    for (unsigned int i = 0; i < 4; ++i) {
        LeftRightGlassAnimationInterpolator[i].StartImmediate(1.0f, 0.0f);
        spDisplayGeometry->SetGraphVariable(BSFixedString(pAnimVarNames_2[i]), 0.0f);
    }

    {
        Workshop::ContextData context(*pPlayer_2);
        if (Workshop::QNewItemMode()) {
            Workshop::ToggleEditMode(context);
        } else if (Workshop::HasActiveEditItem()) {
            Workshop::CancelActiveEdit(context);
        }
    }

    bInEditMode = false;
    Workshop_bMenuModeFlag = 0;
    Workshop_hPlacementItem = BSUntypedPointerHandle_21_5_hNull;

    LoadDisplay3D(true, false);
    UpdateRequirements(false);
    UpdateDisplayName();
    UIUtils::PlayMenuSound("UIWorkshopModeMenuVerticalBackward");
}
}   // namespace ns_WorkshopMenu_DPadDown
