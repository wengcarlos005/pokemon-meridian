Sinnoh_Sunyshore_Farol_MapScripts::
	.byte 0

Sinnoh_Sunyshore_Farol_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_GIFT_SUNYSHORE_FAROL, Sinnoh_Sunyshore_Farol_EventScript_Resident_Done
	msgbox Sinnoh_Sunyshore_Farol_EventScript_Resident_Text, MSGBOX_DEFAULT
	givemon SPECIES_ROTOM, 360
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Sinnoh_Sunyshore_Farol_EventScript_Resident_Got
	waitmessage
	waitfanfare
	setflag FLAG_SINNOH_GIFT_SUNYSHORE_FAROL
Sinnoh_Sunyshore_Farol_EventScript_Resident_Done::
	msgbox Sinnoh_Sunyshore_Farol_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Sinnoh_Sunyshore_Farol_EventScript_Resident_Text::
	.string "Ele entrou no farol, no rádio e na minha\n"
	.string "torradeira!\p"
	.string "Leve antes que ele aprenda a dirigir.$"

Sinnoh_Sunyshore_Farol_EventScript_Resident_After::
	.string "Enfim, torradas sem choque.$"

Sinnoh_Sunyshore_Farol_EventScript_Resident_Got::
	.string "{PLAYER} recebeu ROTOM!$"

