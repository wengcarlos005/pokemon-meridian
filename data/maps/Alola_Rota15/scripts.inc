Alola_Rota15_MapScripts::
	.byte 0

Alola_Rota15_EventScript_Sign1::
	msgbox Alola_Rota15_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Rota15_EventScript_Sign1_Text::
	.string "SUBIDA DO LANAKILA\p"
	.string "Norte: a LIGA que o KUKUI construiu$"

Alola_Rota15_EventScript_Rival::
	lock
	faceplayer
	msgbox Alola_Rota15_EventScript_Rival_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_ALOLA_RIVAL_3, Alola_Rota15_EventScript_Rival_Lose
	msgbox Alola_Rota15_EventScript_Rival_After, MSGBOX_DEFAULT
	giveitem ITEM_MAX_REVIVE
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_ALOLA_RIVAL_3
	fadescreen FADE_FROM_BLACK
	release
	end

Alola_Rota15_EventScript_Rival_Intro::
	.string "HAU: O meu avô me ligou. Ele disse: não\n"
	.string "olhe para mim, olhe para a frente.\p"
	.string "Você está bem na minha frente. ALOLA!$"

Alola_Rota15_EventScript_Rival_Lose::
	.string "HAU: Eu dei tudo! TUDO!$"

Alola_Rota15_EventScript_Rival_After::
	.string "HAU: Agora sim. MALASADAS lá em cima, por\n"
	.string "sua conta!$"

Alola_Rota15_EventScript_T1::
	trainerbattle_single TRAINER_ALOLA_ROTA15_T1, Alola_Rota15_EventScript_T1_Intro, Alola_Rota15_EventScript_T1_Lose
	msgbox Alola_Rota15_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota15_EventScript_T1_Intro::
	.string "Isso no seu cinto é uma POKé BALL ou\n"
	.string "está feliz em me ver?$"

Alola_Rota15_EventScript_T1_Lose::
	.string "Era uma POKé BALL. Seis.$"

Alola_Rota15_EventScript_T1_After::
	.string "Eu devia contar antes de falar.$"

Alola_Rota15_EventScript_T2::
	trainerbattle_single TRAINER_ALOLA_ROTA15_T2, Alola_Rota15_EventScript_T2_Intro, Alola_Rota15_EventScript_T2_Lose
	msgbox Alola_Rota15_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota15_EventScript_T2_Intro::
	.string "Fiz uma promessa: não perder hoje.$"

Alola_Rota15_EventScript_T2_Lose::
	.string "O dia ainda não acabou... acabou?$"

Alola_Rota15_EventScript_T2_After::
	.string "Prometo de novo amanhã.$"

Alola_Rota15_EventScript_T3::
	trainerbattle_single TRAINER_ALOLA_ROTA15_T3, Alola_Rota15_EventScript_T3_Intro, Alola_Rota15_EventScript_T3_Lose
	msgbox Alola_Rota15_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota15_EventScript_T3_Intro::
	.string "Estou a três vitórias do meu recorde!$"

Alola_Rota15_EventScript_T3_Lose::
	.string "Continuo a três vitórias...$"

Alola_Rota15_EventScript_T3_After::
	.string "O meu recorde é três. Não ria.$"

Alola_Rota15_EventScript_Item1::
	finditem ITEM_NEVERMELTICE
	end

Alola_Rota15_EventScript_Item2::
	finditem ITEM_PP_MAX
	end

