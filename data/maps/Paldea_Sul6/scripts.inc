Paldea_Sul6_MapScripts::
	.byte 0

Paldea_Sul6_EventScript_Sign1::
	msgbox Paldea_Sul6_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Paldea_Sul6_EventScript_Sign1_Text::
	.string "SERRA DO SUL\p"
	.string "Caminho das nuvens. Sul: ALFORNADA$"

Paldea_Sul6_EventScript_T1::
	trainerbattle_single TRAINER_PALDEA_SUL6_T1, Paldea_Sul6_EventScript_T1_Intro, Paldea_Sul6_EventScript_T1_Lose
	msgbox Paldea_Sul6_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Paldea_Sul6_EventScript_T1_Intro::
	.string "O meu time comeu bem hoje. Azar o seu!$"

Paldea_Sul6_EventScript_T1_Lose::
	.string "Comeram demais, eu acho.$"

Paldea_Sul6_EventScript_T1_After::
	.string "Barriga cheia não ganha batalha,\n"
	.string "aprendi.$"

Paldea_Sul6_EventScript_T2::
	trainerbattle_single TRAINER_PALDEA_SUL6_T2, Paldea_Sul6_EventScript_T2_Intro, Paldea_Sul6_EventScript_T2_Lose
	msgbox Paldea_Sul6_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Paldea_Sul6_EventScript_T2_Intro::
	.string "Meus POKéMON estavam com saudade de\n"
	.string "batalha.$"

Paldea_Sul6_EventScript_T2_Lose::
	.string "Agora estão com saudade da cama.$"

Paldea_Sul6_EventScript_T2_After::
	.string "Eles gostaram de você. Eu também.$"

Paldea_Sul6_EventScript_T3::
	trainerbattle_single TRAINER_PALDEA_SUL6_T3, Paldea_Sul6_EventScript_T3_Intro, Paldea_Sul6_EventScript_T3_Lose
	msgbox Paldea_Sul6_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Paldea_Sul6_EventScript_T3_Intro::
	.string "Eu treino aqui desde que o sol nasceu.$"

Paldea_Sul6_EventScript_T3_Lose::
	.string "E ele ainda nem se pôs...$"

Paldea_Sul6_EventScript_T3_After::
	.string "Amanhã eu acordo mais cedo ainda.$"

Paldea_Sul6_EventScript_T4::
	trainerbattle_single TRAINER_PALDEA_SUL6_T4, Paldea_Sul6_EventScript_T4_Intro, Paldea_Sul6_EventScript_T4_Lose
	msgbox Paldea_Sul6_EventScript_T4_After, MSGBOX_AUTOCLOSE
	end

Paldea_Sul6_EventScript_T4_Intro::
	.string "Isso no seu cinto é uma POKé BALL ou\n"
	.string "está feliz em me ver?$"

Paldea_Sul6_EventScript_T4_Lose::
	.string "Era uma POKé BALL. Seis.$"

Paldea_Sul6_EventScript_T4_After::
	.string "Eu devia contar antes de falar.$"

Paldea_Sul6_EventScript_Item1::
	finditem ITEM_PP_UP
	end

Paldea_Sul6_EventScript_Item2::
	finditem ITEM_TWISTED_SPOON
	end

