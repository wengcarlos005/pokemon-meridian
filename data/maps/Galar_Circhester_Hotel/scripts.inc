Galar_Circhester_Hotel_MapScripts::
	.byte 0

Galar_Circhester_Hotel_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_GALAR_GIFT_CIRCHESTER_HOTEL, Galar_Circhester_Hotel_EventScript_Resident_Done
	msgbox Galar_Circhester_Hotel_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_ICIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GALAR_GIFT_CIRCHESTER_HOTEL
Galar_Circhester_Hotel_EventScript_Resident_Done::
	msgbox Galar_Circhester_Hotel_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Galar_Circhester_Hotel_EventScript_Resident_Text::
	.string "A MELONY, mãe do GORDIE, me ensinou a\n"
	.string "esquiar. Eu caí em cima disto.$"

Galar_Circhester_Hotel_EventScript_Resident_After::
	.string "Vou descer outra vez. De barriga.$"

