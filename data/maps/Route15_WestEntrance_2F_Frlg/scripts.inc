.equ REQUIRED_CAUGHT_MONS, 50

Route15_WestEntrance_2F_Frlg_MapScripts::
	.byte 0

Route15_WestEntrance_2F_EventScript_LeftBinoculars::
	lockall
	msgbox Route15_WestEntrance_2F_Text_LargeShiningBird
	showmonpic SPECIES_ARTICUNO, 10, 3
	delay 20
	waitbuttonpress
	hidemonpic
	setvar VAR_0x8004, SPECIES_ARTICUNO
	special SetSeenMon
	releaseall
	end

Route15_WestEntrance_2F_EventScript_RightBinoculars::
	msgbox Route15_WestEntrance_2F_Text_SmallIslandOnHorizon, MSGBOX_SIGN
	end

Route15_WestEntrance_2F_EventScript_Aide::
	lock
	faceplayer
	call Route15_WestEntrance_2F_EventScript_GetAideRequestInfo
	goto_if_set FLAG_GOT_EXP_SHARE_FROM_OAKS_AIDE, Route15_WestEntrance_2F_EventScript_AlreadyGotExpShare
	msgbox Route15_WestEntrance_2F_Text_GiveItemIfCaughtEnough, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Aide_EventScript_DeclineCheckMons
	setvar VAR_0x8004, 0
	specialvar VAR_RESULT, GetFrlgPokedexCount
	buffernumberstring STR_VAR_3, VAR_0x8006
	call Route15_WestEntrance_2F_EventScript_GetAideRequestInfo
	goto_if_lt VAR_0x8006, REQUIRED_CAUGHT_MONS, Aide_EventScript_HaventCaughtEnough
	msgbox Route15_WestEntrance_2F_Text_GreatHereYouGo
	checkitemspace ITEM_EXP_SHARE
	goto_if_eq VAR_RESULT, FALSE, Aide_EventScript_NoRoomForItem
	giveitem_msg Route15_WestEntrance_2F_Text_ReceivedItemFromAide, ITEM_EXP_SHARE
	setflag FLAG_GOT_EXP_SHARE_FROM_OAKS_AIDE
	msgbox Route15_WestEntrance_2F_Text_ExplainExpShare
	release
	end

Route15_WestEntrance_2F_EventScript_AlreadyGotExpShare::
	msgbox Route15_WestEntrance_2F_Text_ExplainExpShare
	release
	end

Route15_WestEntrance_2F_EventScript_GetAideRequestInfo::
	buffernumberstring STR_VAR_1, REQUIRED_CAUGHT_MONS
	bufferitemname STR_VAR_2, ITEM_EXP_SHARE
	return

Route15_WestEntrance_2F_Text_GiveItemIfCaughtEnough::
	.string "Oi! Lembra de mim? Sou um dos AJUDANTES\n"
	.string "do PROF. OAK.\p"
	.string "Se a sua POKéDEX tiver dados completos\n"
	.string "de {STR_VAR_1} espécies, devo lhe dar\l"
	.string "uma recompensa.\p"
	.string "O PROF. OAK me confiou {STR_VAR_2} para\n"
	.string "você.\p"
	.string "Então, {PLAYER}, me diga.\p"
	.string "Já reuniu dados de pelo menos\n"
	.string "{STR_VAR_1} tipos de POKéMON?$"

Route15_WestEntrance_2F_Text_GreatHereYouGo::
	.string "Ótimo! Você já teve {STR_VAR_3} tipos\n"
	.string "de POKéMON!\p"
	.string "Parabéns! Aqui está!$"

Route15_WestEntrance_2F_Text_ReceivedItemFromAide::
	.string "{PLAYER} recebeu {STR_VAR_2} do\n"
	.string "AJUDANTE.$"

Route15_WestEntrance_2F_Text_ExplainExpShare::
	.string "EXP. SHARE é um item para um POKéMON\n"
	.string "segurar.\p"
	.string "O POKéMON ganha parte dos pontos de\n"
	.string "EXP. sem precisar batalhar.$"

Route15_WestEntrance_2F_Text_LargeShiningBird::
	.string "Vamos ver o que o binóculo mostra…\p"
	.string "Um grande pássaro brilhante voa em\n"
	.string "direção ao mar.$"

Route15_WestEntrance_2F_Text_SmallIslandOnHorizon::
	.string "Vamos ver o que o binóculo mostra…\p"
	.string "Parece haver uma ilhota no horizonte!$"

