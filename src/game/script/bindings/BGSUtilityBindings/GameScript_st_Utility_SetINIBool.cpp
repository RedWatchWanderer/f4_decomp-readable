#include "f4_common.h"
typedef uint64_t vfunc_t(...);

class BSFixedString;
class Setting;
int BSsprintf(char *, unsigned __int64, char const *, ...);
namespace SettingHandlerMap { void SettingUpdated(::Setting const &); }
void GameScript_st_Utility_SetINIBool(int64_t *a1,uint32_t a2,uint64_t a3,uint8_t *a4, uint8_t a5);
class BSFixedString {
public:
    char const * QString() const;
};

extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
extern uint8_t * SettingT_INIPrefSettingCollection_pCollection;
extern uint8_t * SettingT_INISettingCollection_pCollection;
void SettingT_INISettingCollection_InitCollection();

void SettingT_INIPrefSettingCollection_InitCollection();
uint8_t * SettingCollectionList_Setting_GetPtr(uint8_t *, char *);
uint8_t BSFixedString_ctor_void(uint8_t *);
void BSFixedString_dtor(uint8_t *);

uint32_t Setting_DataType(char *);
uint8_t BSScript_ICachedErrorMessage_ctor(uint8_t *);
void BSScript_ICachedErrorMessage_dtor(uint8_t *);

void GameScript_st_Utility_SetINIBool(int64_t *a1,uint32_t a2,uint64_t a3,uint8_t *a4, uint8_t a5)
{
    uint32_t SVar1;
    char *v2;
    uint8_t *v3;
    char *v4;
    struct { uint8_t **f0; char *f1; } m_s428;
    uint8_t s418[16];
    char s408 [1024];

    v2 = ((char *)(((::BSFixedString *)(a4))->QString()));
    SettingT_INISettingCollection_InitCollection();
    v3 = SettingCollectionList_Setting_GetPtr((uint8_t *)SettingT_INISettingCollection_pCollection,v2);
    if (v3 == (uint8_t *)0x0) {
        v2 = ((char *)(((::BSFixedString *)(a4))->QString()));
        SettingT_INIPrefSettingCollection_InitCollection();
        v3 = SettingCollectionList_Setting_GetPtr((uint8_t *)SettingT_INIPrefSettingCollection_pCollection,v2);
        if (v3 == (uint8_t *)0x0) {
            v2 = ((char *)(((::BSFixedString *)(a4))->QString()));
            v4 = "INI setting \"%s\" does not exist";
            goto LAB_14145200f;
        }
    }
    SVar1 = Setting_DataType(*(char **)(v3 + 0x10));
    if (SVar1 == 0) {
        v3[8] = a5;
        ::SettingHandlerMap::SettingUpdated(*(::Setting const *)(v3));
        return;
    }
    v2 = ((char *)(((::BSFixedString *)(a4))->QString()));
    v4 = "INI setting \"%s\" is not a boolean";
LAB_14145200f:
    ::BSsprintf(s408, 0x400, (char const *)(v4), v2);
    BSScript_ICachedErrorMessage_ctor((uint8_t *)&m_s428.f0);
    m_s428.f0 = (uint8_t **)(&BSScript_Internal_CachedErrorMessageImpl_char_vftable_2);
    m_s428.f1 = s408;
    BSFixedString_ctor_void(s418);
    (*(vfunc_t *)(*(vfunc_t **)(*a1 + 0x1e0)))(a1,&m_s428.f0,a2,2);
    BSFixedString_dtor(s418);
    BSScript_ICachedErrorMessage_dtor((uint8_t *)&m_s428.f0);
    return;
}
