#include "global.h"
#include "battle.h"
#include "battle_anim.h"
#include "data.h"
#include "decompress.h"
#include "palette.h"
#include "util.h"
#include "event_data.h"
#include "pokemon.h"
#include "sprite.h"
#include "task.h"
#include "trainer.h"
#include "trainer_pokemon_sprites.h"
#include "config/saga.h"
#include "constants/battle_anim.h"
#include "constants/trainers.h"

// The emblem that opens a great power, the trainer who calls it, and the burst of a critical hit.
// Pictures: tools/saga/art/emblems.py

static void SpriteCB_Emblem(struct Sprite *sprite);
static void SpriteCB_Spark(struct Sprite *sprite);

#define sTimer  data[0]
#define sPosX   data[1]
#define sPosY   data[2]
#define sSpeedX data[3]
#define sSpeedY data[4]

#define EMBLEM_X 120
#define EMBLEM_Y 54

static const union AffineAnimCmd sAffineAnim_Emblem[] =
{
    AFFINEANIMCMD_FRAME(0x10, 0x10, 0, 0),
    AFFINEANIMCMD_FRAME(0x18, 0x18, 0, 12),     // comes forward
    AFFINEANIMCMD_FRAME(-0x8, -0x8, 0, 8),
    AFFINEANIMCMD_FRAME(0, 0, 0, 34),
    AFFINEANIMCMD_FRAME(-0x4, 0x10, 0, 6),
    AFFINEANIMCMD_FRAME(-0x18, 0x18, 0, 8),     // closes like a door
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd *const sAffineAnims_Emblem[] =
{
    sAffineAnim_Emblem,
};

#define EMBLEM(name, tag)                               \
const struct SpriteTemplate name =                      \
{                                                       \
    .tileTag = tag,                                     \
    .paletteTag = tag,                                  \
    .oam = &gOamData_AffineDouble_ObjNormal_64x64,      \
    .affineAnims = sAffineAnims_Emblem,                 \
    .callback = SpriteCB_Emblem,                        \
}

EMBLEM(gSagaEmblemMegaSpriteTemplate, ANIM_TAG_SAGA_EMBLEM_MEGA);
EMBLEM(gSagaEmblemDynamaxSpriteTemplate, ANIM_TAG_SAGA_EMBLEM_DYNAMAX);
EMBLEM(gSagaEmblemZSpriteTemplate, ANIM_TAG_SAGA_EMBLEM_Z);

static void SpriteCB_EmblemWait(struct Sprite *sprite)
{
    if (sprite->affineAnimEnded)
        DestroyAnimSprite(sprite);
}

static void SpriteCB_Emblem(struct Sprite *sprite)
{
    sprite->x = EMBLEM_X;
    sprite->y = EMBLEM_Y;
    sprite->oam.priority = 0;
    sprite->callback = SpriteCB_EmblemWait;
}

// The stone at twice its size: it hides the largest Pokemon. It shivers before it breaks.
static const union AffineAnimCmd sAffineAnim_Capsule[] =
{
    AFFINEANIMCMD_FRAME(0x10, 0x10, 0, 0),
    AFFINEANIMCMD_FRAME(0x10, 0x10, 0, 31),
    AFFINEANIMCMD_FRAME(0, 0, 2, 2),
    AFFINEANIMCMD_FRAME(0, 0, -2, 4),
    AFFINEANIMCMD_FRAME(0, 0, 2, 4),
    AFFINEANIMCMD_FRAME(0, 0, -2, 4),
    AFFINEANIMCMD_FRAME(0, 0, 2, 4),
    AFFINEANIMCMD_FRAME(0, 0, -2, 4),
    AFFINEANIMCMD_FRAME(0, 0, 2, 2),
    AFFINEANIMCMD_FRAME(0, 0, 0, 4),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd *const sAffineAnims_Capsule[] =
{
    sAffineAnim_Capsule,
};

static void SpriteCB_Capsule(struct Sprite *sprite)
{
    sprite->x = GetBattlerSpriteCoord(gBattleAnimAttacker, BATTLER_COORD_X_2);
    sprite->y = GetBattlerSpriteCoord(gBattleAnimAttacker, BATTLER_COORD_Y_PIC_OFFSET);
    sprite->oam.priority = 1; // the text box stays in front
    sprite->callback = SpriteCB_EmblemWait;
}

const struct SpriteTemplate gSagaCapsuleSpriteTemplate =
{
    .tileTag = ANIM_TAG_MEGA_STONE,
    .paletteTag = ANIM_TAG_MEGA_STONE,
    .oam = &gOamData_AffineDouble_ObjNormal_64x64,
    .affineAnims = sAffineAnims_Capsule,
    .callback = SpriteCB_Capsule,
};

const struct SpriteTemplate gSagaSparkSpriteTemplate =
{
    .tileTag = ANIM_TAG_YELLOW_STAR,
    .paletteTag = ANIM_TAG_YELLOW_STAR,
    .oam = &gOamData_AffineOff_ObjNormal_32x32,
    .callback = SpriteCB_Spark,
};

// Flies out of the battler and falls. args: speed x, speed y (1/16 dot)
static void SpriteCB_SparkFly(struct Sprite *sprite)
{
    sprite->sPosX += sprite->sSpeedX;
    sprite->sPosY += sprite->sSpeedY;
    sprite->sSpeedY += 3;
    sprite->x2 = sprite->sPosX >> 4;
    sprite->y2 = sprite->sPosY >> 4;
    if (++sprite->sTimer > 20)
        sprite->invisible = sprite->sTimer & 1;
    if (sprite->sTimer > 30)
        DestroyAnimSprite(sprite);
}

static void SpriteCB_Spark(struct Sprite *sprite)
{
    sprite->x = GetBattlerSpriteCoord(gBattleAnimAttacker, BATTLER_COORD_X_2);
    sprite->y = GetBattlerSpriteCoord(gBattleAnimAttacker, BATTLER_COORD_Y_PIC_OFFSET);
    sprite->sPosX = 0;
    sprite->sPosY = 0;
    sprite->sTimer = 0;
    sprite->sSpeedX = gBattleAnimArgs[0];
    sprite->sSpeedY = gBattleAnimArgs[1];
    sprite->callback = SpriteCB_SparkFly;
}

// The cut-in: a band of speed lines (five copies of one picture) and the trainer, from the chest up, at twice the size.
#define CUTIN_IN    12
#define CUTIN_STAY  56
#define CUTIN_OUT   68
#define CUTIN_TOP   24

static s32 GetCutinSlide(u32 timer)
{
    s32 away = 0;

    if (timer < CUTIN_IN)
        away = CUTIN_IN - timer;
    else if (timer > CUTIN_STAY)
        away = timer - CUTIN_STAY;
    return away * away * 2;
}

// Wild Pokemon (Primal Reversion, dens) have nobody to call them.
static bool32 HasCaller(enum BattlerId battler)
{
    return IsOnPlayerSide(battler) || (gBattleTypeFlags & BATTLE_TYPE_TRAINER);
}

// The band enters against the trainer
static void SpriteCB_CutinRun(struct Sprite *sprite)
{
    s32 side = sprite->data[2];
    s32 x = sprite->data[1] * 64 - ((sprite->data[0] * 7) & 63) * side;

    if (side < 0)
        x -= 64;
    sprite->x = x + 32;
    sprite->x2 = side * GetCutinSlide(sprite->data[0]);
    sprite->invisible = (sprite->x + sprite->x2 < -32 || sprite->x + sprite->x2 > 272);
    if (++sprite->data[0] > CUTIN_OUT)
        DestroyAnimSprite(sprite);
}

static void SpriteCB_Cutin(struct Sprite *sprite)
{
    if (!HasCaller(gBattleAnimAttacker))
    {
        DestroyAnimSprite(sprite);
        return;
    }
    sprite->data[0] = 0;
    sprite->data[1] = gBattleAnimArgs[0];
    sprite->data[2] = IsOnPlayerSide(gBattleAnimAttacker) ? 1 : -1;
    sprite->y = CUTIN_TOP + 32;
    sprite->oam.priority = 0;
    sprite->subpriority = 1;
    sprite->callback = SpriteCB_CutinRun;
    SpriteCB_CutinRun(sprite);
}

const struct SpriteTemplate gSagaCutinSpriteTemplate =
{
    .tileTag = ANIM_TAG_SAGA_CUTIN,
    .paletteTag = ANIM_TAG_SAGA_CUTIN,
    .oam = &gOamData_AffineOff_ObjNormal_64x64,
    .callback = SpriteCB_Cutin,
};

static const union AffineAnimCmd sAffineAnim_CloseUp[] = {AFFINEANIMCMD_FRAME(0x200, 0x200, 0, 0), AFFINEANIMCMD_END};
static const union AffineAnimCmd sAffineAnim_CloseUpFlip[] = {AFFINEANIMCMD_FRAME(-0x200, 0x200, 0, 0), AFFINEANIMCMD_END};
static const union AffineAnimCmd *const sAffineAnims_CloseUp[] = {sAffineAnim_CloseUp, sAffineAnim_CloseUpFlip};

#define tTimer      data[0]
#define tSpriteId   data[1]
#define tSide       data[2]

static u32 GetCallerPic(enum BattlerId battler)
{
    if (IsOnPlayerSide(battler))
        return PlayerGenderToFrontTrainerPicId(gSaveBlock2Ptr->playerGender);
    if ((gBattleTypeFlags & BATTLE_TYPE_TWO_OPPONENTS) && GetBattlerPosition(battler) == B_POSITION_OPPONENT_RIGHT)
        return GetTrainerPicFromId(TRAINER_BATTLE_PARAM.opponentB);
    return GetTrainerPicFromId(TRAINER_BATTLE_PARAM.opponentA);
}

void AnimTask_SagaTrainerCall(u8 taskId)
{
    struct Task *task = &gTasks[taskId];
    struct Sprite *sprite;

    if (!HasCaller(gBattleAnimAttacker))
    {
        DestroyAnimVisualTask(taskId);
        return;
    }
    if (task->tTimer == 0)
    {
        u32 pic = GetCallerPic(gBattleAnimAttacker);
        u32 spriteId = CreateTrainerPicSprite(pic, TRUE, 0, 0, 0, GetTrainerPicTag(pic, TRUE));

        if (spriteId == 0xFFFF)
        {
            DestroyAnimVisualTask(taskId);
            return;
        }
        task->tSpriteId = spriteId;
        task->tSide = IsOnPlayerSide(gBattleAnimAttacker) ? 1 : -1;
        sprite = &gSprites[spriteId];
        CpuFill32(0, (u8 *)sprite->images[0].data + TILE_OFFSET_4BPP(32), TILE_OFFSET_4BPP(32)); // our own copy: only the upper half
        sprite->x = 120 - task->tSide * 48;
        sprite->y = CUTIN_TOP + 62;
        sprite->oam.priority = 0;
        sprite->subpriority = 0;
        sprite->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
        sprite->affineAnims = sAffineAnims_CloseUp;
        CalcCenterToCornerVec(sprite, sprite->oam.shape, sprite->oam.size, sprite->oam.affineMode);
        InitSpriteAffineAnim(sprite);
        StartSpriteAffineAnim(sprite, task->tSide > 0); // both look at the middle
    }
    sprite = &gSprites[task->tSpriteId];
    sprite->x2 = -task->tSide * GetCutinSlide(task->tTimer) + task->tSide * task->tTimer / 6; // never quite still
    if (++task->tTimer > CUTIN_OUT)
    {
        FreeOamMatrix(sprite->oam.matrixNum);
        sprite->oam.affineMode = ST_OAM_AFFINE_OFF;
        FreeAndDestroyTrainerPicSprite(task->tSpriteId);
        DestroyAnimVisualTask(taskId);
    }
}

// Dynamax: the Pokemon grows where it stands, in three beats, and holds. The new form comes at the third.
static const union AffineAnimCmd sAffineAnim_Giant[] =
{
    AFFINEANIMCMD_FRAME(-4, -4, 0, 12),
    AFFINEANIMCMD_FRAME(2, 2, 0, 6),
    AFFINEANIMCMD_FRAME(-5, -5, 0, 14),
    AFFINEANIMCMD_FRAME(2, 2, 0, 6),
    AFFINEANIMCMD_FRAME(-4, -4, 0, 10),
    AFFINEANIMCMD_FRAME(0, 0, 0, 96),
    AFFINEANIMCMD_FRAME(6, 6, 0, 19),
    AFFINEANIMCMD_END,
};

static void AnimTask_SagaGiantStep(u8 taskId)
{
    if (!RunAffineAnimFromTaskData(&gTasks[taskId]))
        DestroyAnimVisualTask(taskId);
}

void AnimTask_SagaGiant(u8 taskId)
{
    PrepareAffineAnimInTaskData(&gTasks[taskId], GetAnimBattlerSpriteId(ANIM_ATTACKER), sAffineAnim_Giant);
    gTasks[taskId].func = AnimTask_SagaGiantStep;
}

// Loads the picture of the new form under the full tint. args: the tint
void AnimTask_SagaSwapForm(u8 taskId)
{
    struct Sprite *sprite = &gSprites[gBattlerSpriteIds[gBattleAnimAttacker]];

    HandleSpeciesGfxDataChange(gBattleAnimAttacker, gBattleAnimTarget, SPECIES_GFX_CHANGE_FORM_CHANGE);
    BlendPalette(OBJ_PLTT_ID(sprite->oam.paletteNum), 16, 16, gBattleAnimArgs[0]);
    DestroyAnimVisualTask(taskId);
}
