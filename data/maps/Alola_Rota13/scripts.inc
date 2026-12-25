Alola_Rota13_MapScripts::
	.byte 0

Alola_Rota13_EventScript_Sign1::
	msgbox Alola_Rota13_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Rota13_EventScript_Sign1_Text::
	.string "ROTA 13\p"
	.string "Norte: PONI, a ilha quase vazia$"

Alola_Rota13_EventScript_T1::
	trainerbattle_single TRAINER_ALOLA_ROTA13_T1, Alola_Rota13_EventScript_T1_Intro, Alola_Rota13_EventScript_T1_Lose
	msgbox Alola_Rota13_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota13_EventScript_T1_Intro::
	.string "Ei! Olho no olho é desafio!$"

Alola_Rota13_EventScript_T1_Lose::
	.string "Vou andar olhando para o chão.$"

Alola_Rota13_EventScript_T1_After::
	.string "Achei uma moeda assim, uma vez.$"

Alola_Rota13_EventScript_T2::
	trainerbattle_single TRAINER_ALOLA_ROTA13_T2, Alola_Rota13_EventScript_T2_Intro, Alola_Rota13_EventScript_T2_Lose
	msgbox Alola_Rota13_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota13_EventScript_T2_Intro::
	.string "Um viajante! Traz notícias de outras\n"
	.string "terras?$"

Alola_Rota13_EventScript_T2_Lose::
	.string "A notícia é que eu perdi.$"

Alola_Rota13_EventScript_T2_After::
	.string "Dizem que os MERIDIANOS estão se\n"
	.string "mexendo.$"

Alola_Rota13_EventScript_T3::
	trainerbattle_single TRAINER_ALOLA_ROTA13_T3, Alola_Rota13_EventScript_T3_Intro, Alola_Rota13_EventScript_T3_Lose
	msgbox Alola_Rota13_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota13_EventScript_T3_Intro::
	.string "Quase cochilei. Que bom que você veio!$"

Alola_Rota13_EventScript_T3_Lose::
	.string "Agora sim, vou dormir.$"

Alola_Rota13_EventScript_T3_After::
	.string "Zzz... mais uma... zzz...$"

Alola_Rota13_EventScript_LegendTapu_Fini::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 8, Alola_Rota13_EventScript_LegendTapu_Fini_Asleep
	setwildbattle SPECIES_TAPU_FINI, 53
	waitse
	playmoncry SPECIES_TAPU_FINI, CRY_MODE_ENCOUNTER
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
	setflag FLAG_ALOLA_HIDE_TAPU_FINI
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EventScript_RemoveStaticMon
	release
	end

Alola_Rota13_EventScript_LegendTapu_Fini_Asleep::
	msgbox Alola_Rota13_EventScript_LegendTapu_Fini_Text, MSGBOX_DEFAULT
	release
	end

Alola_Rota13_EventScript_LegendTapu_Fini_Text::
	.string "A névoa cobre o mar e, dentro dela, a dor\n"
	.string "passa.\p"
	.string "Talvez ele repare em você com 8\n"
	.string "INSÍGNIAS desta região.$"

Alola_Rota13_EventScript_Item1::
	finditem ITEM_MYSTIC_WATER
	end

Alola_Rota13_EventScript_Item2::
	finditem ITEM_BIG_NUGGET
	end

