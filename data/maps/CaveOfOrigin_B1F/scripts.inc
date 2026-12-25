CaveOfOrigin_B1F_MapScripts::
	.byte 0

CaveOfOrigin_B1F_EventScript_Wallace::
	lock
	faceplayer
	msgbox CaveOfOrigin_B1F_Text_WallaceStory, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAVE_OF_ORIGIN_WALLACE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 60
	playse SE_PIN
	applymovement LOCALID_CAVE_OF_ORIGIN_WALLACE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_CAVE_OF_ORIGIN_WALLACE, Common_Movement_Delay48
	waitmovement 0
	delay 30
	applymovement LOCALID_CAVE_OF_ORIGIN_WALLACE, Common_Movement_FacePlayer
	waitmovement 0
	message CaveOfOrigin_B1F_Text_WhereIsRayquaza
	waitmessage
	goto CaveOfOrigin_B1F_EventScript_WheresRayquaza

CaveOfOrigin_B1F_EventScript_WheresRayquaza::
	multichoice 0, 0, MULTI_WHERES_RAYQUAZA, FALSE
	switch VAR_RESULT
	case 0, CaveOfOrigin_B1F_EventScript_AtCaveOfOrigin
	case 1, CaveOfOrigin_B1F_EventScript_AtMtPyre
	case 2, CaveOfOrigin_B1F_EventScript_AtSkyPillar
	case 3, CaveOfOrigin_B1F_EventScript_DontRemember
	goto CaveOfOrigin_B1F_EventScript_DontRemember
	end

CaveOfOrigin_B1F_EventScript_AtCaveOfOrigin::
	message CaveOfOrigin_B1F_Text_ButWereInCaveOfOrigin
	waitmessage
	goto CaveOfOrigin_B1F_EventScript_WheresRayquaza

CaveOfOrigin_B1F_EventScript_AtMtPyre::
	message CaveOfOrigin_B1F_Text_OldLadyDidntMentionThat
	waitmessage
	goto CaveOfOrigin_B1F_EventScript_WheresRayquaza

CaveOfOrigin_B1F_EventScript_DontRemember::
	message CaveOfOrigin_B1F_Text_CantYouRememberSomehow
	waitmessage
	goto CaveOfOrigin_B1F_EventScript_WheresRayquaza

CaveOfOrigin_B1F_EventScript_AtSkyPillar::
	msgbox CaveOfOrigin_B1F_Text_WellHeadToSkyPillar, MSGBOX_DEFAULT
	closemessage
	playse SE_EXIT
	fadescreenspeed FADE_TO_BLACK, 4
	setflag FLAG_WALLACE_GOES_TO_SKY_PILLAR
	setvar VAR_SOOTOPOLIS_CITY_STATE, 3
	removeobject LOCALID_CAVE_OF_ORIGIN_WALLACE
	clearflag FLAG_HIDE_SKY_PILLAR_WALLACE
	fadescreen FADE_FROM_BLACK
	release
	end

CaveOfOrigin_B1F_Text_WallaceStory:
	.string "Ah, então você é {PLAYER}? Ouvi\n"
	.string "histórias dos seus feitos.\p"
	.string "Meu nome é WALLACE.\p"
	.string "Já fui o LÍDER do GINÁSIO de\n"
	.string "SOOTOPOLIS, mas surgiu um compromisso.\p"
	.string "Então confiei o GINÁSIO ao meu mentor,\n"
	.string "JUAN.\p"
	.string "… … … … … … … … … … … …\p"
	.string "GROUDON e KYOGRE, os dois POKéMON que\n"
	.string "causam este caos, são considerados\l"
	.string "POKéMON superantigos.\p"
	.string "Mas não existem só dois POKéMON\n"
	.string "superantigos.\p"
	.string "Há mais um, em algum lugar.\p"
	.string "É um POKéMON superantigo chamado\n"
	.string "RAYQUAZA.\p"
	.string "Dizem que foi RAYQUAZA quem acalmou os\n"
	.string "dois no passado distante.\p"
	.string "Mas nem eu faço ideia de onde ele está…$"

CaveOfOrigin_B1F_Text_WhereIsRayquaza:
	.string "WALLACE: {PLAYER}, por acaso sabe onde\n"
	.string "RAYQUAZA está agora?\p"
	.string "Se souber, me diga, por favor.$"

CaveOfOrigin_B1F_Text_ButWereInCaveOfOrigin:
	.string "WALLACE: Na CAVE OF ORIGIN?\p"
	.string "Mas é bem aqui! Você pode fazer melhor\n"
	.string "que isso!\p"
	.string "Por favor, pense em onde RAYQUAZA pode\n"
	.string "estar agora.$"

CaveOfOrigin_B1F_Text_OldLadyDidntMentionThat:
	.string "WALLACE: No MT. PYRE?\p"
	.string "Mas estive com a senhora de lá, e ela\n"
	.string "não falou nada.\p"
	.string "Duvido muito que ela esconderia algo de\n"
	.string "mim…\p"
	.string "{PLAYER}, pode pensar com mais cuidado?$"

CaveOfOrigin_B1F_Text_CantYouRememberSomehow:
	.string "WALLACE: Hein? Não lembra? Hmm… Que\n"
	.string "problema…\p"
	.string "Não consegue lembrar de algum jeito?$"

CaveOfOrigin_B1F_Text_WellHeadToSkyPillar:
	.string "WALLACE: No SKY PILLAR?\p"
	.string "É isso! Só pode ser o SKY PILLAR!\p"
	.string "{PLAYER}, não há tempo a perder! Vamos\n"
	.string "já para o SKY PILLAR!$"

