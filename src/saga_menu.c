#include "global.h"
#include "saga_menu.h"
#include "bg.h"
#include "decompress.h"
#include "gpu_regs.h"
#include "main.h"
#include "palette.h"
#include "window.h"
#include "constants/rgb.h"

// The texture that drifts behind the menus, on BG3, and the weave on their windows.
// Pictures: tools/saga/art/menus.py

static const u32 sBackdrop_Gfx[] = INCGFX_U32("graphics/saga/menu_backdrop.png", ".4bpp.smol");

// 1-4 the wave, 5-6 the balls, 7 the sparkles
static const u16 sBackdrop_Pals[SAGA_BACKDROP_COUNT][8] =
{
    [SAGA_BACKDROP_SEA]    = {0, RGB(6, 8, 19), RGB(7, 11, 22), RGB(9, 14, 25), RGB(11, 17, 27), RGB(13, 20, 29), RGB(8, 12, 23), RGB(24, 28, 31)},
    [SAGA_BACKDROP_MEADOW] = {0, RGB(4, 15, 14), RGB(5, 17, 16), RGB(7, 20, 17), RGB(9, 22, 18), RGB(13, 25, 20), RGB(6, 18, 16), RGB(25, 31, 24)},
    [SAGA_BACKDROP_DUSK]   = {0, RGB(14, 7, 19), RGB(17, 9, 21), RGB(21, 11, 21), RGB(24, 14, 20), RGB(28, 18, 20), RGB(19, 10, 21), RGB(31, 28, 22)},
};

static const struct BgTemplate sBackdropTemplate =
{
    .bg = 3,
    .priority = 3,
};

// Call it after the menu has set up its own backgrounds. Takes 2 KB at charBase.
void SagaMenu_LoadBackdrop(enum SagaBackdrop look, u32 charBase, u32 mapBase)
{
    struct BgTemplate template = sBackdropTemplate;
    u16 *map = (u16 *)BG_SCREEN_ADDR(mapBase);
    u32 x, y;

    template.charBaseIndex = charBase;
    template.mapBaseIndex = mapBase;
    InitBgFromTemplate(&template);
    DecompressDataWithHeaderVram(sBackdrop_Gfx, (void *)BG_CHAR_ADDR(charBase));
    for (y = 0; y < 32; y++)
        for (x = 0; x < 32; x++)
            map[y * 32 + x] = ((y % 8) * 8 + x % 8) | (SAGA_BACKDROP_PALETTE << 12);
    LoadPalette(sBackdrop_Pals[look], BG_PLTT_ID(SAGA_BACKDROP_PALETTE), sizeof(sBackdrop_Pals[look]));
    ShowBg(3);
}

// In the V-blank of the menu
void SagaMenu_MoveBackdrop(void)
{
    u32 pos = gMain.vblankCounter2 / 3;

    SetGpuReg(REG_OFFSET_BG3HOFS, pos % 64);
    SetGpuReg(REG_OFFSET_BG3VOFS, (pos / 2) % 64);
}

// A lattice of thin lines, 16x16. One hex digit for each dot.
static const u32 sWeave[16][2] =
{
    {0x00000001, 0x00000000}, {0x00000010, 0x10000000}, {0x00000100, 0x01000000}, {0x00001000, 0x00100000},
    {0x00010000, 0x00010000}, {0x00100000, 0x00001000}, {0x01000000, 0x00000100}, {0x10000000, 0x00000010},
    {0x00000000, 0x00000001}, {0x10000000, 0x00000010}, {0x01000000, 0x00000100}, {0x00100000, 0x00001000},
    {0x00010000, 0x00010000}, {0x00001000, 0x00100000}, {0x00000100, 0x01000000}, {0x00000010, 0x10000000},
};

// Turns part of the empty dots of a window (colour `from`) into the lattice. Safe to repeat after new text.
void SagaMenu_TextureWindow(u32 windowId, u32 from, u32 to)
{
    u32 *row = (u32 *)GetWindowAttribute(windowId, WINDOW_TILE_DATA);
    u32 width = GetWindowAttribute(windowId, WINDOW_WIDTH);
    u32 height = GetWindowAttribute(windowId, WINDOW_HEIGHT);
    u32 x, y, line, other;

    for (y = 0; y < height; y++)
    {
        for (x = 0; x < width; x++)
        {
            for (line = 0; line < 8; line++, row++)
            {
                other = *row ^ (from * 0x11111111); // digits that are not `from`
                other |= other >> 1;
                other |= other >> 2;
                *row ^= (~other & sWeave[(y & 1) * 8 + line][x & 1]) * (from ^ to);
            }
        }
    }
}
