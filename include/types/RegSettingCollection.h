// RegSettingCollection: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class Setting;

class RegSettingCollection
{
public:
    virtual ~RegSettingCollection();
    virtual void Add(Setting *);
    virtual void Remove(Setting *);
    virtual bool WriteSetting(Setting &);
    virtual bool ReadSetting(Setting &);
    virtual bool Open(bool);
    virtual bool Close();
    virtual bool ReadSettingsFromProfile();
    virtual bool WriteSettings();
    virtual bool ReadSettings();
};
