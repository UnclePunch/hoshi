#ifndef HOSHI_PRIV_H
#define HOSHI_PRIV_H

#include "reloc/reloc.h"
#include "hoshi/mod.h"
#include "hoshi/settings.h"
#include "code_patch/code_patch.h" //

#define HOSHI_VERSION 15
/*
  Mod File Version History:
   1 - (07-01-25) introductory version
   2 - (11-19-25) move relocs to the end of the file so they can be discarded at runtime
   3 - (12-15-25) define all mod data in a single ModDesc struct 
   4 - (12-24-25) split On3DLoad() into On3DLoadStart() and On3DLoadEnd()
   5 - (01-15-26) add OnFrameEnd()
   6 - (02-04-26) add mod export support
   7 - (03-14-26) write audio heap whereabouts to game memory
   8 - (05-10-26) move OnFrameEnd() to execute before engine frame increments
   9 - (06-18-26) add a bool to the ModDesc that indicates if the mod impacts gameplay
  10 - (09-27-26) add OnShowHUD, OnHideHUD, and g_hud_is_hidden
  11 - (10-02-26) add On3DPauseStart, On3DPauseEnd
  12 - (10-03-26) add OPTKIND_NUM support in hoshi settings
  13 - (10-21-26) add OnReset()
  14 - (11-14-26) add ModCredits
  15 - (11-24-26) update Hoshi_AddPreloadGameFile args to include priority
   */

typedef struct MenuDesc MenuDesc;
typedef struct MenuSave MenuSave;

typedef struct GlobalMod
{
    ModDesc *desc;
    ModHeader *mod_header;
    int entrynum;
    struct
    {
        int menu_num;
        MenuSave *menu_data;
        int user_size;
        void *user_data;
    } save;
    void *export;               // pointer to mod's exported data
} GlobalMod;

typedef struct ModloaderData
{
    struct
    {
        ModHeader *mod_header;
    } hoshi;
    int mod_num;
    GlobalMod *mods;
} ModloaderData;

extern ModloaderData *stc_modloader_data;

void OnFileLoad(ModHeader *file);
void *MemAllocPersistent(int size);
HSD_Archive *Archive_LoadFilePersistent(char *filename);
void OnSceneChange();
void OnSceneChange_Caller();
void Mods_CountFile(int entrynum, int *num);
void Mods_LoadFile_Callback(int r3, int *is_loaded);
void *Mods_LoadFile(int entrynum);
void Mods_LoadGlobal(int entrynum);
void Mods_LoadVS(int entrynum);
GlobalMod *Mods_GetFromName(char *name, int *out_index);

void Mods_SetDefaultSaveData();
void Mod_SetDefaultSaveData(GlobalMod *mod);
void Mods_OnLoadSaveData();
int Mod_OnLoadSaveData(GlobalMod *mod);

int _hash_32(const void *data, int size);

void Mod_CopyFromSave(GlobalMod *mod);
void Mod_CopyToSave(GlobalMod *mod);
void Mod_CopyAllFromSave();
void Mod_CopyAllToSave();

#endif