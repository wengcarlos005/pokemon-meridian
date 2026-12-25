Paldea_Liga_E2_MapScripts::
	.byte 0

Paldea_Liga_E2_EventScript_Master::
	lock
	faceplayer
	msgbox Paldea_Liga_E2_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_PALDEA_LEAGUE_POPPY
	trainerbattle_no_intro TRAINER_PALDEA_LEAGUE_POPPY, Paldea_Liga_E2_EventScript_Master_Lose
	setflag FLAG_PALDEA_BEAT_E2
	msgbox Paldea_Liga_E2_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_PALDEA_LIGA_E3, 5, 21
	waitstate
	release
	end

Paldea_Liga_E2_EventScript_Master_Intro::
	.string "POPPY: Oiê! Eu sou a POPPY! Eu tenho\n"
	.string "nove anos e bato MUITO forte!\p"
	.string "Brinca comigo?$"

Paldea_Liga_E2_EventScript_Master_Lose::
	.string "POPPY: Aaah! De novo! De novo!$"

Paldea_Liga_E2_EventScript_Master_After::
	.string "POPPY: A titia RIKA disse que eu não\n"
	.string "posso chorar. Então tchau!$"

