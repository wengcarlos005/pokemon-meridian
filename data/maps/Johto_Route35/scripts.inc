Johto_Route35_MapScripts::
	.byte 0

Johto_Route35_EventScript_Sign1::
	msgbox Johto_Route35_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Johto_Route35_EventScript_Sign1_Text::
	.string "ILEX FOREST\n"
	.string "The trees here are older than JOHTO.$"

Johto_Route35_EventScript_Route35_1::
	trainerbattle_single TRAINER_JOHTO_ROUTE35_1, Johto_Route35_EventScript_Route35_1_Intro, Johto_Route35_EventScript_Route35_1_Lose
	msgbox Johto_Route35_EventScript_Route35_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Route35_EventScript_Route35_1_Intro::
	.string "The shrine? I never found it twice.$"

Johto_Route35_EventScript_Route35_1_Lose::
	.string "You're the real thing!$"

Johto_Route35_EventScript_Route35_1_After::
	.string "The road ahead is yours.$"

Johto_Route35_EventScript_Route35_2::
	trainerbattle_single TRAINER_JOHTO_ROUTE35_2, Johto_Route35_EventScript_Route35_2_Intro, Johto_Route35_EventScript_Route35_2_Lose
	msgbox Johto_Route35_EventScript_Route35_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Route35_EventScript_Route35_2_Intro::
	.string "Shh! They're listening!$"

Johto_Route35_EventScript_Route35_2_Lose::
	.string "You're the real thing!$"

Johto_Route35_EventScript_Route35_2_After::
	.string "The road ahead is yours.$"

Johto_Route35_EventScript_Route35_3::
	trainerbattle_single TRAINER_JOHTO_ROUTE35_3, Johto_Route35_EventScript_Route35_3_Intro, Johto_Route35_EventScript_Route35_3_Lose
	msgbox Johto_Route35_EventScript_Route35_3_After, MSGBOX_AUTOCLOSE
	end

Johto_Route35_EventScript_Route35_3_Intro::
	.string "The forest is off limits while the\n"
	.string "tower learns to sing!$"

Johto_Route35_EventScript_Route35_3_Lose::
	.string "You're the real thing!$"

Johto_Route35_EventScript_Route35_3_After::
	.string "The road ahead is yours.$"

Johto_Route35_EventScript_Item::
	finditem ITEM_LEAF_STONE
	end

Johto_Route35_EventScript_Celebi::
	lock
	faceplayer
	callnative Saga_CountJohtoBadges
	goto_if_lt VAR_RESULT, 8, Johto_Route35_EventScript_Celebi_Asleep
	setwildbattle SPECIES_CELEBI, 40
	waitse
	playmoncry SPECIES_CELEBI, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Johto_Route35_EventScript_Celebi_Stays
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Johto_Route35_EventScript_Celebi_Stays
	setflag FLAG_SAGA_JOHTO_HIDE_CELEBI
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EventScript_RemoveStaticMon
	release
	end

Johto_Route35_EventScript_Celebi_Stays::
	release
	end

Johto_Route35_EventScript_Celebi_Asleep::
	msgbox Johto_Route35_EventScript_Celebi_Text, MSGBOX_DEFAULT
	release
	end

Johto_Route35_EventScript_Celebi_Text::
	.string "It looks through you, listening to\n"
	.string "something far away.\p"
	.string "Perhaps with 8 JOHTO BADGES it\n"
	.string "would notice you.$"

