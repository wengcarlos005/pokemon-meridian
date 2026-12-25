Alola_Paniola_Rancho_MapScripts::
	.byte 0

Alola_Paniola_Rancho_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_ALOLA_GIFT_PANIOLA_RANCHO, Alola_Paniola_Rancho_EventScript_Resident_Done
	msgbox Alola_Paniola_Rancho_EventScript_Resident_Text, MSGBOX_DEFAULT
	givemon SPECIES_MILTANK, 620
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Alola_Paniola_Rancho_EventScript_Resident_Got
	waitmessage
	waitfanfare
	setflag FLAG_ALOLA_GIFT_PANIOLA_RANCHO
Alola_Paniola_Rancho_EventScript_Resident_Done::
	msgbox Alola_Paniola_Rancho_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Alola_Paniola_Rancho_EventScript_Resident_Text::
	.string "Trouxe esta aqui de JOHTO. A melhor do\n"
	.string "rancho!\p"
	.string "Mas ela quer correr mundo. Trata bem\n"
	.string "dela, viu?$"

Alola_Paniola_Rancho_EventScript_Resident_After::
	.string "Leite todo dia. Nunca esqueça de\n"
	.string "agradecer.$"

Alola_Paniola_Rancho_EventScript_Resident_Got::
	.string "{PLAYER} recebeu MILTANK!$"

