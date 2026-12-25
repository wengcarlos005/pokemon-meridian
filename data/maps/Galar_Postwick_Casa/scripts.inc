Galar_Postwick_Casa_MapScripts::
	.byte 0

Galar_Postwick_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_GALAR_GIFT_POSTWICK_CASA, Galar_Postwick_Casa_EventScript_Resident_Done
	msgbox Galar_Postwick_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	givemon SPECIES_TOTODILE, 711
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Galar_Postwick_Casa_EventScript_Resident_Got
	waitmessage
	waitfanfare
	setflag FLAG_GALAR_GIFT_POSTWICK_CASA
Galar_Postwick_Casa_EventScript_Resident_Done::
	msgbox Galar_Postwick_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Galar_Postwick_Casa_EventScript_Resident_Text::
	.string "O meu neto trouxe este dentuço de\n"
	.string "JOHTO, mas ele morde os novelos de lã!\p"
	.string "Leva, meu bem, antes que eu fique sem\n"
	.string "suéter.$"

Galar_Postwick_Casa_EventScript_Resident_After::
	.string "Tricotei um gorro para ele. Sirva-se!$"

Galar_Postwick_Casa_EventScript_Resident_Got::
	.string "{PLAYER} recebeu TOTODILE!$"

