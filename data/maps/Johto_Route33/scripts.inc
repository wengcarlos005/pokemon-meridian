Johto_Route33_MapScripts::
	.byte 0

Johto_Route33_EventScript_Sign1::
	msgbox Johto_Route33_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Johto_Route33_EventScript_Sign1_Text::
	.string "ROTA 33 AZALEA TOWN a oeste$"

Johto_Route33_EventScript_Route33_1::
	trainerbattle_single TRAINER_JOHTO_ROUTE33_1, Johto_Route33_EventScript_Route33_1_Intro, Johto_Route33_EventScript_Route33_1_Lose
	msgbox Johto_Route33_EventScript_Route33_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Route33_EventScript_Route33_1_Intro::
	.string "Com chuva ou avalanche, fico de pé!$"

Johto_Route33_EventScript_Route33_1_Lose::
	.string "Você é para valer!$"

Johto_Route33_EventScript_Route33_1_After::
	.string "A estrada à frente é sua.$"

Johto_Route33_EventScript_Route33_2::
	trainerbattle_single TRAINER_JOHTO_ROUTE33_2, Johto_Route33_EventScript_Route33_2_Intro, Johto_Route33_EventScript_Route33_2_Lose
	msgbox Johto_Route33_EventScript_Route33_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Route33_EventScript_Route33_2_Intro::
	.string "Eu me perdi, então vamos batalhar!$"

Johto_Route33_EventScript_Route33_2_Lose::
	.string "Você é para valer!$"

Johto_Route33_EventScript_Route33_2_After::
	.string "A estrada à frente é sua.$"

Johto_Route33_EventScript_Route33_3::
	trainerbattle_single TRAINER_JOHTO_ROUTE33_3, Johto_Route33_EventScript_Route33_3_Intro, Johto_Route33_EventScript_Route33_3_Lose
	msgbox Johto_Route33_EventScript_Route33_3_After, MSGBOX_AUTOCLOSE
	end

Johto_Route33_EventScript_Route33_3_Intro::
	.string "O peixe morde quando a pedra zumbe!$"

Johto_Route33_EventScript_Route33_3_Lose::
	.string "Você é para valer!$"

Johto_Route33_EventScript_Route33_3_After::
	.string "A estrada à frente é sua.$"

Johto_Route33_EventScript_Item::
	finditem ITEM_REVIVE
	end

