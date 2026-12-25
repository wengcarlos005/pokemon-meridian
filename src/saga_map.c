#include "global.h"
#include "saga_map.h"
#include "bg.h"
#include "decompress.h"
#include "gpu_regs.h"
#include "international_string_util.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "region_map.h"
#include "regions.h"
#include "saga_progression.h"
#include "saga_regions.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "text.h"
#include "window.h"
#include "constants/map_types.h"
#include "constants/maps.h"
#include "constants/region_map_sections.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// START > MAPA: the maps of all the regions, one page for each. It opens on the player.
// The pictures and the tables of places are made by tools/saga/art/regionmap.py.

#define MAP_COLUMNS 28
#define MAP_ROWS 15
#define MAP_LEFT 1 // in cells of 8 dots, from the corner of the screen
#define MAP_TOP 2
#define CELL_FRAMES 4 // time for the cursor to move one cell

#define TAG_CURSOR 0x5A00
#define TAG_PLAYER 0x5A01

#define BAR_PALETTE 15

enum
{
    WIN_TITLE,
    WIN_PLACE,
};

// Where the player's icon goes, for each outdoor map
struct SagaMapSpot
{
    u8 mapNum;
    u8 x;
    u8 y;
};

struct SagaMapPage
{
    const u32 *gfx;
    const u32 *tilemap;
    const u16 *palette;
    const u8 *title;
    const u8 (*grid)[MAP_COLUMNS]; // map sections where there are no spots, else number of the map + 1
    const struct SagaMapSpot *spots;
    u16 paletteSize;
    enum Region region:8;
    u8 mapType; // enum RegionMapType, where there are no spots
    u8 mapGroup;
    u8 spotCount;
};

#include "data/saga_region_maps.h"

static EWRAM_DATA struct
{
    MainCallback callback;
    struct Sprite *cursor;
    struct Sprite *player;
    u8 state;
    u8 page;
    u8 playerPage; // ARRAY_COUNT(sPages): nowhere
    u8 playerX;
    u8 playerY;
    u8 x;
    u8 y;
    s8 dx;
    s8 dy;
    u8 step;
} *sSagaMap = NULL;

static const struct BgTemplate sBgTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .priority = 0,
    },
    {
        .bg = 2,
        .charBaseIndex = 1,
        .mapBaseIndex = 30,
        .paletteMode = 1,
        .priority = 2,
    },
};

static const struct WindowTemplate sWindowTemplates[] =
{
    [WIN_TITLE] = {
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = 30,
        .height = 2,
        .paletteNum = BAR_PALETTE,
        .baseBlock = 1,
    },
    [WIN_PLACE] = {
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 18,
        .width = 30,
        .height = 2,
        .paletteNum = BAR_PALETTE,
        .baseBlock = 61,
    },
    DUMMY_WIN_TEMPLATE
};

// 1 the bar, 2 its edge, 3-4 white text, 5-6 golden text
static const u16 sBarPalette[] =
{
    0, RGB(5, 7, 14), RGB(24, 21, 9), RGB(31, 31, 31), RGB(10, 13, 21), RGB(31, 27, 10), RGB(13, 11, 8),
};
static const u8 sWhite[] = {1, 3, 4};
static const u8 sGold[] = {1, 5, 6};

static const u16 sCursor_Pal[] = INCGFX_U16("graphics/pokenav/region_map/cursor.pal", ".gbapal");
static const u8 sCursor_Gfx[] = INCGFX_U8("graphics/pokenav/region_map/cursor_small.png", ".4bpp");
static const u16 sBrendan_Pal[] = INCGFX_U16("graphics/pokenav/region_map/brendan_icon.png", ".gbapal");
static const u8 sBrendan_Gfx[] = INCGFX_U8("graphics/pokenav/region_map/brendan_icon.png", ".4bpp");
static const u16 sMay_Pal[] = INCGFX_U16("graphics/pokenav/region_map/may_icon.png", ".gbapal");
static const u8 sMay_Gfx[] = INCGFX_U8("graphics/pokenav/region_map/may_icon.png", ".4bpp");
static const u16 sRed_Pal[] = INCGFX_U16("graphics/pokenav/region_map/red_icon.pal", ".gbapal");
static const u8 sRed_Gfx[] = INCGFX_U8("graphics/pokenav/region_map/red_icon.png", ".4bpp");
static const u16 sLeaf_Pal[] = INCGFX_U16("graphics/pokenav/region_map/leaf_icon.pal", ".gbapal");
static const u8 sLeaf_Gfx[] = INCGFX_U8("graphics/pokenav/region_map/leaf_icon.png", ".4bpp");

static const u8 sText_Levels[] = _("Nv. {STR_VAR_1} a {STR_VAR_2}");
static const u8 sText_Turn[] = _("{L_BUTTON}{R_BUTTON} REGIÃO");
static const u8 sText_Here[] = _("Você está aqui");

static const struct OamData sIconOam =
{
    .shape = SPRITE_SHAPE(16x16),
    .size = SPRITE_SIZE(16x16),
    .priority = 1,
};

static const union AnimCmd sAnim_Still[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END
};

static const union AnimCmd sAnim_Cursor[] =
{
    ANIMCMD_FRAME(0, 20),
    ANIMCMD_FRAME(4, 20),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd *const sAnims_Still[] = {sAnim_Still};
static const union AnimCmd *const sAnims_Cursor[] = {sAnim_Cursor};

static void SpriteCB_Blink(struct Sprite *sprite)
{
    if (sprite->data[0]) // on the page
        sprite->invisible = (++sprite->data[1] / 24) & 1;
    else
        sprite->invisible = TRUE;
}

static void CB2_SagaMap(void);
static void VBlankCB_SagaMap(void);

// The same pointer for every map of a place
static const u8 *GetPlaceNameOfMap(u32 mapGroup, u32 mapNum)
{
    const u8 *name = Saga_GetPlaceName(mapGroup, mapNum);

    if (name == NULL)
        name = gRegionMapEntries[Overworld_GetMapHeaderByGroupAndId(mapGroup, mapNum)->regionMapSectionId].name;
    return name;
}

static void FindPlayer(void)
{
    enum Region region = GetCurrentRegion();
    u32 page, i;
    u16 x, y;

    sSagaMap->playerPage = ARRAY_COUNT(sPages);
    for (page = 0; page < ARRAY_COUNT(sPages); page++)
    {
        const struct SagaMapPage *p = &sPages[page];

        if (p->region != region)
            continue;
        sSagaMap->page = page; // at least the region is known
        sSagaMap->x = MAP_COLUMNS / 2;
        sSagaMap->y = MAP_ROWS / 2;
        if (p->spots == NULL)
        {
            if (p->mapType != GetRegionMapType(gMapHeader.regionMapSectionId))
                continue;
            if (!GetPlayerPositionOnRegionMap(&x, &y))
                return;
            x -= MAP_LEFT;
            y -= MAP_TOP;
            if (x >= MAP_COLUMNS || y >= MAP_ROWS)
                return;
        }
        else
        {
            const u8 *name = GetPlaceNameOfMap(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum);

            for (i = 0; i < p->spotCount; i++)
            {
                if (GetPlaceNameOfMap(p->mapGroup, p->spots[i].mapNum) == name)
                    break;
            }
            if (i == p->spotCount)
                return;
            x = p->spots[i].x;
            y = p->spots[i].y;
        }
        sSagaMap->playerPage = page;
        sSagaMap->x = sSagaMap->playerX = x;
        sSagaMap->y = sSagaMap->playerY = y;
        return;
    }
}

static void PrintPlace(void)
{
    const struct SagaMapPage *page = &sPages[sSagaMap->page];
    u32 place = page->grid[sSagaMap->y][sSagaMap->x];
    bool32 here = sSagaMap->page == sSagaMap->playerPage && sSagaMap->x == sSagaMap->playerX && sSagaMap->y == sSagaMap->playerY;
    const u8 *name = NULL;

    FillWindowPixelBuffer(WIN_PLACE, PIXEL_FILL(1));
    FillWindowPixelRect(WIN_PLACE, PIXEL_FILL(2), 0, 0, DISPLAY_WIDTH, 1);
    if (here && gMapHeader.mapType == MAP_TYPE_UNDERGROUND) // caves share the cell of a route
        name = GetPlaceNameOfMap(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum);
    else if (page->spots != NULL && place != 0)
        name = GetPlaceNameOfMap(page->mapGroup, place - 1);
    else if (page->spots == NULL && place != MAPSEC_NONE)
        name = gRegionMapEntries[place].name;
    if (name != NULL)
        AddTextPrinterParameterized3(WIN_PLACE, FONT_NORMAL, 8, 1, sWhite, TEXT_SKIP_DRAW, name);
    if (here)
        AddTextPrinterParameterized3(WIN_PLACE, FONT_SMALL, GetStringRightAlignXOffset(FONT_SMALL, sText_Here, DISPLAY_WIDTH - 8), 2, sGold, TEXT_SKIP_DRAW, sText_Here);
    CopyWindowToVram(WIN_PLACE, COPYWIN_GFX);
}

static void PrintTitle(void)
{
    const struct SagaMapPage *page = &sPages[sSagaMap->page];
    const struct SagaRegionProfile *profile = GetSagaRegionProfile(page->region);

    FillWindowPixelBuffer(WIN_TITLE, PIXEL_FILL(1));
    FillWindowPixelRect(WIN_TITLE, PIXEL_FILL(2), 0, 15, DISPLAY_WIDTH, 1);
    AddTextPrinterParameterized3(WIN_TITLE, FONT_NORMAL, 8, 0, sGold, TEXT_SKIP_DRAW, page->title);
    if (page->spots != NULL || page->mapType == REGION_MAP_KANTO || page->mapType == REGION_MAP_HOENN)
    {
        ConvertIntToDecimalStringN(gStringVar1, max(profile->minLevel, 1), STR_CONV_MODE_LEFT_ALIGN, 4);
        ConvertIntToDecimalStringN(gStringVar2, profile->maxLevel, STR_CONV_MODE_LEFT_ALIGN, 4);
        StringExpandPlaceholders(gStringVar4, sText_Levels);
        AddTextPrinterParameterized3(WIN_TITLE, FONT_SMALL, 96, 1, sWhite, TEXT_SKIP_DRAW, gStringVar4);
    }
    AddTextPrinterParameterized3(WIN_TITLE, FONT_SMALL, GetStringRightAlignXOffset(FONT_SMALL, sText_Turn, DISPLAY_WIDTH - 6), 1, sWhite, TEXT_SKIP_DRAW, sText_Turn);
    CopyWindowToVram(WIN_TITLE, COPYWIN_GFX);
}

// While the screen is black
static void LoadPage(void)
{
    const struct SagaMapPage *page = &sPages[sSagaMap->page];
    bool32 here = sSagaMap->page == sSagaMap->playerPage;

    DecompressDataWithHeaderVram(page->gfx, (void *)BG_CHAR_ADDR(1));
    DecompressDataWithHeaderVram(page->tilemap, (void *)BG_SCREEN_ADDR(30));
    LoadPalette(page->palette, BG_PLTT_ID(0), page->paletteSize);
    if (here)
    {
        sSagaMap->x = sSagaMap->playerX;
        sSagaMap->y = sSagaMap->playerY;
    }
    sSagaMap->player->data[0] = here;
    sSagaMap->player->data[1] = 0;
    sSagaMap->cursor->x = (sSagaMap->x + MAP_LEFT) * 8 + 4;
    sSagaMap->cursor->y = (sSagaMap->y + MAP_TOP) * 8 + 4;
    PrintTitle();
    PrintPlace();
}

static struct Sprite *CreateIcon(const u8 *gfx, u32 size, const u16 *palette, u32 tag, const union AnimCmd *const *anims, u32 subpriority)
{
    struct SpriteSheet sheet = {gfx, size, tag};
    struct SpritePalette pal = {palette, tag};
    struct SpriteTemplate template = {tag, tag, &sIconOam, anims, NULL, gDummySpriteAffineAnimTable, SpriteCallbackDummy};

    LoadSpriteSheet(&sheet);
    LoadSpritePalette(&pal);
    return &gSprites[CreateSprite(&template, 0, 0, subpriority)];
}

static void CreateIcons(void)
{
    static const struct { const u8 *gfx; const u16 *palette; } sLooks[2][GENDER_COUNT] =
    {
        {{sBrendan_Gfx, sBrendan_Pal}, {sMay_Gfx, sMay_Pal}},
        {{sRed_Gfx, sRed_Pal}, {sLeaf_Gfx, sLeaf_Pal}},
    };
    u32 gender = gSaveBlock2Ptr->playerGender;

    sSagaMap->cursor = CreateIcon(sCursor_Gfx, sizeof(sCursor_Gfx), sCursor_Pal, TAG_CURSOR, sAnims_Cursor, 0);
    sSagaMap->player = CreateIcon(sLooks[IS_FRLG][gender].gfx, sizeof(sRed_Gfx), sLooks[IS_FRLG][gender].palette, TAG_PLAYER, sAnims_Still, 1);
    sSagaMap->player->callback = SpriteCB_Blink;
    sSagaMap->player->x = (sSagaMap->playerX + MAP_LEFT) * 8 + 4;
    sSagaMap->player->y = (sSagaMap->playerY + MAP_TOP) * 8 + 4;
}

void SagaMap_Open(MainCallback callback)
{
    sSagaMap = AllocZeroed(sizeof(*sSagaMap));
    sSagaMap->callback = callback;
    FindPlayer();
    SetMainCallback2(CB2_SagaMap);
}

static void SetUp(void)
{
    SetVBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    ResetPaletteFade();
    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
    ChangeBgX(0, 0, BG_COORD_SET);
    ChangeBgY(0, 0, BG_COORD_SET);
    ChangeBgX(2, 0, BG_COORD_SET);
    ChangeBgY(2, 0, BG_COORD_SET);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_WININ, 0);
    SetGpuReg(REG_OFFSET_WINOUT, 0);
    DmaClearLarge16(3, (void *)VRAM, VRAM_SIZE, 0x1000);
    DmaClear32(3, (void *)PLTT, PLTT_SIZE);
    InitWindows(sWindowTemplates);
    DeactivateAllTextPrinters();
    LoadPalette(sBarPalette, BG_PLTT_ID(BAR_PALETTE), sizeof(sBarPalette));
    SetBgTilemapBuffer(0, AllocZeroed(BG_SCREEN_SIZE));
    PutWindowTilemap(WIN_TITLE);
    PutWindowTilemap(WIN_PLACE);
    CopyBgTilemapBufferToVram(0);
    CreateIcons();
    LoadPage();
}

static void MoveCursor(void)
{
    if (sSagaMap->step != 0)
    {
        sSagaMap->step--;
        sSagaMap->cursor->x += sSagaMap->dx * (8 / CELL_FRAMES);
        sSagaMap->cursor->y += sSagaMap->dy * (8 / CELL_FRAMES);
        if (sSagaMap->step != 0)
            return;
        sSagaMap->x += sSagaMap->dx;
        sSagaMap->y += sSagaMap->dy;
        PrintPlace();
    }
    sSagaMap->dx = sSagaMap->dy = 0;
    if (JOY_HELD(DPAD_LEFT) && sSagaMap->x > 0)
        sSagaMap->dx = -1;
    else if (JOY_HELD(DPAD_RIGHT) && sSagaMap->x < MAP_COLUMNS - 1)
        sSagaMap->dx = 1;
    if (JOY_HELD(DPAD_UP) && sSagaMap->y > 0)
        sSagaMap->dy = -1;
    else if (JOY_HELD(DPAD_DOWN) && sSagaMap->y < MAP_ROWS - 1)
        sSagaMap->dy = 1;
    if (sSagaMap->dx != 0 || sSagaMap->dy != 0)
        sSagaMap->step = CELL_FRAMES;
}

enum
{
    STATE_SET_UP,
    STATE_FADE_IN,
    STATE_INPUT,
    STATE_TURN,
    STATE_CLOSE,
};

static void CB2_SagaMap(void)
{
    MainCallback callback;

    switch (sSagaMap->state)
    {
    case STATE_SET_UP:
        SetUp();
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        SetVBlankCallback(VBlankCB_SagaMap);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
        ShowBg(0);
        ShowBg(2);
        sSagaMap->state = STATE_FADE_IN;
        break;
    case STATE_FADE_IN:
        if (!gPaletteFade.active)
            sSagaMap->state = STATE_INPUT;
        break;
    case STATE_INPUT:
        if (JOY_NEW(B_BUTTON | START_BUTTON))
        {
            PlaySE(SE_SELECT);
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            sSagaMap->state = STATE_CLOSE;
        }
        else if (JOY_NEW(L_BUTTON | R_BUTTON | SELECT_BUTTON))
        {
            PlaySE(SE_DEX_PAGE);
            sSagaMap->step = 0;
            if (JOY_NEW(L_BUTTON))
                sSagaMap->page += ARRAY_COUNT(sPages) - 1;
            else
                sSagaMap->page++;
            sSagaMap->page %= ARRAY_COUNT(sPages);
            BeginNormalPaletteFade(PALETTES_ALL, -3, 0, 16, RGB_BLACK);
            sSagaMap->state = STATE_TURN;
        }
        else
        {
            MoveCursor();
        }
        break;
    case STATE_TURN:
        if (!gPaletteFade.active)
        {
            LoadPage();
            BeginNormalPaletteFade(PALETTES_ALL, -3, 16, 0, RGB_BLACK);
            sSagaMap->state = STATE_FADE_IN;
        }
        break;
    case STATE_CLOSE:
        if (gPaletteFade.active)
            break;
        callback = sSagaMap->callback;
        SetVBlankCallback(NULL);
        Free(GetBgTilemapBuffer(0));
        SetBgTilemapBuffer(0, NULL);
        FreeAllWindowBuffers();
        ResetSpriteData();
        FreeAllSpritePalettes();
        TRY_FREE_AND_SET_NULL(sSagaMap);
        SetMainCallback2(callback);
        return;
    }
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB_SagaMap(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}
