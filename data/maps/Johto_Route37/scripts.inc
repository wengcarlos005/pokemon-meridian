Johto_Route37_MapScripts::
	.byte 0

Johto_Route37_EventScript_Sign1::
	msgbox Johto_Route37_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Johto_Route37_EventScript_Sign1_Text::
	.string "ROUTE 37\n"
	.string "ECRUTEAK CITY to the north$"

Johto_Route37_EventScript_Route37_1::
	trainerbattle_single TRAINER_JOHTO_ROUTE37_1, Johto_Route37_EventScript_Route37_1_Intro, Johto_Route37_EventScript_Route37_1_Lose
	msgbox Johto_Route37_EventScript_Route37_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Route37_EventScript_Route37_1_Intro::
	.string "I foresaw your defeat!$"

Johto_Route37_EventScript_Route37_1_Lose::
	.string "You're the real thing!$"

Johto_Route37_EventScript_Route37_1_After::
	.string "The road ahead is yours.$"

Johto_Route37_EventScript_Route37_2::
	trainerbattle_single TRAINER_JOHTO_ROUTE37_2, Johto_Route37_EventScript_Route37_2_Intro, Johto_Route37_EventScript_Route37_2_Lose
	msgbox Johto_Route37_EventScript_Route37_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Route37_EventScript_Route37_2_Intro::
	.string "The fire never forgets!$"

Johto_Route37_EventScript_Route37_2_Lose::
	.string "You're the real thing!$"

Johto_Route37_EventScript_Route37_2_After::
	.string "The road ahead is yours.$"

Johto_Route37_EventScript_Item::
	finditem ITEM_MOON_STONE
	end

