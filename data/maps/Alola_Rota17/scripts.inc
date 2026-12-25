Alola_Rota17_MapScripts::
	.byte 0

Alola_Rota17_EventScript_Sign1::
	msgbox Alola_Rota17_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Rota17_EventScript_Sign1_Text::
	.string "ROTA 17\p"
	.string "Chuva eterna. A EQUIPE SKULL picha as\n"
	.string "placas.$"

Alola_Rota17_EventScript_T1::
	trainerbattle_single TRAINER_ALOLA_ROTA17_T1, Alola_Rota17_EventScript_T1_Intro, Alola_Rota17_EventScript_T1_Lose
	msgbox Alola_Rota17_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota17_EventScript_T1_Intro::
	.string "Quem ganhar fica com o caminho livre!$"

Alola_Rota17_EventScript_T1_Lose::
	.string "O caminho é todo seu.$"

Alola_Rota17_EventScript_T1_After::
	.string "Boa viagem. De verdade.$"

Alola_Rota17_EventScript_T2::
	trainerbattle_single TRAINER_ALOLA_ROTA17_T2, Alola_Rota17_EventScript_T2_Intro, Alola_Rota17_EventScript_T2_Lose
	msgbox Alola_Rota17_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota17_EventScript_T2_Intro::
	.string "O meu time comeu bem hoje. Azar o seu!$"

Alola_Rota17_EventScript_T2_Lose::
	.string "Comeram demais, eu acho.$"

Alola_Rota17_EventScript_T2_After::
	.string "Barriga cheia não ganha batalha,\n"
	.string "aprendi.$"

Alola_Rota17_EventScript_T3::
	trainerbattle_single TRAINER_ALOLA_ROTA17_T3, Alola_Rota17_EventScript_T3_Intro, Alola_Rota17_EventScript_T3_Lose
	msgbox Alola_Rota17_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota17_EventScript_T3_Intro::
	.string "Quem me vencer ganha o meu respeito!$"

Alola_Rota17_EventScript_T3_Lose::
	.string "Todinho seu.$"

Alola_Rota17_EventScript_T3_After::
	.string "Guarde bem. Eu dou pouco.$"

Alola_Rota17_EventScript_Item1::
	finditem ITEM_POISON_BARB
	end

Alola_Rota17_EventScript_Item2::
	finditem ITEM_MAX_REVIVE
	end

