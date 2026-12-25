Alola_Heahea_Hotel_MapScripts::
	.byte 0

Alola_Heahea_Hotel_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_ALOLA_GIFT_HEAHEA_HOTEL, Alola_Heahea_Hotel_EventScript_Resident_Done
	msgbox Alola_Heahea_Hotel_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_WATERIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ALOLA_GIFT_HEAHEA_HOTEL
Alola_Heahea_Hotel_EventScript_Resident_Done::
	msgbox Alola_Heahea_Hotel_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Alola_Heahea_Hotel_EventScript_Resident_Text::
	.string "Piscina, praia, piscina... Achei isto no\n"
	.string "fundo de uma das duas.$"

Alola_Heahea_Hotel_EventScript_Resident_After::
	.string "Amanhã, praia. Depois, piscina.$"

