Alola_Liga_E1_MapScripts::
	.byte 0

Alola_Liga_E1_EventScript_Master_Wait::
	msgbox Alola_Liga_E1_EventScript_Master_WaitText, MSGBOX_DEFAULT
	release
	end

Alola_Liga_E1_EventScript_Master_WaitText::
	.string "KUKUI: Calma, primo! O céu ainda está\n"
	.string "cheio de buracos. A LILLIE está no\l"
	.string "CÂNION, com as flautas. Ajude-a\l"
	.string "primeiro!$"

Alola_Liga_E1_EventScript_Master::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 8, Regions_EventScript_NeedBadges
	goto_if_unset FLAG_ALOLA_TALE_ALTAR, Alola_Liga_E1_EventScript_Master_Wait
	msgbox Alola_Liga_E1_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_ALOLA_LEAGUE_MOLAYNE
	trainerbattle_no_intro TRAINER_ALOLA_LEAGUE_MOLAYNE, Alola_Liga_E1_EventScript_Master_Lose
	setflag FLAG_ALOLA_BEAT_E1
	msgbox Alola_Liga_E1_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_ALOLA_LIGA_E2, 7, 16
	waitstate
	release
	end

Alola_Liga_E1_EventScript_Master_Intro::
	.string "MOLAYNE: O KUKUI me chamou para a LIGA.\n"
	.string "Eu disse que não e vim.\p"
	.string "Aço de primeira. Pode bater.$"

Alola_Liga_E1_EventScript_Master_Lose::
	.string "MOLAYNE: Precisava de mais têmpera.$"

Alola_Liga_E1_EventScript_Master_After::
	.string "MOLAYNE: O KUKUI vai adorar esta.$"

