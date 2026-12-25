Paldea_Oeste1_MapScripts::
	.byte 0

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
	setflag FLAG_PALDEA_HIDE_TING_LU
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EventScript_RemoveStaticMon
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

