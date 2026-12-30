#include "f4_common.h"

inline void* operator new(size_t size, void* address) { return address; }

struct BSFixedString {
    BSFixedString(const char* text) throw();
    void* pData;
};

struct LocalInterface {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual bool unkA8(const BSFixedString* name, bool* found);
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    LocalInterface iface;
};

extern BSFixedString blockPipboy;
extern int32_t S20_MenuControls;
extern uint8_t atexit_lambda_d145360e_operator_blockPipboy;
extern Holder* pPlayer_2;

void atexit_atonexit(void* arg);

bool MenuControls_lambda_d145360e_operator_call(void* unused)
{
    int32_t flags = S20_MenuControls;
    bool bblockPipboy = false;
    if (!(flags & 1))
    {
        S20_MenuControls = flags | 1;
        new (&blockPipboy) BSFixedString("bBlockPipboy");
        atexit_atonexit(&atexit_lambda_d145360e_operator_blockPipboy);
    }
    return pPlayer_2->iface.unkA8(&blockPipboy, &bblockPipboy) && bblockPipboy;
}
