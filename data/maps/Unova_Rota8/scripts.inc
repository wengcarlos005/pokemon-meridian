Unova_Rota8_MapScripts::
	.byte 0

Unova_Rota8_EventScript_Sign1::
	msgbox Unova_Rota8_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Rota8_EventScript_Sign1_Text::
	.string "ROTA 8\p"
	.string "PÂNTANO DE ICIRRUS. Leste: OPELUCID$"

Unova_Rota8_EventScript_T1::
	trainerbattle_single TRAINER_UNOVA_ROTA8_T1, Unova_Rota8_EventScript_T1_Intro, Unova_Rota8_EventScript_T1_Lose
	msgbox Unova_Rota8_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota8_EventScript_T1_Intro::
	.string "Este lugar é meu ponto de treino!$"

Unova_Rota8_EventScript_T1_Lose::
	.string "Tudo bem, a gente divide.$"

Unova_Rota8_EventScript_T1_After::
	.string "A vista daqui compensa qualquer\n"
	.string "derrota.$"

Unova_Rota8_EventScript_T2::
	trainerbattle_single TRAINER_UNOVA_ROTA8_T2, Unova_Rota8_EventScript_T2_Intro, Unova_Rota8_EventScript_T2_Lose
	msgbox Unova_Rota8_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota8_EventScript_T2_Intro::
	.string "O segredo é respirar fundo.$"

Unova_Rota8_EventScript_T2_Lose::
	.string "Fiquei sem ar!$"

Unova_Rota8_EventScript_T2_After::
	.string "Inspira... expira... perde... aprende.$"

Unova_Rota8_EventScript_T3::
	trainerbattle_single TRAINER_UNOVA_ROTA8_T3, Unova_Rota8_EventScript_T3_Intro, Unova_Rota8_EventScript_T3_Lose
	msgbox Unova_Rota8_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota8_EventScript_T3_Intro::
	.string "Estou a três vitórias do meu recorde!$"

Unova_Rota8_EventScript_T3_Lose::
	.string "Continuo a três vitórias...$"

Unova_Rota8_EventScript_T3_After::
	.string "O meu recorde é três. Não ria.$"

Unova_Rota8_EventScript_Item1::
	finditem ITEM_DAMP_ROCK
	end

Unova_Rota8_EventScript_Item2::
	finditem ITEM_BIG_PEARL
	end

