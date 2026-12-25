Paldea_Leste1_MapScripts::
	.byte 0

Paldea_Leste1_EventScript_Sign1::
	msgbox Paldea_Leste1_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Paldea_Leste1_EventScript_Sign1_Text::
	.string "BAÍA LESTE\p"
	.string "Norte: LEVINCIA$"

Paldea_Leste1_EventScript_T1::
	trainerbattle_single TRAINER_PALDEA_LESTE1_T1, Paldea_Leste1_EventScript_T1_Intro, Paldea_Leste1_EventScript_T1_Lose
	msgbox Paldea_Leste1_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Paldea_Leste1_EventScript_T1_Intro::
	.string "Não me subestime, eu li o manual inteiro!$"

Paldea_Leste1_EventScript_T1_Lose::
	.string "O manual não tinha você.$"

Paldea_Leste1_EventScript_T1_After::
	.string "Vou escrever um capítulo novo.$"

Paldea_Leste1_EventScript_T2::
	trainerbattle_single TRAINER_PALDEA_LESTE1_T2, Paldea_Leste1_EventScript_T2_Intro, Paldea_Leste1_EventScript_T2_Lose
	msgbox Paldea_Leste1_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Paldea_Leste1_EventScript_T2_Intro::
	.string "Você tem cara de quem veio de longe!$"

Paldea_Leste1_EventScript_T2_Lose::
	.string "De longe e muito forte!$"

Paldea_Leste1_EventScript_T2_After::
	.string "Conta como é a comida de lá?$"

Paldea_Leste1_EventScript_T3::
	trainerbattle_single TRAINER_PALDEA_LESTE1_T3, Paldea_Leste1_EventScript_T3_Intro, Paldea_Leste1_EventScript_T3_Lose
	msgbox Paldea_Leste1_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Paldea_Leste1_EventScript_T3_Intro::
	.string "O silêncio daqui é bom para pensar... e\n"
	.string "lutar!$"

Paldea_Leste1_EventScript_T3_Lose::
	.string "Pensei pouco, lutei menos.$"

Paldea_Leste1_EventScript_T3_After::
	.string "Escute. Nem uma folha.$"

Paldea_Leste1_EventScript_LegendChien_Pao::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 8, Paldea_Leste1_EventScript_LegendChien_Pao_Asleep
	setwildbattle SPECIES_CHIEN_PAO, 55
	waitse
	playmoncry SPECIES_CHIEN_PAO, CRY_MODE_ENCOUNTER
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
	setflag FLAG_PALDEA_HIDE_CHIEN_PAO
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EventScript_RemoveStaticMon
	release
	end

Paldea_Leste1_EventScript_LegendChien_Pao_Asleep::
	msgbox Paldea_Leste1_EventScript_LegendChien_Pao_Text, MSGBOX_DEFAULT
	release
	end

Paldea_Leste1_EventScript_LegendChien_Pao_Text::
	.string "Uma estaca dourada no chão. Do outro\n"
	.string "lado, neve onde não devia nevar.\p"
	.string "Talvez ele repare em você com 8\n"
	.string "INSÍGNIAS desta região.$"

Paldea_Leste1_EventScript_Item1::
	finditem ITEM_MAGNET
	end

Paldea_Leste1_EventScript_Item2::
	finditem ITEM_BIG_PEARL
	end

