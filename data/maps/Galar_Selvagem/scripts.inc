Galar_Selvagem_MapScripts::
	.byte 0

Galar_Selvagem_EventScript_Sign1::
	msgbox Galar_Selvagem_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Selvagem_EventScript_Sign1_Text::
	.string "ÁREA SELVAGEM\p"
	.string "O tempo muda sem avisar.$"

Galar_Selvagem_EventScript_T1::
	trainerbattle_single TRAINER_GALAR_SELVAGEM_T1, Galar_Selvagem_EventScript_T1_Intro, Galar_Selvagem_EventScript_T1_Lose
	msgbox Galar_Selvagem_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Galar_Selvagem_EventScript_T1_Intro::
	.string "O meu time é pequeno, mas é família.$"

Galar_Selvagem_EventScript_T1_Lose::
	.string "A família precisa de descanso.$"

Galar_Selvagem_EventScript_T1_After::
	.string "Ninguém fica para trás. Nunca.$"

Galar_Selvagem_EventScript_T2::
	trainerbattle_single TRAINER_GALAR_SELVAGEM_T2, Galar_Selvagem_EventScript_T2_Intro, Galar_Selvagem_EventScript_T2_Lose
	msgbox Galar_Selvagem_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Galar_Selvagem_EventScript_T2_Intro::
	.string "A minha avó me ensinou esse golpe!$"

Galar_Selvagem_EventScript_T2_Lose::
	.string "Ela vai ficar sabendo disso.$"

Galar_Selvagem_EventScript_T2_After::
	.string "Ela pediu para você visitar um dia.$"

Galar_Selvagem_EventScript_T3::
	trainerbattle_single TRAINER_GALAR_SELVAGEM_T3, Galar_Selvagem_EventScript_T3_Intro, Galar_Selvagem_EventScript_T3_Lose
	msgbox Galar_Selvagem_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Galar_Selvagem_EventScript_T3_Intro::
	.string "Já fui mais jovem, mas nunca fui mais\n"
	.string "forte!$"

Galar_Selvagem_EventScript_T3_Lose::
	.string "Fui mais forte, sim. Ontem.$"

Galar_Selvagem_EventScript_T3_After::
	.string "A estrada ensina quem anda nela.$"

Galar_Selvagem_EventScript_LegendZarude::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 7, Galar_Selvagem_EventScript_LegendZarude_Asleep
	setwildbattle SPECIES_ZARUDE, 52
	waitse
	playmoncry SPECIES_ZARUDE, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Galar_Selvagem_EventScript_LegendZarude_Fainted
	setflag FLAG_GALAR_HIDE_ZARUDE
	release
	end

Galar_Selvagem_EventScript_LegendZarude_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_GALAR_HIDE_ZARUDE
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Galar_Selvagem_EventScript_LegendZarude_Asleep::
	msgbox Galar_Selvagem_EventScript_LegendZarude_Text, MSGBOX_DEFAULT
	release
	end

Galar_Selvagem_EventScript_LegendZarude_Text::
	.string "Cipós balançam sem vento. Algo imita o\n"
	.string "seu assobio.\p"
	.string "Talvez ele repare em você com 7\n"
	.string "INSÍGNIAS desta região.$"

Galar_Selvagem_EventScript_Item1::
	finditem ITEM_MAX_REVIVE
	end

Galar_Selvagem_EventScript_Item2::
	finditem ITEM_STAR_PIECE
	end

Galar_Selvagem_EventScript_Item3::
	finditem ITEM_DYNAMAX_CANDY
	end

Galar_Selvagem_EventScript_TaleAvesCoroa::
	lock
	goto_if_unset FLAG_SYS_GAME_CLEAR, Galar_Selvagem_EventScript_TaleAvesCoroa_Asleep
	goto_if_unset FLAG_GALAR_RIFT_ARTICUNO_GALAR, Galar_Selvagem_EventScript_TaleAvesCoroa_0
	goto_if_unset FLAG_GALAR_RIFT_ZAPDOS_GALAR, Galar_Selvagem_EventScript_TaleAvesCoroa_1
	goto_if_unset FLAG_GALAR_RIFT_MOLTRES_GALAR, Galar_Selvagem_EventScript_TaleAvesCoroa_2
	msgbox Galar_Selvagem_EventScript_TaleAvesCoroa_Empty, MSGBOX_DEFAULT
	release
	end

Galar_Selvagem_EventScript_TaleAvesCoroa_Asleep::
	msgbox Galar_Selvagem_EventScript_TaleAvesCoroa_Hint, MSGBOX_DEFAULT
	release
	end

Galar_Selvagem_EventScript_TaleAvesCoroa_0::
	bufferspeciesname STR_VAR_1, SPECIES_ARTICUNO_GALAR
	msgbox Galar_Selvagem_EventScript_TaleAvesCoroa_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_ARTICUNO_GALAR, 68
	playmoncry SPECIES_ARTICUNO_GALAR, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_GALAR_RIFT_ARTICUNO_GALAR
	release
	end

Galar_Selvagem_EventScript_TaleAvesCoroa_1::
	bufferspeciesname STR_VAR_1, SPECIES_ZAPDOS_GALAR
	msgbox Galar_Selvagem_EventScript_TaleAvesCoroa_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_ZAPDOS_GALAR, 68
	playmoncry SPECIES_ZAPDOS_GALAR, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_GALAR_RIFT_ZAPDOS_GALAR
	release
	end

Galar_Selvagem_EventScript_TaleAvesCoroa_2::
	bufferspeciesname STR_VAR_1, SPECIES_MOLTRES_GALAR
	msgbox Galar_Selvagem_EventScript_TaleAvesCoroa_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_MOLTRES_GALAR, 68
	playmoncry SPECIES_MOLTRES_GALAR, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_GALAR_RIFT_MOLTRES_GALAR
	setflag FLAG_GALAR_TALE_AVESCOROA
	release
	end

Galar_Selvagem_EventScript_TaleAvesCoroa_Text::
	.string "Uma ave enorme bate as asas sobre a\n"
	.string "árvore dos frutos. É o {STR_VAR_1} de\l"
	.string "GALAR! Quer enfrentar?$"

Galar_Selvagem_EventScript_TaleAvesCoroa_Hint::
	.string "Uma árvore cheia de frutos dourados. As\n"
	.string "bicadas nela são GIGANTES.$"

Galar_Selvagem_EventScript_TaleAvesCoroa_Empty::
	.string "A árvore voltou a ser dos SKWOVET.$"

