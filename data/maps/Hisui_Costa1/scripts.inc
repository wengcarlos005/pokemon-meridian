Hisui_Costa1_MapScripts::
	.byte 0

Hisui_Costa1_EventScript_Sign1::
	msgbox Hisui_Costa1_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Hisui_Costa1_EventScript_Sign1_Text::
	.string "COSTA COBALTO\p"
	.string "A ilha de fogo fuma ao longe.$"

Hisui_Costa1_EventScript_T1::
	trainerbattle_single TRAINER_HISUI_COSTA1_T1, Hisui_Costa1_EventScript_T1_Intro, Hisui_Costa1_EventScript_T1_Lose
	msgbox Hisui_Costa1_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Hisui_Costa1_EventScript_T1_Intro::
	.string "Troquei figurinhas o dia todo. Hora da\n"
	.string "ação!$"

Hisui_Costa1_EventScript_T1_Lose::
	.string "Troco esta derrota por uma figurinha?$"

Hisui_Costa1_EventScript_T1_After::
	.string "Tenho três repetidas, quer?$"

Hisui_Costa1_EventScript_T2::
	trainerbattle_single TRAINER_HISUI_COSTA1_T2, Hisui_Costa1_EventScript_T2_Intro, Hisui_Costa1_EventScript_T2_Lose
	msgbox Hisui_Costa1_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Hisui_Costa1_EventScript_T2_Intro::
	.string "Achei uma pedra que parece um POKéMON.\n"
	.string "Olha!$"

Hisui_Costa1_EventScript_T2_Lose::
	.string "Era só uma pedra.$"

Hisui_Costa1_EventScript_T2_After::
	.string "Ela até tem olhinhos. Eu juro!$"

Hisui_Costa1_EventScript_T3::
	trainerbattle_single TRAINER_HISUI_COSTA1_T3, Hisui_Costa1_EventScript_T3_Intro, Hisui_Costa1_EventScript_T3_Lose
	msgbox Hisui_Costa1_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Hisui_Costa1_EventScript_T3_Intro::
	.string "Cuidado, eu fico bravo quando perco!$"

Hisui_Costa1_EventScript_T3_Lose::
	.string "Hum. Nem fiquei tão bravo.$"

Hisui_Costa1_EventScript_T3_After::
	.string "Acho que estou crescendo.$"

Hisui_Costa1_EventScript_LegendManaphy::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 6, Hisui_Costa1_EventScript_LegendManaphy_Asleep
	setwildbattle SPECIES_MANAPHY, 44
	waitse
	playmoncry SPECIES_MANAPHY, CRY_MODE_ENCOUNTER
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
	setflag FLAG_HISUI_HIDE_MANAPHY
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EventScript_RemoveStaticMon
	release
	end

Hisui_Costa1_EventScript_LegendManaphy_Asleep::
	msgbox Hisui_Costa1_EventScript_LegendManaphy_Text, MSGBOX_DEFAULT
	release
	end

Hisui_Costa1_EventScript_LegendManaphy_Text::
	.string "Uma luzinha azul canta debaixo da água,\n"
	.string "só para você.\p"
	.string "Talvez ele repare em você com 6\n"
	.string "INSÍGNIAS desta região.$"

Hisui_Costa1_EventScript_Item1::
	finditem ITEM_FIRE_STONE
	end

Hisui_Costa1_EventScript_Item2::
	finditem ITEM_BIG_PEARL
	end

