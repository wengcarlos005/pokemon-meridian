Kalos_Rota13_MapScripts::
	.byte 0

Kalos_Rota13_EventScript_Sign1::
	msgbox Kalos_Rota13_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Rota13_EventScript_Sign1_Text::
	.string "DESERTO DE LUMIOSE\p"
	.string "A usina zumbe ao longe.$"

Kalos_Rota13_EventScript_T1::
	trainerbattle_single TRAINER_KALOS_ROTA13_T1, Kalos_Rota13_EventScript_T1_Intro, Kalos_Rota13_EventScript_T1_Lose
	msgbox Kalos_Rota13_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota13_EventScript_T1_Intro::
	.string "Você tem INSÍGNIAS? Então serve!$"

Kalos_Rota13_EventScript_T1_Lose::
	.string "Agora eu sei como você as ganhou.$"

Kalos_Rota13_EventScript_T1_After::
	.string "Vou atrás das minhas também.$"

Kalos_Rota13_EventScript_T2::
	trainerbattle_single TRAINER_KALOS_ROTA13_T2, Kalos_Rota13_EventScript_T2_Intro, Kalos_Rota13_EventScript_T2_Lose
	msgbox Kalos_Rota13_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota13_EventScript_T2_Intro::
	.string "O segredo é respirar fundo.$"

Kalos_Rota13_EventScript_T2_Lose::
	.string "Fiquei sem ar!$"

Kalos_Rota13_EventScript_T2_After::
	.string "Inspira... expira... perde... aprende.$"

Kalos_Rota13_EventScript_T3::
	trainerbattle_single TRAINER_KALOS_ROTA13_T3, Kalos_Rota13_EventScript_T3_Intro, Kalos_Rota13_EventScript_T3_Lose
	msgbox Kalos_Rota13_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota13_EventScript_T3_Intro::
	.string "Eu treino aqui desde que o sol nasceu.$"

Kalos_Rota13_EventScript_T3_Lose::
	.string "E ele ainda nem se pôs...$"

Kalos_Rota13_EventScript_T3_After::
	.string "Amanhã eu acordo mais cedo ainda.$"

Kalos_Rota13_EventScript_Item1::
	finditem ITEM_ELECTIRIZER
	end

Kalos_Rota13_EventScript_Item2::
	finditem ITEM_ZAP_PLATE
	end

