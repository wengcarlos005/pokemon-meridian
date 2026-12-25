Alola_Rota5_MapScripts::
	.byte 0

Alola_Rota5_EventScript_Sign1::
	msgbox Alola_Rota5_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Rota5_EventScript_Sign1_Text::
	.string "ROTA 5\p"
	.string "Norte: rancho PANIOLA$"

Alola_Rota5_EventScript_T1::
	trainerbattle_single TRAINER_ALOLA_ROTA5_T1, Alola_Rota5_EventScript_T1_Intro, Alola_Rota5_EventScript_T1_Lose
	msgbox Alola_Rota5_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota5_EventScript_T1_Intro::
	.string "Eu sigo os treinadores fortes por aí.$"

Alola_Rota5_EventScript_T1_Lose::
	.string "Achei quem eu procurava!$"

Alola_Rota5_EventScript_T1_After::
	.string "Vou seguir você de longe. Bem de longe.$"

Alola_Rota5_EventScript_T2::
	trainerbattle_single TRAINER_ALOLA_ROTA5_T2, Alola_Rota5_EventScript_T2_Intro, Alola_Rota5_EventScript_T2_Lose
	msgbox Alola_Rota5_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota5_EventScript_T2_Intro::
	.string "Troquei figurinhas o dia todo. Hora da\n"
	.string "ação!$"

Alola_Rota5_EventScript_T2_Lose::
	.string "Troco esta derrota por uma figurinha?$"

Alola_Rota5_EventScript_T2_After::
	.string "Tenho três repetidas, quer?$"

Alola_Rota5_EventScript_T3::
	trainerbattle_single TRAINER_ALOLA_ROTA5_T3, Alola_Rota5_EventScript_T3_Intro, Alola_Rota5_EventScript_T3_Lose
	msgbox Alola_Rota5_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota5_EventScript_T3_Intro::
	.string "O meu parceiro veio de muito longe,\n"
	.string "sabia?$"

Alola_Rota5_EventScript_T3_Lose::
	.string "Ele estranhou o clima.$"

Alola_Rota5_EventScript_T3_After::
	.string "Um dia volto com ele para a terra dele.$"

Alola_Rota5_EventScript_Item1::
	finditem ITEM_MIRACLE_SEED
	end

Alola_Rota5_EventScript_Item2::
	finditem ITEM_LEAF_STONE
	end

