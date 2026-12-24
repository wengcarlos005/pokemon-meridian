Johto_Route33_MapScripts::
	.byte 0

Johto_Route33_EventScript_Sign1::
	msgbox Johto_Route33_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Johto_Route33_EventScript_Sign1_Text::
	.string "ROUTE 33\n"
	.string "AZALEA TOWN to the south$"

Johto_Route33_EventScript_Route33_1::
	trainerbattle_single TRAINER_JOHTO_ROUTE33_1, Johto_Route33_EventScript_Route33_1_Intro, Johto_Route33_EventScript_Route33_1_Lose
	msgbox Johto_Route33_EventScript_Route33_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Route33_EventScript_Route33_1_Intro::
	.string "Rain or rockfall, I stand!$"

Johto_Route33_EventScript_Route33_1_Lose::
	.string "You're the real thing!$"

Johto_Route33_EventScript_Route33_1_After::
	.string "The road ahead is yours.$"

Johto_Route33_EventScript_Route33_2::
	trainerbattle_single TRAINER_JOHTO_ROUTE33_2, Johto_Route33_EventScript_Route33_2_Intro, Johto_Route33_EventScript_Route33_2_Lose
	msgbox Johto_Route33_EventScript_Route33_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Route33_EventScript_Route33_2_Intro::
	.string "I'm lost, so let's battle!$"

Johto_Route33_EventScript_Route33_2_Lose::
	.string "You're the real thing!$"

Johto_Route33_EventScript_Route33_2_After::
	.string "The road ahead is yours.$"

Johto_Route33_EventScript_Route33_3::
	trainerbattle_single TRAINER_JOHTO_ROUTE33_3, Johto_Route33_EventScript_Route33_3_Intro, Johto_Route33_EventScript_Route33_3_Lose
	msgbox Johto_Route33_EventScript_Route33_3_After, MSGBOX_AUTOCLOSE
	end

Johto_Route33_EventScript_Route33_3_Intro::
	.string "The fish bite when the rock hums!$"

Johto_Route33_EventScript_Route33_3_Lose::
	.string "You're the real thing!$"

Johto_Route33_EventScript_Route33_3_After::
	.string "The road ahead is yours.$"

Johto_Route33_EventScript_Item::
	finditem ITEM_REVIVE
	end

