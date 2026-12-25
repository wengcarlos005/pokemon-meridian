Galar_Wyndon_E4_MapScripts::
	.byte 0

Galar_Wyndon_E4_EventScript_Master::
	lock
	faceplayer
	msgbox Galar_Wyndon_E4_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_GALAR_LEAGUE_LEON
	trainerbattle_no_intro TRAINER_GALAR_LEAGUE_LEON, Galar_Wyndon_E4_EventScript_Master_Lose
	setflag FLAG_GALAR_BEAT_E4
	msgbox Galar_Wyndon_E4_EventScript_Master_After, MSGBOX_DEFAULT
	goto Galar_EventScript_HallOfFame

Galar_Wyndon_E4_EventScript_Master_Intro::
	.string "LEON: GALAR! Vocês estão ouvindo?! CEM\n"
	.string "MIL VOZES!\p"
	.string "O presidente ROSE quis salvar o amanhã\n"
	.string "à força e quase acabou com o hoje. Você\l"
	.string "segurou o céu com as mãos.\p"
	.string "Eu nunca perdi. Então venha, e me dê a\n"
	.string "MELHOR hora da minha vida! É HORA DO\l"
	.string "CAMPEÃO!$"

Galar_Wyndon_E4_EventScript_Master_Lose::
	.string "LEON: O meu tempo como CAMPEÃO\n"
	.string "acabou... Que tempo INCRÍVEL!$"

Galar_Wyndon_E4_EventScript_Master_After::
	.string "LEON: Escuta esse grito. É o seu nome.\n"
	.string "Agora... para que lado fica a saída?$"

