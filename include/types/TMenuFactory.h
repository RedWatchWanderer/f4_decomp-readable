// TMenuFactory: registers a menu with the UI; one object per menu, made at the start of the game (src: PDB 1.10.155)
#pragma once
#include "types/UI.h"

class IMenu;
class UIMessage;

template <class MenuType, const char* pMenuName> class TMenuFactory
{
public:
    TMenuFactory(void (*apStaticUpdate)() = nullptr)
    {
        UI::InitSDM();
        UI::QInstance().RegisterMenu(pMenuName, CreateMenu, apStaticUpdate);
    }
    static IMenu* CreateMenu(const UIMessage& arMessage);
};
