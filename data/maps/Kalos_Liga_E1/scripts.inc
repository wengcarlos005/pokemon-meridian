Kalos_Liga_E1_MapScripts::
	.byte 0

Kalos_Liga_E1_EventScript_Master::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 8, Regions_EventScript_NeedBadges
	msgbox Kalos_Liga_E1_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_KALOS_LEAGUE_MALVA
	trainerbattle_no_intro TRAINER_KALOS_LEAGUE_MALVA, Kalos_Liga_E1_EventScript_Master_Lose
	setflag FLAG_KALOS_BEAT_E1
	msgbox Kalos_Liga_E1_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_KALOS_LIGA_E2, 8, 17
	waitstate
	release
	end

Kalos_Liga_E1_EventScript_Master_Intro::
	.string "MALVA: Eu sou repórter e fui da EQUIPE\n"
	.string "FLARE. Notícia velha.\p"
	.string "A de hoje é a sua derrota.$"

Kalos_Liga_E1_EventScript_Master_Lose::
	.string "MALVA: Corta para os comerciais.$"

Kalos_Liga_E1_EventScript_Master_After::
	.string "MALVA: Eu não gosto de você. Mas o\n"
	.string "público gosta.$"

