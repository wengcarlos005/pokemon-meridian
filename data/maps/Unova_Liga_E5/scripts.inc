Unova_Liga_E5_MapScripts::
	.byte 0

Unova_Liga_E5_EventScript_Master::
	lock
	faceplayer
	msgbox Unova_Liga_E5_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_UNOVA_LEAGUE_N
	trainerbattle_no_intro TRAINER_UNOVA_LEAGUE_N, Unova_Liga_E5_EventScript_Master_Lose
	setflag FLAG_UNOVA_BEAT_E5
	msgbox Unova_Liga_E5_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_UNOVA_LIGA_E6, 6, 11
	waitstate
	release
	end

Unova_Liga_E5_EventScript_Master_Intro::
	.string "N: O CAMPEÃO ALDER caiu. Este é o meu\n"
	.string "castelo.\p"
	.string "O ZEKROM me escolheu pelo IDEAL: um\n"
	.string "mundo em que nenhum POKéMON sofra. E o\l"
	.string "RESHIRAM escolheu você.\p"
	.string "Duas verdades não cabem no mesmo céu.\n"
	.string "Vamos decidir!$"

Unova_Liga_E5_EventScript_Master_Lose::
	.string "N: O ZEKROM e eu... perdemos. Então a sua\n"
	.string "verdade é maior.$"

Unova_Liga_E5_EventScript_Master_After::
	.string "N: Os seus POKéMON são felizes com\n"
	.string "você. Eu ouvi. Eu sempre ouvi.\p"
	.string "GHETSIS: Idiota! Um herói que perde não\n"
	.string "me serve!$"

