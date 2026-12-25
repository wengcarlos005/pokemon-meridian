Kalos_Snowbelle_Gym_MapScripts::
	.byte 0

Kalos_Snowbelle_Gym_EventScript_T1::
	trainerbattle_single TRAINER_KALOS_SNOWBELLE_GYM_T1, Kalos_Snowbelle_Gym_EventScript_T1_Intro, Kalos_Snowbelle_Gym_EventScript_T1_Lose
	msgbox Kalos_Snowbelle_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Kalos_Snowbelle_Gym_EventScript_T1_Intro::
	.string "Você tem cara de quem veio de longe!$"

Kalos_Snowbelle_Gym_EventScript_T1_Lose::
	.string "De longe e muito forte!$"

Kalos_Snowbelle_Gym_EventScript_T1_After::
	.string "Conta como é a comida de lá?$"

Kalos_Snowbelle_Gym_EventScript_T2::
	trainerbattle_single TRAINER_KALOS_SNOWBELLE_GYM_T2, Kalos_Snowbelle_Gym_EventScript_T2_Intro, Kalos_Snowbelle_Gym_EventScript_T2_Lose
	msgbox Kalos_Snowbelle_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Kalos_Snowbelle_Gym_EventScript_T2_Intro::
	.string "Não me subestime, eu li o manual inteiro!$"

Kalos_Snowbelle_Gym_EventScript_T2_Lose::
	.string "O manual não tinha você.$"

Kalos_Snowbelle_Gym_EventScript_T2_After::
	.string "Vou escrever um capítulo novo.$"

Kalos_Snowbelle_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE08_GET, Kalos_Snowbelle_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 7, Regions_EventScript_NotYet
	msgbox Kalos_Snowbelle_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_KALOS_LEADER_WULFRIC
	trainerbattle_no_intro TRAINER_KALOS_LEADER_WULFRIC, Kalos_Snowbelle_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE08_GET
	setflag FLAG_KALOS_GATE_ROTA21
	message Kalos_Snowbelle_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_ABOMASITE
Kalos_Snowbelle_Gym_EventScript_Leader_Beaten::
	msgbox Kalos_Snowbelle_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Kalos_Snowbelle_Gym_EventScript_Leader_Intro::
	.string "WULFRIC: Sabe o que é o gelo? Duro e\n"
	.string "frágil, os dois ao mesmo tempo. Como a\l"
	.string "gente.\p"
	.string "Vamos quebrar alguma coisa!$"

Kalos_Snowbelle_Gym_EventScript_Leader_Lose::
	.string "WULFRIC: Haha! Derreti por dentro!$"

Kalos_Snowbelle_Gym_EventScript_Leader_After::
	.string "WULFRIC: A INSÍGNIA ICEBERG! Vem cá, dá\n"
	.string "um abraço! ...Agora sim, vá para a LIGA.$"

Kalos_Snowbelle_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA ICEBERG de\n"
	.string "WULFRIC!$"

