Paldea_Sul1_MapScripts::
	.byte 0

Paldea_Sul1_EventScript_Sign1::
	msgbox Paldea_Sul1_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Paldea_Sul1_EventScript_Sign1_Text::
	.string "PROVÍNCIA SUL\p"
	.string "Norte: MESAGOZA. Oliveiras à venda!$"

Paldea_Sul1_EventScript_T1::
	trainerbattle_single TRAINER_PALDEA_SUL1_T1, Paldea_Sul1_EventScript_T1_Intro, Paldea_Sul1_EventScript_T1_Lose
	msgbox Paldea_Sul1_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Paldea_Sul1_EventScript_T1_Intro::
	.string "O meu time é pequeno, mas é família.$"

Paldea_Sul1_EventScript_T1_Lose::
	.string "A família precisa de descanso.$"

Paldea_Sul1_EventScript_T1_After::
	.string "Ninguém fica para trás. Nunca.$"

Paldea_Sul1_EventScript_T2::
	trainerbattle_single TRAINER_PALDEA_SUL1_T2, Paldea_Sul1_EventScript_T2_Intro, Paldea_Sul1_EventScript_T2_Lose
	msgbox Paldea_Sul1_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Paldea_Sul1_EventScript_T2_Intro::
	.string "Você anda como quem já venceu muita\n"
	.string "gente.$"

Paldea_Sul1_EventScript_T2_Lose::
	.string "Mais uma para a sua lista.$"

Paldea_Sul1_EventScript_T2_After::
	.string "Continue. Eu torço por você.$"

Paldea_Sul1_EventScript_T3::
	trainerbattle_single TRAINER_PALDEA_SUL1_T3, Paldea_Sul1_EventScript_T3_Intro, Paldea_Sul1_EventScript_T3_Lose
	msgbox Paldea_Sul1_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Paldea_Sul1_EventScript_T3_Intro::
	.string "Cuidado, eu fico bravo quando perco!$"

Paldea_Sul1_EventScript_T3_Lose::
	.string "Hum. Nem fiquei tão bravo.$"

Paldea_Sul1_EventScript_T3_After::
	.string "Acho que estou crescendo.$"

Paldea_Sul1_EventScript_Item1::
	finditem ITEM_POTION
	end

Paldea_Sul1_EventScript_Item2::
	finditem ITEM_SITRUS_BERRY
	end

