Hisui_Jubileu_Casa_MapScripts::
	.byte 0

Hisui_Jubileu_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_HISUI_GIFT_JUBILEU_CASA, Hisui_Jubileu_Casa_EventScript_Resident_Done
	msgbox Hisui_Jubileu_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	givemon SPECIES_MUNCHLAX, 1061
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Hisui_Jubileu_Casa_EventScript_Resident_Got
	waitmessage
	waitfanfare
	setflag FLAG_HISUI_GIFT_JUBILEU_CASA
Hisui_Jubileu_Casa_EventScript_Resident_Done::
	msgbox Hisui_Jubileu_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Hisui_Jubileu_Casa_EventScript_Resident_Text::
	.string "Este comilão acabou com as batatas da\n"
	.string "vila inteira!\p"
	.string "Se você levar, a vila faz uma festa.$"

Hisui_Jubileu_Casa_EventScript_Resident_After::
	.string "Sobraram três batatas. FESTA!$"

Hisui_Jubileu_Casa_EventScript_Resident_Got::
	.string "{PLAYER} recebeu MUNCHLAX!$"

