Kalos_Couriway_Casa_MapScripts::
	.byte 0

Kalos_Couriway_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_KALOS_GIFT_COURIWAY_CASA, Kalos_Couriway_Casa_EventScript_Resident_Done
	msgbox Kalos_Couriway_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	givemon SPECIES_RALTS, 560
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Kalos_Couriway_Casa_EventScript_Resident_Got
	waitmessage
	waitfanfare
	setflag FLAG_KALOS_GIFT_COURIWAY_CASA
Kalos_Couriway_Casa_EventScript_Resident_Done::
	msgbox Kalos_Couriway_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Kalos_Couriway_Casa_EventScript_Resident_Text::
	.string "O meu irmão trouxe este RALTS de HOENN.\n"
	.string "Ele sente tudo o que eu sinto!\p"
	.string "Hoje ele sentiu que devia ir com você.$"

Kalos_Couriway_Casa_EventScript_Resident_After::
	.string "Se você sorrir, ele brilha.$"

Kalos_Couriway_Casa_EventScript_Resident_Got::
	.string "{PLAYER} recebeu RALTS!$"

