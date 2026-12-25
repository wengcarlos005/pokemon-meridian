Johto_Route37_MapScripts::
	.byte 0

Johto_Route37_EventScript_Sign1::
	msgbox Johto_Route37_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Johto_Route37_EventScript_Sign1_Text::
	.string "ROTA 37 ECRUTEAK CITY ao norte$"

Johto_Route37_EventScript_Route37_1::
	trainerbattle_single TRAINER_JOHTO_ROUTE37_1, Johto_Route37_EventScript_Route37_1_Intro, Johto_Route37_EventScript_Route37_1_Lose
	msgbox Johto_Route37_EventScript_Route37_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Route37_EventScript_Route37_1_Intro::
	.string "Eu previ a sua derrota!$"

Johto_Route37_EventScript_Route37_1_Lose::
	.string "Você é para valer!$"

Johto_Route37_EventScript_Route37_1_After::
	.string "A estrada à frente é sua.$"

Johto_Route37_EventScript_Route37_2::
	trainerbattle_single TRAINER_JOHTO_ROUTE37_2, Johto_Route37_EventScript_Route37_2_Intro, Johto_Route37_EventScript_Route37_2_Lose
	msgbox Johto_Route37_EventScript_Route37_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Route37_EventScript_Route37_2_Intro::
	.string "O fogo nunca esquece!$"

Johto_Route37_EventScript_Route37_2_Lose::
	.string "Você é para valer!$"

Johto_Route37_EventScript_Route37_2_After::
	.string "A estrada à frente é sua.$"

Johto_Route37_EventScript_Item::
	finditem ITEM_MOON_STONE
	end

