Paldea_Poco_Casa_MapScripts::
	.byte 0

Paldea_Poco_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_PALDEA_GIFT_POCO_CASA, Paldea_Poco_Casa_EventScript_Resident_Done
	msgbox Paldea_Poco_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	givemon SPECIES_POPPLIO, 865
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Paldea_Poco_Casa_EventScript_Resident_Got
	waitmessage
	waitfanfare
	setflag FLAG_PALDEA_GIFT_POCO_CASA
Paldea_Poco_Casa_EventScript_Resident_Done::
	msgbox Paldea_Poco_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Paldea_Poco_Casa_EventScript_Resident_Text::
	.string "Um circo de ALOLA parou aqui e este\n"
	.string "artista não quis ir embora.\p"
	.string "Bolhas pela casa inteira! Leve, leve!$"

Paldea_Poco_Casa_EventScript_Resident_After::
	.string "O chão já secou. Quase.$"

Paldea_Poco_Casa_EventScript_Resident_Got::
	.string "{PLAYER} recebeu POPPLIO!$"

