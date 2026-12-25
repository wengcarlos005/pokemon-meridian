Kalos_Aquacorde_Casa_MapScripts::
	.byte 0

Kalos_Aquacorde_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_KALOS_GIFT_AQUACORDE_CASA, Kalos_Aquacorde_Casa_EventScript_Resident_Done
	msgbox Kalos_Aquacorde_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	givemon SPECIES_CHIKORITA, 508
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Kalos_Aquacorde_Casa_EventScript_Resident_Got
	waitmessage
	waitfanfare
	setflag FLAG_KALOS_GIFT_AQUACORDE_CASA
Kalos_Aquacorde_Casa_EventScript_Resident_Done::
	msgbox Kalos_Aquacorde_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Kalos_Aquacorde_Casa_EventScript_Resident_Text::
	.string "O professor SYCAMORE cuidava deste\n"
	.string "bebê de JOHTO.\p"
	.string "Ele prefere viajar a ficar em\n"
	.string "laboratório. Com quem será que se\l"
	.string "parece?$"

Kalos_Aquacorde_Casa_EventScript_Resident_After::
	.string "Folhas frescas toda manhã, combinado?$"

Kalos_Aquacorde_Casa_EventScript_Resident_Got::
	.string "{PLAYER} recebeu CHIKORITA!$"

