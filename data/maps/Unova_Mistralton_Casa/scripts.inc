Unova_Mistralton_Casa_MapScripts::
	.byte 0

Unova_Mistralton_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_UNOVA_GIFT_MISTRALTON_CASA, Unova_Mistralton_Casa_EventScript_Resident_Done
	msgbox Unova_Mistralton_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_FLYINIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_UNOVA_GIFT_MISTRALTON_CASA
Unova_Mistralton_Casa_EventScript_Resident_Done::
	msgbox Unova_Mistralton_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Unova_Mistralton_Casa_EventScript_Resident_Text::
	.string "Caiu do céu! De verdade! A SKYLA disse\n"
	.string "que era de quem sabe voar.$"

Unova_Mistralton_Casa_EventScript_Resident_After::
	.string "Se cair outro, eu guardo para mim!$"

