Paldea_Cortondo_Doceria_MapScripts::
	.byte 0

Paldea_Cortondo_Doceria_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_PALDEA_GIFT_CORTONDO_DOCERIA, Paldea_Cortondo_Doceria_EventScript_Resident_Done
	msgbox Paldea_Cortondo_Doceria_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_BUGINIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_PALDEA_GIFT_CORTONDO_DOCERIA
Paldea_Cortondo_Doceria_EventScript_Resident_Done::
	msgbox Paldea_Cortondo_Doceria_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Paldea_Cortondo_Doceria_EventScript_Resident_Text::
	.string "Este cristal estava dentro da farinha!\n"
	.string "Imagina se eu asso?$"

Paldea_Cortondo_Doceria_EventScript_Resident_After::
	.string "O bolo do dia é de mel de COMBEE.$"

