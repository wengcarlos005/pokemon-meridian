Kalos_Laverre_Casa_MapScripts::
	.byte 0

Kalos_Laverre_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_KALOS_GIFT_LAVERRE_CASA, Kalos_Laverre_Casa_EventScript_Resident_Done
	msgbox Kalos_Laverre_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_FAIRIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_KALOS_GIFT_LAVERRE_CASA
Kalos_Laverre_Casa_EventScript_Resident_Done::
	msgbox Kalos_Laverre_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Kalos_Laverre_Casa_EventScript_Resident_Text::
	.string "Costurei este cristal na barra de um\n"
	.string "vestido. A cliente nunca voltou.\p"
	.string "Fica melhor em você.$"

Kalos_Laverre_Casa_EventScript_Resident_After::
	.string "A VALERIE desenha até para POKéMON!$"

