Alola_Rota5_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Alola_Rota5_OnTransition
	.byte 0

Alola_Rota5_OnTransition::
	call Alola_Rota5_ShowKiawe
	end

Alola_Rota5_EventScript_Sign1::
	msgbox Alola_Rota5_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Rota5_EventScript_Sign1_Text::
	.string "ROTA 5\p"
	.string "Norte: rancho PANIOLA$"

Alola_Rota5_EventScript_T1::
	trainerbattle_single TRAINER_ALOLA_ROTA5_T1, Alola_Rota5_EventScript_T1_Intro, Alola_Rota5_EventScript_T1_Lose
	msgbox Alola_Rota5_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota5_EventScript_T1_Intro::
	.string "Eu sigo os treinadores fortes por aí.$"

Alola_Rota5_EventScript_T1_Lose::
	.string "Achei quem eu procurava!$"

Alola_Rota5_EventScript_T1_After::
	.string "Vou seguir você de longe. Bem de longe.$"

Alola_Rota5_EventScript_T2::
	trainerbattle_single TRAINER_ALOLA_ROTA5_T2, Alola_Rota5_EventScript_T2_Intro, Alola_Rota5_EventScript_T2_Lose
	msgbox Alola_Rota5_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota5_EventScript_T2_Intro::
	.string "Troquei figurinhas o dia todo. Hora da\n"
	.string "ação!$"

Alola_Rota5_EventScript_T2_Lose::
	.string "Troco esta derrota por uma figurinha?$"

Alola_Rota5_EventScript_T2_After::
	.string "Tenho três repetidas, quer?$"

Alola_Rota5_EventScript_T3::
	trainerbattle_single TRAINER_ALOLA_ROTA5_T3, Alola_Rota5_EventScript_T3_Intro, Alola_Rota5_EventScript_T3_Lose
	msgbox Alola_Rota5_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota5_EventScript_T3_Intro::
	.string "O meu parceiro veio de muito longe,\n"
	.string "sabia?$"

Alola_Rota5_EventScript_T3_Lose::
	.string "Ele estranhou o clima.$"

Alola_Rota5_EventScript_T3_After::
	.string "Um dia volto com ele para a terra dele.$"

Alola_Rota5_EventScript_Item1::
	finditem ITEM_MIRACLE_SEED
	end

Alola_Rota5_EventScript_Item2::
	finditem ITEM_LEAF_STONE
	end

Alola_Rota5_ShowKiawe::
	goto_if_set FLAG_ALOLA_TALE_KIAWE, Alola_Rota5_HideKiawe
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 2, Alola_Rota5_HideKiawe
	clearflag FLAG_TEMP_14
	return

Alola_Rota5_HideKiawe::
	setflag FLAG_TEMP_14
	return

Alola_Rota5_EventScript_TaleKiawe::
	lock
	faceplayer
	msgbox Alola_Rota5_EventScript_TaleKiawe_Text, MSGBOX_DEFAULT
	giveitem ITEM_FIRIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Alola_Rota5_EventScript_TaleKiawe_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_ALOLA_TALE_KIAWE
	fadescreen FADE_FROM_BLACK
	release
	end

Alola_Rota5_EventScript_TaleKiawe_Text::
	.string "KIAWE: A minha prova é a dança do\n"
	.string "VULCÃO WELA! Olhe bem os dançarinos e\l"
	.string "diga o que mudou!\p"
	.string "Mudou que o do meio é um POKéMON\n"
	.string "DOMINANTE. E ele está ofendido. Aí vem\l"
	.string "ele!$"

Alola_Rota5_EventScript_TaleKiawe_After::
	.string "KIAWE: Que fogo! Que ritmo! A dança\n"
	.string "aceitou você. Leve o cristal!$"

