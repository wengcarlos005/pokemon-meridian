Kalos_Liga_E3_MapScripts::
	.byte 0

Kalos_Liga_E3_EventScript_Master::
	lock
	faceplayer
	msgbox Kalos_Liga_E3_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_KALOS_LEAGUE_WIKSTROM
	trainerbattle_no_intro TRAINER_KALOS_LEAGUE_WIKSTROM, Kalos_Liga_E3_EventScript_Master_Lose
	setflag FLAG_KALOS_BEAT_E3
	msgbox Kalos_Liga_E3_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_KALOS_LIGA_E4, 6, 19
	waitstate
	release
	end

Kalos_Liga_E3_EventScript_Master_Intro::
	.string "WIKSTROM: Salve, mui digno desafiante!\n"
	.string "Eu, WIKSTROM, cavaleiro de aço, vos\l"
	.string "saúdo!\p"
	.string "Em guarda!$"

Kalos_Liga_E3_EventScript_Master_Lose::
	.string "WIKSTROM: Minha armadura cedeu ante\n"
	.string "vossa bravura!$"

Kalos_Liga_E3_EventScript_Master_After::
	.string "WIKSTROM: Avante, nobre alma! Uma dama\n"
	.string "e seus dragões vos aguardam.$"

