// SaveLoadMessageType
// src: PDB
#pragma once

enum SaveLoadMessageType
{
    AutoSaving = 0,
    QuickSaving = 1,
    QuickLoading = 2,
    EndSaveGame = 3,
    EndLoadGame = 4,
    CantFindQuickLoad = 5,
    CantSaveNow = 6,
    QuickSaveFailed_SavingNotAllowed = 7,
    AutoSaveFailed_SavingNotAllowed = 8,
};
