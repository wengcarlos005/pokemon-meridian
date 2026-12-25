Sinnoh_Sandgem_Casa_MapScripts::
	.byte 0

Sinnoh_Sandgem_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_GIFT_SANDGEM_CASA, Sinnoh_Sandgem_Casa_EventScript_Resident_Done
	msgbox Sinnoh_Sandgem_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	givemon SPECIES_CYNDAQUIL, 308
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Sinnoh_Sandgem_Casa_EventScript_Resident_Got
	waitmessage
	waitfanfare
	setflag FLAG_SINNOH_GIFT_SANDGEM_CASA
Sinnoh_Sandgem_Casa_EventScript_Resident_Done::
	msgbox Sinnoh_Sandgem_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Sinnoh_Sandgem_Casa_EventScript_Resident_Text::
	.string "Este filhote nasceu de um OVO que veio\n"
	.string "de JOHTO.\p"
	.string "Ele acende quando está feliz. Cuide bem\n"
	.string "dele!$"

Sinnoh_Sandgem_Casa_EventScript_Resident_After::
	.string "Cuidado com as cortinas, viu?$"

Sinnoh_Sandgem_Casa_EventScript_Resident_Got::
	.string "{PLAYER} recebeu CYNDAQUIL!$"

