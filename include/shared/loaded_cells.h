#pragma once
// The functions of TES and GridCellArray that hand each loaded cell, or each reference in the loaded cells, to a function object
// (src: PC_PDB_2019, shared/fileio/TES.h, shared/misc/GridCell.h and shared/tesforms/world/TESObjectCELL.h).
#include "f4_common.h"
#include "enums/BSContainer.h"
#include "layout/TES.h"
#include "types/GridCell.h"
#include "types/GridCellArray.h"
#include "types/TESObjectCELL.h"

namespace loaded_cells {
using BSContainer::ForEachResult;

class TESObjectCELL : public ::TESObjectCELL
{
public:
    bool GetAttached() const { return cCellState == CS_ATTACHED; }
    template <class F> ForEachResult ForEachReference(const F& arFunc) const;
};

// Hands the references of a cell to arFunc.
template <class F> struct ForEachReferenceFunc
{
    const F& arFunc;
    ForEachReferenceFunc(const F& arFunc) : arFunc(arFunc) {}
    ForEachResult operator()(const TESObjectCELL& arCell) const { return arCell.ForEachReference(arFunc); }
};

class GridCellArray : public ::GridCellArray
{
public:
    template <class F> ForEachResult ForEachAttachedCell(const F& arFunc, TESObjectCELL* apStartCell) const;
};

struct TES : layout::TES
{
    TESObjectCELL* GetSkyCell() const;
    template <class F> ForEachResult ForEachLoadedCell(const F& arFunc, TESObjectCELL* apStartCell) const;
    template <class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes;

template <class F> ForEachResult GridCellArray::ForEachAttachedCell(const F& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult eresult = BSContainer::Continue;
    for (unsigned int x = 0; x < uiDimension && eresult == BSContainer::Continue; ++x)
    {
        for (unsigned int y = 0; y < uiDimension && eresult == BSContainer::Continue; ++y)
        {
            TESObjectCELL* pcell = static_cast<TESObjectCELL*>(Get(x, y)->pCell);
            if (pcell && pcell->GetAttached())
            {
                if (apStartCell)
                {
                    if (apStartCell != pcell)
                        continue;
                    apStartCell = nullptr;
                }
                eresult = arFunc(*pcell);
            }
        }
    }
    return eresult;
}

template <class F> ForEachResult TES::ForEachLoadedCell(const F& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    if (tes->pInteriorCell)
        result = arFunc(*static_cast<TESObjectCELL*>(tes->pInteriorCell));
    else
    {
        result = static_cast<GridCellArray*>(pGridCellA)->ForEachAttachedCell(arFunc, apStartCell);
        if (result == BSContainer::Continue)
        {
            TESObjectCELL* pskyCell = GetSkyCell();
            if (pskyCell && pskyCell->GetAttached())
                result = arFunc(*pskyCell);
        }
    }
    return result;
}

template <class F> ForEachResult TES::ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachReferenceFunc<F> func(arFunc);
    return ForEachLoadedCell(func, apStartCell);
}
}   // namespace loaded_cells
