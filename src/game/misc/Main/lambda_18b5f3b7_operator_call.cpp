#include "f4_common.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
typedef uint64_t vfunc_t(...);

class BSFixedString;
int BSsprintf(char *, unsigned __int64, char const *, ...);
char * BSstristr(char *, char const *);
uint64_t Main_lambda_18b5f3b7_operator_call(uint64_t a1,uint8_t *a2);
class BSFixedString {
public:
    char const * QString() const;
};

extern uint8_t * SettingT_INISettingCollection_pCollection;
extern __declspec(thread) uint32_t etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
uint64_t Main_lambda_18b5f3b7_operator_call(uint64_t a1,uint8_t *a2)
{
    uint8_t *_Dst;
    uint8_t *v2;
    char v3;
    char *v4;
    char s228 [272];
    uint8_t s118[272];

    v4 = ((char *)(((::BSFixedString *)(a2))->QString()));
    strcpy_s(s228,0x104,v4);
    v4 = ::BSstristr(s228, (char const *)(".ESP"));
    if (((v4 == (char *)0x0) && (v4 = ::BSstristr(s228, (char const *)(".ESL")), v4 == (char *)0x0)) && (v4 = ::BSstristr(s228, (char const *)(".ESM")), v4 == (char *)0x0)) {
        return 1;
    }
    *v4 = '\0';
    ::BSsprintf((char *)s118, 0x104, (char const *)("data\\%s.ini"), s228);
    SettingT_INISettingCollection_InitCollection();
    v2 = SettingT_INISettingCollection_pCollection;
    MemoryContextScope ctx0(99);
    _Dst = SettingT_INISettingCollection_pCollection + 8;
    if (s118 != _Dst) {
        strcpy_s((char *)_Dst,0x104,(char *)s118);
    }
    v3 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v2 + 0x28)))(v2,0));
    if (v3 != '\0') {
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v2 + 0x48)))(v2);
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v2 + 0x30)))(v2);
    }
    return 1;
}
