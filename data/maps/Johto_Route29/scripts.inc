Johto_Route29_MapScripts::
	.byte 0

Johto_Route29_EventScript_Sign1::
	msgbox Johto_Route29_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Johto_Route29_EventScript_Sign1_Text::
	.string "ROTA 29 CHERRYGROVE CITY - NEW BARK\n"
	.string "TOWN$"

Johto_Route29_EventScript_Route29_1::
	trainerbattle_single TRAINER_JOHTO_ROUTE29_1, Johto_Route29_EventScript_Route29_1_Intro, Johto_Route29_EventScript_Route29_1_Lose
	msgbox Johto_Route29_EventScript_Route29_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Route29_EventScript_Route29_1_Intro::
	.string "Meu RATICATE não é um RATICATE\n"
	.string "qualquer. É da elite!$"

Johto_Route29_EventScript_Route29_1_Lose::
	.string "Você é para valer!$"

Johto_Route29_EventScript_Route29_1_After::
	.string "A estrada à frente é sua.$"

Johto_Route29_EventScript_Item::
	finditem ITEM_ULTRA_BALL
	end

