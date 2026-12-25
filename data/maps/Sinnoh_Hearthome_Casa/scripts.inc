Sinnoh_Hearthome_Casa_MapScripts::
	.byte 0

Sinnoh_Hearthome_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_GIFT_HEARTHOME_CASA, Sinnoh_Hearthome_Casa_EventScript_Resident_Done
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 3, Sinnoh_Hearthome_Casa_EventScript_Resident_Later
	msgbox Sinnoh_Hearthome_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	givemon SPECIES_SYLVEON, 320
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Sinnoh_Hearthome_Casa_EventScript_Resident_Got
	waitmessage
	waitfanfare
	setflag FLAG_SINNOH_GIFT_HEARTHOME_CASA
Sinnoh_Hearthome_Casa_EventScript_Resident_Done::
	msgbox Sinnoh_Hearthome_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Sinnoh_Hearthome_Casa_EventScript_Resident_Text::
	.string "Este EEVEE evoluiu de tanto carinho no\n"
	.string "parque!\p"
	.string "Só que ele quer ver o mundo. Leva?$"

Sinnoh_Hearthome_Casa_EventScript_Resident_After::
	.string "Ele segura a mão da gente com a fitinha.\n"
	.string "Aproveite!$"

Sinnoh_Hearthome_Casa_EventScript_Resident_Got::
	.string "{PLAYER} recebeu SYLVEON!$"

Sinnoh_Hearthome_Casa_EventScript_Resident_Later::
	msgbox Sinnoh_Hearthome_Casa_EventScript_Resident_LaterText, MSGBOX_DEFAULT
	release
	end

Sinnoh_Hearthome_Casa_EventScript_Resident_LaterText::
	.string "Eu tenho um presente para alguém forte.\p"
	.string "Volte com 3 INSÍGNIAS daqui.$"

