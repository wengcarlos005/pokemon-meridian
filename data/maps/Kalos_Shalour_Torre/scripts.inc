Kalos_Shalour_Torre_MapScripts::
	.byte 0

Kalos_Shalour_Torre_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_KALOS_GIFT_SHALOUR_TORRE, Kalos_Shalour_Torre_EventScript_Resident_Done
	msgbox Kalos_Shalour_Torre_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_LUCARIONITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_KALOS_GIFT_SHALOUR_TORRE
Kalos_Shalour_Torre_EventScript_Resident_Done::
	msgbox Kalos_Shalour_Torre_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Kalos_Shalour_Torre_EventScript_Resident_Text::
	.string "Eu sou o avô da KORRINA, guardião da\n"
	.string "pedra-mãe.\p"
	.string "A sua aura e a dos seus POKéMON batem\n"
	.string "no mesmo compasso. Tome!$"

Kalos_Shalour_Torre_EventScript_Resident_After::
	.string "Mega não é força. É confiança com luz.$"

