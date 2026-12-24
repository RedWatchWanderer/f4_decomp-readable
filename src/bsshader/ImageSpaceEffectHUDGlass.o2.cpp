// Functions of bsshader/ImageSpaceEffectHUDGlass in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x142c0ba80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectHUDGlass {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectHUDGlass()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectHUDGlass

// @f4 0x142c0ba90
namespace ns_atexit_Blur1Tex {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Blur1Tex_2;
void ImageSpaceTexture_dtor(void *object);

void atexit_Blur1Tex() { ImageSpaceTexture_dtor(&Blur1Tex_2); }
}   // namespace ns_atexit_Blur1Tex

// @f4 0x142c0baa0
namespace ns_atexit_Blur2Tex {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Blur2Tex_2;
void ImageSpaceTexture_dtor(void *object);

void atexit_Blur2Tex() { ImageSpaceTexture_dtor(&Blur2Tex_2); }
}   // namespace ns_atexit_Blur2Tex

// @f4 0x142c0bab0
namespace ns_atexit_bDoHUDQuads {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bDoHUDQuads_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bDoHUDQuads:Display" (the key of the setting at bDoHUDQuads_2)
void DestroyINISetting_bDoHUDQuads_Display()
{
	bDoHUDQuads_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bDoHUDQuads_2));
	Setting_dtor(&bDoHUDQuads_2);
}
}   // namespace ns_atexit_bDoHUDQuads

// @f4 0x142c0baf0
namespace ns_atexit_bDoHUDQuadsMerge {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bDoHUDQuadsMerge_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bDoHUDQuadsMerge:Display" (the key of the setting at bDoHUDQuadsMerge_2)
void DestroyINISetting_bDoHUDQuadsMerge_Display()
{
	bDoHUDQuadsMerge_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bDoHUDQuadsMerge_2));
	Setting_dtor(&bDoHUDQuadsMerge_2);
}
}   // namespace ns_atexit_bDoHUDQuadsMerge

// @f4 0x142c0bb30
namespace ns_atexit_fHUDQuadsOffset {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fHUDQuadsOffset_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fHUDQuadsOffset:Display" (the key of the setting at fHUDQuadsOffset_2)
void DestroyINISetting_fHUDQuadsOffset_Display()
{
	fHUDQuadsOffset_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fHUDQuadsOffset_2));
	Setting_dtor(&fHUDQuadsOffset_2);
}
}   // namespace ns_atexit_fHUDQuadsOffset
