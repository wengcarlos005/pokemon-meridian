Paldea_Alfornada_Forno_MapScripts::
	.byte 0

Paldea_Alfornada_Forno_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_PALDEA_GIFT_ALFORNADA_FORNO, Paldea_Alfornada_Forno_EventScript_Resident_Done
	msgbox Paldea_Alfornada_Forno_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_PSYCHIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_PALDEA_GIFT_ALFORNADA_FORNO
Paldea_Alfornada_Forno_EventScript_Resident_Done::
	msgbox Paldea_Alfornada_Forno_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Paldea_Alfornada_Forno_EventScript_Resident_Text::
	.string "Pus argila no forno e saiu cristal. Vinte\n"
	.string "anos de cerâmica e nunca vi isso!$"

Paldea_Alfornada_Forno_EventScript_Resident_After::
	.string "O vaso ficou torto, aliás.$"

