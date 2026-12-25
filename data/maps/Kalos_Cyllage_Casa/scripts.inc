Kalos_Cyllage_Casa_MapScripts::
	.byte 0

Kalos_Cyllage_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_KALOS_GIFT_CYLLAGE_CASA, Kalos_Cyllage_Casa_EventScript_Resident_Done
	msgbox Kalos_Cyllage_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_JAW_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_KALOS_GIFT_CYLLAGE_CASA
Kalos_Cyllage_Casa_EventScript_Resident_Done::
	msgbox Kalos_Cyllage_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Kalos_Cyllage_Casa_EventScript_Resident_Text::
	.string "Tirei do paredão. Pelo tamanho da\n"
	.string "mandíbula, ainda bem que é antigo!$"

Kalos_Cyllage_Casa_EventScript_Resident_After::
	.string "Imagine o dentista dele.$"

