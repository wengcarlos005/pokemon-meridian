Johto_Route45_MapScripts::
	.byte 0

Johto_Route45_EventScript_Sign1::
	msgbox Johto_Route45_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Johto_Route45_EventScript_Sign1_Text::
	.string "ROTA 45 Estrada da montanha para NEW\n"
	.string "BARK$"

Johto_Route45_EventScript_Route45_1::
	trainerbattle_single TRAINER_JOHTO_ROUTE45_1, Johto_Route45_EventScript_Route45_1_Intro, Johto_Route45_EventScript_Route45_1_Lose
	msgbox Johto_Route45_EventScript_Route45_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Route45_EventScript_Route45_1_Intro::
	.string "Uma estrada só, e só descida!$"

Johto_Route45_EventScript_Route45_1_Lose::
	.string "Você é para valer!$"

Johto_Route45_EventScript_Route45_1_After::
	.string "A estrada à frente é sua.$"

Johto_Route45_EventScript_Route45_2::
	trainerbattle_single TRAINER_JOHTO_ROUTE45_2, Johto_Route45_EventScript_Route45_2_Intro, Johto_Route45_EventScript_Route45_2_Lose
	msgbox Johto_Route45_EventScript_Route45_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Route45_EventScript_Route45_2_Intro::
	.string "A montanha é a minha mestra!$"

Johto_Route45_EventScript_Route45_2_Lose::
	.string "Você é para valer!$"

Johto_Route45_EventScript_Route45_2_After::
	.string "A estrada à frente é sua.$"

Johto_Route45_EventScript_Route45_3::
	trainerbattle_single TRAINER_JOHTO_ROUTE45_3, Johto_Route45_EventScript_Route45_3_Intro, Johto_Route45_EventScript_Route45_3_Lose
	msgbox Johto_Route45_EventScript_Route45_3_After, MSGBOX_AUTOCLOSE
	end

Johto_Route45_EventScript_Route45_3_Intro::
	.string "Só os melhores descem por aqui!$"

Johto_Route45_EventScript_Route45_3_Lose::
	.string "Você é para valer!$"

Johto_Route45_EventScript_Route45_3_After::
	.string "A estrada à frente é sua.$"

Johto_Route45_EventScript_Item::
	finditem ITEM_FULL_RESTORE
	end

