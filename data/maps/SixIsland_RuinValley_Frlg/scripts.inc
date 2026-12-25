SixIsland_RuinValley_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, SixIsland_RuinValley_OnLoad
	.byte 0

SixIsland_RuinValley_OnLoad::
	call_if_set FLAG_USED_CUT_ON_RUIN_VALLEY_BRAILLE, SixIsland_RuinValley_EventScript_OpenDottedHoleDoor
	end

SixIsland_RuinValley_EventScript_OpenDottedHoleDoor::
	setmetatile 24, 24, METATILE_SeviiIslands67_DottedHoleDoor_Open, 0
	return

SixIsland_RuinValley_EventScript_Scientist::
	lock
	msgbox SixIsland_RuinValley_Text_CantFigureOutHowToGetInside
	applymovement LOCALID_RUIN_VALLEY_SCIENTIST, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SixIsland_RuinValley_Text_IFoundThisPlace
	applymovement LOCALID_RUIN_VALLEY_SCIENTIST, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

SixIsland_RuinValley_EventScript_DottedHoleDoor::
	lockall
	goto_if_set FLAG_USED_CUT_ON_RUIN_VALLEY_BRAILLE, SixIsland_RuinValley_EventScript_DottedHoleDoorOpen
	msgbox SixIsland_RuinValley_Text_CheckDoorMoreThoroughly, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SixIsland_RuinValley_EventScript_IgnoreDottedHoleDoor
	msgbox SixIsland_RuinValley_Text_SeveralDotsOnTheDoor
	braillemsgbox Braille_Text_Cut
	releaseall
	end

SixIsland_RuinValley_EventScript_DottedHoleDoorOpen::
	msgbox SixIsland_RuinValley_Text_DoorIsOpen
	releaseall
	end

SixIsland_RuinValley_EventScript_IgnoreDottedHoleDoor::
	msgbox SixIsland_RuinValley_Text_LeftDoorAlone
	releaseall
	end

SixIsland_RuinValley_Text_CantFigureOutHowToGetInside::
	.string "Não descubro como entrar aí.$"

SixIsland_RuinValley_Text_IFoundThisPlace::
	.string "Escute bem: fui eu que achei este lugar.\p"
	.string "Não me olhe com tanta inveja, tá?$"

SixIsland_RuinValley_Text_CheckDoorMoreThoroughly::
	.string "A porta não se move. Examinar com mais\n"
	.string "atenção?$"

SixIsland_RuinValley_Text_LeftDoorAlone::
	.string "{PLAYER} deixou a porta como estava.$"

SixIsland_RuinValley_Text_SeveralDotsOnTheDoor::
	.string "Olhando de perto, há vários pontinhos\n"
	.string "na porta…$"

SixIsland_RuinValley_Text_DoorIsOpen::
	.string "A porta está aberta.$"

SixIsland_RuinValley_Text_StanlyIntro::
	.string "Parece que ainda há muitos segredos\n"
	.string "sem solução neste mundo.$"

SixIsland_RuinValley_Text_StanlyDefeat::
	.string "Hmm…$"

SixIsland_RuinValley_Text_StanlyPostBattle::
	.string "Sugiro que você também pense, uma vez\n"
	.string "por dia, nos segredos e mistérios do\l"
	.string "nosso mundo.$"

SixIsland_RuinValley_Text_FosterIntro::
	.string "Fiquei curioso: o que trouxe você aqui?$"

SixIsland_RuinValley_Text_FosterDefeat::
	.string "Faz tanto tempo que não batalho que\n"
	.string "perdi o instinto.$"

SixIsland_RuinValley_Text_FosterPostBattle::
	.string "Há várias ruínas nas SEVII ISLANDS.\p"
	.string "A maioria é muito antiga.$"

SixIsland_RuinValley_Text_LarryIntro::
	.string "Dizem que há pedras misteriosas nesta\n"
	.string "ilha.\p"
	.string "Desconfio que tenha a ver com as\n"
	.string "ruínas daqui.$"

SixIsland_RuinValley_Text_LarryDefeat::
	.string "Ah, interessante.$"

SixIsland_RuinValley_Text_LarryPostBattle::
	.string "Aquelas ruínas ali…\p"
	.string "Ainda não consegui descobrir como\n"
	.string "entrar.$"

SixIsland_RuinValley_Text_DarylIntro::
	.string "Uma batalha com você, aqui no alto!$"

SixIsland_RuinValley_Text_DarylDefeat::
	.string "Ah, que tristeza perder tão fácil!$"

SixIsland_RuinValley_Text_DarylPostBattle::
	.string "Sinta a alegria de escalar!$"

SixIsland_RuinValley_Text_HectorIntro::
	.string "Conheço bem as terras daqui.$"

SixIsland_RuinValley_Text_HectorDefeat::
	.string "Não precisa insistir tanto. Eu conto\n"
	.string "com prazer.$"

SixIsland_RuinValley_Text_HectorPostBattle::
	.string "A porta das ruínas… Tem uns desenhos\n"
	.string "estranhos gravados por fora.\p"
	.string "Mas não sei o que significam.$"
