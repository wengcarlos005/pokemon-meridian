Paldea_Leste1_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Paldea_Leste1_OnTransition
	.byte 0

Paldea_Leste1_OnTransition::
	call Paldea_Leste1_ShowTitan2
	call Paldea_Leste1_ShowMela
	end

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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Paldea_Leste1_EventScript_LegendChien_Pao_Fainted
	setflag FLAG_PALDEA_HIDE_CHIEN_PAO
	release
	end

Paldea_Leste1_EventScript_LegendChien_Pao_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_PALDEA_HIDE_CHIEN_PAO
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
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

Paldea_Leste1_ShowTitan2::
	goto_if_set FLAG_PALDEA_TALE_TITAN2, Paldea_Leste1_HideTitan2
	goto_if_unset FLAG_PALDEA_TALE_TITAN1, Paldea_Leste1_HideTitan2
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 2, Paldea_Leste1_HideTitan2
	clearflag FLAG_TEMP_14
	return

Paldea_Leste1_HideTitan2::
	setflag FLAG_TEMP_14
	return

Paldea_Leste1_EventScript_TaleTitan2::
	lock
	faceplayer
	msgbox Paldea_Leste1_EventScript_TaleTitan2_Text, MSGBOX_DEFAULT
	giveitem ITEM_METAL_ALLOY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Paldea_Leste1_EventScript_TaleTitan2_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_PALDEA_TALE_TITAN2
	fadescreen FADE_FROM_BLACK
	release
	end

Paldea_Leste1_EventScript_TaleTitan2_Text::
	.string "ARVEN: O TITÃ DE FERRO come as minas\n"
	.string "daqui inteiras!\p"
	.string "A erva azeda fica no buraco dele. Você\n"
	.string "distrai, eu corro. Combinado?$"

Paldea_Leste1_EventScript_TaleTitan2_After::
	.string "ARVEN: O MABOSSTIFF ficou de pé!\n"
	.string "Sozinho!\p"
	.string "A minha mãe... digo, a professora, vive na\n"
	.string "ÁREA ZERO. Ela não me liga há anos. Quem\l"
	.string "precisa dela, né?$"

Paldea_Leste1_ShowMela::
	goto_if_set FLAG_PALDEA_TALE_MELA, Paldea_Leste1_HideMela
	goto_if_unset FLAG_PALDEA_TALE_GIACOMO, Paldea_Leste1_HideMela
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 3, Paldea_Leste1_HideMela
	clearflag FLAG_TEMP_15
	return

Paldea_Leste1_HideMela::
	setflag FLAG_TEMP_15
	return

Paldea_Leste1_EventScript_TaleMela::
	lock
	faceplayer
	msgbox Paldea_Leste1_EventScript_TaleMela_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_PALDEA_TALE_MELA, Paldea_Leste1_EventScript_TaleMela_F1
	trainerbattle_no_intro TRAINER_PALDEA_TALE_MELA, Paldea_Leste1_EventScript_TaleMela_F1_Lose
Paldea_Leste1_EventScript_TaleMela_F1::
	giveitem ITEM_FLAME_PLATE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Paldea_Leste1_EventScript_TaleMela_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_PALDEA_TALE_MELA
	fadescreen FADE_FROM_BLACK
	release
	end

Paldea_Leste1_EventScript_TaleMela_Text::
	.string "MELA: SCHEDAR, a turma do FOGO! Eu sou a\n"
	.string "MELA e hoje estou com calor.\p"
	.string "Ninguém pisa no nosso acampamento sem\n"
	.string "se queimar!$"

Paldea_Leste1_EventScript_TaleMela_F1_Lose::
	.string "MELA: Apagou...$"

Paldea_Leste1_EventScript_TaleMela_After::
	.string "MELA: As minhas botas... Tá. Eu saio.\p"
	.string "A nossa CHEFONA sumiu um dia e mandou a\n"
	.string "gente se separar. A gente ficou,\l"
	.string "guardando o lugar dela.$"

