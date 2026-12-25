Hisui_Neve_Casa_MapScripts::
	.byte 0

Hisui_Neve_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_HISUI_GIFT_NEVE_CASA, Hisui_Neve_Casa_EventScript_Resident_Done
	msgbox Hisui_Neve_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_ICIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_HISUI_GIFT_NEVE_CASA
Hisui_Neve_Casa_EventScript_Resident_Done::
	msgbox Hisui_Neve_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Hisui_Neve_Casa_EventScript_Resident_Text::
	.string "Eu sou a SABI e já sabia que você vinha!\n"
	.string "Vi num sonho.\p"
	.string "No sonho eu te dava isto. Então toma!$"

Hisui_Neve_Casa_EventScript_Resident_After::
	.string "Quer saber como termina? Não conto!$"

