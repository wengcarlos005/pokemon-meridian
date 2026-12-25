Galar_Hammerlocke_Casa_MapScripts::
	.byte 0

Galar_Hammerlocke_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_GALAR_GIFT_HAMMERLOCKE_CASA, Galar_Hammerlocke_Casa_EventScript_Resident_Done
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 3, Galar_Hammerlocke_Casa_EventScript_Resident_Later
	msgbox Galar_Hammerlocke_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	givemon SPECIES_LARVITAR, 739
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Galar_Hammerlocke_Casa_EventScript_Resident_Got
	waitmessage
	waitfanfare
	setflag FLAG_GALAR_GIFT_HAMMERLOCKE_CASA
Galar_Hammerlocke_Casa_EventScript_Resident_Done::
	msgbox Galar_Hammerlocke_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Galar_Hammerlocke_Casa_EventScript_Resident_Text::
	.string "O meu filho trouxe de JOHTO uma\n"
	.string "pedrinha que COME pedras!\p"
	.string "Ela já comeu metade da muralha. Por\n"
	.string "favor!$"

Galar_Hammerlocke_Casa_EventScript_Resident_After::
	.string "O prefeito agradece.$"

Galar_Hammerlocke_Casa_EventScript_Resident_Got::
	.string "{PLAYER} recebeu LARVITAR!$"

Galar_Hammerlocke_Casa_EventScript_Resident_Later::
	msgbox Galar_Hammerlocke_Casa_EventScript_Resident_LaterText, MSGBOX_DEFAULT
	release
	end

Galar_Hammerlocke_Casa_EventScript_Resident_LaterText::
	.string "Eu tenho um presente para alguém forte.\p"
	.string "Volte com 3 INSÍGNIAS daqui.$"

