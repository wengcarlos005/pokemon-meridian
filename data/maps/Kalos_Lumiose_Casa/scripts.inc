Kalos_Lumiose_Casa_MapScripts::
	.byte 0

Kalos_Lumiose_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_KALOS_GIFT_LUMIOSE_CASA, Kalos_Lumiose_Casa_EventScript_Resident_Done
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 3, Kalos_Lumiose_Casa_EventScript_Resident_Later
	msgbox Kalos_Lumiose_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	givemon SPECIES_RIOLU, 514
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Kalos_Lumiose_Casa_EventScript_Resident_Got
	waitmessage
	waitfanfare
	setflag FLAG_KALOS_GIFT_LUMIOSE_CASA
Kalos_Lumiose_Casa_EventScript_Resident_Done::
	msgbox Kalos_Lumiose_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Kalos_Lumiose_Casa_EventScript_Resident_Text::
	.string "O KORRINA deixou este RIOLU aos meus\n"
	.string "cuidados, mas ele chuta os meus vasos!\p"
	.string "Ele precisa de aventura, não de\n"
	.string "porcelana.$"

Kalos_Lumiose_Casa_EventScript_Resident_After::
	.string "Sobraram dois vasos. Obrigado.$"

Kalos_Lumiose_Casa_EventScript_Resident_Got::
	.string "{PLAYER} recebeu RIOLU!$"

Kalos_Lumiose_Casa_EventScript_Resident_Later::
	msgbox Kalos_Lumiose_Casa_EventScript_Resident_LaterText, MSGBOX_DEFAULT
	release
	end

Kalos_Lumiose_Casa_EventScript_Resident_LaterText::
	.string "Eu tenho um presente para alguém forte.\p"
	.string "Volte com 3 INSÍGNIAS daqui.$"

