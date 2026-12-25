Sinnoh_Rota209_MapScripts::
	.byte 0

Sinnoh_Rota209_EventScript_Sign1::
	msgbox Sinnoh_Rota209_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Rota209_EventScript_Sign1_Text::
	.string "ROTA 209\p"
	.string "A TORRE PERDIDA guarda quem se foi.\n"
	.string "Norte: VEILSTONE$"

Sinnoh_Rota209_EventScript_T1::
	trainerbattle_single TRAINER_SINNOH_ROTA209_T1, Sinnoh_Rota209_EventScript_T1_Intro, Sinnoh_Rota209_EventScript_T1_Lose
	msgbox Sinnoh_Rota209_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota209_EventScript_T1_Intro::
	.string "Aqui não passa ninguém sem treinar!$"

Sinnoh_Rota209_EventScript_T1_Lose::
	.string "Você passou por cima.$"

Sinnoh_Rota209_EventScript_T1_After::
	.string "Treino é todo dia, chuva ou sol.$"

Sinnoh_Rota209_EventScript_T2::
	trainerbattle_single TRAINER_SINNOH_ROTA209_T2, Sinnoh_Rota209_EventScript_T2_Intro, Sinnoh_Rota209_EventScript_T2_Lose
	msgbox Sinnoh_Rota209_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota209_EventScript_T2_Intro::
	.string "Rápido, antes que comece a chover!$"

Sinnoh_Rota209_EventScript_T2_Lose::
	.string "Choveu em cima de mim.$"

Sinnoh_Rota209_EventScript_T2_After::
	.string "Eu devia ter trazido um guarda-chuva.$"

Sinnoh_Rota209_EventScript_T3::
	trainerbattle_single TRAINER_SINNOH_ROTA209_T3, Sinnoh_Rota209_EventScript_T3_Intro, Sinnoh_Rota209_EventScript_T3_Lose
	msgbox Sinnoh_Rota209_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota209_EventScript_T3_Intro::
	.string "Troquei figurinhas o dia todo. Hora da\n"
	.string "ação!$"

Sinnoh_Rota209_EventScript_T3_Lose::
	.string "Troco esta derrota por uma figurinha?$"

Sinnoh_Rota209_EventScript_T3_After::
	.string "Tenho três repetidas, quer?$"

Sinnoh_Rota209_EventScript_Item1::
	finditem ITEM_SPOOKY_PLATE
	end

Sinnoh_Rota209_EventScript_Item2::
	finditem ITEM_RARE_CANDY
	end

