Unova_Nuvema_Casa_MapScripts::
	.byte 0

Unova_Nuvema_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_UNOVA_GIFT_NUVEMA_CASA, Unova_Nuvema_Casa_EventScript_Resident_Done
	msgbox Unova_Nuvema_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	givemon SPECIES_FLETCHLING, 408
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Unova_Nuvema_Casa_EventScript_Resident_Got
	waitmessage
	waitfanfare
	setflag FLAG_UNOVA_GIFT_NUVEMA_CASA
Unova_Nuvema_Casa_EventScript_Resident_Done::
	msgbox Unova_Nuvema_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Unova_Nuvema_Casa_EventScript_Resident_Text::
	.string "A minha filha viajou para KALOS e\n"
	.string "mandou este passarinho.\p"
	.string "Ele canta toda manhã. TODA manhã. Leva?$"

Unova_Nuvema_Casa_EventScript_Resident_After::
	.string "Finalmente vou dormir até as sete!$"

Unova_Nuvema_Casa_EventScript_Resident_Got::
	.string "{PLAYER} recebeu FLETCHLING!$"

