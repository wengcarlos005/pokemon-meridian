Paldea_Sul3_MapScripts::
	.byte 0

Paldea_Sul3_EventScript_Sign1::
	msgbox Paldea_Sul3_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Paldea_Sul3_EventScript_Sign1_Text::
	.string "PROVÍNCIA LESTE\p"
	.string "Leste: ARTAZON$"

Paldea_Sul3_EventScript_T1::
	trainerbattle_single TRAINER_PALDEA_SUL3_T1, Paldea_Sul3_EventScript_T1_Intro, Paldea_Sul3_EventScript_T1_Lose
	msgbox Paldea_Sul3_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Paldea_Sul3_EventScript_T1_Intro::
	.string "Vamos ver se o seu laço é de verdade!$"

Paldea_Sul3_EventScript_T1_Lose::
	.string "É de verdade, sim.$"

Paldea_Sul3_EventScript_T1_After::
	.string "Cuide deles. Eles cuidam de você.$"

Paldea_Sul3_EventScript_T2::
	trainerbattle_single TRAINER_PALDEA_SUL3_T2, Paldea_Sul3_EventScript_T2_Intro, Paldea_Sul3_EventScript_T2_Lose
	msgbox Paldea_Sul3_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Paldea_Sul3_EventScript_T2_Intro::
	.string "Quase cochilei. Que bom que você veio!$"

Paldea_Sul3_EventScript_T2_Lose::
	.string "Agora sim, vou dormir.$"

Paldea_Sul3_EventScript_T2_After::
	.string "Zzz... mais uma... zzz...$"

Paldea_Sul3_EventScript_T3::
	trainerbattle_single TRAINER_PALDEA_SUL3_T3, Paldea_Sul3_EventScript_T3_Intro, Paldea_Sul3_EventScript_T3_Lose
	msgbox Paldea_Sul3_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Paldea_Sul3_EventScript_T3_Intro::
	.string "Fiz uma promessa: não perder hoje.$"

Paldea_Sul3_EventScript_T3_Lose::
	.string "O dia ainda não acabou... acabou?$"

Paldea_Sul3_EventScript_T3_After::
	.string "Prometo de novo amanhã.$"

Paldea_Sul3_EventScript_Item1::
	finditem ITEM_SUN_STONE
	end

Paldea_Sul3_EventScript_Item2::
	finditem ITEM_QUICK_BALL
	end

