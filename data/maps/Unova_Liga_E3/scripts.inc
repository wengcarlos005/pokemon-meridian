Unova_Liga_E3_MapScripts::
	.byte 0

Unova_Liga_E3_EventScript_Master::
	lock
	faceplayer
	msgbox Unova_Liga_E3_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_UNOVA_LEAGUE_CAITLIN
	trainerbattle_no_intro TRAINER_UNOVA_LEAGUE_CAITLIN, Unova_Liga_E3_EventScript_Master_Lose
	setflag FLAG_UNOVA_BEAT_E3
	msgbox Unova_Liga_E3_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_UNOVA_LIGA_E4, 7, 16
	waitstate
	release
	end

Unova_Liga_E3_EventScript_Master_Intro::
	.string "CAITLIN: Eu cochilava. Espero que valha\n"
	.string "a pena acordar.$"

Unova_Liga_E3_EventScript_Master_Lose::
	.string "CAITLIN: Valeu. Boa noite.$"

Unova_Liga_E3_EventScript_Master_After::
	.string "CAITLIN: O MARSHAL não dorme nunca.\n"
	.string "Coitado.$"

