Galar_Rota6_MapScripts::
	.byte 0

Galar_Rota6_EventScript_Sign1::
	msgbox Galar_Rota6_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Rota6_EventScript_Sign1_Text::
	.string "ROTA 6\p"
	.string "Escadarias no deserto. Oeste: STOW$"

Galar_Rota6_EventScript_T1::
	trainerbattle_single TRAINER_GALAR_ROTA6_T1, Galar_Rota6_EventScript_T1_Intro, Galar_Rota6_EventScript_T1_Lose
	msgbox Galar_Rota6_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Galar_Rota6_EventScript_T1_Intro::
	.string "Rápido, antes que comece a chover!$"

Galar_Rota6_EventScript_T1_Lose::
	.string "Choveu em cima de mim.$"

Galar_Rota6_EventScript_T1_After::
	.string "Eu devia ter trazido um guarda-chuva.$"

Galar_Rota6_EventScript_T2::
	trainerbattle_single TRAINER_GALAR_ROTA6_T2, Galar_Rota6_EventScript_T2_Intro, Galar_Rota6_EventScript_T2_Lose
	msgbox Galar_Rota6_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Galar_Rota6_EventScript_T2_Intro::
	.string "Aposto que o seu POKéMON é bonito.\n"
	.string "Mostra!$"

Galar_Rota6_EventScript_T2_Lose::
	.string "É bonito e bate forte!$"

Galar_Rota6_EventScript_T2_After::
	.string "Posso só fazer um carinho nele?$"

Galar_Rota6_EventScript_T3::
	trainerbattle_single TRAINER_GALAR_ROTA6_T3, Galar_Rota6_EventScript_T3_Intro, Galar_Rota6_EventScript_T3_Lose
	msgbox Galar_Rota6_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Galar_Rota6_EventScript_T3_Intro::
	.string "Quem me vencer ganha o meu respeito!$"

Galar_Rota6_EventScript_T3_Lose::
	.string "Todinho seu.$"

Galar_Rota6_EventScript_T3_After::
	.string "Guarde bem. Eu dou pouco.$"

Galar_Rota6_EventScript_Item1::
	finditem ITEM_SOFT_SAND
	end

Galar_Rota6_EventScript_Item2::
	finditem ITEM_HEAT_ROCK
	end

