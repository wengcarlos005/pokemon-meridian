Sinnoh_Rota208_MapScripts::
	.byte 0

Sinnoh_Rota208_EventScript_Sign1::
	msgbox Sinnoh_Rota208_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Rota208_EventScript_Sign1_Text::
	.string "ROTA 208\p"
	.string "Passagem do MONTE CORONET. Leste:\n"
	.string "HEARTHOME$"

Sinnoh_Rota208_EventScript_T1::
	trainerbattle_single TRAINER_SINNOH_ROTA208_T1, Sinnoh_Rota208_EventScript_T1_Intro, Sinnoh_Rota208_EventScript_T1_Lose
	msgbox Sinnoh_Rota208_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota208_EventScript_T1_Intro::
	.string "Já viu um POKéMON tão bem penteado?$"

Sinnoh_Rota208_EventScript_T1_Lose::
	.string "Desmanchou tudo!$"

Sinnoh_Rota208_EventScript_T1_After::
	.string "Duas horas de escova, no mínimo.$"

Sinnoh_Rota208_EventScript_T2::
	trainerbattle_single TRAINER_SINNOH_ROTA208_T2, Sinnoh_Rota208_EventScript_T2_Intro, Sinnoh_Rota208_EventScript_T2_Lose
	msgbox Sinnoh_Rota208_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota208_EventScript_T2_Intro::
	.string "O meu time comeu bem hoje. Azar o seu!$"

Sinnoh_Rota208_EventScript_T2_Lose::
	.string "Comeram demais, eu acho.$"

Sinnoh_Rota208_EventScript_T2_After::
	.string "Barriga cheia não ganha batalha,\n"
	.string "aprendi.$"

Sinnoh_Rota208_EventScript_T3::
	trainerbattle_single TRAINER_SINNOH_ROTA208_T3, Sinnoh_Rota208_EventScript_T3_Intro, Sinnoh_Rota208_EventScript_T3_Lose
	msgbox Sinnoh_Rota208_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota208_EventScript_T3_Intro::
	.string "Faz dias que eu não vejo ninguém.$"

Sinnoh_Rota208_EventScript_T3_Lose::
	.string "Que bom ver alguém. Mesmo assim.$"

Sinnoh_Rota208_EventScript_T3_After::
	.string "Fica mais um pouquinho?$"

Sinnoh_Rota208_EventScript_Item1::
	finditem ITEM_IRON_PLATE
	end

Sinnoh_Rota208_EventScript_Item2::
	finditem ITEM_MAX_ETHER
	end

