Johto_Route38_MapScripts::
	.byte 0

Johto_Route38_EventScript_Sign1::
	msgbox Johto_Route38_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Johto_Route38_EventScript_Sign1_Text::
	.string "ROUTE 38\n"
	.string "OLIVINE CITY - ECRUTEAK CITY$"

Johto_Route38_EventScript_Route38_1::
	trainerbattle_single TRAINER_JOHTO_ROUTE38_1, Johto_Route38_EventScript_Route38_1_Intro, Johto_Route38_EventScript_Route38_1_Lose
	msgbox Johto_Route38_EventScript_Route38_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Route38_EventScript_Route38_1_Intro::
	.string "Land makes me seasick!$"

Johto_Route38_EventScript_Route38_1_Lose::
	.string "You're the real thing!$"

Johto_Route38_EventScript_Route38_1_After::
	.string "The road ahead is yours.$"

Johto_Route38_EventScript_Route38_2::
	trainerbattle_single TRAINER_JOHTO_ROUTE38_2, Johto_Route38_EventScript_Route38_2_Intro, Johto_Route38_EventScript_Route38_2_Lose
	msgbox Johto_Route38_EventScript_Route38_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Route38_EventScript_Route38_2_Intro::
	.string "A thunderclap ran beside me!$"

Johto_Route38_EventScript_Route38_2_Lose::
	.string "You're the real thing!$"

Johto_Route38_EventScript_Route38_2_After::
	.string "The road ahead is yours.$"

Johto_Route38_EventScript_Route38_3::
	trainerbattle_single TRAINER_JOHTO_ROUTE38_3, Johto_Route38_EventScript_Route38_3_Intro, Johto_Route38_EventScript_Route38_3_Lose
	msgbox Johto_Route38_EventScript_Route38_3_After, MSGBOX_AUTOCLOSE
	end

Johto_Route38_EventScript_Route38_3_Intro::
	.string "Shine bright, sweetie!$"

Johto_Route38_EventScript_Route38_3_Lose::
	.string "You're the real thing!$"

Johto_Route38_EventScript_Route38_3_After::
	.string "The road ahead is yours.$"

Johto_Route38_EventScript_Item::
	finditem ITEM_MOOMOO_MILK
	end

Johto_Route38_EventScript_Raikou::
	lock
	faceplayer
	callnative Saga_CountJohtoBadges
	goto_if_lt VAR_RESULT, 4, Johto_Route38_EventScript_Raikou_Asleep
	setwildbattle SPECIES_RAIKOU, 42
	waitse
	playmoncry SPECIES_RAIKOU, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Johto_Route38_EventScript_Raikou_Stays
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Johto_Route38_EventScript_Raikou_Stays
	setflag FLAG_SAGA_JOHTO_HIDE_RAIKOU
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EventScript_RemoveStaticMon
	release
	end

Johto_Route38_EventScript_Raikou_Stays::
	release
	end

Johto_Route38_EventScript_Raikou_Asleep::
	msgbox Johto_Route38_EventScript_Raikou_Text, MSGBOX_DEFAULT
	release
	end

Johto_Route38_EventScript_Raikou_Text::
	.string "It looks through you, listening to\n"
	.string "something far away.\p"
	.string "Perhaps with 4 JOHTO BADGES it\n"
	.string "would notice you.$"

