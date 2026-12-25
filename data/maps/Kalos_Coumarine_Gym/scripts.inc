Kalos_Coumarine_Gym_MapScripts::
	.byte 0

Kalos_Coumarine_Gym_EventScript_T1::
	trainerbattle_single TRAINER_KALOS_COUMARINE_GYM_T1, Kalos_Coumarine_Gym_EventScript_T1_Intro, Kalos_Coumarine_Gym_EventScript_T1_Lose
	msgbox Kalos_Coumarine_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Kalos_Coumarine_Gym_EventScript_T1_Intro::
	.string "Já viu um POKéMON tão bem penteado?$"

Kalos_Coumarine_Gym_EventScript_T1_Lose::
	.string "Desmanchou tudo!$"

Kalos_Coumarine_Gym_EventScript_T1_After::
	.string "Duas horas de escova, no mínimo.$"

Kalos_Coumarine_Gym_EventScript_T2::
	trainerbattle_single TRAINER_KALOS_COUMARINE_GYM_T2, Kalos_Coumarine_Gym_EventScript_T2_Intro, Kalos_Coumarine_Gym_EventScript_T2_Lose
	msgbox Kalos_Coumarine_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Kalos_Coumarine_Gym_EventScript_T2_Intro::
	.string "Achei uma pedra que parece um POKéMON.\n"
	.string "Olha!$"

Kalos_Coumarine_Gym_EventScript_T2_Lose::
	.string "Era só uma pedra.$"

Kalos_Coumarine_Gym_EventScript_T2_After::
	.string "Ela até tem olhinhos. Eu juro!$"

Kalos_Coumarine_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE04_GET, Kalos_Coumarine_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 3, Regions_EventScript_NotYet
	msgbox Kalos_Coumarine_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_KALOS_LEADER_RAMOS
	trainerbattle_no_intro TRAINER_KALOS_LEADER_RAMOS, Kalos_Coumarine_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE04_GET
	setflag FLAG_KALOS_GATE_ROTA14
	setflag FLAG_KALOS_GATE_ROTA13
	message Kalos_Coumarine_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_VENUSAURITE
Kalos_Coumarine_Gym_EventScript_Leader_Beaten::
	msgbox Kalos_Coumarine_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Kalos_Coumarine_Gym_EventScript_Leader_Intro::
	.string "RAMOS: Oho! Um broto novo. Vejamos se\n"
	.string "aguenta o vento, rapaziada!$"

Kalos_Coumarine_Gym_EventScript_Leader_Lose::
	.string "RAMOS: Oho! Que tronco firme.$"

Kalos_Coumarine_Gym_EventScript_Leader_After::
	.string "RAMOS: A INSÍGNIA PLANTA, jovem. Regue\n"
	.string "os amigos todo dia.$"

Kalos_Coumarine_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA PLANTA de\n"
	.string "RAMOS!$"

