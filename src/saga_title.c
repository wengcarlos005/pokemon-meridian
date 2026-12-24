#include "global.h"
#include "saga_title.h"
#include "bg.h"
#include "clear_save_data_menu.h"
#include "decompress.h"
#include "gpu_regs.h"
#include "main.h"
#include "main_menu.h"
#include "malloc.h"
#include "m4a.h"
#include "palette.h"
#include "quickstart.h"
#include "event_data.h"
#include "reset_rtc_screen.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "title_screen.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// One 256-colour picture (BG1) and the blinking PRESS START (BG0). Drawn by tools/saga/art/title.py.

#define PICTURE_MAP     30
#define PROMPT_MAP      31
#define PROMPT_CHARS    3
#define PROMPT_PALETTE  15
#define PROMPT_WIDTH    12
#define PROMPT_X        5
#define PROMPT_Y        17

static const u32 sPicture_Gfx[] = INCGFX_U32("graphics/saga/title.png", ".8bpp.smol");
static const u16 sPicture_Pal[] = INCGFX_U16("graphics/saga/title.png", ".gbapal");
static const u32 sPrompt_Gfx[] = INCGFX_U32("graphics/saga/press_start.png", ".4bpp.smol");
static const u16 sPrompt_Pal[] = INCGFX_U16("graphics/saga/press_start.png", ".gbapal");

#define KEYS_DELETE_SAVE (B_BUTTON | SELECT_BUTTON | DPAD_UP)
#define KEYS_RESET_RTC   (B_BUTTON | SELECT_BUTTON | DPAD_LEFT)

#define tTimer data[0]

static void VBlankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void MainCB(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void LeaveTo(u8 taskId, TaskFunc func, u32 color)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, color);
    FadeOutBGM(4);
    gTasks[taskId].func = func;
}

static void Task_ToMainMenu(u8 taskId)
{
    if (!gPaletteFade.active)
        SetMainCallback2(CB2_InitMainMenu);
}

static void Task_ToClearSave(u8 taskId)
{
    if (!gPaletteFade.active)
        SetMainCallback2(CB2_InitClearSaveDataScreen);
}

static void Task_ToResetRtc(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        m4aMPlayAllStop();
        SetMainCallback2(CB2_InitResetRtcScreen);
    }
}

static void Task_Title(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    if (++gTasks[taskId].tTimer & 32)
        SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_BG0_ON);
    else
        ClearGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_BG0_ON);

    if (JOY_HELD(KEYS_DELETE_SAVE) == KEYS_DELETE_SAVE)
        LeaveTo(taskId, Task_ToClearSave, RGB_BLACK);
    else if (JOY_HELD(KEYS_RESET_RTC) == KEYS_RESET_RTC && CanResetRTC() == TRUE)
        LeaveTo(taskId, Task_ToResetRtc, RGB_BLACK);
    else if (JOY_NEW(A_BUTTON | START_BUTTON))
    {
        PlayCry_Normal(SPECIES_LUGIA, 0);
        LeaveTo(taskId, Task_ToMainMenu, RGB_WHITE);
    }
    else if (QUICKSTART && JOY_NEW(SELECT_BUTTON))
        Quickstart();
}

void CB2_InitSagaTitle(void)
{
    u32 x, y;
    u16 *map;

    SetVBlankCallback(NULL);
    StartTimer1();
    InitHeap(gHeap, HEAP_SIZE);
    ResetTasks();
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetPaletteFade();
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    DmaFill16(3, 0, (void *)VRAM, VRAM_SIZE);
    DmaFill32(3, 0, (void *)OAM, OAM_SIZE);
    DmaFill16(3, 0, (void *)PLTT, PLTT_SIZE);

    DecompressDataWithHeaderVram(sPicture_Gfx, (void *)BG_CHAR_ADDR(0));
    DecompressDataWithHeaderVram(sPrompt_Gfx, (void *)(BG_CHAR_ADDR(PROMPT_CHARS) + TILE_SIZE_4BPP));
    map = (u16 *)BG_SCREEN_ADDR(PICTURE_MAP);
    for (y = 0; y < DISPLAY_TILE_HEIGHT; y++)
        for (x = 0; x < DISPLAY_TILE_WIDTH; x++)
            map[y * 32 + x] = y * DISPLAY_TILE_WIDTH + x;
    map = (u16 *)BG_SCREEN_ADDR(PROMPT_MAP);
    for (y = 0; y < 2; y++)
        for (x = 0; x < PROMPT_WIDTH; x++)
            map[(y + PROMPT_Y) * 32 + PROMPT_X + x] = (y * PROMPT_WIDTH + x + 1) | (PROMPT_PALETTE << 12);
    LoadPalette(sPicture_Pal, 0, 224 * sizeof(u16));
    LoadPalette(sPrompt_Pal, BG_PLTT_ID(PROMPT_PALETTE), PLTT_SIZE_4BPP);

    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);
    SetGpuReg(REG_OFFSET_WININ, 0);
    SetGpuReg(REG_OFFSET_WINOUT, 0);
    SetGpuReg(REG_OFFSET_BG0HOFS, 0);
    SetGpuReg(REG_OFFSET_BG0VOFS, 0);
    SetGpuReg(REG_OFFSET_BG1HOFS, 0);
    SetGpuReg(REG_OFFSET_BG1VOFS, 0);
    SetGpuReg(REG_OFFSET_BG0CNT, BGCNT_PRIORITY(0) | BGCNT_CHARBASE(PROMPT_CHARS) | BGCNT_16COLOR | BGCNT_SCREENBASE(PROMPT_MAP) | BGCNT_TXT256x256);
    SetGpuReg(REG_OFFSET_BG1CNT, BGCNT_PRIORITY(1) | BGCNT_CHARBASE(0) | BGCNT_256COLOR | BGCNT_SCREENBASE(PICTURE_MAP) | BGCNT_TXT256x256);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON | DISPCNT_BG1_ON);

    if (QUICKSTART && QUICKSTART_HUD)
        CreateQuickstartHud();
    CreateTask(Task_Title, 0);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    EnableInterrupts(INTR_FLAG_VBLANK);
    SetVBlankCallback(VBlankCB);
    SetMainCallback2(MainCB);
    m4aSongNumStart(MUS_TITLE);
}
