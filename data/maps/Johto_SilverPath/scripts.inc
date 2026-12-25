Johto_SilverPath_MapScripts::
	.byte 0

Johto_SilverPath_EventScript_Sign1::
	msgbox Johto_SilverPath_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Johto_SilverPath_EventScript_Sign1_Text::
	.string "LIGA DE JOHTO Oito insígnias, uma\n"
	.string "estrada e um só rumo: em frente.$"

Johto_SilverPath_EventScript_Silver::
	lock
	faceplayer
	msgbox Johto_SilverPath_EventScript_Silver_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JOHTO_SILVER_3, Johto_SilverPath_EventScript_Silver_Lose
	msgbox Johto_SilverPath_EventScript_Silver_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SAGA_JOHTO_SILVER_3
	fadescreen FADE_FROM_BLACK
	release
	end

Johto_SilverPath_EventScript_Silver_Intro::
	.string "Não vim impedir você. Vim ver se confiar\n"
	.string "neles funciona.\p"
	.string "Meus POKéMON estão prontos. Todos nós.$"

Johto_SilverPath_EventScript_Silver_Lose::
	.string "…Então é assim que se perde sem sentir\n"
	.string "raiva.$"

Johto_SilverPath_EventScript_Silver_After::
	.string "SILVER: Vá. LANCE está esperando. Eu\n"
	.string "alcanço você.$"

Johto_SilverPath_EventScript_SilverPath_1::
	trainerbattle_single TRAINER_JOHTO_SILVERPATH_1, Johto_SilverPath_EventScript_SilverPath_1_Intro, Johto_SilverPath_EventScript_SilverPath_1_Lose
	msgbox Johto_SilverPath_EventScript_SilverPath_1_After, MSGBOX_AUTOCLOSE
	end

Johto_SilverPath_EventScript_SilverPath_1_Intro::
	.string "A LIGA acaba com sonhos fracos!$"

Johto_SilverPath_EventScript_SilverPath_1_Lose::
	.string "Você é para valer!$"

Johto_SilverPath_EventScript_SilverPath_1_After::
	.string "A estrada à frente é sua.$"

Johto_SilverPath_EventScript_SilverPath_2::
	trainerbattle_single TRAINER_JOHTO_SILVERPATH_2, Johto_SilverPath_EventScript_SilverPath_2_Intro, Johto_SilverPath_EventScript_SilverPath_2_Lose
	msgbox Johto_SilverPath_EventScript_SilverPath_2_After, MSGBOX_AUTOCLOSE
	end

Johto_SilverPath_EventScript_SilverPath_2_Intro::
	.string "Mostre as suas oito insígnias!$"

Johto_SilverPath_EventScript_SilverPath_2_Lose::
	.string "Você é para valer!$"

Johto_SilverPath_EventScript_SilverPath_2_After::
	.string "A estrada à frente é sua.$"

Johto_SilverPath_EventScript_SilverPath_3::
	trainerbattle_single TRAINER_JOHTO_SILVERPATH_3, Johto_SilverPath_EventScript_SilverPath_3_Intro, Johto_SilverPath_EventScript_SilverPath_3_Lose
	msgbox Johto_SilverPath_EventScript_SilverPath_3_After, MSGBOX_AUTOCLOSE
	end

Johto_SilverPath_EventScript_SilverPath_3_Intro::
	.string "Sonhei com um dragão à espera.$"

Johto_SilverPath_EventScript_SilverPath_3_Lose::
	.string "Você é para valer!$"

Johto_SilverPath_EventScript_SilverPath_3_After::
	.string "A estrada à frente é sua.$"

Johto_SilverPath_EventScript_Item::
	finditem ITEM_MAX_REVIVE
	end

