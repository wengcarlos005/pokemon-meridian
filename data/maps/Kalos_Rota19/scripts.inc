Kalos_Rota19_MapScripts::
	.byte 0

Kalos_Rota19_EventScript_Sign1::
	msgbox Kalos_Rota19_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Rota19_EventScript_Sign1_Text::
	.string "ROTA 19\p"
	.string "Pontes sobre o charco. Leste:\n"
	.string "SNOWBELLE$"

Kalos_Rota19_EventScript_T1::
	trainerbattle_single TRAINER_KALOS_ROTA19_T1, Kalos_Rota19_EventScript_T1_Intro, Kalos_Rota19_EventScript_T1_Lose
	msgbox Kalos_Rota19_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota19_EventScript_T1_Intro::
	.string "Já fui mais jovem, mas nunca fui mais\n"
	.string "forte!$"

Kalos_Rota19_EventScript_T1_Lose::
	.string "Fui mais forte, sim. Ontem.$"

Kalos_Rota19_EventScript_T1_After::
	.string "A estrada ensina quem anda nela.$"

Kalos_Rota19_EventScript_T2::
	trainerbattle_single TRAINER_KALOS_ROTA19_T2, Kalos_Rota19_EventScript_T2_Intro, Kalos_Rota19_EventScript_T2_Lose
	msgbox Kalos_Rota19_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota19_EventScript_T2_Intro::
	.string "A minha avó me ensinou esse golpe!$"

Kalos_Rota19_EventScript_T2_Lose::
	.string "Ela vai ficar sabendo disso.$"

Kalos_Rota19_EventScript_T2_After::
	.string "Ela pediu para você visitar um dia.$"

Kalos_Rota19_EventScript_T3::
	trainerbattle_single TRAINER_KALOS_ROTA19_T3, Kalos_Rota19_EventScript_T3_Intro, Kalos_Rota19_EventScript_T3_Lose
	msgbox Kalos_Rota19_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota19_EventScript_T3_Intro::
	.string "Os meus pais não sabem que eu estou\n"
	.string "aqui.$"

Kalos_Rota19_EventScript_T3_Lose::
	.string "Eles vão saber agora...$"

Kalos_Rota19_EventScript_T3_After::
	.string "Não conta para eles, por favor!$"

Kalos_Rota19_EventScript_Item1::
	finditem ITEM_DRAGON_FANG
	end

Kalos_Rota19_EventScript_Item2::
	finditem ITEM_MAX_ETHER
	end

