Sinnoh_Rota222_MapScripts::
	.byte 0

Sinnoh_Rota222_EventScript_Sign1::
	msgbox Sinnoh_Rota222_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Rota222_EventScript_Sign1_Text::
	.string "ROTA 222\p"
	.string "Oeste: PASTORIA - Leste: SUNYSHORE$"

Sinnoh_Rota222_EventScript_T1::
	trainerbattle_single TRAINER_SINNOH_ROTA222_T1, Sinnoh_Rota222_EventScript_T1_Intro, Sinnoh_Rota222_EventScript_T1_Lose
	msgbox Sinnoh_Rota222_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota222_EventScript_T1_Intro::
	.string "Estou a três vitórias do meu recorde!$"

Sinnoh_Rota222_EventScript_T1_Lose::
	.string "Continuo a três vitórias...$"

Sinnoh_Rota222_EventScript_T1_After::
	.string "O meu recorde é três. Não ria.$"

Sinnoh_Rota222_EventScript_T2::
	trainerbattle_single TRAINER_SINNOH_ROTA222_T2, Sinnoh_Rota222_EventScript_T2_Intro, Sinnoh_Rota222_EventScript_T2_Lose
	msgbox Sinnoh_Rota222_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota222_EventScript_T2_Intro::
	.string "O meu parceiro veio de muito longe,\n"
	.string "sabia?$"

Sinnoh_Rota222_EventScript_T2_Lose::
	.string "Ele estranhou o clima.$"

Sinnoh_Rota222_EventScript_T2_After::
	.string "Um dia volto com ele para a terra dele.$"

Sinnoh_Rota222_EventScript_T3::
	trainerbattle_single TRAINER_SINNOH_ROTA222_T3, Sinnoh_Rota222_EventScript_T3_Intro, Sinnoh_Rota222_EventScript_T3_Lose
	msgbox Sinnoh_Rota222_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota222_EventScript_T3_Intro::
	.string "Um viajante! Traz notícias de outras\n"
	.string "terras?$"

Sinnoh_Rota222_EventScript_T3_Lose::
	.string "A notícia é que eu perdi.$"

Sinnoh_Rota222_EventScript_T3_After::
	.string "Dizem que os MERIDIANOS estão se\n"
	.string "mexendo.$"

Sinnoh_Rota222_EventScript_Item1::
	finditem ITEM_ZAP_PLATE
	end

Sinnoh_Rota222_EventScript_Item2::
	finditem ITEM_THUNDER_STONE
	end

