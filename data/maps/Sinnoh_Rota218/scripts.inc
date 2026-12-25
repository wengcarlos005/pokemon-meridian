Sinnoh_Rota218_MapScripts::
	.byte 0

Sinnoh_Rota218_EventScript_Sign1::
	msgbox Sinnoh_Rota218_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Rota218_EventScript_Sign1_Text::
	.string "ROTA 218\p"
	.string "Oeste: CANALAVE$"

Sinnoh_Rota218_EventScript_T1::
	trainerbattle_single TRAINER_SINNOH_ROTA218_T1, Sinnoh_Rota218_EventScript_T1_Intro, Sinnoh_Rota218_EventScript_T1_Lose
	msgbox Sinnoh_Rota218_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota218_EventScript_T1_Intro::
	.string "Eu coleciono batalhas. Faltava a sua!$"

Sinnoh_Rota218_EventScript_T1_Lose::
	.string "Essa vai para a parte triste do álbum.$"

Sinnoh_Rota218_EventScript_T1_After::
	.string "Página doze: você, sorrindo.$"

Sinnoh_Rota218_EventScript_T2::
	trainerbattle_single TRAINER_SINNOH_ROTA218_T2, Sinnoh_Rota218_EventScript_T2_Intro, Sinnoh_Rota218_EventScript_T2_Lose
	msgbox Sinnoh_Rota218_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota218_EventScript_T2_Intro::
	.string "Isso no seu cinto é uma POKé BALL ou\n"
	.string "está feliz em me ver?$"

Sinnoh_Rota218_EventScript_T2_Lose::
	.string "Era uma POKé BALL. Seis.$"

Sinnoh_Rota218_EventScript_T2_After::
	.string "Eu devia contar antes de falar.$"

Sinnoh_Rota218_EventScript_T3::
	trainerbattle_single TRAINER_SINNOH_ROTA218_T3, Sinnoh_Rota218_EventScript_T3_Intro, Sinnoh_Rota218_EventScript_T3_Lose
	msgbox Sinnoh_Rota218_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota218_EventScript_T3_Intro::
	.string "Escute o chão. Ele conta quem vem\n"
	.string "vindo.$"

Sinnoh_Rota218_EventScript_T3_Lose::
	.string "Ele não contou que era você.$"

Sinnoh_Rota218_EventScript_T3_After::
	.string "Agora ele diz que está na hora do\n"
	.string "lanche.$"

Sinnoh_Rota218_EventScript_Item1::
	finditem ITEM_SPLASH_PLATE
	end

Sinnoh_Rota218_EventScript_Item2::
	finditem ITEM_DUSK_STONE
	end

