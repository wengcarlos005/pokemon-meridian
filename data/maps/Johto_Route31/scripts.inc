Johto_Route31_MapScripts::
	.byte 0

Johto_Route31_EventScript_Sign1::
	msgbox Johto_Route31_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Johto_Route31_EventScript_Sign1_Text::
	.string "ROTA 31 VIOLET CITY à frente$"

Johto_Route31_EventScript_Route31_1::
	trainerbattle_single TRAINER_JOHTO_ROUTE31_1, Johto_Route31_EventScript_Route31_1_Intro, Johto_Route31_EventScript_Route31_1_Lose
	msgbox Johto_Route31_EventScript_Route31_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Route31_EventScript_Route31_1_Intro::
	.string "Peguei todos ao amanhecer!$"

Johto_Route31_EventScript_Route31_1_Lose::
	.string "Você é para valer!$"

Johto_Route31_EventScript_Route31_1_After::
	.string "A estrada à frente é sua.$"

Johto_Route31_EventScript_Route31_2::
	trainerbattle_single TRAINER_JOHTO_ROUTE31_2, Johto_Route31_EventScript_Route31_2_Intro, Johto_Route31_EventScript_Route31_2_Lose
	msgbox Johto_Route31_EventScript_Route31_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Route31_EventScript_Route31_2_Intro::
	.string "O chão daqui zumbe à noite!$"

Johto_Route31_EventScript_Route31_2_Lose::
	.string "Você é para valer!$"

Johto_Route31_EventScript_Route31_2_After::
	.string "A estrada à frente é sua.$"

Johto_Route31_EventScript_Item::
	finditem ITEM_HYPER_POTION
	end

