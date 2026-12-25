Galar_Motostoke_Hotel_MapScripts::
	.byte 0

Galar_Motostoke_Hotel_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_GALAR_GIFT_MOTOSTOKE_HOTEL, Galar_Motostoke_Hotel_EventScript_Resident_Done
	msgbox Galar_Motostoke_Hotel_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_FIRIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GALAR_GIFT_MOTOSTOKE_HOTEL
Galar_Motostoke_Hotel_EventScript_Resident_Done::
	msgbox Galar_Motostoke_Hotel_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Galar_Motostoke_Hotel_EventScript_Resident_Text::
	.string "Isto caiu da fornalha sem derreter!\p"
	.string "O KABU disse: dê a quem não derrete\n"
	.string "também.$"

Galar_Motostoke_Hotel_EventScript_Resident_After::
	.string "Ele fala bonito assim mesmo.$"

