#ifndef GUARD_SAGA_MENU_H
#define GUARD_SAGA_MENU_H

enum SagaBackdrop
{
    SAGA_BACKDROP_SEA,      // main menu, options
    SAGA_BACKDROP_MEADOW,   // party
    SAGA_BACKDROP_DUSK,     // bag
    SAGA_BACKDROP_COUNT,
};

#define SAGA_BACKDROP_PALETTE 11

void SagaMenu_LoadBackdrop(enum SagaBackdrop look, u32 charBase, u32 mapBase);
void SagaMenu_MoveBackdrop(void);
void SagaMenu_TextureWindow(u32 windowId, u32 from, u32 to);

#endif // GUARD_SAGA_MENU_H
