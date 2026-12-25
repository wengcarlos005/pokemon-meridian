Unova_Rota9_MapScripts::
	.byte 0

Unova_Rota9_EventScript_Sign1::
	msgbox Unova_Rota9_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Rota9_EventScript_Sign1_Text::
	.string "ROTA 9\p"
	.string "Atalho. Norte: OPELUCID - Sul: NIMBASA$"

Unova_Rota9_EventScript_T1::
	trainerbattle_single TRAINER_UNOVA_ROTA9_T1, Unova_Rota9_EventScript_T1_Intro, Unova_Rota9_EventScript_T1_Lose
	msgbox Unova_Rota9_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota9_EventScript_T1_Intro::
	.string "Ei! Olho no olho é desafio!$"

Unova_Rota9_EventScript_T1_Lose::
	.string "Vou andar olhando para o chão.$"

Unova_Rota9_EventScript_T1_After::
	.string "Achei uma moeda assim, uma vez.$"

Unova_Rota9_EventScript_T2::
	trainerbattle_single TRAINER_UNOVA_ROTA9_T2, Unova_Rota9_EventScript_T2_Intro, Unova_Rota9_EventScript_T2_Lose
	msgbox Unova_Rota9_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota9_EventScript_T2_Intro::
	.string "Quem me vencer ganha o meu respeito!$"

Unova_Rota9_EventScript_T2_Lose::
	.string "Todinho seu.$"

Unova_Rota9_EventScript_T2_After::
	.string "Guarde bem. Eu dou pouco.$"

Unova_Rota9_EventScript_T3::
	trainerbattle_single TRAINER_UNOVA_ROTA9_T3, Unova_Rota9_EventScript_T3_Intro, Unova_Rota9_EventScript_T3_Lose
	msgbox Unova_Rota9_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota9_EventScript_T3_Intro::
	.string "O meu parceiro veio de muito longe,\n"
	.string "sabia?$"

Unova_Rota9_EventScript_T3_Lose::
	.string "Ele estranhou o clima.$"

Unova_Rota9_EventScript_T3_After::
	.string "Um dia volto com ele para a terra dele.$"

Unova_Rota9_EventScript_Item1::
	finditem ITEM_BLACK_GLASSES
	end

Unova_Rota9_EventScript_Item2::
	finditem ITEM_PP_UP
	end

