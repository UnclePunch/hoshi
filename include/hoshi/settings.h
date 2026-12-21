#ifndef HOSHISETTINGS_H
#define HOSHISETTINGS_H

#include "scene.h"

typedef enum OptionKind
{
    OPTKIND_VALUE,
    OPTKIND_MENU,
    OPTKIND_SCENE,
    OPTKIND_NUM,
} OptionKind;

typedef enum MenuPriority
{
    MENUPRI_VERYHIGH,
    MENUPRI_HIGH,
    MENUPRI_NORMAL,
    MENUPRI_LOW,
    MENUPRI_VERYLOW,
} MenuPriority;

typedef struct MenuDesc MenuDesc;

typedef struct OptionDesc
{
    char *name;
    char *description;
    OptionKind kind : 16;
    MenuPriority pri : 16;
    int *val;
    int min;
    union
    {
        int max;
        int value_num;
    };
    void (*on_change)(int val);
    union
    {
        struct
        {
            char **value_names;
        };
        struct
        {
            MenuDesc *menu_ptr;
        };
        struct
        {
            MajorKind major_idx;
        };
    };

} OptionDesc;

struct MenuDesc
{
    MenuDesc *prev;
    u16 cursor;
    u16 scroll;
    u16 option_num;
    OptionDesc *options[];
};

// Align to 1-byte boundaries
#pragma pack(push, 1)
typedef struct MenuSave
{
    u16 hash;
    u8 val;
} MenuSave;
#pragma pack(pop)

#endif