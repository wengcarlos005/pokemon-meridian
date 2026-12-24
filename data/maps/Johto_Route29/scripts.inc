Johto_Route29_MapScripts::
	.byte 0

Johto_Route29_EventScript_Sign1::
	msgbox Johto_Route29_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Johto_Route29_EventScript_Sign1_Text::
	.string "ROUTE 29\n"
	.string "CHERRYGROVE CITY - NEW BARK TOWN$"

Johto_Route29_EventScript_Route29_1::
	trainerbattle_single TRAINER_JOHTO_ROUTE29_1, Johto_Route29_EventScript_Route29_1_Intro, Johto_Route29_EventScript_Route29_1_Lose
	msgbox Johto_Route29_EventScript_Route29_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Route29_EventScript_Route29_1_Intro::
	.string "My RATICATE is different from\n"
	.string "regular RATICATE. Top percentage!$"

Johto_Route29_EventScript_Route29_1_Lose::
	.string "You're the real thing!$"

Johto_Route29_EventScript_Route29_1_After::
	.string "The road ahead is yours.$"

Johto_Route29_EventScript_Item::
	finditem ITEM_ULTRA_BALL
	end

