Kalos_Liga_E5_MapScripts::
	.byte 0

Kalos_Liga_E5_EventScript_Master::
	lock
	faceplayer
	msgbox Kalos_Liga_E5_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_KALOS_LEAGUE_DIANTHA
	trainerbattle_no_intro TRAINER_KALOS_LEAGUE_DIANTHA, Kalos_Liga_E5_EventScript_Master_Lose
	setflag FLAG_KALOS_BEAT_E5
	msgbox Kalos_Liga_E5_EventScript_Master_After, MSGBOX_DEFAULT
	goto Kalos_EventScript_HallOfFame

Kalos_Liga_E5_EventScript_Master_Intro::
	.string "DIANTHA: Nos meus filmes, o herói chega\n"
	.string "cansado e bonito. Você chegou só\l"
	.string "cansado.\p"
	.string "LYSANDRE também era meu amigo. Ele\n"
	.string "queria parar a beleza no tempo.\p"
	.string "Mas beleza é isto: algo que pode acabar,\n"
	.string "e por isso a gente segura firme. Venha!$"

Kalos_Liga_E5_EventScript_Master_Lose::
	.string "DIANTHA: Que cena... Ninguém ensaiaria\n"
	.string "melhor.$"

Kalos_Liga_E5_EventScript_Master_After::
	.string "DIANTHA: Obrigada por esta batalha. As\n"
	.string "cortinas são suas.$"

