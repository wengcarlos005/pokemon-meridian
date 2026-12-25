Unova_Undella_Casa_MapScripts::
	.byte 0

Unova_Undella_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_UNOVA_GIFT_UNDELLA_CASA, Unova_Undella_Casa_EventScript_Resident_Done
	msgbox Unova_Undella_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	givemon SPECIES_FENNEKIN, 460
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Unova_Undella_Casa_EventScript_Resident_Got
	waitmessage
	waitfanfare
	setflag FLAG_UNOVA_GIFT_UNDELLA_CASA
Unova_Undella_Casa_EventScript_Resident_Done::
	msgbox Unova_Undella_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Unova_Undella_Casa_EventScript_Resident_Text::
	.string "Achei esta raposinha dormindo na minha\n"
	.string "rede. Coleira de KALOS!\p"
	.string "Mandei carta para o dono e ele disse:\n"
	.string "fique com alguém valente.$"

Unova_Undella_Casa_EventScript_Resident_After::
	.string "Ela gosta de gravetos. Leve sempre um.$"

Unova_Undella_Casa_EventScript_Resident_Got::
	.string "{PLAYER} recebeu FENNEKIN!$"

