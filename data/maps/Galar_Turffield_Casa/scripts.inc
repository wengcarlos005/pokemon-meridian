Galar_Turffield_Casa_MapScripts::
	.byte 0

Galar_Turffield_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_GALAR_GIFT_TURFFIELD_CASA, Galar_Turffield_Casa_EventScript_Resident_Done
	msgbox Galar_Turffield_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_GRASSY_SEED
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GALAR_GIFT_TURFFIELD_CASA
Galar_Turffield_Casa_EventScript_Resident_Done::
	msgbox Galar_Turffield_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Galar_Turffield_Casa_EventScript_Resident_Text::
	.string "Nasceu uma abóbora de seis quilos! Mas\n"
	.string "isto aqui também nasceu.$"

Galar_Turffield_Casa_EventScript_Resident_After::
	.string "O segredo é adubo e música alta.$"

