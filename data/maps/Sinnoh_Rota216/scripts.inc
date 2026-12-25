Sinnoh_Rota216_MapScripts::
	.byte 0

Sinnoh_Rota216_EventScript_Sign1::
	msgbox Sinnoh_Rota216_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Rota216_EventScript_Sign1_Text::
	.string "ROTA 216\p"
	.string "Neve o ano inteiro. Norte: SNOWPOINT$"

Sinnoh_Rota216_EventScript_T1::
	trainerbattle_single TRAINER_SINNOH_ROTA216_T1, Sinnoh_Rota216_EventScript_T1_Intro, Sinnoh_Rota216_EventScript_T1_Lose
	msgbox Sinnoh_Rota216_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota216_EventScript_T1_Intro::
	.string "Meu amigo disse que eu não teria\n"
	.string "coragem!$"

Sinnoh_Rota216_EventScript_T1_Lose::
	.string "Coragem eu tive.$"

Sinnoh_Rota216_EventScript_T1_After::
	.string "Vou contar para ele que foi por pouco.$"

Sinnoh_Rota216_EventScript_T2::
	trainerbattle_single TRAINER_SINNOH_ROTA216_T2, Sinnoh_Rota216_EventScript_T2_Intro, Sinnoh_Rota216_EventScript_T2_Lose
	msgbox Sinnoh_Rota216_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota216_EventScript_T2_Intro::
	.string "Parou, olhou, batalhou! É a regra da\n"
	.string "estrada.$"

Sinnoh_Rota216_EventScript_T2_Lose::
	.string "A regra não falava em perder.$"

Sinnoh_Rota216_EventScript_T2_After::
	.string "Quem perde conta a história. Também é\n"
	.string "regra.$"

Sinnoh_Rota216_EventScript_T3::
	trainerbattle_single TRAINER_SINNOH_ROTA216_T3, Sinnoh_Rota216_EventScript_T3_Intro, Sinnoh_Rota216_EventScript_T3_Lose
	msgbox Sinnoh_Rota216_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota216_EventScript_T3_Intro::
	.string "A minha avó me ensinou esse golpe!$"

Sinnoh_Rota216_EventScript_T3_Lose::
	.string "Ela vai ficar sabendo disso.$"

Sinnoh_Rota216_EventScript_T3_After::
	.string "Ela pediu para você visitar um dia.$"

Sinnoh_Rota216_EventScript_LegendUxie::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 7, Sinnoh_Rota216_EventScript_LegendUxie_Asleep
	setwildbattle SPECIES_UXIE, 53
	waitse
	playmoncry SPECIES_UXIE, CRY_MODE_ENCOUNTER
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
	setflag FLAG_SINNOH_HIDE_UXIE
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EventScript_RemoveStaticMon
	release
	end

Sinnoh_Rota216_EventScript_LegendUxie_Asleep::
	msgbox Sinnoh_Rota216_EventScript_LegendUxie_Text, MSGBOX_DEFAULT
	release
	end

Sinnoh_Rota216_EventScript_LegendUxie_Text::
	.string "De olhos fechados, alguém o observa do\n"
	.string "fundo do lago gelado.\p"
	.string "Talvez ele repare em você com 7\n"
	.string "INSÍGNIAS desta região.$"

Sinnoh_Rota216_EventScript_Item1::
	finditem ITEM_ICICLE_PLATE
	end

Sinnoh_Rota216_EventScript_Item2::
	finditem ITEM_ICE_STONE
	end

Sinnoh_Rota216_EventScript_Item3::
	finditem ITEM_MAX_REVIVE
	end

