Kalos_Rota5_MapScripts::
	.byte 0

Kalos_Rota5_EventScript_Sign1::
	msgbox Kalos_Rota5_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Rota5_EventScript_Sign1_Text::
	.string "ROTA 5\p"
	.string "Vinhedos e CASTELO DE CAMPHRIER.\n"
	.string "Oeste: CYLLAGE$"

Kalos_Rota5_EventScript_T1::
	trainerbattle_single TRAINER_KALOS_ROTA5_T1, Kalos_Rota5_EventScript_T1_Intro, Kalos_Rota5_EventScript_T1_Lose
	msgbox Kalos_Rota5_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota5_EventScript_T1_Intro::
	.string "Aqui não passa ninguém sem treinar!$"

Kalos_Rota5_EventScript_T1_Lose::
	.string "Você passou por cima.$"

Kalos_Rota5_EventScript_T1_After::
	.string "Treino é todo dia, chuva ou sol.$"

Kalos_Rota5_EventScript_T2::
	trainerbattle_single TRAINER_KALOS_ROTA5_T2, Kalos_Rota5_EventScript_T2_Intro, Kalos_Rota5_EventScript_T2_Lose
	msgbox Kalos_Rota5_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota5_EventScript_T2_Intro::
	.string "Ei! Olho no olho é desafio!$"

Kalos_Rota5_EventScript_T2_Lose::
	.string "Vou andar olhando para o chão.$"

Kalos_Rota5_EventScript_T2_After::
	.string "Achei uma moeda assim, uma vez.$"

Kalos_Rota5_EventScript_T3::
	trainerbattle_single TRAINER_KALOS_ROTA5_T3, Kalos_Rota5_EventScript_T3_Intro, Kalos_Rota5_EventScript_T3_Lose
	msgbox Kalos_Rota5_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota5_EventScript_T3_Intro::
	.string "Um dia ainda vou para a LIGA!$"

Kalos_Rota5_EventScript_T3_Lose::
	.string "Um dia. Hoje não.$"

Kalos_Rota5_EventScript_T3_After::
	.string "Deixa um lugar para mim lá.$"

Kalos_Rota5_EventScript_Item1::
	finditem ITEM_SHINY_STONE
	end

Kalos_Rota5_EventScript_Item2::
	finditem ITEM_GREAT_BALL
	end

