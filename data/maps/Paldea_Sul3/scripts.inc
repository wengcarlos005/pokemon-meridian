Paldea_Sul3_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Paldea_Sul3_OnTransition
	.byte 0

Paldea_Sul3_OnTransition::
	call Paldea_Sul3_ShowTitan1
	end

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

Paldea_Sul3_ShowTitan1::
	goto_if_set FLAG_PALDEA_TALE_TITAN1, Paldea_Sul3_HideTitan1
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 1, Paldea_Sul3_HideTitan1
	clearflag FLAG_TEMP_14
	return

Paldea_Sul3_HideTitan1::
	setflag FLAG_TEMP_14
	return

Paldea_Sul3_EventScript_TaleTitan1::
	lock
	faceplayer
	msgbox Paldea_Sul3_EventScript_TaleTitan1_Text, MSGBOX_DEFAULT
	giveitem ITEM_LEFTOVERS
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Paldea_Sul3_EventScript_TaleTitan1_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_PALDEA_TALE_TITAN1
	fadescreen FADE_FROM_BLACK
	release
	end

Paldea_Sul3_EventScript_TaleTitan1_Text::
	.string "ARVEN: Ei! Eu sou o ARVEN. Eu procuro as\n"
	.string "ERVAS MÍSTICAS para... para uma receita.\l"
	.string "Só cinco TITÃS sabem onde elas crescem.\p"
	.string "O TITÃ DO PENHASCO está logo ali!\n"
	.string "Cuidado com a pinça!$"

Paldea_Sul3_EventScript_TaleTitan1_After::
	.string "ARVEN: Erva doce! Um sanduíche saindo!\p"
	.string "...Não é para mim. É para o MABOSSTIFF.\n"
	.string "Ele se machucou por minha culpa e não\l"
	.string "abre os olhos.\p"
	.string "Ei... ele abriu! Ele abriu os olhos!$"

