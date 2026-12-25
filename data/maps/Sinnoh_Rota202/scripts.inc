Sinnoh_Rota202_MapScripts::
	.byte 0

Sinnoh_Rota202_EventScript_Sign1::
	msgbox Sinnoh_Rota202_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Rota202_EventScript_Sign1_Text::
	.string "ROTA 202\p"
	.string "Sul: SANDGEM - Norte: JUBILIFE$"

Sinnoh_Rota202_EventScript_T1::
	trainerbattle_single TRAINER_SINNOH_ROTA202_T1, Sinnoh_Rota202_EventScript_T1_Intro, Sinnoh_Rota202_EventScript_T1_Lose
	msgbox Sinnoh_Rota202_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota202_EventScript_T1_Intro::
	.string "Esse caminho leva longe. Você aguenta?$"

Sinnoh_Rota202_EventScript_T1_Lose::
	.string "Aguenta e sobra.$"

Sinnoh_Rota202_EventScript_T1_After::
	.string "Bebe água e não corre na descida.$"

Sinnoh_Rota202_EventScript_T2::
	trainerbattle_single TRAINER_SINNOH_ROTA202_T2, Sinnoh_Rota202_EventScript_T2_Intro, Sinnoh_Rota202_EventScript_T2_Lose
	msgbox Sinnoh_Rota202_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota202_EventScript_T2_Intro::
	.string "Quero um retrato da minha vitória!$"

Sinnoh_Rota202_EventScript_T2_Lose::
	.string "Pode apagar essa foto.$"

Sinnoh_Rota202_EventScript_T2_After::
	.string "Fica a foto da amizade, então.$"

Sinnoh_Rota202_EventScript_T3::
	trainerbattle_single TRAINER_SINNOH_ROTA202_T3, Sinnoh_Rota202_EventScript_T3_Intro, Sinnoh_Rota202_EventScript_T3_Lose
	msgbox Sinnoh_Rota202_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota202_EventScript_T3_Intro::
	.string "Vi você andando e pensei: é agora!$"

Sinnoh_Rota202_EventScript_T3_Lose::
	.string "Pensei errado.$"

Sinnoh_Rota202_EventScript_T3_After::
	.string "Eu penso rápido demais.$"

Sinnoh_Rota202_EventScript_Item1::
	finditem ITEM_POTION
	end

Sinnoh_Rota202_EventScript_Item2::
	finditem ITEM_QUICK_BALL
	end

