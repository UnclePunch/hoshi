#ifndef KAR_H_HUD
#define KAR_H_HUD

#include "datatypes.h"
#include "obj.h"
#include "rider.h"

typedef enum HUDKind
{
    HUDKIND_0,
    HUDKIND_SPEEDOMETEROUT,
    HUDKIND_SPEEDOMETERIN,
    HUDKIND_TIMER,
    HUDKIND_PLYNUM,
    HUDKIND_PLICON,
    HUDKIND_HPBAR = 12,
    HUDKIND_HUDCAM = 19,
    HUDKIND_ITEMINDICATOR = 25,
    HUDKIND_PLYHUDPOS = 35,
    HUDKIND_INFMAPBASE4,
    HUDKIND_CITYPAUSE = 65,
    HUDKIND_CITYSTATBG = 66,
    HUDKIND_CITYSTATBAR = 67,
} HUDKind;

typedef struct HudMapIconData
{
    int x0;  // 0x00
    int x4;  // 0x04
    int x8;  // 0x08
    int xc;  // 0x0c
    int x10; // 0x10
    int x14; // 0x14
    int x18; // 0x1c
    int x1c; // 0x1c
    int ply; // 0x20
} HudMapIconData;

typedef struct HUDElementData // created by 80114e24
{
    int x0;            // 0x0
    HUDKind kind;      // 0x4
    u8 x8_80 : 1;      // 0x8, 0x80
    u8 x8_40 : 1;      // 0x8, 0x40
    u8 x8_20 : 1;      // 0x8, 0x20
    u8 x8_10 : 1;      // 0x8, 0x10
    u8 ply : 2;        // 0x8, 0x0c
    u8 is_visible : 1; // 0x8, 0x02
    u8 x8_01 : 1;      // 0x8, 0x01
    int xc;            //
    int x10;           //
    union
    {
        struct 
        {
            int hud_kind;           // 0x14, is 1 for this
            int hidden;             // 0x18, does not display if this is enabled
            int x1c;                // 0x1c
            int is_visible;         // 0x20
        } ply_num;
        struct 
        {
            int x14;            // 0x14
            int x18;            // 0x18
            int ply;            // 0x1c
            int is_visible;     // 0x20
        } plicon;
        struct
        {
            int x14;          // 0x1c
            int x18;          // 0x1c
            int x1c;          // 0x1c
            int x20;          // 0x2c
            int x24;          // 0x2c
            int x28;          // 0x2c
            int x2c;          // 0x2c
            int x30;          // 0x3c
            int x34;          // 0x3c
            int x38;          // 0x3c
            int x3c;          // 0x3c
            int x40;          // 0x4c
            int x44;          // 0x4c
            int x48;          // 0x4c
            JOBJ *kirby_jobj; // 0x4c
        } hp_bar;
        struct
        {
           int x14;         // 0x14
           int timer;       // 0x18
           JOBJ *x1c;       // 0x1c
           JOBJ *x20;       // 0x20
           JOBJ *x24;       // 0x24
        } speedometer_outer;
        struct
        {
           int x14;         // 0x14
           int x18;         // 0x18
           int x1c;         // 0x1c
           int x20;         // 0x20
           int x24;         // 0x24
           int x28;         // 0x28
           JOBJ *x2c;       // 0x2c
           JOBJ *x30;       // 0x30
           JOBJ *x34;       // 0x34
           JOBJ *x38;       // 0x38
           JOBJ *x3c;       // 0x3c
           JOBJ *x40;       // 0x40
        } timer;
        struct
        {   
            Vec3 pos[4];           // 0x14
            JOBJ *j[4];            // 0x34
        } ply_hud;
        struct
        {   
            int x14;           // 0x14
            int x18;           // 0x1c
            int x1c;           // 0x1c
            int ply;           // 0x20
            JOBJ *bar_j;       // 0x24
            JOBJ *num_right_j; // 0x28
            JOBJ *num_left_j;  // 0x2c
            JOBJ *sign_j;      // 0x30
        } city_stat_bar;
        struct
        {   
            int x14;                // 0x14
            int x18;                // 0x1c
            int x1c;                // 0x1c
            int ply;                // 0x20
            Vec3 ply_offset[2];    // 0x24
        } city_pause;
        struct
        {   
            Vec3 start_pos;         // 0x14
            Vec3 end_pos;           // 0x20
            JOBJ *start_j;          // 0x2c
            JOBJ *end_j;            // 0x30
        } inf_map_base_4;
    };
} HUDElementData;

// this is a generic copy of the initial data in the struct above
// for the purpose of facilitating the creation of new hud objects.
typedef struct HUDElementCommonData
{
    int x0;            // 0x0
    HUDKind kind;      // 0x4
    u8 x8_80 : 1;      // 0x8, 0x80
    u8 x8_40 : 1;      // 0x8, 0x40
    u8 x8_20 : 1;      // 0x8, 0x20
    u8 x8_10 : 1;      // 0x8, 0x10
    u8 ply : 2;        // 0x8, 0x0c
    u8 is_visible : 1; // 0x8, 0x02
    u8 x8_01 : 1;      // 0x8, 0x01
    int xc;            //
    int x10;           //
} HUDElementCommonData;

typedef enum HUDScreenEdgeKind
{
    SCREENEDGE_TOP,
    SCREENEDGE_BOTTOM,
    SCREENEDGE_LEFT,
    SCREENEDGE_RIGHT,
} HUDScreenEdgeKind;


static HSD_Archive **stc_if_all_s_archive = (HSD_Archive **)(0x805dd0e0 + 0x68c);
static HSD_Archive **stc_if_all_archive = (HSD_Archive **)(0x805dd0e0 + 0x690);
static u8 *g_hud_is_hidden = (u8 *)0x8048b5d9;  // this is a hoshi variable, placing it here for convenience

void CityHUD_CreateStatChart(int ply, int ply2);
void CityHUD_CreateStatBar(int ply, int ply2, int stat_kind);

void HUD_PauseCreate();
void HUD_PauseDestroy();
GOBJ *HUD_CreatePlyElement(int ply, JOBJDesc *j);
GOBJ *HUD_CreateMiscElement(JOBJ *desc, int p_link, int gx_link, int gx_pri);
GOBJ *HUD_CreateTimeUp(int ply);
GOBJ *HUD_CreateFinish(int ply);

void HUD_CreatePlyDamageP(int ply, RiderKind kind, int color_idx);
void HUD_CreatePlyDamageE(int ply, int enemy_kind);
void HUD_CreateDamageP(int ply, int view_idx, int is_enemy, int frame_idx);

void HUD_GXLink(GOBJ *g, int pass);
void HUD_AddElementData(GOBJ *g, HUDKind kind, int ply, int ply2);
void HUD_UpdateElement(JOBJ *j, int frame);

// this function handles scaling the plicon and rotating it based on the edge its on
HUDScreenEdgeKind HUD_AdjustPliconEdge(GOBJ *g, Vec3 *self_pos, Vec3 *opponent_pos, Vec3 *out_screen_pos, Vec3 *eye_pos);

HSD_Archive **Gm_GetIfAllCityArchive();   // IfAll1c, contains common city trial specific graphics (timer, ready, pause, etc)
HSD_Archive **Gm_GetIfAllScreenArchive(); // IfAll1Xs, contains player related HUD that needs to be scaled down based on screen number

#endif