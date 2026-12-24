#include "BSFixedString.h"
#include "TESObjectREFR.h"

namespace BSScript {
class ICachedErrorMessage {
public:
  ICachedErrorMessage();
  virtual ~ICachedErrorMessage();
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};
}
extern void BSFixedString_ctor_void(BSFixedString *);
extern void BSFixedString_dtor(BSFixedString *);
struct ErrorText : BSFixedString {
  ErrorText() { BSFixedString_ctor_void(this); }
  ~ErrorText() { BSFixedString_dtor(this); }
};
namespace BSScript {
namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
  T text;
  ErrorText cache;

public:
  CachedErrorMessageImpl(T s) : text(s) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
}
class IVirtualMachine {
public:
  struct Methods {
    void *scriptMethods[60];
    void (*PostErrorToLogger)(IVirtualMachine *, const ICachedErrorMessage &, unsigned, int);
  } *methods;
  __forceinline void PostError(const char *text, unsigned stackID) {
    Internal::CachedErrorMessageImpl<const char *> error(text);
    methods->PostErrorToLogger(this, error, stackID, 2);
  }
};
}
class BSFixedString;
class NiAVObject;
class NiMatrix3;
class NiPoint3;
class TESForm;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
extern class NiAVObject *BSUtilities_GetObjectByName(class NiAVObject *apScene, class BSFixedString const &aName,
                                       bool bTestScenegraph, bool abDefer);
extern bool NiMatrix3_ToEulerAnglesXYZ(NiMatrix3 const *self, float &rfXAngle, float &rfYAngle, float &rfZAngle);
extern short TESObjectREFR_GetCalcLevel_void(TESObjectREFR const *self);
extern class TESWorldSpace *TESObjectREFR_GetWorldSpace(TESObjectREFR const *self);
extern class TESObjectREFR *GameScript_PlaceAtMeHelper(class NiPoint3 const &aPos, class NiPoint3 const &aRot,
                                          class TESObjectCELL *apCell, class TESWorldSpace *apWorld,
                                          class TESForm &arObject, unsigned int auiCount,
                                          unsigned short ausCalcLevel, bool abForcePersist,
                                          bool abInitiallyDisable, bool abTransient,
                                          class TESObjectREFR *apAttachParent);
extern char const *BSFixedString_QString(BSFixedString const *self);
extern int BSsprintf_char_u_int64_char(char *apDest, unsigned __int64 auiSize, char const *apFormat, ...);
extern void GameScript_LogFormError_BGSGameScriptUtils(class TESForm const *apObj, char const *apError, void *apVM,
                          unsigned int aStackID, int aSeverity);

#include <xmmintrin.h>
class NiMatrix3 {
public:
  __m128 rows[3];
};
struct NiTransform {
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
  NiTransform(const NiTransform &rhs) : m_Rotate(rhs.m_Rotate), m_fScale(1.0f) {
    _mm_store_ps(&m_Translate.x, _mm_load_ps(&rhs.m_Translate.x));
  }
};
class NiAVObject {
public:
  char localData[0x70];
  NiTransform m_world;
};
struct SceneMethods {
  void *beforeGet3D[140];
  NiAVObject *(*Get3D)(const TESObjectREFR *);
  static NiAVObject *get3D(const TESObjectREFR *ref) {
    return (*reinterpret_cast<SceneMethods *const *>(ref))->Get3D(ref);
  }
};
namespace GameScript {
// src: PC_PDB_2019 0x14140b720
TESObjectREFR *mem_ObjectReference_PlaceAtNode(BSScript::IVirtualMachine *apVM, unsigned auiStackID,
                                               TESObjectREFR *apSelf, const BSFixedString &nodeName,
                                               TESForm *object, unsigned count, bool forcePersist,
                                               bool initiallyDisable, bool transient,
                                               bool attachParent) throw() {
  TESObjectREFR *result = 0;
  if (!object) {
    apVM->PostError("Cannot place a None object", auiStackID);
  } else {
    NiAVObject *root = SceneMethods::get3D(apSelf);
    if (root) {
      NiAVObject *ptemp = BSUtilities_GetObjectByName(root, nodeName, true, true);
      if (ptemp) {
        NiPoint3 placepos, placerot;
        NiTransform trans(ptemp->m_world);
        placepos.x = trans.m_Translate.x;
        placepos.y = trans.m_Translate.y;
        placepos.z = trans.m_Translate.z;
        NiMatrix3_ToEulerAnglesXYZ(&trans.m_Rotate, placerot.x, placerot.y, placerot.z);
        if (count) {
          TESObjectCELL *cell = apSelf->pParentCell;
          result = GameScript_PlaceAtMeHelper(placepos, placerot, cell, TESObjectREFR_GetWorldSpace(apSelf), *object, count,
                                 TESObjectREFR_GetCalcLevel_void(apSelf), forcePersist, initiallyDisable, transient,
                                 attachParent ? apSelf : 0);
        }
      } else {
        char message[260];
        const char *name = BSFixedString_QString(&nodeName);
        BSsprintf_char_u_int64_char(message, sizeof(message), "does not have a node named '%s'",
                      name ? name : "<UNKNOWN>");
        GameScript_LogFormError_BGSGameScriptUtils(apSelf, message, apVM, auiStackID, 2);
      }
    } else
      GameScript_LogFormError_BGSGameScriptUtils(apSelf, "does not have any 3d and so cannot be placed at", apVM, auiStackID, 2);
  }
  return result;
}
}
