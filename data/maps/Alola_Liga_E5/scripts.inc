Alola_Liga_E5_MapScripts::
	.byte 0

Alola_Liga_E5_EventScript_Master::
	lock
	faceplayer
	msgbox Alola_Liga_E5_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_ALOLA_LEAGUE_KUKUI
	trainerbattle_no_intro TRAINER_ALOLA_LEAGUE_KUKUI, Alola_Liga_E5_EventScript_Master_Lose
	setflag FLAG_ALOLA_BEAT_E5
	msgbox Alola_Liga_E5_EventScript_Master_After, MSGBOX_DEFAULT
	goto Alola_EventScript_HallOfFame

Alola_Liga_E5_EventScript_Master_Intro::
	.string "KUKUI: Woo! ALOLA, primo! Surpresa!\p"
	.string "Eu sempre quis um lugar onde todas as\n"
	.string "ilhas lutassem juntas, sem se perder\l"
	.string "uma da outra.\p"
	.string "E alguém digno de estrear o trono. Me\n"
	.string "mostre TODOS os seus golpes!$"

Alola_Liga_E5_EventScript_Master_Lose::
	.string "KUKUI: WOO! Que golpe! QUE GOLPE!$"

Alola_Liga_E5_EventScript_Master_After::
	.string "KUKUI: As quatro ilhas gritam o seu\n"
	.string "nome. Escute só!$"

