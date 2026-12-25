Alola_Rota2_MapScripts::
	.byte 0

Alola_Rota2_EventScript_Sign1::
	msgbox Alola_Rota2_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Rota2_EventScript_Sign1_Text::
	.string "PASSARELA DO MAR\p"
	.string "Leste: ilha de AKALA$"

Alola_Rota2_EventScript_Rival::
	lock
	faceplayer
	msgbox Alola_Rota2_EventScript_Rival_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_ALOLA_RIVAL_1, Alola_Rota2_EventScript_Rival_Lose
	msgbox Alola_Rota2_EventScript_Rival_After, MSGBOX_DEFAULT
	giveitem ITEM_SHELL_BELL
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_ALOLA_RIVAL_1
	fadescreen FADE_FROM_BLACK
	release
	end

Alola_Rota2_EventScript_Rival_Intro::
	.string "HAU: ALOLA! Eu sou o HAU! O meu avô é o\n"
	.string "KAHUNA.\p"
	.string "Vamos lutar? E depois MALASADAS? Ou\n"
	.string "antes? Antes também dá!$"

Alola_Rota2_EventScript_Rival_Lose::
	.string "HAU: Uaaau! Que forte!$"

Alola_Rota2_EventScript_Rival_After::
	.string "HAU: Perder com fome é pior. Toma, eu\n"
	.string "achei!$"

Alola_Rota2_EventScript_T1::
	trainerbattle_single TRAINER_ALOLA_ROTA2_T1, Alola_Rota2_EventScript_T1_Intro, Alola_Rota2_EventScript_T1_Lose
	msgbox Alola_Rota2_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota2_EventScript_T1_Intro::
	.string "Aposto que o seu POKéMON é bonito.\n"
	.string "Mostra!$"

Alola_Rota2_EventScript_T1_Lose::
	.string "É bonito e bate forte!$"

Alola_Rota2_EventScript_T1_After::
	.string "Posso só fazer um carinho nele?$"

Alola_Rota2_EventScript_T2::
	trainerbattle_single TRAINER_ALOLA_ROTA2_T2, Alola_Rota2_EventScript_T2_Intro, Alola_Rota2_EventScript_T2_Lose
	msgbox Alola_Rota2_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota2_EventScript_T2_Intro::
	.string "Não me subestime, eu li o manual inteiro!$"

Alola_Rota2_EventScript_T2_Lose::
	.string "O manual não tinha você.$"

Alola_Rota2_EventScript_T2_After::
	.string "Vou escrever um capítulo novo.$"

Alola_Rota2_EventScript_T3::
	trainerbattle_single TRAINER_ALOLA_ROTA2_T3, Alola_Rota2_EventScript_T3_Intro, Alola_Rota2_EventScript_T3_Lose
	msgbox Alola_Rota2_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota2_EventScript_T3_Intro::
	.string "Faz dias que eu não vejo ninguém.$"

Alola_Rota2_EventScript_T3_Lose::
	.string "Que bom ver alguém. Mesmo assim.$"

Alola_Rota2_EventScript_T3_After::
	.string "Fica mais um pouquinho?$"

Alola_Rota2_EventScript_Item1::
	finditem ITEM_SILK_SCARF
	end

Alola_Rota2_EventScript_Item2::
	finditem ITEM_DIVE_BALL
	end

