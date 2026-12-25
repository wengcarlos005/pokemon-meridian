Kalos_Liga_E2_MapScripts::
	.byte 0

Kalos_Liga_E2_EventScript_Master::
	lock
	faceplayer
	msgbox Kalos_Liga_E2_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_KALOS_LEAGUE_SIEBOLD
	trainerbattle_no_intro TRAINER_KALOS_LEAGUE_SIEBOLD, Kalos_Liga_E2_EventScript_Master_Lose
	setflag FLAG_KALOS_BEAT_E2
	msgbox Kalos_Liga_E2_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_KALOS_LIGA_E3, 7, 17
	waitstate
	release
	end

Kalos_Liga_E2_EventScript_Master_Intro::
	.string "SIEBOLD: Cozinhar é uma arte que\n"
	.string "desaparece ao ser provada. Batalha\l"
	.string "também.\p"
	.string "Prove.$"

Kalos_Liga_E2_EventScript_Master_Lose::
	.string "SIEBOLD: Um prato inesquecível.$"

Kalos_Liga_E2_EventScript_Master_After::
	.string "SIEBOLD: Ainda há sobremesa. É de aço.$"

