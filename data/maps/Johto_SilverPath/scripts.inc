Johto_SilverPath_MapScripts::
	.byte 0

Johto_SilverPath_EventScript_Sign1::
	msgbox Johto_SilverPath_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Johto_SilverPath_EventScript_Sign1_Text::
	.string "JOHTO LEAGUE\n"
	.string "Eight badges, one road, no way back\n"
	.string "but forward.$"

Johto_SilverPath_EventScript_Silver::
	lock
	faceplayer
	msgbox Johto_SilverPath_EventScript_Silver_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JOHTO_SILVER_3, Johto_SilverPath_EventScript_Silver_Lose
	msgbox Johto_SilverPath_EventScript_Silver_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SAGA_JOHTO_SILVER_3
	fadescreen FADE_FROM_BLACK
	release
	end

Johto_SilverPath_EventScript_Silver_Intro::
	.string "I didn't come to stop you. I came to\n"
	.string "see if trusting them works.\p"
	.string "My POKéMON are ready. All of us.$"

Johto_SilverPath_EventScript_Silver_Lose::
	.string "…So this is what it feels like to\n"
	.string "lose and not be angry.$"

Johto_SilverPath_EventScript_Silver_After::
	.string "SILVER: Go on. LANCE is waiting.\n"
	.string "I'll catch up.$"

Johto_SilverPath_EventScript_SilverPath_1::
	trainerbattle_single TRAINER_JOHTO_SILVERPATH_1, Johto_SilverPath_EventScript_SilverPath_1_Intro, Johto_SilverPath_EventScript_SilverPath_1_Lose
	msgbox Johto_SilverPath_EventScript_SilverPath_1_After, MSGBOX_AUTOCLOSE
	end

Johto_SilverPath_EventScript_SilverPath_1_Intro::
	.string "The LEAGUE ends weak dreams!$"

Johto_SilverPath_EventScript_SilverPath_1_Lose::
	.string "You're the real thing!$"

Johto_SilverPath_EventScript_SilverPath_1_After::
	.string "The road ahead is yours.$"

Johto_SilverPath_EventScript_SilverPath_2::
	trainerbattle_single TRAINER_JOHTO_SILVERPATH_2, Johto_SilverPath_EventScript_SilverPath_2_Intro, Johto_SilverPath_EventScript_SilverPath_2_Lose
	msgbox Johto_SilverPath_EventScript_SilverPath_2_After, MSGBOX_AUTOCLOSE
	end

Johto_SilverPath_EventScript_SilverPath_2_Intro::
	.string "Show me your eight badges!$"

Johto_SilverPath_EventScript_SilverPath_2_Lose::
	.string "You're the real thing!$"

Johto_SilverPath_EventScript_SilverPath_2_After::
	.string "The road ahead is yours.$"

Johto_SilverPath_EventScript_SilverPath_3::
	trainerbattle_single TRAINER_JOHTO_SILVERPATH_3, Johto_SilverPath_EventScript_SilverPath_3_Intro, Johto_SilverPath_EventScript_SilverPath_3_Lose
	msgbox Johto_SilverPath_EventScript_SilverPath_3_After, MSGBOX_AUTOCLOSE
	end

Johto_SilverPath_EventScript_SilverPath_3_Intro::
	.string "I dreamed of a dragon, waiting.$"

Johto_SilverPath_EventScript_SilverPath_3_Lose::
	.string "You're the real thing!$"

Johto_SilverPath_EventScript_SilverPath_3_After::
	.string "The road ahead is yours.$"

Johto_SilverPath_EventScript_Item::
	finditem ITEM_MAX_REVIVE
	end

