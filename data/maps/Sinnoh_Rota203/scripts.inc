Sinnoh_Rota203_MapScripts::
	.byte 0

Sinnoh_Rota203_EventScript_Sign1::
	msgbox Sinnoh_Rota203_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Rota203_EventScript_Sign1_Text::
	.string "ROTA 203\p"
	.string "Oeste: JUBILIFE - Leste: OREBURGH$"

Sinnoh_Rota203_EventScript_Rival::
	lock
	faceplayer
	msgbox Sinnoh_Rota203_EventScript_Rival_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_SINNOH_RIVAL_1, Sinnoh_Rota203_EventScript_Rival_Lose
	msgbox Sinnoh_Rota203_EventScript_Rival_After, MSGBOX_DEFAULT
	giveitem ITEM_CHOICE_SCARF
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SINNOH_RIVAL_1
	fadescreen FADE_FROM_BLACK
	release
	end

Sinnoh_Rota203_EventScript_Rival_Intro::
	.string "BARRY: Ei! Você! Chegou atrasado! São\n"
	.string "dez milhões de multa!\p"
	.string "Tá, luta comigo e eu esqueço a multa!$"

Sinnoh_Rota203_EventScript_Rival_Lose::
	.string "BARRY: Tão rápido?!$"

Sinnoh_Rota203_EventScript_Rival_After::
	.string "BARRY: Eu vou treinar correndo.\n"
	.string "LITERALMENTE correndo. Toma!$"

Sinnoh_Rota203_EventScript_T1::
	trainerbattle_single TRAINER_SINNOH_ROTA203_T1, Sinnoh_Rota203_EventScript_T1_Intro, Sinnoh_Rota203_EventScript_T1_Lose
	msgbox Sinnoh_Rota203_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota203_EventScript_T1_Intro::
	.string "Vou te mostrar como se faz nesta\n"
	.string "região!$"

Sinnoh_Rota203_EventScript_T1_Lose::
	.string "Aqui a gente também perde, às vezes.$"

Sinnoh_Rota203_EventScript_T1_After::
	.string "Volte sempre. Mas avise antes.$"

Sinnoh_Rota203_EventScript_T2::
	trainerbattle_single TRAINER_SINNOH_ROTA203_T2, Sinnoh_Rota203_EventScript_T2_Intro, Sinnoh_Rota203_EventScript_T2_Lose
	msgbox Sinnoh_Rota203_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota203_EventScript_T2_Intro::
	.string "Fiz uma promessa: não perder hoje.$"

Sinnoh_Rota203_EventScript_T2_Lose::
	.string "O dia ainda não acabou... acabou?$"

Sinnoh_Rota203_EventScript_T2_After::
	.string "Prometo de novo amanhã.$"

Sinnoh_Rota203_EventScript_T3::
	trainerbattle_single TRAINER_SINNOH_ROTA203_T3, Sinnoh_Rota203_EventScript_T3_Intro, Sinnoh_Rota203_EventScript_T3_Lose
	msgbox Sinnoh_Rota203_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota203_EventScript_T3_Intro::
	.string "Um dia ainda vou para a LIGA!$"

Sinnoh_Rota203_EventScript_T3_Lose::
	.string "Um dia. Hoje não.$"

Sinnoh_Rota203_EventScript_T3_After::
	.string "Deixa um lugar para mim lá.$"

Sinnoh_Rota203_EventScript_Item1::
	finditem ITEM_GREAT_BALL
	end

Sinnoh_Rota203_EventScript_Item2::
	finditem ITEM_HARD_STONE
	end

