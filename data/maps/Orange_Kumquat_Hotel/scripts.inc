Orange_Kumquat_Hotel_MapScripts::
	.byte 0

Orange_Kumquat_Hotel_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_ORANGE_GIFT_KUMQUAT_HOTEL, Orange_Kumquat_Hotel_EventScript_Resident_Done
	msgbox Orange_Kumquat_Hotel_EventScript_Resident_Text, MSGBOX_DEFAULT
	givemon SPECIES_SCORBUNNY, 110
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Orange_Kumquat_Hotel_EventScript_Resident_Got
	waitmessage
	waitfanfare
	setflag FLAG_ORANGE_GIFT_KUMQUAT_HOTEL
Orange_Kumquat_Hotel_EventScript_Resident_Done::
	msgbox Orange_Kumquat_Hotel_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Orange_Kumquat_Hotel_EventScript_Resident_Text::
	.string "O papai comprou este coelho em GALAR,\n"
	.string "mas ele não cabe na suíte. Ele CHUTA\l"
	.string "tudo!\p"
	.string "Você corre bastante? Fica com ele!$"

Orange_Kumquat_Hotel_EventScript_Resident_After::
	.string "A suíte ficou tão silenciosa...$"

Orange_Kumquat_Hotel_EventScript_Resident_Got::
	.string "{PLAYER} recebeu SCORBUNNY!$"

