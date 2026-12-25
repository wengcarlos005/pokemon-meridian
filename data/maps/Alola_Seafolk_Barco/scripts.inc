Alola_Seafolk_Barco_MapScripts::
	.byte 0

Alola_Seafolk_Barco_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_ALOLA_GIFT_SEAFOLK_BARCO, Alola_Seafolk_Barco_EventScript_Resident_Done
	msgbox Alola_Seafolk_Barco_EventScript_Resident_Text, MSGBOX_DEFAULT
	givemon SPECIES_DRATINI, 649
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Alola_Seafolk_Barco_EventScript_Resident_Got
	waitmessage
	waitfanfare
	setflag FLAG_ALOLA_GIFT_SEAFOLK_BARCO
Alola_Seafolk_Barco_EventScript_Resident_Done::
	msgbox Alola_Seafolk_Barco_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Alola_Seafolk_Barco_EventScript_Resident_Text::
	.string "Pesquei esta menina a caminho daqui,\n"
	.string "longe, muito longe!\p"
	.string "Num barco ela não cresce. Leva para o\n"
	.string "céu.$"

Alola_Seafolk_Barco_EventScript_Resident_After::
	.string "Quando ela voar, acena para nós.$"

Alola_Seafolk_Barco_EventScript_Resident_Got::
	.string "{PLAYER} recebeu DRATINI!$"

