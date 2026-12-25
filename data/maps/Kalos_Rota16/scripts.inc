Kalos_Rota16_MapScripts::
	.byte 0

Kalos_Rota16_EventScript_Sign1::
	msgbox Kalos_Rota16_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Rota16_EventScript_Sign1_Text::
	.string "ROTA 16\p"
	.string "Uma pousada velha e muito outono.\n"
	.string "Leste: ANISTAR$"

Kalos_Rota16_EventScript_T1::
	trainerbattle_single TRAINER_KALOS_ROTA16_T1, Kalos_Rota16_EventScript_T1_Intro, Kalos_Rota16_EventScript_T1_Lose
	msgbox Kalos_Rota16_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota16_EventScript_T1_Intro::
	.string "O chão daqui treme quando alguém forte\n"
	.string "chega.$"

Kalos_Rota16_EventScript_T1_Lose::
	.string "Tremeu tudo!$"

Kalos_Rota16_EventScript_T1_After::
	.string "Ou será que era a minha perna?$"

Kalos_Rota16_EventScript_T2::
	trainerbattle_single TRAINER_KALOS_ROTA16_T2, Kalos_Rota16_EventScript_T2_Intro, Kalos_Rota16_EventScript_T2_Lose
	msgbox Kalos_Rota16_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota16_EventScript_T2_Intro::
	.string "Shhh! Tem um POKéMON raro por aqui.$"

Kalos_Rota16_EventScript_T2_Lose::
	.string "Assustei todo mundo com o meu grito.$"

Kalos_Rota16_EventScript_T2_After::
	.string "Se você ouvir um barulhinho, é ele!$"

Kalos_Rota16_EventScript_T3::
	trainerbattle_single TRAINER_KALOS_ROTA16_T3, Kalos_Rota16_EventScript_T3_Intro, Kalos_Rota16_EventScript_T3_Lose
	msgbox Kalos_Rota16_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota16_EventScript_T3_Intro::
	.string "Vou te mostrar como se faz nesta\n"
	.string "região!$"

Kalos_Rota16_EventScript_T3_Lose::
	.string "Aqui a gente também perde, às vezes.$"

Kalos_Rota16_EventScript_T3_After::
	.string "Volte sempre. Mas avise antes.$"

Kalos_Rota16_EventScript_T4::
	trainerbattle_single TRAINER_KALOS_ROTA16_T4, Kalos_Rota16_EventScript_T4_Intro, Kalos_Rota16_EventScript_T4_Lose
	msgbox Kalos_Rota16_EventScript_T4_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota16_EventScript_T4_Intro::
	.string "Eu estava esperando alguém melhor que\n"
	.string "o eco.$"

Kalos_Rota16_EventScript_T4_Lose::
	.string "O eco nunca me venceu.$"

Kalos_Rota16_EventScript_T4_After::
	.string "Olá-á-á! Viu? Ele é educado.$"

Kalos_Rota16_EventScript_Item1::
	finditem ITEM_LEAF_STONE
	end

Kalos_Rota16_EventScript_Item2::
	finditem ITEM_RARE_CANDY
	end

