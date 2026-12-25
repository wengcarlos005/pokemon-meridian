Hisui_Grande_Casa_MapScripts::
	.byte 0

Hisui_Grande_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_HISUI_GIFT_GRANDE_CASA, Hisui_Grande_Casa_EventScript_Resident_Done
	msgbox Hisui_Grande_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_PINSIRITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_HISUI_GIFT_GRANDE_CASA
Hisui_Grande_Casa_EventScript_Resident_Done::
	msgbox Hisui_Grande_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Hisui_Grande_Casa_EventScript_Resident_Text::
	.string "No oco da árvore havia isto, preso na\n"
	.string "resina.\p"
	.string "Brilha como uma asa.$"

Hisui_Grande_Casa_EventScript_Resident_After::
	.string "A árvore agradece com sombra.$"

