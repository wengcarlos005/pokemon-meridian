Kalos_Liga_E4_MapScripts::
	.byte 0

Kalos_Liga_E4_EventScript_Master::
	lock
	faceplayer
	msgbox Kalos_Liga_E4_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_KALOS_LEAGUE_DRASNA
	trainerbattle_no_intro TRAINER_KALOS_LEAGUE_DRASNA, Kalos_Liga_E4_EventScript_Master_Lose
	setflag FLAG_KALOS_BEAT_E4
	msgbox Kalos_Liga_E4_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_KALOS_LIGA_E5, 6, 11
	waitstate
	release
	end

Kalos_Liga_E4_EventScript_Master_Intro::
	.string "DRASNA: Ai, que amor, uma visita! Estes\n"
	.string "são os meus bebês. Eles mordem um\l"
	.string "pouquinho.$"

Kalos_Liga_E4_EventScript_Master_Lose::
	.string "DRASNA: Ai, ai! Que sapeca!$"

Kalos_Liga_E4_EventScript_Master_After::
	.string "DRASNA: Volte para o chá, sim? A DIANTHA\n"
	.string "está logo ali.$"

