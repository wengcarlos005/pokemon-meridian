Hisui_Neve_Gym_MapScripts::
	.byte 0

Hisui_Neve_Gym_EventScript_T1::
	trainerbattle_single TRAINER_HISUI_NEVE_GYM_T1, Hisui_Neve_Gym_EventScript_T1_Intro, Hisui_Neve_Gym_EventScript_T1_Lose
	msgbox Hisui_Neve_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Hisui_Neve_Gym_EventScript_T1_Intro::
	.string "O segredo é respirar fundo.$"

Hisui_Neve_Gym_EventScript_T1_Lose::
	.string "Fiquei sem ar!$"

Hisui_Neve_Gym_EventScript_T1_After::
	.string "Inspira... expira... perde... aprende.$"

Hisui_Neve_Gym_EventScript_T2::
	trainerbattle_single TRAINER_HISUI_NEVE_GYM_T2, Hisui_Neve_Gym_EventScript_T2_Intro, Hisui_Neve_Gym_EventScript_T2_Lose
	msgbox Hisui_Neve_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Hisui_Neve_Gym_EventScript_T2_Intro::
	.string "Já viu um POKéMON tão bem penteado?$"

Hisui_Neve_Gym_EventScript_T2_Lose::
	.string "Desmanchou tudo!$"

Hisui_Neve_Gym_EventScript_T2_After::
	.string "Duas horas de escova, no mínimo.$"

Hisui_Neve_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, Hisui_Neve_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 6, Regions_EventScript_NotYet
	msgbox Hisui_Neve_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_HISUI_LEADER_GAERIC
	trainerbattle_no_intro TRAINER_HISUI_LEADER_GAERIC, Hisui_Neve_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE07_GET
	message Hisui_Neve_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_ABOMASITE
Hisui_Neve_Gym_EventScript_Leader_Beaten::
	msgbox Hisui_Neve_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Hisui_Neve_Gym_EventScript_Leader_Intro::
	.string "GAERIC: HAHAHA! Que dia QUENTE! Só\n"
	.string "menos vinte!\p"
	.string "O AVALUGG é uma montanha que anda.\n"
	.string "DERRUBE A MONTANHA!$"

Hisui_Neve_Gym_EventScript_Leader_Lose::
	.string "GAERIC: HAHAHA! Suei! Pela primeira vez!$"

Hisui_Neve_Gym_EventScript_Leader_After::
	.string "GAERIC: A PLACA DO ICEBERG! Volte a\n"
	.string "JUBILEU: o comandante quer falar com\l"
	.string "você. De igual para igual, desta vez.$"

Hisui_Neve_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA ICEBERG de\n"
	.string "GAERIC!$"

