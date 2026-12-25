Alola_Lanakila_Abrigo_MapScripts::
	.byte 0

Alola_Lanakila_Abrigo_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_ALOLA_GIFT_LANAKILA_ABRIGO, Alola_Lanakila_Abrigo_EventScript_Resident_Done
	msgbox Alola_Lanakila_Abrigo_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_LYCANIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ALOLA_GIFT_LANAKILA_ABRIGO
Alola_Lanakila_Abrigo_EventScript_Resident_Done::
	msgbox Alola_Lanakila_Abrigo_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Alola_Lanakila_Abrigo_EventScript_Resident_Text::
	.string "Um LYCANROC desceu da montanha e\n"
	.string "largou isto na porta.\p"
	.string "Depois uivou para a lua. Que educado.$"

Alola_Lanakila_Abrigo_EventScript_Resident_After::
	.string "Ele volta toda lua cheia.$"

