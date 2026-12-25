Unova_Rota4_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Unova_Rota4_OnTransition
	.byte 0

Unova_Rota4_OnTransition::
	call Unova_Rota4_ShowCasteloAreia
	end

Unova_Rota4_EventScript_Sign1::
	msgbox Unova_Rota4_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Rota4_EventScript_Sign1_Text::
	.string "ROTA 4\p"
	.string "Tempestade de areia. Norte: NIMBASA$"

Unova_Rota4_EventScript_T1::
	trainerbattle_single TRAINER_UNOVA_ROTA4_T1, Unova_Rota4_EventScript_T1_Intro, Unova_Rota4_EventScript_T1_Lose
	msgbox Unova_Rota4_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota4_EventScript_T1_Intro::
	.string "Você tem cara de quem veio de longe!$"

Unova_Rota4_EventScript_T1_Lose::
	.string "De longe e muito forte!$"

Unova_Rota4_EventScript_T1_After::
	.string "Conta como é a comida de lá?$"

Unova_Rota4_EventScript_T2::
	trainerbattle_single TRAINER_UNOVA_ROTA4_T2, Unova_Rota4_EventScript_T2_Intro, Unova_Rota4_EventScript_T2_Lose
	msgbox Unova_Rota4_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota4_EventScript_T2_Intro::
	.string "Troquei figurinhas o dia todo. Hora da\n"
	.string "ação!$"

Unova_Rota4_EventScript_T2_Lose::
	.string "Troco esta derrota por uma figurinha?$"

Unova_Rota4_EventScript_T2_After::
	.string "Tenho três repetidas, quer?$"

Unova_Rota4_EventScript_T3::
	trainerbattle_single TRAINER_UNOVA_ROTA4_T3, Unova_Rota4_EventScript_T3_Intro, Unova_Rota4_EventScript_T3_Lose
	msgbox Unova_Rota4_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota4_EventScript_T3_Intro::
	.string "Fiz uma promessa: não perder hoje.$"

Unova_Rota4_EventScript_T3_Lose::
	.string "O dia ainda não acabou... acabou?$"

Unova_Rota4_EventScript_T3_After::
	.string "Prometo de novo amanhã.$"

Unova_Rota4_EventScript_LegendVolcarona::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 6, Unova_Rota4_EventScript_LegendVolcarona_Asleep
	setwildbattle SPECIES_VOLCARONA, 42
	waitse
	playmoncry SPECIES_VOLCARONA, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Unova_Rota4_EventScript_LegendVolcarona_Fainted
	setflag FLAG_UNOVA_HIDE_VOLCARONA
	release
	end

Unova_Rota4_EventScript_LegendVolcarona_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_UNOVA_HIDE_VOLCARONA
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Unova_Rota4_EventScript_LegendVolcarona_Asleep::
	msgbox Unova_Rota4_EventScript_LegendVolcarona_Text, MSGBOX_DEFAULT
	release
	end

Unova_Rota4_EventScript_LegendVolcarona_Text::
	.string "Das ruínas sai um calor de verão. Asas\n"
	.string "batem devagar no escuro.\p"
	.string "Talvez ele repare em você com 6\n"
	.string "INSÍGNIAS desta região.$"

Unova_Rota4_EventScript_Item1::
	finditem ITEM_SOFT_SAND
	end

Unova_Rota4_EventScript_Item2::
	finditem ITEM_FIRE_STONE
	end

Unova_Rota4_EventScript_Item3::
	finditem ITEM_STARDUST
	end

Unova_Rota4_ShowCasteloAreia::
	goto_if_set FLAG_UNOVA_TALE_CASTELOAREIA, Unova_Rota4_HideCasteloAreia
	goto_if_unset FLAG_UNOVA_TALE_TORREDRAGAO, Unova_Rota4_HideCasteloAreia
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 7, Unova_Rota4_HideCasteloAreia
	clearflag FLAG_TEMP_14
	return

Unova_Rota4_HideCasteloAreia::
	setflag FLAG_TEMP_14
	return

Unova_Rota4_EventScript_TaleCasteloAreia::
	lock
	faceplayer
	msgbox Unova_Rota4_EventScript_TaleCasteloAreia_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_UNOVA_TALE_CASTELO_AREIA, Unova_Rota4_EventScript_TaleCasteloAreia_F1
	trainerbattle_no_intro TRAINER_UNOVA_TALE_CASTELO_AREIA, Unova_Rota4_EventScript_TaleCasteloAreia_F1_Lose
Unova_Rota4_EventScript_TaleCasteloAreia_F1::
	msgbox Unova_Rota4_EventScript_TaleCasteloAreia_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_UNOVA_TALE_CASTELOAREIA
	fadescreen FADE_FROM_BLACK
	release
	end

Unova_Rota4_EventScript_TaleCasteloAreia_Text::
	.string "GHETSIS: O CASTELO ENTERRADO não\n"
	.string "guarda dragão nenhum. Nós já olhamos.\p"
	.string "O nosso REI tem o dele. E o seu, herói?\n"
	.string "Onde está?\p"
	.string "Desista. Entregue os seus POKéMON e\n"
	.string "descanse.$"

Unova_Rota4_EventScript_TaleCasteloAreia_F1_Lose::
	.string "PLASMA: Areia... na boca...$"

Unova_Rota4_EventScript_TaleCasteloAreia_After::
	.string "GHETSIS: Continue teimando. Fica mais\n"
	.string "bonito quando cai.$"

