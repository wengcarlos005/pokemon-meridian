Alola_Rota1_MapScripts::
	.byte 0

Alola_Rota1_EventScript_Sign1::
	msgbox Alola_Rota1_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Rota1_EventScript_Sign1_Text::
	.string "ROTA 1\p"
	.string "Norte: HAU OLI. Beba água!$"

Alola_Rota1_EventScript_T1::
	trainerbattle_single TRAINER_ALOLA_ROTA1_T1, Alola_Rota1_EventScript_T1_Intro, Alola_Rota1_EventScript_T1_Lose
	msgbox Alola_Rota1_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota1_EventScript_T1_Intro::
	.string "O café acabou, a coragem não!$"

Alola_Rota1_EventScript_T1_Lose::
	.string "Agora acabaram os dois.$"

Alola_Rota1_EventScript_T1_After::
	.string "O próximo café é por sua conta.$"

Alola_Rota1_EventScript_T2::
	trainerbattle_single TRAINER_ALOLA_ROTA1_T2, Alola_Rota1_EventScript_T2_Intro, Alola_Rota1_EventScript_T2_Lose
	msgbox Alola_Rota1_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota1_EventScript_T2_Intro::
	.string "Um dia ainda vou para a LIGA!$"

Alola_Rota1_EventScript_T2_Lose::
	.string "Um dia. Hoje não.$"

Alola_Rota1_EventScript_T2_After::
	.string "Deixa um lugar para mim lá.$"

Alola_Rota1_EventScript_T3::
	trainerbattle_single TRAINER_ALOLA_ROTA1_T3, Alola_Rota1_EventScript_T3_Intro, Alola_Rota1_EventScript_T3_Lose
	msgbox Alola_Rota1_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota1_EventScript_T3_Intro::
	.string "Os meus pais não sabem que eu estou\n"
	.string "aqui.$"

Alola_Rota1_EventScript_T3_Lose::
	.string "Eles vão saber agora...$"

Alola_Rota1_EventScript_T3_After::
	.string "Não conta para eles, por favor!$"

Alola_Rota1_EventScript_LegendTapu_Koko::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 6, Alola_Rota1_EventScript_LegendTapu_Koko_Asleep
	setwildbattle SPECIES_TAPU_KOKO, 42
	waitse
	playmoncry SPECIES_TAPU_KOKO, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Alola_Rota1_EventScript_LegendTapu_Koko_Fainted
	setflag FLAG_ALOLA_HIDE_TAPU_KOKO
	release
	end

Alola_Rota1_EventScript_LegendTapu_Koko_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_ALOLA_HIDE_TAPU_KOKO
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Alola_Rota1_EventScript_LegendTapu_Koko_Asleep::
	msgbox Alola_Rota1_EventScript_LegendTapu_Koko_Text, MSGBOX_DEFAULT
	release
	end

Alola_Rota1_EventScript_LegendTapu_Koko_Text::
	.string "Um grito elétrico corta o céu. Algo\n"
	.string "desafia você, rindo.\p"
	.string "Talvez ele repare em você com 6\n"
	.string "INSÍGNIAS desta região.$"

Alola_Rota1_EventScript_Item1::
	finditem ITEM_POTION
	end

Alola_Rota1_EventScript_Item2::
	finditem ITEM_NEST_BALL
	end

