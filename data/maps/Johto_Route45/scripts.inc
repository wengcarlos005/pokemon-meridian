Johto_Route45_MapScripts::
	.byte 0

Johto_Route45_EventScript_Sign1::
	msgbox Johto_Route45_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Johto_Route45_EventScript_Sign1_Text::
	.string "ROUTE 45\n"
	.string "Mountain road to NEW BARK$"

Johto_Route45_EventScript_Route45_1::
	trainerbattle_single TRAINER_JOHTO_ROUTE45_1, Johto_Route45_EventScript_Route45_1_Intro, Johto_Route45_EventScript_Route45_1_Lose
	msgbox Johto_Route45_EventScript_Route45_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Route45_EventScript_Route45_1_Intro::
	.string "One road, all downhill!$"

Johto_Route45_EventScript_Route45_1_Lose::
	.string "You're the real thing!$"

Johto_Route45_EventScript_Route45_1_After::
	.string "The road ahead is yours.$"

Johto_Route45_EventScript_Route45_2::
	trainerbattle_single TRAINER_JOHTO_ROUTE45_2, Johto_Route45_EventScript_Route45_2_Intro, Johto_Route45_EventScript_Route45_2_Lose
	msgbox Johto_Route45_EventScript_Route45_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Route45_EventScript_Route45_2_Intro::
	.string "The mountain is my master!$"

Johto_Route45_EventScript_Route45_2_Lose::
	.string "You're the real thing!$"

Johto_Route45_EventScript_Route45_2_After::
	.string "The road ahead is yours.$"

Johto_Route45_EventScript_Route45_3::
	trainerbattle_single TRAINER_JOHTO_ROUTE45_3, Johto_Route45_EventScript_Route45_3_Intro, Johto_Route45_EventScript_Route45_3_Lose
	msgbox Johto_Route45_EventScript_Route45_3_After, MSGBOX_AUTOCLOSE
	end

Johto_Route45_EventScript_Route45_3_Intro::
	.string "Only the best walk down here!$"

Johto_Route45_EventScript_Route45_3_Lose::
	.string "You're the real thing!$"

Johto_Route45_EventScript_Route45_3_After::
	.string "The road ahead is yours.$"

Johto_Route45_EventScript_Item::
	finditem ITEM_FULL_RESTORE
	end

