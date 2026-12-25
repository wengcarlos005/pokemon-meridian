Paldea_Oeste1_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Paldea_Oeste1_OnTransition
	.byte 0

Paldea_Oeste1_OnTransition::
	call Paldea_Oeste1_ShowTitan3
	end

Paldea_Oeste1_EventScript_Sign1::
	msgbox Paldea_Oeste1_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Paldea_Oeste1_EventScript_Sign1_Text::
	.string "DESERTO ASSADO\p"
	.string "Norte: CASCARRAFA. Leve dois cantis.$"

Paldea_Oeste1_EventScript_T1::
	trainerbattle_single TRAINER_PALDEA_OESTE1_T1, Paldea_Oeste1_EventScript_T1_Intro, Paldea_Oeste1_EventScript_T1_Lose
	msgbox Paldea_Oeste1_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Paldea_Oeste1_EventScript_T1_Intro::
	.string "Vi você andando e pensei: é agora!$"

Paldea_Oeste1_EventScript_T1_Lose::
	.string "Pensei errado.$"

Paldea_Oeste1_EventScript_T1_After::
	.string "Eu penso rápido demais.$"

Paldea_Oeste1_EventScript_T2::
	trainerbattle_single TRAINER_PALDEA_OESTE1_T2, Paldea_Oeste1_EventScript_T2_Intro, Paldea_Oeste1_EventScript_T2_Lose
	msgbox Paldea_Oeste1_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Paldea_Oeste1_EventScript_T2_Intro::
	.string "Quero um retrato da minha vitória!$"

Paldea_Oeste1_EventScript_T2_Lose::
	.string "Pode apagar essa foto.$"

Paldea_Oeste1_EventScript_T2_After::
	.string "Fica a foto da amizade, então.$"

Paldea_Oeste1_EventScript_T3::
	trainerbattle_single TRAINER_PALDEA_OESTE1_T3, Paldea_Oeste1_EventScript_T3_Intro, Paldea_Oeste1_EventScript_T3_Lose
	msgbox Paldea_Oeste1_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Paldea_Oeste1_EventScript_T3_Intro::
	.string "Esse caminho leva longe. Você aguenta?$"

Paldea_Oeste1_EventScript_T3_Lose::
	.string "Aguenta e sobra.$"

Paldea_Oeste1_EventScript_T3_After::
	.string "Bebe água e não corre na descida.$"

Paldea_Oeste1_EventScript_LegendTing_Lu::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 8, Paldea_Oeste1_EventScript_LegendTing_Lu_Asleep
	setwildbattle SPECIES_TING_LU, 55
	waitse
	playmoncry SPECIES_TING_LU, CRY_MODE_ENCOUNTER
	message Text_Gyaoo
	waitmessage
	waitmoncry
	delay 10
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	waitbuttonpress
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Regions_EventScript_Release
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Regions_EventScript_Release
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Paldea_Oeste1_EventScript_LegendTing_Lu_Fainted
	setflag FLAG_PALDEA_HIDE_TING_LU
	release
	end

Paldea_Oeste1_EventScript_LegendTing_Lu_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_PALDEA_HIDE_TING_LU
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Paldea_Oeste1_EventScript_LegendTing_Lu_Asleep::
	msgbox Paldea_Oeste1_EventScript_LegendTing_Lu_Text, MSGBOX_DEFAULT
	release
	end

Paldea_Oeste1_EventScript_LegendTing_Lu_Text::
	.string "O chão treme. Uma tigela enorme, cheia\n"
	.string "de medo antigo, espera embaixo.\p"
	.string "Talvez ele repare em você com 8\n"
	.string "INSÍGNIAS desta região.$"

Paldea_Oeste1_EventScript_Item1::
	finditem ITEM_SOFT_SAND
	end

Paldea_Oeste1_EventScript_Item2::
	finditem ITEM_HEAT_ROCK
	end

Paldea_Oeste1_ShowTitan3::
	goto_if_set FLAG_PALDEA_TALE_TITAN3, Paldea_Oeste1_HideTitan3
	goto_if_unset FLAG_PALDEA_TALE_TITAN2, Paldea_Oeste1_HideTitan3
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 3, Paldea_Oeste1_HideTitan3
	clearflag FLAG_TEMP_14
	return

Paldea_Oeste1_HideTitan3::
	setflag FLAG_TEMP_14
	return

Paldea_Oeste1_EventScript_TaleTitan3::
	lock
	faceplayer
	msgbox Paldea_Oeste1_EventScript_TaleTitan3_Text, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY, 2
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Paldea_Oeste1_EventScript_TaleTitan3_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_PALDEA_TALE_TITAN3
	fadescreen FADE_FROM_BLACK
	release
	end

Paldea_Oeste1_EventScript_TaleTitan3_Text::
	.string "ARVEN: Pedras caindo do céu? Não é o\n"
	.string "céu. É o TITÃ DOS ARES!\p"
	.string "Ele joga pedras em quem sobe. Vai na\n"
	.string "frente que eu levo o pão!$"

Paldea_Oeste1_EventScript_TaleTitan3_After::
	.string "ARVEN: Ele latiu! Rouco, mas latiu!\p"
	.string "Faltam duas ervas. Eu nunca contei isso\n"
	.string "para ninguém, sabia? Só para você.$"

