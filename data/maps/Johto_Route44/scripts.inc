Johto_Route44_MapScripts::
	.byte 0

Johto_Route44_EventScript_Sign1::
	msgbox Johto_Route44_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Johto_Route44_EventScript_Sign1_Text::
	.string "ICE PATH\n"
	.string "Watch your step.$"

Johto_Route44_EventScript_Route44_1::
	trainerbattle_single TRAINER_JOHTO_ROUTE44_1, Johto_Route44_EventScript_Route44_1_Intro, Johto_Route44_EventScript_Route44_1_Lose
	msgbox Johto_Route44_EventScript_Route44_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Route44_EventScript_Route44_1_Intro::
	.string "I froze waiting for you!$"

Johto_Route44_EventScript_Route44_1_Lose::
	.string "You're the real thing!$"

Johto_Route44_EventScript_Route44_1_After::
	.string "The road ahead is yours.$"

Johto_Route44_EventScript_Route44_2::
	trainerbattle_single TRAINER_JOHTO_ROUTE44_2, Johto_Route44_EventScript_Route44_2_Intro, Johto_Route44_EventScript_Route44_2_Lose
	msgbox Johto_Route44_EventScript_Route44_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Route44_EventScript_Route44_2_Intro::
	.string "Cold hands, cold tactics!$"

Johto_Route44_EventScript_Route44_2_Lose::
	.string "You're the real thing!$"

Johto_Route44_EventScript_Route44_2_After::
	.string "The road ahead is yours.$"

Johto_Route44_EventScript_Route44_3::
	trainerbattle_single TRAINER_JOHTO_ROUTE44_3, Johto_Route44_EventScript_Route44_3_Intro, Johto_Route44_EventScript_Route44_3_Lose
	msgbox Johto_Route44_EventScript_Route44_3_After, MSGBOX_AUTOCLOSE
	end

Johto_Route44_EventScript_Route44_3_Intro::
	.string "The boss will hear our signal!$"

Johto_Route44_EventScript_Route44_3_Lose::
	.string "You're the real thing!$"

Johto_Route44_EventScript_Route44_3_After::
	.string "The road ahead is yours.$"

Johto_Route44_EventScript_Item::
	finditem ITEM_ICE_STONE
	end

Johto_Route44_EventScript_Entei::
	lock
	faceplayer
	callnative Saga_CountJohtoBadges
	goto_if_lt VAR_RESULT, 4, Johto_Route44_EventScript_Entei_Asleep
	setwildbattle SPECIES_ENTEI, 42
	waitse
	playmoncry SPECIES_ENTEI, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Johto_Route44_EventScript_Entei_Stays
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Johto_Route44_EventScript_Entei_Stays
	setflag FLAG_SAGA_JOHTO_HIDE_ENTEI
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EventScript_RemoveStaticMon
	release
	end

Johto_Route44_EventScript_Entei_Stays::
	release
	end

Johto_Route44_EventScript_Entei_Asleep::
	msgbox Johto_Route44_EventScript_Entei_Text, MSGBOX_DEFAULT
	release
	end

Johto_Route44_EventScript_Entei_Text::
	.string "It looks through you, listening to\n"
	.string "something far away.\p"
	.string "Perhaps with 4 JOHTO BADGES it\n"
	.string "would notice you.$"

