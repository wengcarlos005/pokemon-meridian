Unova_Driftveil_Casa_MapScripts::
	.byte 0

Unova_Driftveil_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_UNOVA_GIFT_DRIFTVEIL_CASA, Unova_Driftveil_Casa_EventScript_Resident_Done
	msgbox Unova_Driftveil_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	givemon SPECIES_CHARCADET, 434
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Unova_Driftveil_Casa_EventScript_Resident_Got
	waitmessage
	waitfanfare
	setflag FLAG_UNOVA_GIFT_DRIFTVEIL_CASA
Unova_Driftveil_Casa_EventScript_Resident_Done::
	msgbox Unova_Driftveil_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Unova_Driftveil_Casa_EventScript_Resident_Text::
	.string "Este pequenino chegou num barco de\n"
	.string "PALDEA, todo de armadura.\p"
	.string "Ele quer um mestre. Eu só sei fazer\n"
	.string "sopa!$"

Unova_Driftveil_Casa_EventScript_Resident_After::
	.string "A sopa era boa, mas o destino dele é\n"
	.string "outro.$"

Unova_Driftveil_Casa_EventScript_Resident_Got::
	.string "{PLAYER} recebeu CHARCADET!$"

