Alola_Hauoli_Casa_MapScripts::
	.byte 0

Alola_Hauoli_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_ALOLA_GIFT_HAUOLI_CASA, Alola_Hauoli_Casa_EventScript_Resident_Done
	msgbox Alola_Hauoli_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_ALORAICHIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ALOLA_GIFT_HAUOLI_CASA
Alola_Hauoli_Casa_EventScript_Resident_Done::
	msgbox Alola_Hauoli_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Alola_Hauoli_Casa_EventScript_Resident_Text::
	.string "Um RAICHU surfista me pagou a MALASADA\n"
	.string "com isto.\p"
	.string "Eu não surfo. Você tem cara de quem\n"
	.string "surfa.$"

Alola_Hauoli_Casa_EventScript_Resident_After::
	.string "A MALASADA grande custa o dobro e vale\n"
	.string "o triplo.$"

