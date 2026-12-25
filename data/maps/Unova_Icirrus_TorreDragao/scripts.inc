Unova_Icirrus_TorreDragao_MapScripts::
	.byte 0

Unova_Icirrus_TorreDragao_EventScript_G1::
	trainerbattle_single TRAINER_UNOVA_TORRE_DRAGAO_G1, Unova_Icirrus_TorreDragao_EventScript_G1_Intro, Unova_Icirrus_TorreDragao_EventScript_G1_Lose
	msgbox Unova_Icirrus_TorreDragao_EventScript_G1_After, MSGBOX_AUTOCLOSE
	end

Unova_Icirrus_TorreDragao_EventScript_G1_Intro::
	.string "PLASMA: O REI está no topo! Ninguém o\n"
	.string "incomoda!$"

Unova_Icirrus_TorreDragao_EventScript_G1_Lose::
	.string "PLASMA: O topo é seu.$"

Unova_Icirrus_TorreDragao_EventScript_G1_After::
	.string "PLASMA: Eu ouvi o rugido. Eu tremi\n"
	.string "inteiro.$"

Unova_Icirrus_TorreDragao_EventScript_G2::
	trainerbattle_single TRAINER_UNOVA_TORRE_DRAGAO_G2, Unova_Icirrus_TorreDragao_EventScript_G2_Intro, Unova_Icirrus_TorreDragao_EventScript_G2_Lose
	msgbox Unova_Icirrus_TorreDragao_EventScript_G2_After, MSGBOX_AUTOCLOSE
	end

Unova_Icirrus_TorreDragao_EventScript_G2_Intro::
	.string "PLASMA: Hoje a lenda acorda!$"

Unova_Icirrus_TorreDragao_EventScript_G2_Lose::
	.string "PLASMA: E eu dormi no ponto.$"

Unova_Icirrus_TorreDragao_EventScript_G2_After::
	.string "PLASMA: Ele chora quando ninguém vê,\n"
	.string "sabia? O nosso rei.$"

Unova_Icirrus_TorreDragao_EventScript_LegendZekrom::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, Unova_Icirrus_TorreDragao_EventScript_LegendZekrom_Asleep
	setwildbattle SPECIES_ZEKROM, 58
	waitse
	playmoncry SPECIES_ZEKROM, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Unova_Icirrus_TorreDragao_EventScript_LegendZekrom_Fainted
	setflag FLAG_UNOVA_HIDE_ZEKROM
	release
	end

Unova_Icirrus_TorreDragao_EventScript_LegendZekrom_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_UNOVA_HIDE_ZEKROM
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Unova_Icirrus_TorreDragao_EventScript_LegendZekrom_Asleep::
	msgbox Unova_Icirrus_TorreDragao_EventScript_LegendZekrom_Text, MSGBOX_DEFAULT
	release
	end

Unova_Icirrus_TorreDragao_EventScript_LegendZekrom_Text::
	.string "Uma pedra negra, cheia de raios. Ela\n"
	.string "espera quem já provou a VERDADE.\p"
	.string "Talvez ele desperte para quem for\n"
	.string "CAMPEÃO daqui.$"

