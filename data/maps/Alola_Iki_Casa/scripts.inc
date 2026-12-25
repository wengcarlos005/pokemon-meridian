Alola_Iki_Casa_MapScripts::
	.byte 0

Alola_Iki_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_ALOLA_GIFT_IKI_CASA, Alola_Iki_Casa_EventScript_Resident_Done
	msgbox Alola_Iki_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	givemon SPECIES_EEVEE, 608
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Alola_Iki_Casa_EventScript_Resident_Got
	waitmessage
	waitfanfare
	setflag FLAG_ALOLA_GIFT_IKI_CASA
Alola_Iki_Casa_EventScript_Resident_Done::
	msgbox Alola_Iki_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Alola_Iki_Casa_EventScript_Resident_Text::
	.string "Este EEVEE cruzou o mar escondido na\n"
	.string "minha mala, desde KANTO!\p"
	.string "Ele merece uma aventura inteira, não só\n"
	.string "uma mala.$"

Alola_Iki_Casa_EventScript_Resident_After::
	.string "Qual evolução será? Mal posso esperar!$"

Alola_Iki_Casa_EventScript_Resident_Got::
	.string "{PLAYER} recebeu EEVEE!$"

