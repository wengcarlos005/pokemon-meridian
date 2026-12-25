Unova_Liga_E5_MapScripts::
	.byte 0

Unova_Liga_E5_EventScript_Master::
	lock
	faceplayer
	msgbox Unova_Liga_E5_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_UNOVA_LEAGUE_ALDER
	trainerbattle_no_intro TRAINER_UNOVA_LEAGUE_ALDER, Unova_Liga_E5_EventScript_Master_Lose
	setflag FLAG_UNOVA_BEAT_E5
	msgbox Unova_Liga_E5_EventScript_Master_After, MSGBOX_DEFAULT
	goto Unova_EventScript_HallOfFame

Unova_Liga_E5_EventScript_Master_Intro::
	.string "ALDER: Zzz... Hã? Ah! Você veio!\p"
	.string "N queria separar pessoas e POKéMON.\n"
	.string "Você respondeu sem gritar. Só\l"
	.string "caminhando ao lado deles.\p"
	.string "Venha, mostre essa resposta para este\n"
	.string "velho!$"

Unova_Liga_E5_EventScript_Master_Lose::
	.string "ALDER: Bravo! Bravo! BRAVO!$"

Unova_Liga_E5_EventScript_Master_After::
	.string "ALDER: Eu não me sentia tão vivo há\n"
	.string "anos. Venha, há uma sala que espera o\l"
	.string "seu nome.$"

