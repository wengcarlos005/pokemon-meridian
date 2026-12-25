Galar_Rota3_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Galar_Rota3_OnTransition
	.byte 0

Galar_Rota3_OnTransition::
	call Galar_Rota3_ShowBede1
	end

Galar_Rota3_EventScript_Sign1::
	msgbox Galar_Rota3_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Rota3_EventScript_Sign1_Text::
	.string "ROTA 3\p"
	.string "Mina de GALAR. Oeste: TURFFIELD$"

Galar_Rota3_EventScript_Rival::
	lock
	faceplayer
	msgbox Galar_Rota3_EventScript_Rival_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GALAR_RIVAL_1, Galar_Rota3_EventScript_Rival_Lose
	msgbox Galar_Rota3_EventScript_Rival_After, MSGBOX_DEFAULT
	giveitem ITEM_SCIZORITE
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_GALAR_RIVAL_1
	fadescreen FADE_FROM_BLACK
	release
	end

Galar_Rota3_EventScript_Rival_Intro::
	.string "HOP: Você vai ser o meu rival! Eu decidi\n"
	.string "agora!\p"
	.string "Eu sou o HOP, e vou ser o próximo\n"
	.string "CAMPEÃO de GALAR!$"

Galar_Rota3_EventScript_Rival_Lose::
	.string "HOP: Que time! QUE TIME!$"

Galar_Rota3_EventScript_Rival_After::
	.string "HOP: Vou treinar mais. O LEON treinava\n"
	.string "no escuro. Bom, ele estava perdido.$"

Galar_Rota3_EventScript_T1::
	trainerbattle_single TRAINER_GALAR_ROTA3_T1, Galar_Rota3_EventScript_T1_Intro, Galar_Rota3_EventScript_T1_Lose
	msgbox Galar_Rota3_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Galar_Rota3_EventScript_T1_Intro::
	.string "Esse caminho leva longe. Você aguenta?$"

Galar_Rota3_EventScript_T1_Lose::
	.string "Aguenta e sobra.$"

Galar_Rota3_EventScript_T1_After::
	.string "Bebe água e não corre na descida.$"

Galar_Rota3_EventScript_T2::
	trainerbattle_single TRAINER_GALAR_ROTA3_T2, Galar_Rota3_EventScript_T2_Intro, Galar_Rota3_EventScript_T2_Lose
	msgbox Galar_Rota3_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Galar_Rota3_EventScript_T2_Intro::
	.string "Cuidado, eu fico bravo quando perco!$"

Galar_Rota3_EventScript_T2_Lose::
	.string "Hum. Nem fiquei tão bravo.$"

Galar_Rota3_EventScript_T2_After::
	.string "Acho que estou crescendo.$"

Galar_Rota3_EventScript_T3::
	trainerbattle_single TRAINER_GALAR_ROTA3_T3, Galar_Rota3_EventScript_T3_Intro, Galar_Rota3_EventScript_T3_Lose
	msgbox Galar_Rota3_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Galar_Rota3_EventScript_T3_Intro::
	.string "Você tem cara de quem veio de longe!$"

Galar_Rota3_EventScript_T3_Lose::
	.string "De longe e muito forte!$"

Galar_Rota3_EventScript_T3_After::
	.string "Conta como é a comida de lá?$"

Galar_Rota3_EventScript_Item1::
	finditem ITEM_EVERSTONE
	end

Galar_Rota3_EventScript_Item2::
	finditem ITEM_HARD_STONE
	end

Galar_Rota3_ShowBede1::
	goto_if_set FLAG_GALAR_TALE_BEDE1, Galar_Rota3_HideBede1
	clearflag FLAG_TEMP_14
	return

Galar_Rota3_HideBede1::
	setflag FLAG_TEMP_14
	return

Galar_Rota3_EventScript_TaleBede1::
	lock
	faceplayer
	msgbox Galar_Rota3_EventScript_TaleBede1_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_GALAR_TALE_BEDE1, Galar_Rota3_EventScript_TaleBede1_F1
	trainerbattle_no_intro TRAINER_GALAR_TALE_BEDE1, Galar_Rota3_EventScript_TaleBede1_F1_Lose
Galar_Rota3_EventScript_TaleBede1_F1::
	msgbox Galar_Rota3_EventScript_TaleBede1_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_GALAR_TALE_BEDE1
	fadescreen FADE_FROM_BLACK
	release
	end

Galar_Rota3_EventScript_TaleBede1_Text::
	.string "BEDE: Você é um dos desafiantes? Que\n"
	.string "decepção.\p"
	.string "Eu sou o BEDE. O presidente ROSE em\n"
	.string "pessoa me escolheu. Eu recolho\l"
	.string "ESTRELAS DO DESEJO para ele.\p"
	.string "Permita que eu mostre a sua\n"
	.string "insignificância.$"

Galar_Rota3_EventScript_TaleBede1_F1_Lose::
	.string "BEDE: Tch. Sorte.$"

Galar_Rota3_EventScript_TaleBede1_After::
	.string "BEDE: Eu não estava sério. Conte isso\n"
	.string "para alguém e eu nego.$"

