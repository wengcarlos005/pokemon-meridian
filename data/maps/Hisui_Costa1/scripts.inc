Hisui_Costa1_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Hisui_Costa1_OnTransition
	.byte 0

Hisui_Costa1_OnTransition::
	call Hisui_Costa1_ShowArcanine
	end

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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Hisui_Costa1_EventScript_LegendManaphy_Fainted
	setflag FLAG_HISUI_HIDE_MANAPHY
	release
	end

Hisui_Costa1_EventScript_LegendManaphy_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_HISUI_HIDE_MANAPHY
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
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

Hisui_Costa1_ShowArcanine::
	goto_if_set FLAG_HISUI_TALE_ARCANINE, Hisui_Costa1_HideArcanine
	goto_if_unset FLAG_HISUI_TALE_LILLIGANT, Hisui_Costa1_HideArcanine
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 5, Hisui_Costa1_HideArcanine
	clearflag FLAG_TEMP_14
	return

Hisui_Costa1_HideArcanine::
	setflag FLAG_TEMP_14
	return

Hisui_Costa1_EventScript_TaleArcanine::
	lock
	faceplayer
	msgbox Hisui_Costa1_EventScript_TaleArcanine_Text, MSGBOX_DEFAULT
	giveitem ITEM_FIRE_STONE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Hisui_Costa1_EventScript_TaleArcanine_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_HISUI_TALE_ARCANINE
	fadescreen FADE_FROM_BLACK
	release
	end

Hisui_Costa1_EventScript_TaleArcanine_Text::
	.string "PALINA: O pai dele morreu me salvando. E\n"
	.string "ele, tão pequeno, virou o NOBRE desta\l"
	.string "costa.\p"
	.string "Hoje o raio caiu nele. A ilha pega fogo.\n"
	.string "Ele não sabe usar essa força toda!\l"
	.string "Pare-o antes que ele se apague!$"

Hisui_Costa1_EventScript_TaleArcanine_After::
	.string "O fogo baixa. O ARCANINE encosta a\n"
	.string "testa na mão de PALINA.\p"
	.string "PALINA: Ele chora como o pai rugia. Vai\n"
	.string "ser um grande senhor.$"

