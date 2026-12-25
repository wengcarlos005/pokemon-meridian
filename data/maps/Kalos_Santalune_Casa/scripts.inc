Kalos_Santalune_Casa_MapScripts::
	.byte 0

Kalos_Santalune_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_KALOS_GIFT_SANTALUNE_CASA, Kalos_Santalune_Casa_EventScript_Resident_Done
	msgbox Kalos_Santalune_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_KEBIA_BERRY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_KALOS_GIFT_SANTALUNE_CASA
Kalos_Santalune_Casa_EventScript_Resident_Done::
	msgbox Kalos_Santalune_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Kalos_Santalune_Casa_EventScript_Resident_Text::
	.string "As cercas vivas são minhas. Podo todas\n"
	.string "à mão!\p"
	.string "Tome umas frutinhas do quintal.$"

Kalos_Santalune_Casa_EventScript_Resident_After::
	.string "O segredo é conversar com as plantas.$"

