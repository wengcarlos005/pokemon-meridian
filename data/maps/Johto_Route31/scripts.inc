Johto_Route31_MapScripts::
	.byte 0

Johto_Route31_EventScript_Sign1::
	msgbox Johto_Route31_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Johto_Route31_EventScript_Sign1_Text::
	.string "ROUTE 31\n"
	.string "VIOLET CITY ahead$"

Johto_Route31_EventScript_Route31_1::
	trainerbattle_single TRAINER_JOHTO_ROUTE31_1, Johto_Route31_EventScript_Route31_1_Intro, Johto_Route31_EventScript_Route31_1_Lose
	msgbox Johto_Route31_EventScript_Route31_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Route31_EventScript_Route31_1_Intro::
	.string "I caught them all at dawn!$"

Johto_Route31_EventScript_Route31_1_Lose::
	.string "You're the real thing!$"

Johto_Route31_EventScript_Route31_1_After::
	.string "The road ahead is yours.$"

Johto_Route31_EventScript_Route31_2::
	trainerbattle_single TRAINER_JOHTO_ROUTE31_2, Johto_Route31_EventScript_Route31_2_Intro, Johto_Route31_EventScript_Route31_2_Lose
	msgbox Johto_Route31_EventScript_Route31_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Route31_EventScript_Route31_2_Intro::
	.string "The ground hums here at night!$"

Johto_Route31_EventScript_Route31_2_Lose::
	.string "You're the real thing!$"

Johto_Route31_EventScript_Route31_2_After::
	.string "The road ahead is yours.$"

Johto_Route31_EventScript_Item::
	finditem ITEM_HYPER_POTION
	end

