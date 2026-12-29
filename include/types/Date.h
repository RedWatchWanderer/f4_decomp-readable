// Date: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct FullDate;

class Date
{
public:
    unsigned short GetYear() const;
    unsigned short GetDay() const;
    int GetMonth() const;
    int IsHoliday() const;
    static FullDate GetHolidayDate(int);
    static FullDate CalculateFullDate(unsigned short);

    unsigned short sDate;   // 0x0
    unsigned short sYear;   // 0x2
};   // 0x4
