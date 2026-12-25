Galar_Rota1_MapScripts::
	.byte 0

Galar_Rota1_EventScript_Sign1::
	msgbox Galar_Rota1_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Rota1_EventScript_Sign1_Text::
	.string "ROTA 1\p"
	.string "Norte: MOTOSTOKE. Cuidado, ovelhas\n"
	.string "rolando!$"

Galar_Rota1_EventScript_T1::
	trainerbattle_single TRAINER_GALAR_ROTA1_T1, Galar_Rota1_EventScript_T1_Intro, Galar_Rota1_EventScript_T1_Lose
	msgbox Galar_Rota1_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Galar_Rota1_EventScript_T1_Intro::
	.string "Eu coleciono batalhas. Faltava a sua!$"

Galar_Rota1_EventScript_T1_Lose::
	.string "Essa vai para a parte triste do álbum.$"

Galar_Rota1_EventScript_T1_After::
	.string "Página doze: você, sorrindo.$"

Galar_Rota1_EventScript_T2::
	trainerbattle_single TRAINER_GALAR_ROTA1_T2, Galar_Rota1_EventScript_T2_Intro, Galar_Rota1_EventScript_T2_Lose
	msgbox Galar_Rota1_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Galar_Rota1_EventScript_T2_Intro::
	.string "O meu parceiro veio de muito longe,\n"
	.string "sabia?$"

Galar_Rota1_EventScript_T2_Lose::
	.string "Ele estranhou o clima.$"

Galar_Rota1_EventScript_T2_After::
	.string "Um dia volto com ele para a terra dele.$"

Galar_Rota1_EventScript_T3::
	trainerbattle_single TRAINER_GALAR_ROTA1_T3, Galar_Rota1_EventScript_T3_Intro, Galar_Rota1_EventScript_T3_Lose
	msgbox Galar_Rota1_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Galar_Rota1_EventScript_T3_Intro::
	.string "Escute o chão. Ele conta quem vem\n"
	.string "vindo.$"

Galar_Rota1_EventScript_T3_Lose::
	.string "Ele não contou que era você.$"

Galar_Rota1_EventScript_T3_After::
	.string "Agora ele diz que está na hora do\n"
	.string "lanche.$"

Galar_Rota1_EventScript_Item1::
	finditem ITEM_POTION
	end

Galar_Rota1_EventScript_Item2::
	finditem ITEM_LEMONADE
	end

