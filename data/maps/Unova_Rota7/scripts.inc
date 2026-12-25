Unova_Rota7_MapScripts::
	.byte 0

Unova_Rota7_EventScript_Sign1::
	msgbox Unova_Rota7_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Rota7_EventScript_Sign1_Text::
	.string "ROTA 7\p"
	.string "MONTE TWIST. Norte: ICIRRUS$"

Unova_Rota7_EventScript_T1::
	trainerbattle_single TRAINER_UNOVA_ROTA7_T1, Unova_Rota7_EventScript_T1_Intro, Unova_Rota7_EventScript_T1_Lose
	msgbox Unova_Rota7_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota7_EventScript_T1_Intro::
	.string "Diga as suas últimas palavras... de\n"
	.string "incentivo!$"

Unova_Rota7_EventScript_T1_Lose::
	.string "Que palavras duras!$"

Unova_Rota7_EventScript_T1_After::
	.string "Obrigado pela força. Literalmente.$"

Unova_Rota7_EventScript_T2::
	trainerbattle_single TRAINER_UNOVA_ROTA7_T2, Unova_Rota7_EventScript_T2_Intro, Unova_Rota7_EventScript_T2_Lose
	msgbox Unova_Rota7_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota7_EventScript_T2_Intro::
	.string "Meus POKéMON estavam com saudade de\n"
	.string "batalha.$"

Unova_Rota7_EventScript_T2_Lose::
	.string "Agora estão com saudade da cama.$"

Unova_Rota7_EventScript_T2_After::
	.string "Eles gostaram de você. Eu também.$"

Unova_Rota7_EventScript_T3::
	trainerbattle_single TRAINER_UNOVA_ROTA7_T3, Unova_Rota7_EventScript_T3_Intro, Unova_Rota7_EventScript_T3_Lose
	msgbox Unova_Rota7_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota7_EventScript_T3_Intro::
	.string "Um dia ainda vou para a LIGA!$"

Unova_Rota7_EventScript_T3_Lose::
	.string "Um dia. Hoje não.$"

Unova_Rota7_EventScript_T3_After::
	.string "Deixa um lugar para mim lá.$"

Unova_Rota7_EventScript_Item1::
	finditem ITEM_HEAT_ROCK
	end

Unova_Rota7_EventScript_Item2::
	finditem ITEM_HYPER_POTION
	end

